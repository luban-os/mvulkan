// luban.mvulkan.test.scenes: what a card is asked to draw and to count, by any driver (mcpp.toml).
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.test.scenes;

import std;
import luban.mvulkan.test.shaders;
import luban.venus;

export namespace luban::mvulkan::test {

using Result = std::expected<std::vector<std::byte>, std::string>;

// A driver, its first card and one queue of it that draws. `error` says what went wrong first: every call is looked at.
class Card {
public:
    explicit Card(PFN_vkGetInstanceProcAddr get, std::uint32_t version = VK_API_VERSION_1_3);
    ~Card();
    Card(const Card&) = delete;

    venus::Functions                 vk;
    // Those whose parameters say something to the driver in this process alone, so that no command stands for them.
    PFN_vkMapMemory                       map {};
    PFN_vkUpdateDescriptorSetWithTemplate update {};
    VkInstance                       instance {};
    VkPhysicalDevice                 card {};
    VkDevice                         device {};
    VkQueue                          queue {};
    std::uint32_t                    family { 0 };
    VkPhysicalDeviceProperties       about {};
    VkPhysicalDeviceMemoryProperties memory {};
    std::string                      error;

    // Whether a call went well; a call after one that did not is not to be made.
    bool well(VkResult result, std::string_view what);

    struct Buffer { VkBuffer buffer {}; VkDeviceMemory memory {}; std::span<std::byte> bytes; };    // mapped, where the host sees it
    struct Image { VkImage image {}; VkDeviceMemory memory {}; VkImageView view {}; };
    Buffer buffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags where);
    Image  image(VkFormat format, std::uint32_t side, std::uint32_t levels, VkImageUsageFlags usage, VkImageAspectFlags aspect);
    VkShaderModule  shader(std::span<const std::uint32_t> words);
    VkPipelineLayout layout(VkDescriptorSetLayout set, VkPushConstantRange push);
    // Recorded by `commands` and carried out before this returns.
    bool once(const std::function<void(VkCommandBuffer)>& commands);
    void free(Buffer& b);
    void free(Image& i);

private:
    std::uint32_t type(std::uint32_t bits, VkMemoryPropertyFlags wanted) const;
    VkCommandPool pool_ {};
};

inline constexpr std::uint32_t kSide = 256;

// Of what Vulkan gives no meaning to a program may leave anything in its place. A driver has not to look at it: with `litter`
// these scenes leave pointers to nowhere and handles of nothing, and the result is to be the same.

// A triangle, `draws` times in a grid, by a render pass: 256 x 256 pixels of RGBA.
Result triangle(PFN_vkGetInstanceProcAddr get, std::uint32_t draws = 1, bool litter = false);
// The same picture again and again, of an instance's life: how long a frame takes, in milliseconds, the median of `count`.
struct Times { double record, submit, whole; };    // until recording ended, until the submission came back, until the fence was seen
std::expected<Times, std::string> frames(PFN_vkGetInstanceProcAddr get, std::uint32_t draws, std::uint32_t count);
// Textured cards one behind the other, by dynamic rendering, with depth, an index buffer, a template of descriptors, a specialized
// shader and a secondary command buffer. Says nothing where the card is of an older Vulkan than 1.3.
Result mesh(PFN_vkGetInstanceProcAddr get, bool litter = false);
// Numbers made on the card in several steps that wait for each other: 64 x 1024 of them.
Result sums(PFN_vkGetInstanceProcAddr get, bool litter = false);

}  // namespace luban::mvulkan::test

module :private;

namespace luban::mvulkan::test {

namespace {

constexpr VkFormat kPixel = VK_FORMAT_R8G8B8A8_UNORM, kDepth = VK_FORMAT_D32_SFLOAT;
constexpr VkMemoryPropertyFlags kMapped = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
constexpr VkMemoryPropertyFlags kOnCard = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;

template <class T, std::size_t N> std::uint32_t count(const T (&)[N]) { return N; }
template <class T> void fill(std::span<std::byte> to, std::span<const T> from) { std::memcpy(to.data(), from.data(), from.size_bytes()); }

void moved(const venus::Functions& vk, VkCommandBuffer b, VkImage image, VkImageAspectFlags aspect, std::uint32_t level, std::uint32_t levels,
           VkImageLayout from, VkImageLayout to) {
    const VkImageMemoryBarrier barrier{.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER, .srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT,
        .dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT, .oldLayout = from, .newLayout = to,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .image = image, .subresourceRange = {aspect, level, levels, 0, 1}};
    vk.vkCmdPipelineBarrier(b, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, nullptr, 0, nullptr, 1, &barrier);
}

VkBufferImageCopy whole(std::uint32_t side) {
    return {.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .imageExtent = {side, side, 1}};
}

// A pointer or a handle where none has a meaning.
template <class T> T left(bool litter) { return litter ? reinterpret_cast<T>(std::uintptr_t{0xdead0}) : T{}; }

std::vector<std::byte> copied(std::span<const std::byte> from) { return {from.begin(), from.end()}; }

}  // namespace

Card::Card(PFN_vkGetInstanceProcAddr get, std::uint32_t version) {
    const auto load = [&](auto from) {
        vk.each([&](std::int32_t number, auto& function) {
            const auto name = std::ranges::find(venus::kNames, number, &venus::Name::number)->name;
            if (const auto found = from(name)) function = reinterpret_cast<std::remove_reference_t<decltype(function)>>(found);
        });
    };
    load([&](const char* name) { return get(nullptr, name); });
    if (!vk.vkCreateInstance) {
        error = "the driver has no vkCreateInstance";
        return;
    }
    const VkApplicationInfo    app{.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO, .pApplicationName = "scenes", .apiVersion = version};
    VkInstanceCreateInfo       info{.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .pApplicationInfo = &app};
    // Vulkan over Metal is not whole, and Khronos' loader lists it only for who asks.
    constexpr const char* kPartly = "VK_KHR_portability_enumeration";
    std::uint32_t         count   = 0;
    vk.vkEnumerateInstanceExtensionProperties(nullptr, &count, nullptr);
    std::vector<VkExtensionProperties> there(count);
    vk.vkEnumerateInstanceExtensionProperties(nullptr, &count, there.data());
    if (std::ranges::any_of(there, [&](const auto& e) { return std::string_view(e.extensionName) == kPartly; })) {
        info.flags                   = VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
        info.enabledExtensionCount   = 1;
        info.ppEnabledExtensionNames = &kPartly;
    }
    if (!well(vk.vkCreateInstance(&info, nullptr, &instance), "vkCreateInstance")) return;
    load([&](const char* name) { return get(instance, name); });

    std::uint32_t one = 1;
    const auto    listed = vk.vkEnumeratePhysicalDevices(instance, &one, &card);
    if (!well(listed == VK_INCOMPLETE ? VK_SUCCESS : listed, "vkEnumeratePhysicalDevices")) return;
    if (!one) {
        error = "there is no card";
        return;
    }
    vk.vkGetPhysicalDeviceProperties(card, &about);
    vk.vkGetPhysicalDeviceMemoryProperties(card, &memory);
    std::uint32_t families = 0;
    vk.vkGetPhysicalDeviceQueueFamilyProperties(card, &families, nullptr);
    std::vector<VkQueueFamilyProperties> all(families);
    vk.vkGetPhysicalDeviceQueueFamilyProperties(card, &families, all.data());
    const auto draws = std::ranges::find_if(all, [](const auto& f) { return (f.queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0; });
    if (draws == all.end()) {
        error = "no queue of the card draws";
        return;
    }
    family = static_cast<std::uint32_t>(draws - all.begin());

    const bool                       new_enough = std::min(version, about.apiVersion) >= VK_API_VERSION_1_3;
    VkPhysicalDeviceVulkan13Features v13{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES, .synchronization2 = VK_TRUE, .dynamicRendering = VK_TRUE};
    VkPhysicalDeviceVulkan12Features v12{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES, .pNext = &v13, .timelineSemaphore = VK_TRUE};
    const float                      priority = 1;
    const VkDeviceQueueCreateInfo    wanted{.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, .queueFamilyIndex = family, .queueCount = 1, .pQueuePriorities = &priority};
    const VkDeviceCreateInfo         with{.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, .pNext = new_enough ? &v12 : nullptr, .queueCreateInfoCount = 1, .pQueueCreateInfos = &wanted};
    if (!well(vk.vkCreateDevice(card, &with, nullptr, &device), "vkCreateDevice")) return;
    const auto of_device = reinterpret_cast<PFN_vkGetDeviceProcAddr>(get(instance, "vkGetDeviceProcAddr"));
    load([&](const char* name) { return of_device(device, name); });
    map    = reinterpret_cast<PFN_vkMapMemory>(of_device(device, "vkMapMemory"));
    update = reinterpret_cast<PFN_vkUpdateDescriptorSetWithTemplate>(of_device(device, "vkUpdateDescriptorSetWithTemplate"));
    if (!map || !update) error = "the driver has no vkMapMemory, or no vkUpdateDescriptorSetWithTemplate";
    vk.vkGetDeviceQueue(device, family, 0, &queue);
    const VkCommandPoolCreateInfo pool{.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, .queueFamilyIndex = family};
    well(vk.vkCreateCommandPool(device, &pool, nullptr, &pool_), "vkCreateCommandPool");
}

Card::~Card() {
    if (device) {
        vk.vkDeviceWaitIdle(device);
        vk.vkDestroyCommandPool(device, pool_, nullptr);
        vk.vkDestroyDevice(device, nullptr);
    }
    if (instance) vk.vkDestroyInstance(instance, nullptr);
}

bool Card::well(VkResult result, std::string_view what) {
    if (result != VK_SUCCESS && error.empty()) error = std::format("{} answers {}", what, static_cast<int>(result));
    return error.empty();
}

std::uint32_t Card::type(std::uint32_t bits, VkMemoryPropertyFlags wanted) const {
    for (std::uint32_t i = 0; i < memory.memoryTypeCount; ++i)
        if ((bits >> i & 1) && (memory.memoryTypes[i].propertyFlags & wanted) == wanted) return i;
    return 0;
}

Card::Buffer Card::buffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags where) {
    Buffer                   b;
    const VkBufferCreateInfo info{.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = size, .usage = usage};
    if (!error.empty() || !well(vk.vkCreateBuffer(device, &info, nullptr, &b.buffer), "vkCreateBuffer")) return b;
    VkMemoryRequirements needs{};
    vk.vkGetBufferMemoryRequirements(device, b.buffer, &needs);
    const VkMemoryAllocateInfo take{.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = needs.size, .memoryTypeIndex = type(needs.memoryTypeBits, where)};
    if (!well(vk.vkAllocateMemory(device, &take, nullptr, &b.memory), "vkAllocateMemory")
        || !well(vk.vkBindBufferMemory(device, b.buffer, b.memory, 0), "vkBindBufferMemory"))
        return b;
    void* at = nullptr;
    if ((where & kMapped) && well(map(device, b.memory, 0, VK_WHOLE_SIZE, 0, &at), "vkMapMemory"))
        b.bytes = {static_cast<std::byte*>(at), static_cast<std::size_t>(size)};
    return b;
}

Card::Image Card::image(VkFormat format, std::uint32_t side, std::uint32_t levels, VkImageUsageFlags usage, VkImageAspectFlags aspect) {
    Image                   i;
    const VkImageCreateInfo info{.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = format, .extent = {side, side, 1},
                                 .mipLevels = levels, .arrayLayers = 1, .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL, .usage = usage};
    if (!error.empty() || !well(vk.vkCreateImage(device, &info, nullptr, &i.image), "vkCreateImage")) return i;
    VkMemoryRequirements needs{};
    vk.vkGetImageMemoryRequirements(device, i.image, &needs);
    const VkMemoryAllocateInfo take{.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = needs.size, .memoryTypeIndex = type(needs.memoryTypeBits, kOnCard)};
    const auto                 view = [&] {
        const VkImageViewCreateInfo v{.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = i.image, .viewType = VK_IMAGE_VIEW_TYPE_2D, .format = format,
                                      .subresourceRange = {aspect, 0, levels, 0, 1}};
        return vk.vkCreateImageView(device, &v, nullptr, &i.view);
    };
    static_cast<void>(well(vk.vkAllocateMemory(device, &take, nullptr, &i.memory), "vkAllocateMemory")
                      && well(vk.vkBindImageMemory(device, i.image, i.memory, 0), "vkBindImageMemory") && well(view(), "vkCreateImageView"));
    return i;
}

VkShaderModule Card::shader(std::span<const std::uint32_t> words) {
    const VkShaderModuleCreateInfo info{.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO, .codeSize = words.size_bytes(), .pCode = words.data()};
    VkShaderModule                 made{};
    if (error.empty()) well(vk.vkCreateShaderModule(device, &info, nullptr, &made), "vkCreateShaderModule");
    return made;
}

VkPipelineLayout Card::layout(VkDescriptorSetLayout set, VkPushConstantRange push) {
    const VkPipelineLayoutCreateInfo info{.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, .setLayoutCount = set ? 1u : 0u, .pSetLayouts = &set,
                                          .pushConstantRangeCount = push.size ? 1u : 0u, .pPushConstantRanges = &push};
    VkPipelineLayout made{};
    if (error.empty()) well(vk.vkCreatePipelineLayout(device, &info, nullptr, &made), "vkCreatePipelineLayout");
    return made;
}

bool Card::once(const std::function<void(VkCommandBuffer)>& commands) {
    if (!error.empty()) return false;
    const VkCommandBufferAllocateInfo one{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = pool_, .commandBufferCount = 1};
    VkCommandBuffer                   buffer{};
    if (!well(vk.vkAllocateCommandBuffers(device, &one, &buffer), "vkAllocateCommandBuffers")) return false;
    const VkCommandBufferBeginInfo begin{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
    well(vk.vkBeginCommandBuffer(buffer, &begin), "vkBeginCommandBuffer");
    commands(buffer);
    well(vk.vkEndCommandBuffer(buffer), "vkEndCommandBuffer");
    const VkFenceCreateInfo plain{.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    VkFence                 done{};
    if (well(vk.vkCreateFence(device, &plain, nullptr, &done), "vkCreateFence")) {
        const VkSubmitInfo submit{.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .commandBufferCount = 1, .pCommandBuffers = &buffer};
        static_cast<void>(well(vk.vkQueueSubmit(queue, 1, &submit, done), "vkQueueSubmit")
                          && well(vk.vkWaitForFences(device, 1, &done, VK_TRUE, 60'000'000'000), "vkWaitForFences")
                          && well(vk.vkGetFenceStatus(device, done), "vkGetFenceStatus"));
        vk.vkDestroyFence(device, done, nullptr);
    }
    vk.vkFreeCommandBuffers(device, pool_, 1, &buffer);
    return error.empty();
}

void Card::free(Buffer& b) {
    if (!device) return;
    vk.vkDestroyBuffer(device, b.buffer, nullptr);
    vk.vkFreeMemory(device, b.memory, nullptr);
    b = {};
}
void Card::free(Image& i) {
    if (!device) return;
    vk.vkDestroyImageView(device, i.view, nullptr);
    vk.vkDestroyImage(device, i.image, nullptr);
    vk.vkFreeMemory(device, i.memory, nullptr);
    i = {};
}

// ── a triangle ──────────────────────────────────────────────────────────────────────────────────────────────────────

namespace {

// What draws the triangles, until it goes.
struct Triangles {
    Card             card;
    Card::Image      picture;
    Card::Buffer     pixels;
    VkShaderModule   vertex {}, fragment {};
    VkPipelineLayout layout {};
    VkRenderPass     render {};
    VkFramebuffer    framebuffer {};
    VkPipeline       pipeline {};

    Triangles(PFN_vkGetInstanceProcAddr get, bool litter);
    ~Triangles();
    void record(VkCommandBuffer b, std::uint32_t draws);
};

Triangles::Triangles(PFN_vkGetInstanceProcAddr get, bool litter) : card(get, VK_API_VERSION_1_1) {
    const auto& vk = card.vk;
    picture  = card.image(kPixel, kSide, 1, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT, VK_IMAGE_ASPECT_COLOR_BIT);
    pixels   = card.buffer(4 * kSide * kSide, VK_BUFFER_USAGE_TRANSFER_DST_BIT, kMapped);
    vertex   = card.shader(shaders::triangle_vert);
    fragment = card.shader(shaders::triangle_frag);
    layout   = card.layout({}, {VK_SHADER_STAGE_VERTEX_BIT, 0, 16});
    if (!card.error.empty()) return;

    const VkAttachmentDescription color{.format = kPixel, .samples = VK_SAMPLE_COUNT_1_BIT, .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
                                        .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE, .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                                        .finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL};
    const VkAttachmentReference   at{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    const VkSubpassDescription    pass{.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS, .colorAttachmentCount = 1, .pColorAttachments = &at};
    const VkSubpassDependency     then{.srcSubpass = 0, .dstSubpass = VK_SUBPASS_EXTERNAL, .srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                                       .dstStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT, .srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, .dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT};
    const VkRenderPassCreateInfo  passes{.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO, .attachmentCount = 1, .pAttachments = &color, .subpassCount = 1, .pSubpasses = &pass,
                                         .dependencyCount = 1, .pDependencies = &then};
    if (!card.well(vk.vkCreateRenderPass(card.device, &passes, nullptr, &render), "vkCreateRenderPass")) return;
    const VkFramebufferCreateInfo frame{.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO, .renderPass = render, .attachmentCount = 1, .pAttachments = &picture.view,
                                        .width = kSide, .height = kSide, .layers = 1};
    if (!card.well(vk.vkCreateFramebuffer(card.device, &frame, nullptr, &framebuffer), "vkCreateFramebuffer")) return;

    const VkPipelineShaderStageCreateInfo stages[]{
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_VERTEX_BIT, .module = vertex, .pName = "main"},
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_FRAGMENT_BIT, .module = fragment, .pName = "main"}};
    const VkPipelineVertexInputStateCreateInfo   input{.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    const VkPipelineInputAssemblyStateCreateInfo assembly{.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO, .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
    const VkViewport                             view{0, 0, kSide, kSide, 0, 1};
    const VkRect2D                               all{{0, 0}, {kSide, kSide}};
    const VkPipelineViewportStateCreateInfo      viewport{.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO, .viewportCount = 1, .pViewports = &view, .scissorCount = 1, .pScissors = &all};
    const VkPipelineRasterizationStateCreateInfo raster{.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO, .lineWidth = 1};
    const VkPipelineMultisampleStateCreateInfo   samples{.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO, .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT};
    const VkPipelineColorBlendAttachmentState    over{.colorWriteMask = 0xf};
    const VkPipelineColorBlendStateCreateInfo    blend{.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO, .attachmentCount = 1, .pAttachments = &over};
    // No tessellation shader and no depth: what is given for them has no meaning.
    const VkGraphicsPipelineCreateInfo made{.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO, .stageCount = 2, .pStages = stages, .pVertexInputState = &input,
        .pInputAssemblyState = &assembly, .pTessellationState = left<const VkPipelineTessellationStateCreateInfo*>(litter), .pViewportState = &viewport,
        .pRasterizationState = &raster, .pMultisampleState = &samples, .pDepthStencilState = left<const VkPipelineDepthStencilStateCreateInfo*>(litter),
        .pColorBlendState = &blend, .layout = layout, .renderPass = render};
    card.well(vk.vkCreateGraphicsPipelines(card.device, {}, 1, &made, nullptr, &pipeline), "vkCreateGraphicsPipelines");
}

void Triangles::record(VkCommandBuffer b, std::uint32_t draws) {
    const auto&    vk = card.vk;
    const VkRect2D all{{0, 0}, {kSide, kSide}};
    const VkClearValue          clear{.color = {.float32 = {0.1f, 0.2f, 0.3f, 1}}};
    const VkRenderPassBeginInfo begin{.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO, .renderPass = render, .framebuffer = framebuffer, .renderArea = all,
                                      .clearValueCount = 1, .pClearValues = &clear};
    vk.vkCmdBeginRenderPass(b, &begin, VK_SUBPASS_CONTENTS_INLINE);
    vk.vkCmdBindPipeline(b, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    const auto across = static_cast<std::uint32_t>(std::ceil(std::sqrt(static_cast<double>(draws))));
    for (std::uint32_t i = 0; i < draws; ++i) {
        const float cell = 2.0f / static_cast<float>(across);
        const float place[4]{-1 + cell * (static_cast<float>(i % across) + 0.5f), -1 + cell * (static_cast<float>(i / across) + 0.5f), cell, cell};
        vk.vkCmdPushConstants(b, layout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof place, place);
        vk.vkCmdDraw(b, 3, 1, 0, 0);
    }
    vk.vkCmdEndRenderPass(b);
    const auto copy = whole(kSide);
    vk.vkCmdCopyImageToBuffer(b, picture.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, pixels.buffer, 1, &copy);
}

Triangles::~Triangles() {
    const auto& vk = card.vk;
    if (card.device) {
        vk.vkDeviceWaitIdle(card.device);
        vk.vkDestroyPipeline(card.device, pipeline, nullptr);
        vk.vkDestroyFramebuffer(card.device, framebuffer, nullptr);
        vk.vkDestroyRenderPass(card.device, render, nullptr);
        vk.vkDestroyPipelineLayout(card.device, layout, nullptr);
        vk.vkDestroyShaderModule(card.device, vertex, nullptr);
        vk.vkDestroyShaderModule(card.device, fragment, nullptr);
    }
    card.free(picture);
    card.free(pixels);
}

}  // namespace

Result triangle(PFN_vkGetInstanceProcAddr get, std::uint32_t draws, bool litter) {
    Triangles t(get, litter);
    if (!t.card.once([&](VkCommandBuffer b) { t.record(b, draws); })) return std::unexpected(t.card.error);
    return copied(t.pixels.bytes);
}

std::expected<Times, std::string> frames(PFN_vkGetInstanceProcAddr get, std::uint32_t draws, std::uint32_t count) {
    Triangles   t(get, false);
    const auto& vk = t.card.vk;
    if (!t.card.error.empty()) return std::unexpected(t.card.error);
    const VkCommandPoolCreateInfo pool_info{.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, .queueFamilyIndex = t.card.family};
    VkCommandPool                 pool{};
    t.card.well(vk.vkCreateCommandPool(t.card.device, &pool_info, nullptr, &pool), "vkCreateCommandPool");
    const VkCommandBufferAllocateInfo one{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = pool, .commandBufferCount = 1};
    VkCommandBuffer                   b{};
    t.card.well(vk.vkAllocateCommandBuffers(t.card.device, &one, &b), "vkAllocateCommandBuffers");
    const VkFenceCreateInfo plain{.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    VkFence                 done{};
    t.card.well(vk.vkCreateFence(t.card.device, &plain, nullptr, &done), "vkCreateFence");

    std::vector<double> record, submit, whole;
    for (std::uint32_t i = 0; i < count && t.card.error.empty(); ++i) {
        const auto start = std::chrono::steady_clock::now();
        const auto since = [&] { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count(); };
        t.card.well(vk.vkResetCommandPool(t.card.device, pool, 0), "vkResetCommandPool");
        const VkCommandBufferBeginInfo begin{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
        t.card.well(vk.vkBeginCommandBuffer(b, &begin), "vkBeginCommandBuffer");
        t.record(b, draws);
        t.card.well(vk.vkEndCommandBuffer(b), "vkEndCommandBuffer");
        record.push_back(since());
        const VkSubmitInfo with{.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .commandBufferCount = 1, .pCommandBuffers = &b};
        t.card.well(vk.vkQueueSubmit(t.card.queue, 1, &with, done), "vkQueueSubmit");
        submit.push_back(since());
        t.card.well(vk.vkWaitForFences(t.card.device, 1, &done, VK_TRUE, 60'000'000'000), "vkWaitForFences");
        t.card.well(vk.vkResetFences(t.card.device, 1, &done), "vkResetFences");
        whole.push_back(since());
    }
    vk.vkDestroyFence(t.card.device, done, nullptr);
    vk.vkDestroyCommandPool(t.card.device, pool, nullptr);
    if (!t.card.error.empty()) return std::unexpected(t.card.error);
    const auto median = [](std::vector<double>& of) {
        std::ranges::nth_element(of, of.begin() + static_cast<std::ptrdiff_t>(of.size() / 2));
        return of[of.size() / 2];
    };
    return Times{median(record), median(submit), median(whole)};
}

// ── textured cards ──────────────────────────────────────────────────────────────────────────────────────────────────

Result mesh(PFN_vkGetInstanceProcAddr get, bool litter) {
    Card  card(get);
    auto& vk = card.vk;
    if (card.error.empty() && card.about.apiVersion < VK_API_VERSION_1_3) return {};
    constexpr std::uint32_t kTexture = 64, kLevels = 4;
    auto picture = card.image(kPixel, kSide, 1, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT, VK_IMAGE_ASPECT_COLOR_BIT);
    auto depth   = card.image(kDepth, kSide, 1, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, VK_IMAGE_ASPECT_DEPTH_BIT);
    auto texture = card.image(kPixel, kTexture, kLevels, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT, VK_IMAGE_ASPECT_COLOR_BIT);
    auto pixels  = card.buffer(4 * kSide * kSide, VK_BUFFER_USAGE_TRANSFER_DST_BIT, kMapped);
    auto staging = card.buffer(4 * kTexture * kTexture, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, kMapped);
    auto given   = card.buffer(4096, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, kMapped);
    auto corners = card.buffer(4096, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, kOnCard);
    auto turn    = card.buffer(64, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, kMapped);
    const auto vertex = card.shader(shaders::mesh_vert), fragment = card.shader(shaders::mesh_frag);
    if (!card.error.empty()) return std::unexpected(card.error);

    for (std::uint32_t y = 0; y < kTexture; ++y)
        for (std::uint32_t x = 0; x < kTexture; ++x) {
            const bool         dark = (x / 8 + y / 8) % 2;
            const std::uint8_t texel[4]{static_cast<std::uint8_t>(dark ? 40 : 4 * x), static_cast<std::uint8_t>(dark ? 60 : 4 * y), 200, 255};
            std::memcpy(staging.bytes.data() + 4 * (y * kTexture + x), texel, 4);
        }
    const float         vertices[]{-0.6f, -0.6f, 0.1f, 0, 0, 0.6f, -0.6f, 0.1f, 3, 0, 0.6f, 0.6f, 0.1f, 3, 3, -0.6f, 0.6f, 0.1f, 0, 3};
    const std::uint16_t indices[]{0, 1, 2, 2, 3, 0};
    fill<float>(given.bytes, vertices);
    fill<std::uint16_t>(given.bytes.subspan(1024), indices);
    const float c = 0.866f, s = 0.5f, matrix[16]{c, s, 0, 0, -s, c, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    fill<float>(turn.bytes, matrix);

    const VkSamplerCreateInfo linear{.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO, .magFilter = VK_FILTER_LINEAR, .minFilter = VK_FILTER_LINEAR,
                                     .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR, .maxLod = kLevels};
    VkSampler sampler{};
    card.well(vk.vkCreateSampler(card.device, &linear, nullptr, &sampler), "vkCreateSampler");
    const VkDescriptorSetLayoutBinding bindings[]{{0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_VERTEX_BIT, left<const VkSampler*>(litter)},
                                                  {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr}};
    const VkDescriptorSetLayoutCreateInfo set_info{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, .bindingCount = 2, .pBindings = bindings};
    VkDescriptorSetLayout set_layout{};
    card.well(vk.vkCreateDescriptorSetLayout(card.device, &set_info, nullptr, &set_layout), "vkCreateDescriptorSetLayout");
    const VkDescriptorPoolSize       sizes[]{{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1}, {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1}};
    const VkDescriptorPoolCreateInfo pool_info{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, .maxSets = 1, .poolSizeCount = 2, .pPoolSizes = sizes};
    VkDescriptorPool pool{};
    card.well(vk.vkCreateDescriptorPool(card.device, &pool_info, nullptr, &pool), "vkCreateDescriptorPool");
    const VkDescriptorSetAllocateInfo one{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, .descriptorPool = pool, .descriptorSetCount = 1, .pSetLayouts = &set_layout};
    VkDescriptorSet set{};
    if (!card.error.empty() || !card.well(vk.vkAllocateDescriptorSets(card.device, &one, &set), "vkAllocateDescriptorSets")) return std::unexpected(card.error);

    // Both at once from a struct of the program's own.
    const struct { VkDescriptorImageInfo image; VkDescriptorBufferInfo buffer; } data{{sampler, texture.view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL}, {turn.buffer, 0, VK_WHOLE_SIZE}};
    const VkDescriptorUpdateTemplateEntry entries[]{{0, 0, 1, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, sizeof data.image, 0}, {1, 0, 1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 0, 0}};
    const VkDescriptorUpdateTemplateCreateInfo template_info{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_CREATE_INFO, .descriptorUpdateEntryCount = 2,
        .pDescriptorUpdateEntries = entries, .templateType = VK_DESCRIPTOR_UPDATE_TEMPLATE_TYPE_DESCRIPTOR_SET, .descriptorSetLayout = set_layout};
    VkDescriptorUpdateTemplate with{};
    card.well(vk.vkCreateDescriptorUpdateTemplate(card.device, &template_info, nullptr, &with), "vkCreateDescriptorUpdateTemplate");
    if (card.error.empty()) card.update(card.device, set, with, &data);
    vk.vkDestroyDescriptorUpdateTemplate(card.device, with, nullptr);

    const auto                     layout = card.layout(set_layout, {});
    const float                    bright = 0.75f;
    const VkSpecializationMapEntry constant{0, 0, sizeof bright};
    const VkSpecializationInfo     special{1, &constant, sizeof bright, &bright};
    const VkPipelineShaderStageCreateInfo stages[]{
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_VERTEX_BIT, .module = vertex, .pName = "main"},
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_FRAGMENT_BIT, .module = fragment, .pName = "main", .pSpecializationInfo = &special}};
    const VkVertexInputBindingDescription        stream{0, 20, VK_VERTEX_INPUT_RATE_VERTEX};
    const VkVertexInputAttributeDescription      attributes[]{{0, 0, VK_FORMAT_R32G32B32_SFLOAT, 0}, {1, 0, VK_FORMAT_R32G32_SFLOAT, 12}};
    const VkPipelineVertexInputStateCreateInfo   input{.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO, .vertexBindingDescriptionCount = 1,
        .pVertexBindingDescriptions = &stream, .vertexAttributeDescriptionCount = 2, .pVertexAttributeDescriptions = attributes};
    const VkPipelineInputAssemblyStateCreateInfo assembly{.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO, .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
    // Set while drawing.
    const VkPipelineViewportStateCreateInfo      viewport{.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO, .viewportCount = 1,
        .pViewports = left<const VkViewport*>(litter), .scissorCount = 1, .pScissors = left<const VkRect2D*>(litter)};
    const VkDynamicState                         states[]{VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    const VkPipelineDynamicStateCreateInfo       dynamic{.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO, .dynamicStateCount = 2, .pDynamicStates = states};
    const VkPipelineRasterizationStateCreateInfo raster{.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO, .lineWidth = 1};
    const VkPipelineMultisampleStateCreateInfo   samples{.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO, .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT};
    const VkPipelineDepthStencilStateCreateInfo  nearest{.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO, .depthTestEnable = VK_TRUE, .depthWriteEnable = VK_TRUE,
        .depthCompareOp = VK_COMPARE_OP_LESS};
    const VkPipelineColorBlendAttachmentState    over{.colorWriteMask = 0xf};
    const VkPipelineColorBlendStateCreateInfo    blend{.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO, .attachmentCount = 1, .pAttachments = &over};
    const VkPipelineRenderingCreateInfo          formats{.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO, .colorAttachmentCount = 1, .pColorAttachmentFormats = &kPixel,
        .depthAttachmentFormat = kDepth};
    const VkGraphicsPipelineCreateInfo made{.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO, .pNext = &formats, .stageCount = 2, .pStages = stages, .pVertexInputState = &input,
        .pInputAssemblyState = &assembly, .pViewportState = &viewport, .pRasterizationState = &raster, .pMultisampleState = &samples, .pDepthStencilState = &nearest,
        .pColorBlendState = &blend, .pDynamicState = &dynamic, .layout = layout};
    VkPipeline pipeline{};
    if (!card.error.empty() || !card.well(vk.vkCreateGraphicsPipelines(card.device, {}, 1, &made, nullptr, &pipeline), "vkCreateGraphicsPipelines")) return std::unexpected(card.error);

    // The drawing itself, in a buffer another one carries out.
    const VkCommandPoolCreateInfo beside_info{.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, .queueFamilyIndex = card.family};
    VkCommandPool                 beside{};
    card.well(vk.vkCreateCommandPool(card.device, &beside_info, nullptr, &beside), "vkCreateCommandPool");
    const VkCommandBufferAllocateInfo second{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = beside, .level = VK_COMMAND_BUFFER_LEVEL_SECONDARY, .commandBufferCount = 1};
    VkCommandBuffer                   drawing{};
    card.well(vk.vkAllocateCommandBuffers(card.device, &second, &drawing), "vkAllocateCommandBuffers");
    const VkCommandBufferInheritanceRenderingInfo goes{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_RENDERING_INFO, .colorAttachmentCount = 1, .pColorAttachmentFormats = &kPixel,
        .depthAttachmentFormat = kDepth, .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT};
    const VkCommandBufferInheritanceInfo inherits{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO, .pNext = &goes};
    const VkCommandBufferBeginInfo       begin{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, .flags = VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT, .pInheritanceInfo = &inherits};
    if (!card.error.empty()) return std::unexpected(card.error);
    vk.vkBeginCommandBuffer(drawing, &begin);
    const VkViewport   view{0, 0, kSide, kSide, 0, 1};
    const VkRect2D     all{{0, 0}, {kSide, kSide}};
    const VkDeviceSize start = 0;
    vk.vkCmdBindPipeline(drawing, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    vk.vkCmdSetViewport(drawing, 0, 1, &view);
    vk.vkCmdSetScissor(drawing, 0, 1, &all);
    vk.vkCmdBindDescriptorSets(drawing, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &set, 0, nullptr);
    vk.vkCmdBindVertexBuffers(drawing, 0, 1, &corners.buffer, &start);
    vk.vkCmdBindIndexBuffer(drawing, corners.buffer, 1024, VK_INDEX_TYPE_UINT16);
    vk.vkCmdDrawIndexed(drawing, 6, 4, 0, 0, 0);
    card.well(vk.vkEndCommandBuffer(drawing), "vkEndCommandBuffer");

    card.once([&](VkCommandBuffer b) {
        constexpr auto     kColor = VK_IMAGE_ASPECT_COLOR_BIT;
        const VkBufferCopy corner_copy{0, 0, 4096};
        vk.vkCmdCopyBuffer(b, given.buffer, corners.buffer, 1, &corner_copy);
        const auto texel_copy = whole(kTexture);
        moved(vk, b, texture.image, kColor, 0, kLevels, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        vk.vkCmdCopyBufferToImage(b, staging.buffer, texture.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &texel_copy);
        for (std::uint32_t l = 1; l < kLevels; ++l) {
            const auto        from = static_cast<std::int32_t>(kTexture >> (l - 1)), to = static_cast<std::int32_t>(kTexture >> l);
            const VkImageBlit half{{kColor, l - 1, 0, 1}, {{0, 0, 0}, {from, from, 1}}, {kColor, l, 0, 1}, {{0, 0, 0}, {to, to, 1}}};
            moved(vk, b, texture.image, kColor, l - 1, 1, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            vk.vkCmdBlitImage(b, texture.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, texture.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &half, VK_FILTER_LINEAR);
        }
        moved(vk, b, texture.image, kColor, 0, kLevels - 1, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        moved(vk, b, texture.image, kColor, kLevels - 1, 1, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        moved(vk, b, picture.image, kColor, 0, 1, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        moved(vk, b, depth.image, VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL);
        // Nothing resolves.
        const VkRenderingAttachmentInfo color{.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO, .imageView = picture.view, .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
            .resolveMode = VK_RESOLVE_MODE_NONE, .resolveImageView = left<VkImageView>(litter), .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE, .clearValue = {.color = {.float32 = {0, 0, 0, 1}}}};
        const VkRenderingAttachmentInfo far{.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO, .imageView = depth.view, .imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, .storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE, .clearValue = {.depthStencil = {1, 0}}};
        const VkRenderingInfo rendering{.sType = VK_STRUCTURE_TYPE_RENDERING_INFO, .flags = VK_RENDERING_CONTENTS_SECONDARY_COMMAND_BUFFERS_BIT, .renderArea = all, .layerCount = 1,
            .colorAttachmentCount = 1, .pColorAttachments = &color, .pDepthAttachment = &far};
        vk.vkCmdBeginRendering(b, &rendering);
        vk.vkCmdExecuteCommands(b, 1, &drawing);
        vk.vkCmdEndRendering(b);
        moved(vk, b, picture.image, kColor, 0, 1, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        const auto copy = whole(kSide);
        vk.vkCmdCopyImageToBuffer(b, picture.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, pixels.buffer, 1, &copy);
    });
    auto out = copied(pixels.bytes);
    vk.vkDestroyCommandPool(card.device, beside, nullptr);
    vk.vkDestroyPipeline(card.device, pipeline, nullptr);
    vk.vkDestroyPipelineLayout(card.device, layout, nullptr);
    vk.vkDestroyDescriptorPool(card.device, pool, nullptr);
    vk.vkDestroyDescriptorSetLayout(card.device, set_layout, nullptr);
    vk.vkDestroySampler(card.device, sampler, nullptr);
    vk.vkDestroyShaderModule(card.device, vertex, nullptr);
    vk.vkDestroyShaderModule(card.device, fragment, nullptr);
    for (auto* i : {&picture, &depth, &texture}) card.free(*i);
    for (auto* b : {&pixels, &staging, &given, &corners, &turn}) card.free(*b);
    if (!card.error.empty()) return std::unexpected(card.error);
    return out;
}

// ── sums ────────────────────────────────────────────────────────────────────────────────────────────────────────────

Result sums(PFN_vkGetInstanceProcAddr get, bool litter) {
    Card  card(get);
    auto& vk = card.vk;
    if (card.error.empty() && card.about.apiVersion < VK_API_VERSION_1_3) return {};
    constexpr std::uint32_t kNumbers = 64 * 1024;
    auto from = card.buffer(4 * kNumbers, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, kMapped);
    auto to   = card.buffer(4 * kNumbers, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, kMapped);
    if (!card.error.empty()) return std::unexpected(card.error);
    for (std::uint32_t i = 0; i < kNumbers; ++i) std::memcpy(from.bytes.data() + 4 * i, &i, 4);
    std::ranges::fill(to.bytes, std::byte{0});

    const VkDescriptorSetLayoutBinding    bindings[]{{0, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr}, {1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr}};
    const VkDescriptorSetLayoutCreateInfo set_info{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, .bindingCount = 2, .pBindings = bindings};
    VkDescriptorSetLayout set_layout{};
    card.well(vk.vkCreateDescriptorSetLayout(card.device, &set_info, nullptr, &set_layout), "vkCreateDescriptorSetLayout");
    const VkDescriptorPoolSize       size{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 2};
    const VkDescriptorPoolCreateInfo pool_info{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, .maxSets = 1, .poolSizeCount = 1, .pPoolSizes = &size};
    VkDescriptorPool pool{};
    card.well(vk.vkCreateDescriptorPool(card.device, &pool_info, nullptr, &pool), "vkCreateDescriptorPool");
    const VkDescriptorSetAllocateInfo one{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, .descriptorPool = pool, .descriptorSetCount = 1, .pSetLayouts = &set_layout};
    VkDescriptorSet set{};
    if (!card.error.empty() || !card.well(vk.vkAllocateDescriptorSets(card.device, &one, &set), "vkAllocateDescriptorSets")) return std::unexpected(card.error);
    const VkDescriptorBufferInfo buffers[]{{from.buffer, 0, VK_WHOLE_SIZE}, {to.buffer, 0, VK_WHOLE_SIZE}};
    const VkWriteDescriptorSet   write{.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = set, .descriptorCount = 2, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
                                       .pImageInfo = left<const VkDescriptorImageInfo*>(litter), .pBufferInfo = buffers, .pTexelBufferView = left<const VkBufferView*>(litter)};
    vk.vkUpdateDescriptorSets(card.device, 1, &write, 0, nullptr);

    const auto layout = card.layout(set_layout, {VK_SHADER_STAGE_COMPUTE_BIT, 0, 4});
    const auto shader = card.shader(shaders::sums_comp);
    const VkPipelineCacheCreateInfo empty{.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    VkPipelineCache cache{};
    card.well(vk.vkCreatePipelineCache(card.device, &empty, nullptr, &cache), "vkCreatePipelineCache");
    const VkComputePipelineCreateInfo made{.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
        .stage = {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_COMPUTE_BIT, .module = shader, .pName = "main"}, .layout = layout,
        .basePipelineHandle = left<VkPipeline>(litter), .basePipelineIndex = -1};
    VkPipeline pipeline{};
    if (!card.error.empty() || !card.well(vk.vkCreateComputePipelines(card.device, cache, 1, &made, nullptr, &pipeline), "vkCreateComputePipelines")) return std::unexpected(card.error);
    // What the driver keeps of a compiled shader comes back, and another cache is made of it.
    std::size_t bytes = 0;
    card.well(vk.vkGetPipelineCacheData(card.device, cache, &bytes, nullptr), "vkGetPipelineCacheData");
    std::vector<std::byte> compiled(bytes);
    card.well(vk.vkGetPipelineCacheData(card.device, cache, &bytes, compiled.data()), "vkGetPipelineCacheData");
    const VkPipelineCacheCreateInfo full{.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO, .initialDataSize = bytes, .pInitialData = compiled.data()};
    VkPipelineCache again{};
    card.well(vk.vkCreatePipelineCache(card.device, &full, nullptr, &again), "vkCreatePipelineCache");

    // Four steps, each submitted before the one it waits for has ended.
    const VkSemaphoreTypeCreateInfo timeline{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO, .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE};
    const VkSemaphoreCreateInfo     semaphore{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, .pNext = &timeline};
    VkSemaphore steps{};
    card.well(vk.vkCreateSemaphore(card.device, &semaphore, nullptr, &steps), "vkCreateSemaphore");
    const VkCommandPoolCreateInfo commands_info{.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, .queueFamilyIndex = card.family};
    VkCommandPool                 commands{};
    card.well(vk.vkCreateCommandPool(card.device, &commands_info, nullptr, &commands), "vkCreateCommandPool");
    constexpr std::uint32_t           kSteps = 4;
    const VkCommandBufferAllocateInfo four{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = commands, .commandBufferCount = kSteps};
    VkCommandBuffer                   recorded[kSteps]{};
    if (!card.error.empty() || !card.well(vk.vkAllocateCommandBuffers(card.device, &four, recorded), "vkAllocateCommandBuffers")) return std::unexpected(card.error);
    for (std::uint32_t i = 0; i < kSteps; ++i) {
        const VkCommandBufferBeginInfo begin{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, .pInheritanceInfo = left<const VkCommandBufferInheritanceInfo*>(litter)};
        vk.vkBeginCommandBuffer(recorded[i], &begin);
        vk.vkCmdBindPipeline(recorded[i], VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
        vk.vkCmdBindDescriptorSets(recorded[i], VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &set, 0, nullptr);
        const std::uint32_t rounds = i + 1;
        vk.vkCmdPushConstants(recorded[i], layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, 4, &rounds);
        vk.vkCmdDispatch(recorded[i], kNumbers / 64, 1, 1);
        const VkMemoryBarrier2 after{.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, .srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, .srcAccessMask = VK_ACCESS_2_SHADER_WRITE_BIT,
            .dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT | VK_PIPELINE_STAGE_2_HOST_BIT, .dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_HOST_READ_BIT};
        const VkDependencyInfo barrier{.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &after};
        vk.vkCmdPipelineBarrier2(recorded[i], &barrier);
        card.well(vk.vkEndCommandBuffer(recorded[i]), "vkEndCommandBuffer");
        const VkSemaphoreSubmitInfo     before{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = steps, .value = i, .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT};
        const VkSemaphoreSubmitInfo     then{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = steps, .value = i + 1, .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT};
        const VkCommandBufferSubmitInfo buffer{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO, .commandBuffer = recorded[i]};
        const VkSubmitInfo2             submit{.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2, .waitSemaphoreInfoCount = 1, .pWaitSemaphoreInfos = &before, .commandBufferInfoCount = 1,
                                               .pCommandBufferInfos = &buffer, .signalSemaphoreInfoCount = 1, .pSignalSemaphoreInfos = &then};
        card.well(vk.vkQueueSubmit2(card.queue, 1, &submit, {}), "vkQueueSubmit2");
    }
    const std::uint64_t       last = kSteps;
    const VkSemaphoreWaitInfo wait{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO, .semaphoreCount = 1, .pSemaphores = &steps, .pValues = &last};
    card.well(vk.vkWaitSemaphores(card.device, &wait, 60'000'000'000), "vkWaitSemaphores");
    std::uint64_t reached = 0;
    card.well(vk.vkGetSemaphoreCounterValue(card.device, steps, &reached), "vkGetSemaphoreCounterValue");
    if (card.error.empty() && reached != kSteps) card.error = std::format("the steps came to {}", reached);
    auto out = copied(to.bytes);
    vk.vkDeviceWaitIdle(card.device);
    vk.vkDestroyCommandPool(card.device, commands, nullptr);
    vk.vkDestroySemaphore(card.device, steps, nullptr);
    vk.vkDestroyPipeline(card.device, pipeline, nullptr);
    vk.vkDestroyPipelineCache(card.device, cache, nullptr);
    vk.vkDestroyPipelineCache(card.device, again, nullptr);
    vk.vkDestroyShaderModule(card.device, shader, nullptr);
    vk.vkDestroyPipelineLayout(card.device, layout, nullptr);
    vk.vkDestroyDescriptorPool(card.device, pool, nullptr);
    vk.vkDestroyDescriptorSetLayout(card.device, set_layout, nullptr);
    card.free(from);
    card.free(to);
    if (!card.error.empty()) return std::unexpected(card.error);
    return out;
}

}  // namespace luban::mvulkan::test
