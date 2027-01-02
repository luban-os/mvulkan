// luban.mvulkan.memory: memory. A type the host sees is, by openhal §11.4, one whose memory the program makes: a file the
// provider has the driver take as its own. So mapping asks nobody, and what the card wrote is there when the program is
// told that it is done.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.memory;

import std;
export import luban.mvulkan.call;

export namespace luban::mvulkan {

// The commands of these the driver answers itself, or changes before they go to the provider.
void carry(command::vkAllocateMemory& c);
// The same for memory of a type the host sees that is to be shown: `Shared::file` is there.
void carry_to_be_shown(command::vkAllocateMemory& c);
void carry(command::vkFreeMemory& c);
void carry(command::vkBindBufferMemory2& c);
void carry(command::vkBindImageMemory2& c);
inline void carry(command::vkUnmapMemory&) {}
inline void carry(command::vkUnmapMemory2& c) { c.ret = VK_SUCCESS; }
void carry(command::vkFlushMappedMemoryRanges& c);
void carry(command::vkInvalidateMappedMemoryRanges& c);
VKAPI_ATTR VkResult VKAPI_CALL map(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size, VkMemoryMapFlags flags, void** at);
VKAPI_ATTR VkResult VKAPI_CALL map2(VkDevice device, const VkMemoryMapInfo* info, void** at);

}  // namespace luban::mvulkan

module :private;

namespace luban::mvulkan {

namespace {

void allocate(command::vkAllocateMemory& c, bool to_be_shown) {
    auto&       device = of(c.device);
    const auto& types  = memory_of(*device.card);
    auto        info   = *c.pAllocateInfo;
    const auto  flags  = info.memoryTypeIndex < types.memoryTypeCount ? types.memoryTypes[info.memoryTypeIndex].propertyFlags : 0;
    *c.pMemory         = handle_of<VkDeviceMemory>(next_number());
    if (!(flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)) return ask(c, *device.session->ring);

    auto shared = device.session->provider->share(info.allocationSize, to_be_shown);
    if (!shared) {
        *c.pMemory = {};
        c.ret      = device.session->provider->lost() ? VK_ERROR_DEVICE_LOST : VK_ERROR_OUT_OF_HOST_MEMORY;
        return;
    }
    const venus::VkImportMemoryResourceInfoMESA from{.sType = venus::Listed<venus::VkImportMemoryResourceInfoMESA>::type, .pNext = info.pNext,
                                                     .resourceId = shared->id()};
    info.pNext = &from;
    auto asked          = c;
    asked.pAllocateInfo = &info;
    // The ring has to know of the memory before it reads the command.
    device.session->ring->know(shared->known());
    ask(asked, *device.session->ring);
    if ((c.ret = asked.ret) == VK_SUCCESS)
        device.memories.put(bits_of(*c.pMemory), {std::move(shared), (flags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT) != 0});
    else if (c.ret == VK_ERROR_INVALID_EXTERNAL_HANDLE) c.ret = VK_ERROR_OUT_OF_DEVICE_MEMORY;    // which a program did not ask for
}

}  // namespace

void carry(command::vkAllocateMemory& c) { allocate(c, false); }
void carry_to_be_shown(command::vkAllocateMemory& c) { allocate(c, true); }

void carry(command::vkFreeMemory& c) {
    if (!c.memory) return;
    auto& device = of(c.device);
    // The provider holds the file until the driver has let go of it, whichever it hears of first.
    device.memories.take(bits_of(c.memory));
    device.session->ring->give(c, ids);
}

namespace {

// Several at once, each of which may have a place for its own result.
template <class C>
void bind(C& c) {
    plainly(c);
    for (const auto& one : std::span(c.pBindInfos, c.bindInfoCount))
        if (const auto* status = chained<const VkBindMemoryStatus>(one.pNext)) *status->pResult = c.ret;
}

}  // namespace

void carry(command::vkBindBufferMemory2& c) { bind(c); }
void carry(command::vkBindImageMemory2& c) {
    // An image made over a picture of a swapchain lies in that one's memory.
    std::vector infos(c.pBindInfos, c.pBindInfos + c.bindInfoCount);
    for (auto& one : infos)
        for (auto* at = static_cast<const VkBaseInStructure*>(one.pNext); at; at = at->pNext) {
            if (at->sType != VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_SWAPCHAIN_INFO_KHR) continue;
            const auto& over = *reinterpret_cast<const VkBindImageMemorySwapchainInfoKHR*>(at);
            of(c.device).swapchains.with(bits_of(over.swapchain), [&](const auto* pictures) {
                if (pictures) one.memory = (*pictures)[over.imageIndex];
            });
        }
    auto asked       = c;
    asked.pBindInfos = infos.data();
    bind(asked);
    c.ret = asked.ret;
}

VKAPI_ATTR VkResult VKAPI_CALL map(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize, VkMemoryMapFlags, void** at) {
    return of(device).memories.with(bits_of(memory), [&](const Memory* m) {
        if (!m || offset >= m->shared->bytes().size()) return VK_ERROR_MEMORY_MAP_FAILED;
        *at = m->shared->bytes().data() + offset;
        return VK_SUCCESS;
    });
}
VKAPI_ATTR VkResult VKAPI_CALL map2(VkDevice device, const VkMemoryMapInfo* info, void** at) {
    return map(device, info->memory, info->offset, info->size, info->flags, at);
}

namespace {

// Memory that is not coherent is the driver's to flush; for the rest there is nothing to do.
template <class C>
void coherence(C& c) {
    auto& device = of(c.device);
    std::vector<VkMappedMemoryRange> left;
    for (const auto& range : std::span(c.pMemoryRanges, c.memoryRangeCount))
        if (device.memories.with(bits_of(range.memory), [](const Memory* m) { return m && !m->coherent; })) left.push_back(range);
    c.ret = VK_SUCCESS;
    if (left.empty()) return;
    c.pMemoryRanges    = left.data();
    c.memoryRangeCount = static_cast<std::uint32_t>(left.size());
    plainly(c);
}

}  // namespace

void carry(command::vkFlushMappedMemoryRanges& c) { coherence(c); }
void carry(command::vkInvalidateMappedMemoryRanges& c) { coherence(c); }

}  // namespace luban::mvulkan
