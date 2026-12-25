// luban.mvulkan.pipelines: pipelines. Which parts of a pipeline's description mean anything depends on its other parts, and
// a program may have left anything in the rest: that is not sent.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.pipelines;

import std;
export import luban.mvulkan.call;

export namespace luban::mvulkan {

// The commands of these the driver answers itself, or changes before they go to the provider.
void carry(command::vkCreateRenderPass& c);
void carry(command::vkCreateRenderPass2& c);
void carry(command::vkDestroyRenderPass& c);
void carry(command::vkCreateGraphicsPipelines& c);
void carry(command::vkCreateComputePipelines& c);

}  // namespace luban::mvulkan

module :private;

namespace luban::mvulkan {

namespace {

// Which kinds of attachments each subpass has.
template <class Info>
std::vector<Subpass> subpasses(const Info& info) {
    std::vector<Subpass> all;
    for (const auto& s : std::span(info.pSubpasses, info.subpassCount)) {
        const auto used = [](const auto& a) { return a.attachment != VK_ATTACHMENT_UNUSED; };
        all.push_back({std::ranges::any_of(std::span(s.pColorAttachments, s.colorAttachmentCount), used),
                       s.pDepthStencilAttachment && used(*s.pDepthStencilAttachment)});
    }
    return all;
}

template <class C>
void pass(C& c) {
    plainly(c);
    if (c.ret == VK_SUCCESS) of(c.device).passes.put(bits_of(*c.pRenderPass), subpasses(*c.pCreateInfo));
}

template <class Info>
void derived(Info& info) {
    const auto* more  = chained<const VkPipelineCreateFlags2CreateInfo>(info.pNext);
    const auto  flags = more ? more->flags : info.flags;
    if (!(flags & VK_PIPELINE_CREATE_DERIVATIVE_BIT) || info.basePipelineIndex != -1) info.basePipelineHandle = {};
}

// One pipeline, and copies of what of it is sent otherwise than it was given.
struct Graphics {
    VkGraphicsPipelineCreateInfo      info;
    VkPipelineViewportStateCreateInfo viewports;

    Graphics(const Device& device, const VkGraphicsPipelineCreateInfo& from) : info(from) {
        const auto states  = info.pDynamicState ? std::span(info.pDynamicState->pDynamicStates, info.pDynamicState->dynamicStateCount) : std::span<const VkDynamicState>();
        const auto dynamic = [&](std::same_as<VkDynamicState> auto... state) { return (std::ranges::contains(states, state) || ...); };

        // A pipeline may be described in parts, each a library.
        constexpr VkFlags kAll = VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT | VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT
                                 | VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT | VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_OUTPUT_INTERFACE_BIT_EXT;
        const auto* library = chained<const VkGraphicsPipelineLibraryCreateInfoEXT>(info.pNext);
        const auto* linked  = chained<const VkPipelineLibraryCreateInfoKHR>(info.pNext);
        const auto  parts   = library ? library->flags : linked && linked->libraryCount ? 0 : kAll;
        const bool  input   = parts & VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT;
        const bool  before  = parts & VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT;
        const bool  shades  = parts & VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT;
        const bool  output  = parts & VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_OUTPUT_INTERFACE_BIT_EXT;

        if (!before && !shades) info.stageCount = 0;
        VkShaderStageFlags stages = 0;
        for (const auto& s : std::span(info.pStages, info.stageCount)) stages |= s.stage;
        const bool meshes = stages & VK_SHADER_STAGE_MESH_BIT_EXT;

        if (!input || meshes || dynamic(VK_DYNAMIC_STATE_VERTEX_INPUT_EXT)) info.pVertexInputState = nullptr;
        if (!input || meshes) info.pInputAssemblyState = nullptr;
        if (!before || !(stages & VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT)) info.pTessellationState = nullptr;
        if (!before) info.pRasterizationState = nullptr;
        const bool discards = info.pRasterizationState && info.pRasterizationState->rasterizerDiscardEnable && !dynamic(VK_DYNAMIC_STATE_RASTERIZER_DISCARD_ENABLE);

        if (!before || discards) info.pViewportState = nullptr;
        if (info.pViewportState) {
            viewports = *info.pViewportState;
            if (dynamic(VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT)) viewports.pViewports = nullptr;
            if (dynamic(VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT)) viewports.pScissors = nullptr;
            info.pViewportState = &viewports;
        }

        // Which attachments there are: of the pass, or as the pipeline says where it is used without one.
        Subpass has{true, true};
        if (info.renderPass && (before || shades || output))
            has = device.passes.with(bits_of(info.renderPass), [&](const std::vector<Subpass>* all) {
                return all && info.subpass < all->size() ? (*all)[info.subpass] : Subpass{true, true};
            });
        else if (output) {
            const auto* formats = chained<const VkPipelineRenderingCreateInfo>(info.pNext);
            has = {formats && formats->colorAttachmentCount, formats && (formats->depthAttachmentFormat || formats->stencilAttachmentFormat)};
        }
        if ((!shades && !output) || discards) info.pMultisampleState = nullptr;
        if (!shades || discards || !has.depth) info.pDepthStencilState = nullptr;
        if (!output || discards || !has.color) info.pColorBlendState = nullptr;

        if (!before && !shades && !output) info.renderPass = {};
        if (library && !before && !shades) info.layout = {};
        derived(info);
    }
};

}  // namespace

void carry(command::vkCreateRenderPass& c) { pass(c); }
void carry(command::vkCreateRenderPass2& c) { pass(c); }
void carry(command::vkDestroyRenderPass& c) {
    of(c.device).passes.take(bits_of(c.renderPass));
    plainly(c);
}

void carry(command::vkCreateGraphicsPipelines& c) {
    std::deque<Graphics> kept;    // whose members are pointed to
    std::vector<VkGraphicsPipelineCreateInfo> infos;
    for (const auto& info : std::span(c.pCreateInfos, c.createInfoCount)) infos.push_back(kept.emplace_back(of(c.device), info).info);
    c.pCreateInfos = infos.data();
    plainly(c);
}

void carry(command::vkCreateComputePipelines& c) {
    std::vector<VkComputePipelineCreateInfo> infos(c.pCreateInfos, c.pCreateInfos + c.createInfoCount);
    for (auto& info : infos) derived(info);
    c.pCreateInfos = infos.data();
    plainly(c);
}

}  // namespace luban::mvulkan
