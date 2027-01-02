// luban.mvulkan.windows: pictures shown one after another (VK_KHR_surface and VK_KHR_swapchain). The provider knows nothing of
// it: a swapchain is images like any others here, each with memory a presented picture is copied to by the card. A window is
// told where that is, and nothing is copied for it here. What a window is, is the program's: whatever shows a picture.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.windows;

import std;
export import luban.mvulkan.call;

export namespace luban::mvulkan {

// Where a picture lies: rows from the top, four bytes a pixel, blue first; the fourth is whatever was drawn. The memory is a file with
// no name, which a window gives to the program that shows it: openhal's displays and opensal's surfaces take it as it is.
struct Picture {
    std::uint64_t              memory { 0 };    // its number, which no other memory of this program has
    std::uintptr_t             file { 0 };      // openkal's, and the driver's: a window that needs it for longer gives it on
    std::uint64_t              bytes { 0 };     // how long that file is
    std::uint64_t              offset { 0 };    // where in it the first row begins
    std::uint32_t              stride { 0 };    // from a row to the next
    VkExtent2D                 size {};
    std::span<const std::byte> pixels;          // the same rows, as this program has them
};

// Whatever shows pictures: a window of the system, a display given over a connection, a file.
class Window {
public:
    virtual ~Window() = default;
    // How large it is now. A swapchain of another size is out of date.
    virtual VkExtent2D size() = 0;
    // Whether what lies behind it is never seen through it. Otherwise a picture's fourth byte is its opacity, and its colours are
    // multiplied by that (VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR).
    virtual bool opaque() { return true; }
    // Shows a picture, and says whether it did. The next is given when this returns, from the same thread, one of the driver's:
    // a window that shows no more than so many in a second waits here. Nobody writes to a picture that is shown until a later
    // one of the same swapchain is; one that is not shown is the program's again.
    virtual bool show(const Picture& picture) = 0;
    // No picture lies in this memory any more. From any thread.
    virtual void forget(std::uint64_t memory) { static_cast<void>(memory); }
};

// A window's surface, which vkDestroySurfaceKHR ends before the window goes.
VkSurfaceKHR surface_of(VkInstance instance, Window& window);

struct Windows_function {
    PFN_vkVoidFunction at { nullptr };
    venus::Level       level { venus::Level::none };
    std::uint32_t      extension { 0 };    // that gives it its name
};
Windows_function windows_function(std::string_view name);

}  // namespace luban::mvulkan

module :private;

import luban.mvulkan.device;
import luban.mvulkan.memory;
import luban.mvulkan.recording;

namespace luban::mvulkan {

namespace {

constexpr std::uint32_t kMostPictures = 16;
// One is seen while another is drawn; where nobody sees them one will do.
constexpr std::uint32_t least_pictures(const Window* window) { return window ? 2 : 1; }
constexpr std::uint32_t kAnySize      = 0xffffffff;    // a surface without a window has the size its swapchain has
constexpr VkSurfaceFormatKHR kFormats[]{{VK_FORMAT_B8G8R8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR}, {VK_FORMAT_B8G8R8A8_SRGB, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR}};
constexpr VkImageSubresourceLayers kWhole{VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};

// A command of this module's own, as a program's goes.
template <class C>
auto run(C c) {
    if constexpr (requires { carry(c); }) carry(c);
    else if constexpr (std::string_view(C::kName).starts_with("vkCmd")) record(c);
    else plainly(c);
    if constexpr (requires { c.ret; }) return c.ret;
}

struct Swapchain;
struct Surface {
    Window*    window { nullptr };
    Swapchain* shows { nullptr };    // the one that is not retired
    bool fits(VkExtent2D extent) const {
        if (!window) return true;
        const auto now = window->size();
        return now.width == extent.width && now.height == extent.height;
    }
};

struct Drawn {
    VkImage         image {};
    VkDeviceMemory  memory {};
    VkBuffer        copy {};
    VkDeviceMemory  copied {};
    Picture         shown;
    VkFence         done {};
    VkCommandPool   pool {};        // of the family it was presented by last
    std::uint32_t   family { VK_QUEUE_FAMILY_IGNORED };
    VkCommandBuffer copies {};
};

struct Swapchain {
    Swapchain(VkDevice d, Surface& s) : device(d), surface(s) {}
    ~Swapchain();
    VkResult begin(const VkSwapchainCreateInfoKHR& info);
    VkResult acquire(std::uint64_t timeout, VkSemaphore semaphore, VkFence fence, std::uint32_t& index);
    VkResult present(VkQueue queue, std::uint32_t index, std::span<const VkSemaphore> after);
    void     show(std::stop_token ends);    // a thread's

    VkDevice                    device;
    Surface&                    surface;
    VkExtent2D                  extent {};
    std::vector<Drawn>          pictures;
    std::mutex                  mutex;
    std::condition_variable_any changed;
    std::deque<std::uint32_t>   free, on_their_way;    // each in the order they came
    bool                        retired { false }, lost { false };
    std::jthread                shows;    // the last to be made, and the first to go
};

Surface&   of(VkSurfaceKHR h) { return *reinterpret_cast<Surface*>(bits_of(h)); }
Swapchain& of(VkSwapchainKHR h) { return *reinterpret_cast<Swapchain*>(bits_of(h)); }

// `to_be_shown`: of a type the host sees, with its file.
VkResult memory_for(VkDevice device, const VkMemoryRequirements& needs, bool to_be_shown, VkDeviceMemory& into) {
    const VkMemoryPropertyFlags has    = to_be_shown ? VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT : 0;
    const VkMemoryPropertyFlags better = to_be_shown ? VK_MEMORY_PROPERTY_HOST_CACHED_BIT : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    const auto& types = memory_of(*mvulkan::of(device).card);
    std::optional<std::uint32_t> chosen;
    for (std::uint32_t i = 0; i < types.memoryTypeCount; ++i) {
        const auto flags = types.memoryTypes[i].propertyFlags;
        if (!(needs.memoryTypeBits >> i & 1) || (flags & has) != has) continue;
        if (!chosen) chosen = i;
        if ((flags & better) == better) {
            chosen = i;
            break;
        }
    }
    if (!chosen) return VK_ERROR_OUT_OF_DEVICE_MEMORY;
    const VkMemoryAllocateInfo info{.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = needs.size, .memoryTypeIndex = *chosen};
    command::vkAllocateMemory  c{.device = device, .pAllocateInfo = &info, .pMemory = &into};
    if (to_be_shown) carry_to_be_shown(c);
    else carry(c);
    return c.ret;
}

// ── a swapchain ─────────────────────────────────────────────────────────────────────────────────────────────────────

VkResult Swapchain::begin(const VkSwapchainCreateInfoKHR& info) {
    extent = info.imageExtent;
    // Aliased by the images a program makes over them.
    const VkImageCreateInfo image{.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .flags = VK_IMAGE_CREATE_ALIAS_BIT, .imageType = VK_IMAGE_TYPE_2D,
                                  .format = info.imageFormat, .extent = {extent.width, extent.height, 1}, .mipLevels = 1, .arrayLayers = 1,
                                  .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL, .usage = info.imageUsage | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
                                  .sharingMode = info.imageSharingMode, .queueFamilyIndexCount = info.queueFamilyIndexCount, .pQueueFamilyIndices = info.pQueueFamilyIndices};
    const VkBufferCreateInfo buffer{.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = VkDeviceSize{4} * extent.width * extent.height, .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT};
    const VkFenceCreateInfo  fence{.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    pictures.resize(std::max(info.minImageCount, least_pictures(surface.window)));
    VkResult r = VK_SUCCESS;
    const auto well = [&](VkResult now) { return (r = now) == VK_SUCCESS; };
    for (std::uint32_t i = 0; i < pictures.size(); ++i) {
        auto& p = pictures[i];
        VkMemoryRequirements needs{};
        if (!well(run(command::vkCreateImage{.device = device, .pCreateInfo = &image, .pImage = &p.image}))) return r;
        run(command::vkGetImageMemoryRequirements{.device = device, .image = p.image, .pMemoryRequirements = &needs});
        if (!well(memory_for(device, needs, false, p.memory))) return r;
        if (!well(run(command::vkBindImageMemory{.device = device, .image = p.image, .memory = p.memory}))) return r;
        if (!well(run(command::vkCreateBuffer{.device = device, .pCreateInfo = &buffer, .pBuffer = &p.copy}))) return r;
        run(command::vkGetBufferMemoryRequirements{.device = device, .buffer = p.copy, .pMemoryRequirements = &needs});
        if (!well(memory_for(device, needs, true, p.copied))) return r;
        if (!well(run(command::vkBindBufferMemory{.device = device, .buffer = p.copy, .memory = p.copied}))) return r;
        mvulkan::of(device).memories.with(bits_of(p.copied), [&](const Memory* m) {
            p.shown = {.memory = next_number(), .file = m->shared->file(), .bytes = m->shared->bytes().size(), .stride = 4 * extent.width, .size = extent,
                       .pixels = std::span<const std::byte>(m->shared->bytes()).first(std::size_t{4} * extent.width * extent.height)};
        });
        if (!well(run(command::vkCreateFence{.device = device, .pCreateInfo = &fence, .pFence = &p.done}))) return r;
        free.push_back(i);
    }
    shows = std::jthread([this](std::stop_token ends) { show(std::move(ends)); });
    return VK_SUCCESS;
}

Swapchain::~Swapchain() {
    // What was presented is shown before it goes.
    if (shows.joinable()) {
        shows.request_stop();
        changed.notify_all();
        shows.join();
    }
    for (const auto& p : pictures) {
        if (surface.window && p.shown.memory) surface.window->forget(p.shown.memory);
        if (p.pool) run(command::vkDestroyCommandPool{.device = device, .commandPool = p.pool});
        if (p.done) run(command::vkDestroyFence{.device = device, .fence = p.done});
        if (p.copy) run(command::vkDestroyBuffer{.device = device, .buffer = p.copy});
        if (p.copied) run(command::vkFreeMemory{.device = device, .memory = p.copied});
        if (p.image) run(command::vkDestroyImage{.device = device, .image = p.image});
        if (p.memory) run(command::vkFreeMemory{.device = device, .memory = p.memory});
    }
    if (surface.shows == this) surface.shows = nullptr;
}

VkResult Swapchain::acquire(std::uint64_t timeout, VkSemaphore semaphore, VkFence fence, std::uint32_t& index) {
    {
        std::unique_lock lock(mutex);
        if (retired || !surface.fits(extent)) return VK_ERROR_OUT_OF_DATE_KHR;
        const auto there = [&] { return !free.empty() || lost; };
        if (timeout == UINT64_MAX) changed.wait(lock, there);
        else if (!changed.wait_for(lock, std::chrono::nanoseconds(std::min<std::uint64_t>(timeout, INT64_MAX / 2)), there)) return timeout ? VK_TIMEOUT : VK_NOT_READY;
        if (lost) return VK_ERROR_DEVICE_LOST;
        index = free.front();
        free.pop_front();
    }
    // Nothing is read of the picture any more: whoever waits for it need not wait.
    auto&              d = mvulkan::of(device);
    const VkSubmitInfo signals{.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .signalSemaphoreCount = semaphore ? 1u : 0u, .pSignalSemaphores = &semaphore};
    return run(command::vkQueueSubmit{.queue = reinterpret_cast<VkQueue>(d.queues.front().get()), .submitCount = 1, .pSubmits = &signals, .fence = fence});
}

VkResult Swapchain::present(VkQueue queue, std::uint32_t index, std::span<const VkSemaphore> after) {
    auto&      p      = pictures[index];
    const auto family = mvulkan::of(queue).which.queueFamilyIndex;
    VkResult   r      = VK_SUCCESS;
    if (p.family != family) {
        if (p.pool) run(command::vkDestroyCommandPool{.device = device, .commandPool = std::exchange(p.pool, {})});
        const VkCommandPoolCreateInfo pool{.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, .queueFamilyIndex = family};
        if ((r = run(command::vkCreateCommandPool{.device = device, .pCreateInfo = &pool, .pCommandPool = &p.pool})) != VK_SUCCESS) return r;
        const VkCommandBufferAllocateInfo one{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = p.pool, .commandBufferCount = 1};
        if ((r = run(command::vkAllocateCommandBuffers{.device = device, .pAllocateInfo = &one, .pCommandBuffers = &p.copies})) != VK_SUCCESS) return r;
        p.family = family;
        const VkCommandBufferBeginInfo again{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        run(command::vkBeginCommandBuffer{.commandBuffer = p.copies, .pBeginInfo = &again});
        const VkMemoryBarrier   drawn{.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER, .srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT, .dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT};
        const VkMemoryBarrier   read{.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER, .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT, .dstAccessMask = VK_ACCESS_HOST_READ_BIT};
        const VkBufferImageCopy whole{.imageSubresource = kWhole, .imageExtent = {extent.width, extent.height, 1}};
        run(command::vkCmdPipelineBarrier{.commandBuffer = p.copies, .srcStageMask = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, .dstStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT, .memoryBarrierCount = 1, .pMemoryBarriers = &drawn});
        run(command::vkCmdCopyImageToBuffer{.commandBuffer = p.copies, .srcImage = p.image, .srcImageLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, .dstBuffer = p.copy, .regionCount = 1, .pRegions = &whole});
        run(command::vkCmdPipelineBarrier{.commandBuffer = p.copies, .srcStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT, .dstStageMask = VK_PIPELINE_STAGE_HOST_BIT, .memoryBarrierCount = 1, .pMemoryBarriers = &read});
        if ((r = run(command::vkEndCommandBuffer{.commandBuffer = p.copies})) != VK_SUCCESS) return r;
    }
    const std::vector<VkPipelineStageFlags> all(after.size(), VK_PIPELINE_STAGE_ALL_COMMANDS_BIT);
    const VkSubmitInfo submit{.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .waitSemaphoreCount = static_cast<std::uint32_t>(after.size()), .pWaitSemaphores = after.data(),
                              .pWaitDstStageMask = all.data(), .commandBufferCount = 1, .pCommandBuffers = &p.copies};
    if ((r = run(command::vkQueueSubmit{.queue = queue, .submitCount = 1, .pSubmits = &submit, .fence = p.done})) != VK_SUCCESS) return r;
    const std::lock_guard lock(mutex);
    on_their_way.push_back(index);
    changed.notify_all();
    return lost ? VK_ERROR_DEVICE_LOST : surface.fits(extent) ? VK_SUCCESS : VK_ERROR_OUT_OF_DATE_KHR;
}

void Swapchain::show(std::stop_token ends) {
    std::optional<std::uint32_t> seen;    // not drawn into until a later one is
    for (;;) {
        std::uint32_t index = 0;
        {
            std::unique_lock lock(mutex);
            if (!changed.wait(lock, ends, [&] { return !on_their_way.empty(); })) return;
            index = on_their_way.front();
            on_their_way.pop_front();
        }
        auto&      p    = pictures[index];
        const bool well = run(command::vkWaitForFences{.device = device, .fenceCount = 1, .pFences = &p.done, .waitAll = VK_TRUE, .timeout = UINT64_MAX}) == VK_SUCCESS;
        if (well) run(command::vkResetFences{.device = device, .fenceCount = 1, .pFences = &p.done});
        const auto over = well && surface.window && surface.window->show(p.shown) ? std::exchange(seen, index) : index;
        const std::lock_guard lock(mutex);
        lost |= !well;
        if (over) free.push_back(*over);
        changed.notify_all();
    }
}

// ── the functions ───────────────────────────────────────────────────────────────────────────────────────────────────

VKAPI_ATTR VkResult VKAPI_CALL create_headless(VkInstance, const VkHeadlessSurfaceCreateInfoEXT*, const VkAllocationCallbacks*, VkSurfaceKHR* made) {
    *made = handle_of<VkSurfaceKHR>(reinterpret_cast<std::uintptr_t>(new Surface()));
    return VK_SUCCESS;
}
VKAPI_ATTR void VKAPI_CALL destroy_surface(VkInstance, VkSurfaceKHR surface, const VkAllocationCallbacks*) {
    if (surface) delete &of(surface);
}

VKAPI_ATTR VkResult VKAPI_CALL supports(VkPhysicalDevice card, std::uint32_t family, VkSurfaceKHR, VkBool32* yes) {
    std::uint32_t count = 0;
    run(command::vkGetPhysicalDeviceQueueFamilyProperties{.physicalDevice = card, .pQueueFamilyPropertyCount = &count});
    std::vector<VkQueueFamilyProperties> all(count);
    run(command::vkGetPhysicalDeviceQueueFamilyProperties{.physicalDevice = card, .pQueueFamilyPropertyCount = &count, .pQueueFamilyProperties = all.data()});
    // One that can copy a picture.
    *yes = family < count && (all[family].queueFlags & (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT)) != 0;
    return VK_SUCCESS;
}

VkImageUsageFlags usages(VkPhysicalDevice card) {
    VkFormatProperties can{};
    run(command::vkGetPhysicalDeviceFormatProperties{.physicalDevice = card, .format = kFormats[0].format, .pFormatProperties = &can});
    VkImageUsageFlags out = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    for (const auto& [feature, usage] : {std::pair{VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT},
                                         std::pair{VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT, VK_IMAGE_USAGE_SAMPLED_BIT | 0}})
        if (can.optimalTilingFeatures & feature) out |= static_cast<VkImageUsageFlags>(usage);
    return out;
}

VKAPI_ATTR VkResult VKAPI_CALL capabilities(VkPhysicalDevice card, VkSurfaceKHR surface, VkSurfaceCapabilitiesKHR* into) {
    const auto  most   = mvulkan::of(card).properties.limits.maxImageDimension2D;
    auto* const window = of(surface).window;
    const auto  now    = window ? window->size() : VkExtent2D{kAnySize, kAnySize};
    const VkCompositeAlphaFlagsKHR opaque = !window || window->opaque() ? VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR : VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR;
    *into = {.minImageCount = least_pictures(window), .maxImageCount = kMostPictures, .currentExtent = now, .minImageExtent = window ? now : VkExtent2D{1, 1},
             .maxImageExtent = window ? now : VkExtent2D{most, most}, .maxImageArrayLayers = 1, .supportedTransforms = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
             .currentTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR, .supportedCompositeAlpha = opaque, .supportedUsageFlags = usages(card)};
    return VK_SUCCESS;
}
VKAPI_ATTR VkResult VKAPI_CALL formats(VkPhysicalDevice, VkSurfaceKHR, std::uint32_t* count, VkSurfaceFormatKHR* into) { return listed<VkSurfaceFormatKHR>(kFormats, *count, into); }
VKAPI_ATTR VkResult VKAPI_CALL capabilities2(VkPhysicalDevice card, const VkPhysicalDeviceSurfaceInfo2KHR* info, VkSurfaceCapabilities2KHR* into) {
    return capabilities(card, info->surface, &into->surfaceCapabilities);
}
VKAPI_ATTR VkResult VKAPI_CALL formats2(VkPhysicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR*, std::uint32_t* count, VkSurfaceFormat2KHR* into) {
    const auto room = std::exchange(*count, static_cast<std::uint32_t>(std::size(kFormats)));
    if (!into) return VK_SUCCESS;
    *count = std::min(room, *count);
    for (std::uint32_t i = 0; i < *count; ++i) into[i].surfaceFormat = kFormats[i];
    return *count < std::size(kFormats) ? VK_INCOMPLETE : VK_SUCCESS;
}
VKAPI_ATTR VkResult VKAPI_CALL present_modes(VkPhysicalDevice, VkSurfaceKHR, std::uint32_t* count, VkPresentModeKHR* into) {
    static constexpr VkPresentModeKHR kAll[]{VK_PRESENT_MODE_FIFO_KHR};
    return listed<VkPresentModeKHR>(kAll, *count, into);
}

VKAPI_ATTR VkResult VKAPI_CALL create_swapchain(VkDevice device, const VkSwapchainCreateInfoKHR* info, const VkAllocationCallbacks*, VkSwapchainKHR* made) {
    auto& surface = of(info->surface);
    auto* before  = info->oldSwapchain ? &of(info->oldSwapchain) : nullptr;
    if (surface.shows && surface.shows != before) return VK_ERROR_NATIVE_WINDOW_IN_USE_KHR;
    if (before) {
        const std::lock_guard lock(before->mutex);
        before->retired = true;
    }
    surface.shows = nullptr;
    auto       swapchain = std::make_unique<Swapchain>(device, surface);
    const auto r         = swapchain->begin(*info);
    if (r != VK_SUCCESS) return r;
    surface.shows = swapchain.get();
    std::vector<VkDeviceMemory> memories;
    for (const auto& p : swapchain->pictures) memories.push_back(p.memory);
    *made = handle_of<VkSwapchainKHR>(reinterpret_cast<std::uintptr_t>(swapchain.release()));
    mvulkan::of(device).swapchains.put(bits_of(*made), std::move(memories));
    return VK_SUCCESS;
}
VKAPI_ATTR void VKAPI_CALL destroy_swapchain(VkDevice device, VkSwapchainKHR swapchain, const VkAllocationCallbacks*) {
    if (!swapchain) return;
    mvulkan::of(device).swapchains.take(bits_of(swapchain));
    delete &of(swapchain);
}
VKAPI_ATTR VkResult VKAPI_CALL images(VkDevice, VkSwapchainKHR swapchain, std::uint32_t* count, VkImage* into) {
    std::vector<VkImage> all;
    for (const auto& p : of(swapchain).pictures) all.push_back(p.image);
    return listed<VkImage>(all, *count, into);
}
VKAPI_ATTR VkResult VKAPI_CALL acquire(VkDevice, VkSwapchainKHR swapchain, std::uint64_t timeout, VkSemaphore semaphore, VkFence fence, std::uint32_t* index) {
    return of(swapchain).acquire(timeout, semaphore, fence, *index);
}
VKAPI_ATTR VkResult VKAPI_CALL acquire2(VkDevice, const VkAcquireNextImageInfoKHR* info, std::uint32_t* index) {
    return of(info->swapchain).acquire(info->timeout, info->semaphore, info->fence, *index);
}
VKAPI_ATTR VkResult VKAPI_CALL present(VkQueue queue, const VkPresentInfoKHR* info) {
    // The first waits, and the others come after it on the queue.
    std::span<const VkSemaphore> after(info->pWaitSemaphores, info->waitSemaphoreCount);
    VkResult                     worst = VK_SUCCESS;
    for (std::uint32_t i = 0; i < info->swapchainCount; ++i) {
        const auto r = of(info->pSwapchains[i]).present(queue, info->pImageIndices[i], std::exchange(after, {}));
        if (info->pResults) info->pResults[i] = r;
        if (r < 0 && (worst >= 0 || r == VK_ERROR_DEVICE_LOST)) worst = r;
    }
    return worst;
}

// A group is one card, which shows what it has drawn.
VKAPI_ATTR VkResult VKAPI_CALL group_capabilities(VkDevice, VkDeviceGroupPresentCapabilitiesKHR* into) {
    std::ranges::fill(into->presentMask, 0u);
    into->presentMask[0] = 1;
    into->modes          = VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_BIT_KHR;
    return VK_SUCCESS;
}
VKAPI_ATTR VkResult VKAPI_CALL group_modes(VkDevice, VkSurfaceKHR, VkDeviceGroupPresentModeFlagsKHR* modes) {
    *modes = VK_DEVICE_GROUP_PRESENT_MODE_LOCAL_BIT_KHR;
    return VK_SUCCESS;
}
VKAPI_ATTR VkResult VKAPI_CALL rectangles(VkPhysicalDevice, VkSurfaceKHR surface, std::uint32_t* count, VkRect2D* into) {
    auto* const    window = of(surface).window;
    const VkRect2D whole{.extent = window ? window->size() : VkExtent2D{kAnySize, kAnySize}};
    return listed<VkRect2D>({&whole, 1}, *count, into);
}

struct Row {
    std::string_view name;
    Windows_function function;
};
template <class F> PFN_vkVoidFunction as_any(F function) { return reinterpret_cast<PFN_vkVoidFunction>(function); }

}  // namespace

VkSurfaceKHR surface_of(VkInstance, Window& window) {
    return handle_of<VkSurfaceKHR>(reinterpret_cast<std::uintptr_t>(new Surface{.window = &window}));
}

Windows_function windows_function(std::string_view name) {
    using enum venus::Level;
    static const Row kAll[]{
        {"vkDestroySurfaceKHR", {as_any(&destroy_surface), instance, 1}},
        {"vkGetPhysicalDeviceSurfaceSupportKHR", {as_any(&supports), instance, 1}},
        {"vkGetPhysicalDeviceSurfaceCapabilitiesKHR", {as_any(&capabilities), instance, 1}},
        {"vkGetPhysicalDeviceSurfaceFormatsKHR", {as_any(&formats), instance, 1}},
        {"vkGetPhysicalDeviceSurfacePresentModesKHR", {as_any(&present_modes), instance, 1}},
        {"vkGetPhysicalDeviceSurfaceCapabilities2KHR", {as_any(&capabilities2), instance, 120}},
        {"vkGetPhysicalDeviceSurfaceFormats2KHR", {as_any(&formats2), instance, 120}},
        {"vkCreateHeadlessSurfaceEXT", {as_any(&create_headless), instance, 257}},
        {"vkGetPhysicalDevicePresentRectanglesKHR", {as_any(&rectangles), instance, 2}},
        {"vkCreateSwapchainKHR", {as_any(&create_swapchain), device, 2}},
        {"vkDestroySwapchainKHR", {as_any(&destroy_swapchain), device, 2}},
        {"vkGetSwapchainImagesKHR", {as_any(&images), device, 2}},
        {"vkAcquireNextImageKHR", {as_any(&acquire), device, 2}},
        {"vkAcquireNextImage2KHR", {as_any(&acquire2), device, 2}},
        {"vkQueuePresentKHR", {as_any(&present), device, 2}},
        {"vkGetDeviceGroupPresentCapabilitiesKHR", {as_any(&group_capabilities), device, 2}},
        {"vkGetDeviceGroupSurfacePresentModesKHR", {as_any(&group_modes), device, 2}},
    };
    const auto at = std::ranges::find(kAll, name, &Row::name);
    return at == std::ranges::end(kAll) ? Windows_function{} : at->function;
}

}  // namespace luban::mvulkan
