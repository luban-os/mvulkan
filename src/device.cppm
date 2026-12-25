// luban.mvulkan.device: devices, queues and waiting; and data a program keeps beside an object, which nobody else reads.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.device;

import std;
export import luban.mvulkan.call;

export namespace luban::mvulkan {

// The commands of these the driver answers itself, or changes before they go to the provider.
void carry(command::vkCreateDevice& c);
void carry(command::vkDestroyDevice& c);
void carry(command::vkGetDeviceQueue& c);
void carry(command::vkGetDeviceQueue2& c);
inline void carry(command::vkQueueWaitIdle& c) { wait(c); }
inline void carry(command::vkDeviceWaitIdle& c) { wait(c); }
inline void carry(command::vkWaitForFences& c) { c.timeout ? wait(c) : plainly(c); }
inline void carry(command::vkWaitSemaphores& c) { c.timeout ? wait(c) : plainly(c); }
void carry(command::vkCreatePrivateDataSlot& c);
void carry(command::vkDestroyPrivateDataSlot& c);
void carry(command::vkSetPrivateData& c);
void carry(command::vkGetPrivateData& c);

}  // namespace luban::mvulkan

module :private;

namespace luban::mvulkan {

void carry(command::vkCreateDevice& c) {
    auto& card = of(c.physicalDevice);
    auto  made = std::make_unique<Device>();
    std::vector<const char*> names;
    for (const std::string_view name : std::span(c.pCreateInfo->ppEnabledExtensionNames, c.pCreateInfo->enabledExtensionCount)) {
        if (std::ranges::none_of(card.extensions, [&](const auto& e) { return name == e.extensionName; }))
            return void(c.ret = VK_ERROR_EXTENSION_NOT_PRESENT);
        const auto is = [&](const venus::Extension& e) { return name == e.name; };
        // What is this driver's alone the provider is not asked for.
        if (const auto own = std::ranges::find_if(kOwnExtensions, is); own != std::ranges::end(kOwnExtensions)) {
            made->extensions.push_back(own->number);
            continue;
        }
        made->extensions.push_back(std::ranges::find_if(venus::kExtensions, is)->number);
        names.push_back(name.data());
    }
    made->session = card.session;
    made->number  = next_number();
    made->card    = &card;
    auto handle   = reinterpret_cast<VkDevice>(made.get());
    auto info     = *c.pCreateInfo;
    info.enabledLayerCount       = 0;    // devices have had none since Vulkan 1.0.13
    info.enabledExtensionCount   = static_cast<std::uint32_t>(names.size());
    info.ppEnabledExtensionNames = names.data();
    // A group is one card, the one the device is made of; Khronos' loader leaves handles of its own there.
    const Without<VkDeviceCreateInfo> alone(info.pNext, VK_STRUCTURE_TYPE_DEVICE_GROUP_DEVICE_CREATE_INFO);
    info.pNext = alone.next();
    command::vkCreateDevice asked{.physicalDevice = c.physicalDevice, .pCreateInfo = &info, .pDevice = &handle};
    ask(asked, *made->session->ring);
    if ((c.ret = asked.ret) != VK_SUCCESS) return;

    // Its queues are known from the start: a program may ask for one from any thread.
    for (const auto& family : std::span(info.pQueueCreateInfos, info.queueCreateInfoCount))
        for (std::uint32_t i = 0; i < family.queueCount; ++i) {
            auto& queue   = *made->queues.emplace_back(std::make_unique<Queue>());
            queue.session = made->session;
            queue.number  = next_number();
            queue.device  = made.get();
            queue.which   = {.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_INFO_2, .flags = family.flags, .queueFamilyIndex = family.queueFamilyIndex, .queueIndex = i};
            auto h        = reinterpret_cast<VkQueue>(&queue);
            made->session->ring->give(command::vkGetDeviceQueue2{.device = handle, .pQueueInfo = &queue.which, .pQueue = &h}, ids);
        }
    *c.pDevice = reinterpret_cast<VkDevice>(made.release());
}

void carry(command::vkDestroyDevice& c) {
    if (!c.device) return;
    const std::unique_ptr<Device> last(&of(c.device));
    last->session->ring->give(c, ids);
}

void carry(command::vkGetDeviceQueue2& c) {
    const auto& info = *c.pQueueInfo;
    *c.pQueue        = {};
    for (const auto& queue : of(c.device).queues)
        if (queue->which.flags == info.flags && queue->which.queueFamilyIndex == info.queueFamilyIndex && queue->which.queueIndex == info.queueIndex)
            *c.pQueue = reinterpret_cast<VkQueue>(queue.get());
}
void carry(command::vkGetDeviceQueue& c) {
    const VkDeviceQueueInfo2   info{.queueFamilyIndex = c.queueFamilyIndex, .queueIndex = c.queueIndex};
    command::vkGetDeviceQueue2 asked{.device = c.device, .pQueueInfo = &info, .pQueue = c.pQueue};
    carry(asked);
}

// ── private data ────────────────────────────────────────────────────────────────────────────────────────────────────

namespace {

struct Slot { Kept<std::uint64_t> of_object; };
Slot& slot(VkPrivateDataSlot handle) { return *reinterpret_cast<Slot*>(bits_of(handle)); }

}  // namespace

void carry(command::vkCreatePrivateDataSlot& c) {
    *c.pPrivateDataSlot = handle_of<VkPrivateDataSlot>(reinterpret_cast<std::uintptr_t>(new Slot()));
    c.ret               = VK_SUCCESS;
}
void carry(command::vkDestroyPrivateDataSlot& c) {
    if (c.privateDataSlot) delete &slot(c.privateDataSlot);
}
// Handles are of all kinds, and no two are the same: numbers are counted for all kinds together, and addresses are far above.
void carry(command::vkSetPrivateData& c) {
    slot(c.privateDataSlot).of_object.put(c.objectHandle, c.data);
    c.ret = VK_SUCCESS;
}
void carry(command::vkGetPrivateData& c) {
    *c.pData = slot(c.privateDataSlot).of_object.with(c.objectHandle, [](const std::uint64_t* at) { return at ? *at : 0; });
}

}  // namespace luban::mvulkan
