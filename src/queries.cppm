// luban.mvulkan.queries: results of queries. Of a query that has none yet Vulkan leaves a program's memory as it was, which the
// provider does not know: it is asked which have one, and only those are written.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.queries;

import std;
export import luban.mvulkan.call;

export namespace luban::mvulkan {

// The commands of these the driver answers itself, or changes before they go to the provider.
void carry(command::vkCreateQueryPool& c);
void carry(command::vkDestroyQueryPool& c);
void carry(command::vkGetQueryPoolResults& c);

}  // namespace luban::mvulkan

module :private;

namespace luban::mvulkan {

void carry(command::vkCreateQueryPool& c) {
    plainly(c);
    if (c.ret != VK_SUCCESS) return;
    const auto& info   = *c.pCreateInfo;
    const auto  values = info.queryType == VK_QUERY_TYPE_PIPELINE_STATISTICS             ? static_cast<std::uint32_t>(std::popcount(info.pipelineStatistics))
                         : info.queryType == VK_QUERY_TYPE_TRANSFORM_FEEDBACK_STREAM_EXT ? 2u
                                                                                         : 1u;
    of(c.device).queries.put(bits_of(*c.pQueryPool), values);
}

void carry(command::vkDestroyQueryPool& c) {
    of(c.device).queries.take(bits_of(c.queryPool));
    plainly(c);
}

void carry(command::vkGetQueryPoolResults& c) {
    if (c.flags & VK_QUERY_RESULT_WAIT_BIT) return wait(c);    // all of them have one then
    const auto values = of(c.device).queries.with(bits_of(c.queryPool), [](const std::uint32_t* v) { return v ? *v : 1u; });
    const auto size   = c.flags & VK_QUERY_RESULT_64_BIT ? 8u : 4u;
    const auto told   = values * size;

    // The same, close together and each with whether it is there.
    std::vector<std::byte> results((told + size) * c.queryCount);
    auto asked     = c;
    asked.pData    = results.data();
    asked.dataSize = results.size();
    asked.stride   = told + size;
    asked.flags |= VK_QUERY_RESULT_WITH_AVAILABILITY_BIT;
    plainly(asked);
    c.ret = asked.ret;
    if (c.ret < 0) return;
    for (std::uint32_t i = 0; i < c.queryCount; ++i) {
        const auto* from  = results.data() + i * asked.stride;
        auto*       to    = static_cast<std::byte*>(c.pData) + i * c.stride;
        const bool  there = std::ranges::any_of(std::span(from + told, size), [](std::byte b) { return b != std::byte{0}; });
        if (there || c.flags & VK_QUERY_RESULT_PARTIAL_BIT) std::memcpy(to, from, told);
        if (c.flags & VK_QUERY_RESULT_WITH_AVAILABILITY_BIT) std::memcpy(to + told, from + told, size);
    }
}

}  // namespace luban::mvulkan
