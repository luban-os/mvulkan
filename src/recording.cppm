// luban.mvulkan.recording: command buffers. What is recorded is kept in the buffer and sent in larger pieces, the last when
// recording ends.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.recording;

import std;
export import luban.mvulkan.call;

export namespace luban::mvulkan {

// The commands of these the driver answers itself, or changes before they go to the provider.
void carry(command::vkDestroyCommandPool& c);
void carry(command::vkAllocateCommandBuffers& c);
void carry(command::vkFreeCommandBuffers& c);
void carry(command::vkBeginCommandBuffer& c);
void carry(command::vkEndCommandBuffer& c);
void carry(command::vkCmdBeginRendering& c);
void carry(command::vkDestroyPipelineLayout& c);

}  // namespace luban::mvulkan

module :private;

namespace luban::mvulkan {

namespace {

// A recording has ended, or its buffer is gone: what was only kept for it goes.
void ended(Device& device, std::uint64_t began) {
    for (const auto layout : device.recordings.end(began))
        device.session->ring->give(command::vkDestroyPipelineLayout{.device = reinterpret_cast<VkDevice>(&device), .pipelineLayout = layout}, ids);
}

}  // namespace

// Drivers let a program end a layout while a buffer that was recorded with it is still being recorded, and programs do.
void carry(command::vkDestroyPipelineLayout& c) {
    if (!c.pipelineLayout) return;
    auto& device = of(c.device);
    device.recordings.put_off(c.pipelineLayout);
    ended(device, 0);
}

void carry(command::vkAllocateCommandBuffers& c) {
    auto&       device = of(c.device);
    const auto& info   = *c.pAllocateInfo;
    Command_buffers made;
    for (std::uint32_t i = 0; i < info.commandBufferCount; ++i) {
        auto& buffer        = *made.emplace_back(std::make_unique<Command_buffer>());
        buffer.session      = device.session;
        buffer.number       = next_number();
        buffer.device       = &device;
        buffer.level        = info.level;
        c.pCommandBuffers[i] = reinterpret_cast<VkCommandBuffer>(&buffer);
    }
    ask(c, *device.session->ring);
    if (c.ret != VK_SUCCESS) return void(std::ranges::fill(std::span(c.pCommandBuffers, info.commandBufferCount), VkCommandBuffer{}));
    const auto pool = bits_of(info.commandPool);
    if (!device.pools.has(pool)) device.pools.put(pool, {});
    device.pools.change(pool, [&](Command_buffers& all) { std::ranges::move(made, std::back_inserter(all)); });
}

void carry(command::vkFreeCommandBuffers& c) {
    auto& device = of(c.device);
    device.session->ring->give(c, ids);
    device.pools.change(bits_of(c.commandPool), [&](Command_buffers& all) {
        for (const auto handle : std::span(c.pCommandBuffers, c.commandBufferCount)) {
            if (handle) ended(device, of(handle).began);
            std::erase_if(all, [&](const auto& b) { return b.get() == reinterpret_cast<Command_buffer*>(handle); });
        }
    });
}

void carry(command::vkDestroyCommandPool& c) {
    if (!c.commandPool) return;
    auto& device = of(c.device);
    device.session->ring->give(c, ids);
    if (const auto last = device.pools.take(bits_of(c.commandPool)))
        for (const auto& buffer : *last) ended(device, buffer->began);
}

void carry(command::vkBeginCommandBuffer& c) {
    auto& buffer = of(c.commandBuffer);
    auto  info   = *c.pBeginInfo;
    // What a buffer inherits has a meaning for a secondary one alone, and its pass only where it goes on with one.
    VkCommandBufferInheritanceInfo inherits;
    if (buffer.level == VK_COMMAND_BUFFER_LEVEL_PRIMARY) info.pInheritanceInfo = nullptr;
    else if (info.pInheritanceInfo) {
        inherits = *info.pInheritanceInfo;
        if (!(info.flags & VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT)) {
            inherits.renderPass  = {};
            inherits.framebuffer = {};
        }
        info.pInheritanceInfo = &inherits;
    }
    buffer.commands.clear();
    if (const auto before = std::exchange(buffer.began, buffer.device->recordings.begin())) ended(*buffer.device, before);
    record(command::vkBeginCommandBuffer{.commandBuffer = c.commandBuffer, .pBeginInfo = &info});
    c.ret = VK_SUCCESS;
}

void carry(command::vkEndCommandBuffer& c) {
    auto& buffer = of(c.commandBuffer);
    record(c);
    buffer.session->ring->write(buffer.commands);
    buffer.commands.clear();
    ended(*buffer.device, std::exchange(buffer.began, 0));
    c.ret = buffer.session->provider->lost() ? VK_ERROR_DEVICE_LOST : VK_SUCCESS;
}

void carry(command::vkCmdBeginRendering& c) {
    // An attachment without a view, or without a way to resolve, has nothing beside it that means anything.
    const auto meant = [](VkRenderingAttachmentInfo a) {
        if (!a.imageView) a.resolveMode = VK_RESOLVE_MODE_NONE;
        if (a.resolveMode == VK_RESOLVE_MODE_NONE) a.resolveImageView = {};
        return a;
    };
    auto                                   info = *c.pRenderingInfo;
    std::vector<VkRenderingAttachmentInfo> colors;
    VkRenderingAttachmentInfo              depth, stencil;
    for (const auto& a : std::span(info.pColorAttachments, info.colorAttachmentCount)) colors.push_back(meant(a));
    info.pColorAttachments = colors.data();
    if (info.pDepthAttachment) info.pDepthAttachment = &(depth = meant(*info.pDepthAttachment));
    if (info.pStencilAttachment) info.pStencilAttachment = &(stencil = meant(*info.pStencilAttachment));
    record(command::vkCmdBeginRendering{.commandBuffer = c.commandBuffer, .pRenderingInfo = &info});
}

}  // namespace luban::mvulkan
