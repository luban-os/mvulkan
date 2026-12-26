// Pictures shown one after another: what a program draws into a swapchain comes to its window, whole and in order, in memory
// another program can be given.
#include <vulkan/vulkan_core.h>
import std;
import luban.mvulkan;
import luban.mvulkan.test.scenes;
import luban.venus;
import mcpplibs.mtest;
import openkal.map;
import openkal.types;

using namespace mcpplibs::mtest;
namespace mvulkan = luban::mvulkan;
namespace scenes  = luban::mvulkan::test;

namespace {

// The colour a picture has; none where it has several.
std::optional<std::uint32_t> colour_of(const std::byte* first, const mvulkan::Picture& p) {
    std::optional<std::uint32_t> colour;
    std::vector<std::uint32_t>   row(p.size.width);
    for (std::uint32_t y = 0; y < p.size.height; ++y) {
        std::memcpy(row.data(), first + std::size_t{p.stride} * y, row.size() * 4);
        if (!colour) colour = row[0];
        if (!std::ranges::all_of(row, [&](std::uint32_t v) { return v == *colour; })) return std::nullopt;
    }
    return colour;
}

// The memory of a picture as another program has it, which was given the file.
class Mapped {
public:
    explicit Mapped(const mvulkan::Picture& p) : bytes_(p.bytes) {
        expect(kal_map_file(kal_file{p.file}, 0, p.bytes, kal::map::shared.bits, &at_) == kal_ok) << "a picture's file is mapped";
    }
    ~Mapped() { if (at_) kal_map_release(at_, bytes_); }
    Mapped(const Mapped&) = delete;
    Mapped& operator=(const Mapped&) = delete;
    std::optional<std::uint32_t> colour(const mvulkan::Picture& p) const { return at_ ? colour_of(static_cast<const std::byte*>(at_) + p.offset, p) : std::nullopt; }

private:
    std::uint64_t bytes_;
    void*         at_ { nullptr };
};

// A window that keeps the colour of each picture, and looks at the one that is seen until a later one is.
class Kept final : public mvulkan::Window {
public:
    explicit Kept(VkExtent2D size) : size_(size) {}
    VkExtent2D size() override {
        const std::lock_guard lock(mutex_);
        return size_;
    }
    bool show(const mvulkan::Picture& p) override {
        const std::lock_guard lock(mutex_);
        auto&      memory = memories_[p.memory];
        if (!memory) memory = std::make_unique<Mapped>(p);
        const auto colour = memory->colour(p);
        const bool same   = p.pixels.size() == std::size_t{4} * p.size.width * p.size.height && colour_of(p.pixels.data(), p) == colour;
        if (seen_ && memories_.at(seen_->memory)->colour(*seen_) != seen_colour_) ++written_;
        if (passes_over_ && ++given_ % passes_over_ == 0) return false;
        shown_.push_back(same ? colour : std::nullopt);
        seen_        = p;
        seen_colour_ = colour;
        changed_.notify_all();
        return true;
    }
    void forget(std::uint64_t memory) override {
        const std::lock_guard lock(mutex_);
        ++forgotten_;
        if (seen_ && seen_->memory == memory) seen_.reset();
        memories_.erase(memory);
    }
    // Every so many is not shown.
    void passes_over(int every) { passes_over_ = every; }
    // How often a picture was other than it had been while it was seen; how many memories there still are; and were.
    int         written() { const std::lock_guard lock(mutex_); return written_; }
    std::size_t memories() { const std::lock_guard lock(mutex_); return memories_.size(); }
    int         forgotten() { const std::lock_guard lock(mutex_); return forgotten_; }
    void becomes(VkExtent2D size) {
        const std::lock_guard lock(mutex_);
        size_ = size;
    }
    std::vector<std::optional<std::uint32_t>> shown(std::size_t many) {
        std::unique_lock lock(mutex_);
        changed_.wait_for(lock, std::chrono::seconds{20}, [&] { return shown_.size() >= many; });
        return shown_;
    }

private:
    std::mutex                                mutex_;
    std::condition_variable                   changed_;
    VkExtent2D                                size_;
    std::vector<std::optional<std::uint32_t>> shown_;
    std::map<std::uint64_t, std::unique_ptr<Mapped>> memories_;
    std::optional<mvulkan::Picture>           seen_;
    std::optional<std::uint32_t>              seen_colour_;
    int                                       written_ { 0 }, forgotten_ { 0 }, given_ { 0 }, passes_over_ { 0 };
};

template <class F> F function(VkInstance instance, const char* name) {
    const auto found = mvulkan::get_instance_proc_addr(instance, name);
    expect(fatal(found != nullptr)) << name;
    return reinterpret_cast<F>(found);
}
void well(VkResult r, std::string_view what) { expect(fatal(eq(int{r}, 0))) << what; }

// A program with a window: it clears each picture and presents it.
struct Program {
    Program() {
        const char*                extensions[]{VK_KHR_SURFACE_EXTENSION_NAME};
        const VkApplicationInfo    app{.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO, .apiVersion = VK_API_VERSION_1_1};
        const VkInstanceCreateInfo info{.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .pApplicationInfo = &app, .enabledExtensionCount = 1, .ppEnabledExtensionNames = extensions};
        const auto                 made = reinterpret_cast<PFN_vkCreateInstance>(mvulkan::get_instance_proc_addr(nullptr, "vkCreateInstance"))(&info, nullptr, &instance);
        if (made != VK_SUCCESS && !std::getenv("OPENHAL_GPU")) skip("OPENHAL_GPU names no provider: " + mvulkan::trouble());
        well(made, "vkCreateInstance");
        std::uint32_t one = 1;
        expect(fatal(function<PFN_vkEnumeratePhysicalDevices>(instance, "vkEnumeratePhysicalDevices")(instance, &one, &card) >= 0 && one == 1));
        const float                   priority = 1;
        const VkDeviceQueueCreateInfo queues{.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, .queueCount = 1, .pQueuePriorities = &priority};
        const char*                   swapchains[]{VK_KHR_SWAPCHAIN_EXTENSION_NAME};
        const VkDeviceCreateInfo      with{.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, .queueCreateInfoCount = 1, .pQueueCreateInfos = &queues, .enabledExtensionCount = 1, .ppEnabledExtensionNames = swapchains};
        well(function<PFN_vkCreateDevice>(instance, "vkCreateDevice")(card, &with, nullptr, &device), "vkCreateDevice");
        function<PFN_vkGetDeviceQueue>(instance, "vkGetDeviceQueue")(device, 0, 0, &queue);
        const VkCommandPoolCreateInfo pool_info{.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
        well(call<PFN_vkCreateCommandPool>("vkCreateCommandPool")(device, &pool_info, nullptr, &pool), "vkCreateCommandPool");
    }
    ~Program() {
        if (!device) return;
        call<PFN_vkDeviceWaitIdle>("vkDeviceWaitIdle")(device);
        for (const auto s : semaphores) call<PFN_vkDestroySemaphore>("vkDestroySemaphore")(device, s, nullptr);
        call<PFN_vkDestroyCommandPool>("vkDestroyCommandPool")(device, pool, nullptr);
        call<PFN_vkDestroyDevice>("vkDestroyDevice")(device, nullptr);
        function<PFN_vkDestroyInstance>(instance, "vkDestroyInstance")(instance, nullptr);
    }
    template <class F> F call(const char* name) const {
        const auto found = mvulkan::get_device_proc_addr(device, name);
        expect(fatal(found != nullptr)) << name;
        return reinterpret_cast<F>(found);
    }

    VkResult swapchain(VkSurfaceKHR surface, VkExtent2D size, VkSwapchainKHR before, VkSwapchainKHR& made, std::uint32_t pictures = 3) const {
        const VkSwapchainCreateInfoKHR info{.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR, .surface = surface, .minImageCount = pictures, .imageFormat = VK_FORMAT_B8G8R8A8_UNORM,
                                            .imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, .imageExtent = size, .imageArrayLayers = 1, .imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                                            .preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR, .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
                                            .presentMode = VK_PRESENT_MODE_FIFO_KHR, .clipped = VK_TRUE, .oldSwapchain = before};
        return call<PFN_vkCreateSwapchainKHR>("vkCreateSwapchainKHR")(device, &info, nullptr, &made);
    }
    VkSemaphore semaphore() {
        const VkSemaphoreCreateInfo info{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        well(call<PFN_vkCreateSemaphore>("vkCreateSemaphore")(device, &info, nullptr, &semaphores.emplace_back()), "vkCreateSemaphore");
        return semaphores.back();
    }
    // One picture, of one colour; what acquiring or presenting it answers.
    VkResult draw(VkSwapchainKHR swapchain, float blue, float green, float red) {
        const auto    there = semaphore(), drawn = semaphore();
        std::uint32_t index = 0;
        if (const auto r = call<PFN_vkAcquireNextImageKHR>("vkAcquireNextImageKHR")(device, swapchain, 20'000'000'000, there, {}, &index); r != VK_SUCCESS) return r;
        std::uint32_t count = 0;
        const auto    images = call<PFN_vkGetSwapchainImagesKHR>("vkGetSwapchainImagesKHR");
        images(device, swapchain, &count, nullptr);
        std::vector<VkImage> all(count);
        images(device, swapchain, &count, all.data());

        VkCommandBuffer                   commands{};
        const VkCommandBufferAllocateInfo one{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = pool, .commandBufferCount = 1};
        well(call<PFN_vkAllocateCommandBuffers>("vkAllocateCommandBuffers")(device, &one, &commands), "vkAllocateCommandBuffers");
        const VkCommandBufferBeginInfo once{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
        call<PFN_vkBeginCommandBuffer>("vkBeginCommandBuffer")(commands, &once);
        const VkImageSubresourceRange whole{VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        const auto turns = [&](VkImageLayout from, VkImageLayout to, VkAccessFlags before, VkAccessFlags after) {
            const VkImageMemoryBarrier barrier{.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER, .srcAccessMask = before, .dstAccessMask = after, .oldLayout = from, .newLayout = to,
                                               .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .image = all[index], .subresourceRange = whole};
            call<PFN_vkCmdPipelineBarrier>("vkCmdPipelineBarrier")(commands, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0, nullptr, 1, &barrier);
        };
        const VkClearColorValue colour{.float32 = {red, green, blue, 1}};
        turns(VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0, VK_ACCESS_TRANSFER_WRITE_BIT);
        call<PFN_vkCmdClearColorImage>("vkCmdClearColorImage")(commands, all[index], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &colour, 1, &whole);
        turns(VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_ACCESS_TRANSFER_WRITE_BIT, 0);
        call<PFN_vkEndCommandBuffer>("vkEndCommandBuffer")(commands);
        const VkPipelineStageFlags at = VK_PIPELINE_STAGE_TRANSFER_BIT;
        const VkSubmitInfo submit{.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .waitSemaphoreCount = 1, .pWaitSemaphores = &there, .pWaitDstStageMask = &at,
                                  .commandBufferCount = 1, .pCommandBuffers = &commands, .signalSemaphoreCount = 1, .pSignalSemaphores = &drawn};
        well(call<PFN_vkQueueSubmit>("vkQueueSubmit")(queue, 1, &submit, {}), "vkQueueSubmit");
        const VkPresentInfoKHR present{.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR, .waitSemaphoreCount = 1, .pWaitSemaphores = &drawn, .swapchainCount = 1, .pSwapchains = &swapchain, .pImageIndices = &index};
        return call<PFN_vkQueuePresentKHR>("vkQueuePresentKHR")(queue, &present);
    }

    VkInstance               instance {};
    VkPhysicalDevice         card {};
    VkDevice                 device {};
    VkQueue                  queue {};
    VkCommandPool            pool {};
    std::vector<VkSemaphore> semaphores;
};

}  // namespace

UTest Windows__PicturesAreShownWholeAndInOrder{"Windows.PicturesAreShownWholeAndInOrder", tag{"gpu"}, clause{"DRIVER-WINDOWS"}, [] {
    Program    me;
    Kept       window({320, 200});
    const auto surface = mvulkan::surface_of(me.instance, window);
    VkSurfaceCapabilitiesKHR can{};
    well(function<PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR>(me.instance, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR")(me.card, surface, &can), "its capabilities");
    expect(eq(can.currentExtent.width, 320u) && eq(can.currentExtent.height, 200u) && eq(can.minImageCount, 2u));
    VkSwapchainKHR swapchain{};
    well(me.swapchain(surface, can.currentExtent, {}, swapchain), "vkCreateSwapchainKHR");
    constexpr int kMany = 24;    // more than there are pictures: each is used again
    for (int i = 0; i < kMany; ++i) well(me.draw(swapchain, static_cast<float>(i) / 255, 0, 1), "a picture");
    const auto shown = window.shown(kMany);
    expect(fatal(eq(shown.size(), std::size_t{kMany})));
    for (std::uint32_t i = 0; i < kMany; ++i) expect(shown[i] == std::optional(0xffff0000u | i)) << "picture" << i << "is" << shown[i].value_or(0);
    // Another swapchain has the window only in the place of this one.
    VkSwapchainKHR other{};
    expect(eq(int{me.swapchain(surface, can.currentExtent, {}, other)}, int{VK_ERROR_NATIVE_WINDOW_IN_USE_KHR}));
    me.call<PFN_vkDestroySwapchainKHR>("vkDestroySwapchainKHR")(me.device, swapchain, nullptr);
    function<PFN_vkDestroySurfaceKHR>(me.instance, "vkDestroySurfaceKHR")(me.instance, surface, nullptr);
}};

UTest Windows__APictureThatIsSeenIsNotWritten{"Windows.APictureThatIsSeenIsNotWritten", tag{"gpu"}, clause{"DRIVER-WINDOWS"}, [] {
    Program    me;
    const auto many = [&](std::uint32_t pictures, int every) {
        Kept       window({64, 64});
        window.passes_over(every);
        const auto     surface = mvulkan::surface_of(me.instance, window);
        VkSwapchainKHR swapchain{};
        well(me.swapchain(surface, {64, 64}, {}, swapchain, pictures), "vkCreateSwapchainKHR");
        for (int i = 0; i < 30; ++i) well(me.draw(swapchain, static_cast<float>(i) / 255, 1, 0), "a picture");
        // What was presented is shown before the swapchain goes, and its memory is forgotten.
        me.call<PFN_vkDestroySwapchainKHR>("vkDestroySwapchainKHR")(me.device, swapchain, nullptr);
        const auto shown = window.shown(0);
        expect(eq(shown.size(), std::size_t(every ? 30 - 30 / every : 30)) && std::ranges::is_sorted(shown) && std::ranges::none_of(shown, [](const auto& c) { return !c; }));
        expect(eq(window.written(), 0) && eq(window.memories(), std::size_t{0}) && eq(window.forgotten(), static_cast<int>(pictures)));
        function<PFN_vkDestroySurfaceKHR>(me.instance, "vkDestroySurfaceKHR")(me.instance, surface, nullptr);
    };
    many(2, 0), many(3, 0), many(4, 3);
}};

UTest Windows__ASwapchainThatShowedNothingGoes{"Windows.ASwapchainThatShowedNothingGoes", tag{"gpu"}, clause{"DRIVER-WINDOWS"}, [] {
    Program    me;
    Kept       window({8, 8});
    const auto surface = mvulkan::surface_of(me.instance, window);
    for (int i = 0; i < 300; ++i) {
        VkSwapchainKHR swapchain{};
        well(me.swapchain(surface, {8, 8}, {}, swapchain), "vkCreateSwapchainKHR");
        me.call<PFN_vkDestroySwapchainKHR>("vkDestroySwapchainKHR")(me.device, swapchain, nullptr);
    }
    function<PFN_vkDestroySurfaceKHR>(me.instance, "vkDestroySurfaceKHR")(me.instance, surface, nullptr);
}};

UTest Windows__AWindowOfAnotherSizeAsksForAnotherSwapchain{"Windows.AWindowOfAnotherSizeAsksForAnotherSwapchain", tag{"gpu"}, clause{"DRIVER-WINDOWS"}, [] {
    Program    me;
    Kept       window({64, 48});
    const auto surface = mvulkan::surface_of(me.instance, window);
    VkSwapchainKHR first{}, second{};
    well(me.swapchain(surface, {64, 48}, {}, first), "vkCreateSwapchainKHR");
    well(me.draw(first, 1, 0, 0), "a picture");
    window.becomes({200, 100});
    expect(eq(int{me.draw(first, 1, 0, 0)}, int{VK_ERROR_OUT_OF_DATE_KHR}));
    well(me.swapchain(surface, {200, 100}, first, second), "the one in its place");
    expect(eq(int{me.draw(first, 1, 0, 0)}, int{VK_ERROR_OUT_OF_DATE_KHR}));
    me.call<PFN_vkDestroySwapchainKHR>("vkDestroySwapchainKHR")(me.device, first, nullptr);
    well(me.draw(second, 0, 1, 0), "a picture of the new size");
    expect(window.shown(2) == std::vector<std::optional<std::uint32_t>>{0xff0000ffu, 0xff00ff00u});
    me.call<PFN_vkDestroySwapchainKHR>("vkDestroySwapchainKHR")(me.device, second, nullptr);
    function<PFN_vkDestroySurfaceKHR>(me.instance, "vkDestroySurfaceKHR")(me.instance, surface, nullptr);
}};
