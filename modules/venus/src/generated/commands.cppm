// Made from Khronos' registry, version 1.4.357, by tools/generate/generate.py; not written by hand.
//
// luban.venus.commands: each command of Vulkan as a struct of what it is given and gives, by the command's own name. `each`
// goes through it for a coder (luban.venus.coder); `call` has a driver's function carry it out.
module;
#include <vulkan/vulkan_core.h>
export module luban.venus.commands;

import std;
import luban.venus.coder;
import luban.venus.structs;

export namespace luban::venus::command {

struct vkCreateInstance {
    static constexpr std::int32_t kNumber = 0;
    VkResult ret {};
    const VkInstanceCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkInstance* pInstance {};
    static void each(auto& c, auto& a) {
        c.in([&] { c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pInstance); });
    }
    static void call(const auto& vk, vkCreateInstance& a) { a.ret = vk.vkCreateInstance(a.pCreateInfo, a.pAllocator, a.pInstance); }
};
struct vkDestroyInstance {
    static constexpr std::int32_t kNumber = 1;
    VkInstance instance {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.instance); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyInstance& a) { vk.vkDestroyInstance(a.instance, a.pAllocator); }
};
struct vkEnumeratePhysicalDevices {
    static constexpr std::int32_t kNumber = 2;
    VkResult ret {};
    VkInstance instance {};
    uint32_t* pPhysicalDeviceCount {};
    VkPhysicalDevice* pPhysicalDevices {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.instance); });
        c.both([&] { c.one(a.pPhysicalDeviceCount); });
        c.out([&] { c.maybe_many(a.pPhysicalDevices, (a.pPhysicalDeviceCount ? *a.pPhysicalDeviceCount : 0)); });
    }
    static void call(const auto& vk, vkEnumeratePhysicalDevices& a) { a.ret = vk.vkEnumeratePhysicalDevices(a.instance, a.pPhysicalDeviceCount, a.pPhysicalDevices); }
};
struct vkGetPhysicalDeviceProperties {
    static constexpr std::int32_t kNumber = 6;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceProperties& a) { vk.vkGetPhysicalDeviceProperties(a.physicalDevice, a.pProperties); }
};
struct vkGetPhysicalDeviceQueueFamilyProperties {
    static constexpr std::int32_t kNumber = 7;
    VkPhysicalDevice physicalDevice {};
    uint32_t* pQueueFamilyPropertyCount {};
    VkQueueFamilyProperties* pQueueFamilyProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pQueueFamilyPropertyCount); });
        c.out([&] {
            c.maybe_many(a.pQueueFamilyProperties, (a.pQueueFamilyPropertyCount ? *a.pQueueFamilyPropertyCount : 0));
        });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceQueueFamilyProperties& a) { vk.vkGetPhysicalDeviceQueueFamilyProperties(a.physicalDevice, a.pQueueFamilyPropertyCount, a.pQueueFamilyProperties); }
};
struct vkGetPhysicalDeviceMemoryProperties {
    static constexpr std::int32_t kNumber = 8;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceMemoryProperties* pMemoryProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pMemoryProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceMemoryProperties& a) { vk.vkGetPhysicalDeviceMemoryProperties(a.physicalDevice, a.pMemoryProperties); }
};
struct vkGetPhysicalDeviceFeatures {
    static constexpr std::int32_t kNumber = 3;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceFeatures* pFeatures {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pFeatures); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceFeatures& a) { vk.vkGetPhysicalDeviceFeatures(a.physicalDevice, a.pFeatures); }
};
struct vkGetPhysicalDeviceFormatProperties {
    static constexpr std::int32_t kNumber = 4;
    VkPhysicalDevice physicalDevice {};
    VkFormat format {};
    VkFormatProperties* pFormatProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice, a.format); });
        c.out([&] { c.one(a.pFormatProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceFormatProperties& a) { vk.vkGetPhysicalDeviceFormatProperties(a.physicalDevice, a.format, a.pFormatProperties); }
};
struct vkGetPhysicalDeviceImageFormatProperties {
    static constexpr std::int32_t kNumber = 5;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    VkFormat format {};
    VkImageType type {};
    VkImageTiling tiling {};
    VkImageUsageFlags usage {};
    VkImageCreateFlags flags {};
    VkImageFormatProperties* pImageFormatProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice, a.format, a.type, a.tiling, a.usage, a.flags); });
        c.out([&] { c.one(a.pImageFormatProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceImageFormatProperties& a) { a.ret = vk.vkGetPhysicalDeviceImageFormatProperties(a.physicalDevice, a.format, a.type, a.tiling, a.usage, a.flags, a.pImageFormatProperties); }
};
struct vkCreateDevice {
    static constexpr std::int32_t kNumber = 11;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    const VkDeviceCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDevice* pDevice {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pDevice); });
    }
    static void call(const auto& vk, vkCreateDevice& a) { a.ret = vk.vkCreateDevice(a.physicalDevice, a.pCreateInfo, a.pAllocator, a.pDevice); }
};
struct vkDestroyDevice {
    static constexpr std::int32_t kNumber = 12;
    VkDevice device {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyDevice& a) { vk.vkDestroyDevice(a.device, a.pAllocator); }
};
struct vkEnumerateInstanceVersion {
    static constexpr std::int32_t kNumber = 137;
    VkResult ret {};
    uint32_t* pApiVersion {};
    static void each(auto& c, auto& a) {
        c.out([&] { c.one(a.pApiVersion); });
    }
    static void call(const auto& vk, vkEnumerateInstanceVersion& a) { a.ret = vk.vkEnumerateInstanceVersion(a.pApiVersion); }
};
struct vkEnumerateInstanceLayerProperties {
    static constexpr std::int32_t kNumber = 15;
    VkResult ret {};
    uint32_t* pPropertyCount {};
    VkLayerProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    static void call(const auto& vk, vkEnumerateInstanceLayerProperties& a) { a.ret = vk.vkEnumerateInstanceLayerProperties(a.pPropertyCount, a.pProperties); }
};
struct vkEnumerateInstanceExtensionProperties {
    static constexpr std::int32_t kNumber = 13;
    VkResult ret {};
    const char* pLayerName {};
    uint32_t* pPropertyCount {};
    VkExtensionProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c.maybe_text(a.pLayerName); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    static void call(const auto& vk, vkEnumerateInstanceExtensionProperties& a) { a.ret = vk.vkEnumerateInstanceExtensionProperties(a.pLayerName, a.pPropertyCount, a.pProperties); }
};
struct vkEnumerateDeviceLayerProperties {
    static constexpr std::int32_t kNumber = 16;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    uint32_t* pPropertyCount {};
    VkLayerProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    static void call(const auto& vk, vkEnumerateDeviceLayerProperties& a) { a.ret = vk.vkEnumerateDeviceLayerProperties(a.physicalDevice, a.pPropertyCount, a.pProperties); }
};
struct vkEnumerateDeviceExtensionProperties {
    static constexpr std::int32_t kNumber = 14;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    const char* pLayerName {};
    uint32_t* pPropertyCount {};
    VkExtensionProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.maybe_text(a.pLayerName); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    static void call(const auto& vk, vkEnumerateDeviceExtensionProperties& a) { a.ret = vk.vkEnumerateDeviceExtensionProperties(a.physicalDevice, a.pLayerName, a.pPropertyCount, a.pProperties); }
};
struct vkGetDeviceQueue {
    static constexpr std::int32_t kNumber = 17;
    VkDevice device {};
    uint32_t queueFamilyIndex {};
    uint32_t queueIndex {};
    VkQueue* pQueue {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.queueFamilyIndex, a.queueIndex); });
        c.out([&] { c.one(a.pQueue); });
    }
    static void call(const auto& vk, vkGetDeviceQueue& a) { vk.vkGetDeviceQueue(a.device, a.queueFamilyIndex, a.queueIndex, a.pQueue); }
};
struct vkQueueSubmit {
    static constexpr std::int32_t kNumber = 18;
    VkResult ret {};
    VkQueue queue {};
    uint32_t submitCount {};
    const VkSubmitInfo* pSubmits {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.queue); c.length(a.submitCount); c.many(a.pSubmits, a.submitCount); c(a.fence); });
    }
    static void call(const auto& vk, vkQueueSubmit& a) { a.ret = vk.vkQueueSubmit(a.queue, a.submitCount, a.pSubmits, a.fence); }
};
struct vkQueueWaitIdle {
    static constexpr std::int32_t kNumber = 19;
    VkResult ret {};
    VkQueue queue {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.queue); });
    }
    static void call(const auto& vk, vkQueueWaitIdle& a) { a.ret = vk.vkQueueWaitIdle(a.queue); }
};
struct vkDeviceWaitIdle {
    static constexpr std::int32_t kNumber = 20;
    VkResult ret {};
    VkDevice device {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); });
    }
    static void call(const auto& vk, vkDeviceWaitIdle& a) { a.ret = vk.vkDeviceWaitIdle(a.device); }
};
struct vkAllocateMemory {
    static constexpr std::int32_t kNumber = 21;
    VkResult ret {};
    VkDevice device {};
    const VkMemoryAllocateInfo* pAllocateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDeviceMemory* pMemory {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pAllocateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pMemory); });
    }
    static void call(const auto& vk, vkAllocateMemory& a) { a.ret = vk.vkAllocateMemory(a.device, a.pAllocateInfo, a.pAllocator, a.pMemory); }
};
struct vkFreeMemory {
    static constexpr std::int32_t kNumber = 22;
    VkDevice device {};
    VkDeviceMemory memory {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.memory); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkFreeMemory& a) { vk.vkFreeMemory(a.device, a.memory, a.pAllocator); }
};
struct vkUnmapMemory {
    static constexpr std::int32_t kNumber = 24;
    VkDevice device {};
    VkDeviceMemory memory {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.memory); });
    }
    static void call(const auto& vk, vkUnmapMemory& a) { vk.vkUnmapMemory(a.device, a.memory); }
};
struct vkFlushMappedMemoryRanges {
    static constexpr std::int32_t kNumber = 25;
    VkResult ret {};
    VkDevice device {};
    uint32_t memoryRangeCount {};
    const VkMappedMemoryRange* pMemoryRanges {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.memoryRangeCount); c.many(a.pMemoryRanges, a.memoryRangeCount); });
    }
    static void call(const auto& vk, vkFlushMappedMemoryRanges& a) { a.ret = vk.vkFlushMappedMemoryRanges(a.device, a.memoryRangeCount, a.pMemoryRanges); }
};
struct vkInvalidateMappedMemoryRanges {
    static constexpr std::int32_t kNumber = 26;
    VkResult ret {};
    VkDevice device {};
    uint32_t memoryRangeCount {};
    const VkMappedMemoryRange* pMemoryRanges {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.memoryRangeCount); c.many(a.pMemoryRanges, a.memoryRangeCount); });
    }
    static void call(const auto& vk, vkInvalidateMappedMemoryRanges& a) { a.ret = vk.vkInvalidateMappedMemoryRanges(a.device, a.memoryRangeCount, a.pMemoryRanges); }
};
struct vkGetDeviceMemoryCommitment {
    static constexpr std::int32_t kNumber = 27;
    VkDevice device {};
    VkDeviceMemory memory {};
    VkDeviceSize* pCommittedMemoryInBytes {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.memory); });
        c.out([&] { c.one(a.pCommittedMemoryInBytes); });
    }
    static void call(const auto& vk, vkGetDeviceMemoryCommitment& a) { vk.vkGetDeviceMemoryCommitment(a.device, a.memory, a.pCommittedMemoryInBytes); }
};
struct vkGetBufferMemoryRequirements {
    static constexpr std::int32_t kNumber = 30;
    VkDevice device {};
    VkBuffer buffer {};
    VkMemoryRequirements* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.buffer); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    static void call(const auto& vk, vkGetBufferMemoryRequirements& a) { vk.vkGetBufferMemoryRequirements(a.device, a.buffer, a.pMemoryRequirements); }
};
struct vkBindBufferMemory {
    static constexpr std::int32_t kNumber = 28;
    VkResult ret {};
    VkDevice device {};
    VkBuffer buffer {};
    VkDeviceMemory memory {};
    VkDeviceSize memoryOffset {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.buffer, a.memory, a.memoryOffset); });
    }
    static void call(const auto& vk, vkBindBufferMemory& a) { a.ret = vk.vkBindBufferMemory(a.device, a.buffer, a.memory, a.memoryOffset); }
};
struct vkGetImageMemoryRequirements {
    static constexpr std::int32_t kNumber = 31;
    VkDevice device {};
    VkImage image {};
    VkMemoryRequirements* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    static void call(const auto& vk, vkGetImageMemoryRequirements& a) { vk.vkGetImageMemoryRequirements(a.device, a.image, a.pMemoryRequirements); }
};
struct vkBindImageMemory {
    static constexpr std::int32_t kNumber = 29;
    VkResult ret {};
    VkDevice device {};
    VkImage image {};
    VkDeviceMemory memory {};
    VkDeviceSize memoryOffset {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image, a.memory, a.memoryOffset); });
    }
    static void call(const auto& vk, vkBindImageMemory& a) { a.ret = vk.vkBindImageMemory(a.device, a.image, a.memory, a.memoryOffset); }
};
struct vkGetImageSparseMemoryRequirements {
    static constexpr std::int32_t kNumber = 32;
    VkDevice device {};
    VkImage image {};
    uint32_t* pSparseMemoryRequirementCount {};
    VkSparseImageMemoryRequirements* pSparseMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image); });
        c.both([&] { c.one(a.pSparseMemoryRequirementCount); });
        c.out([&] {
            c.maybe_many(a.pSparseMemoryRequirements, (a.pSparseMemoryRequirementCount ? *a.pSparseMemoryRequirementCount : 0));
        });
    }
    static void call(const auto& vk, vkGetImageSparseMemoryRequirements& a) { vk.vkGetImageSparseMemoryRequirements(a.device, a.image, a.pSparseMemoryRequirementCount, a.pSparseMemoryRequirements); }
};
struct vkGetPhysicalDeviceSparseImageFormatProperties {
    static constexpr std::int32_t kNumber = 33;
    VkPhysicalDevice physicalDevice {};
    VkFormat format {};
    VkImageType type {};
    VkSampleCountFlagBits samples {};
    VkImageUsageFlags usage {};
    VkImageTiling tiling {};
    uint32_t* pPropertyCount {};
    VkSparseImageFormatProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice, a.format, a.type, a.samples, a.usage, a.tiling); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceSparseImageFormatProperties& a) { vk.vkGetPhysicalDeviceSparseImageFormatProperties(a.physicalDevice, a.format, a.type, a.samples, a.usage, a.tiling, a.pPropertyCount, a.pProperties); }
};
struct vkQueueBindSparse {
    static constexpr std::int32_t kNumber = 34;
    VkResult ret {};
    VkQueue queue {};
    uint32_t bindInfoCount {};
    const VkBindSparseInfo* pBindInfo {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.queue); c.length(a.bindInfoCount); c.many(a.pBindInfo, a.bindInfoCount); c(a.fence); });
    }
    static void call(const auto& vk, vkQueueBindSparse& a) { a.ret = vk.vkQueueBindSparse(a.queue, a.bindInfoCount, a.pBindInfo, a.fence); }
};
struct vkCreateFence {
    static constexpr std::int32_t kNumber = 35;
    VkResult ret {};
    VkDevice device {};
    const VkFenceCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkFence* pFence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pFence); });
    }
    static void call(const auto& vk, vkCreateFence& a) { a.ret = vk.vkCreateFence(a.device, a.pCreateInfo, a.pAllocator, a.pFence); }
};
struct vkDestroyFence {
    static constexpr std::int32_t kNumber = 36;
    VkDevice device {};
    VkFence fence {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.fence); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyFence& a) { vk.vkDestroyFence(a.device, a.fence, a.pAllocator); }
};
struct vkResetFences {
    static constexpr std::int32_t kNumber = 37;
    VkResult ret {};
    VkDevice device {};
    uint32_t fenceCount {};
    const VkFence* pFences {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.fenceCount); c.many(a.pFences, a.fenceCount); });
    }
    static void call(const auto& vk, vkResetFences& a) { a.ret = vk.vkResetFences(a.device, a.fenceCount, a.pFences); }
};
struct vkGetFenceStatus {
    static constexpr std::int32_t kNumber = 38;
    VkResult ret {};
    VkDevice device {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.fence); });
    }
    static void call(const auto& vk, vkGetFenceStatus& a) { a.ret = vk.vkGetFenceStatus(a.device, a.fence); }
};
struct vkWaitForFences {
    static constexpr std::int32_t kNumber = 39;
    VkResult ret {};
    VkDevice device {};
    uint32_t fenceCount {};
    const VkFence* pFences {};
    VkBool32 waitAll {};
    uint64_t timeout {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.device);
            c.length(a.fenceCount);
            c.many(a.pFences, a.fenceCount);
            c(a.waitAll, a.timeout);
        });
    }
    static void call(const auto& vk, vkWaitForFences& a) { a.ret = vk.vkWaitForFences(a.device, a.fenceCount, a.pFences, a.waitAll, a.timeout); }
};
struct vkCreateSemaphore {
    static constexpr std::int32_t kNumber = 40;
    VkResult ret {};
    VkDevice device {};
    const VkSemaphoreCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkSemaphore* pSemaphore {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pSemaphore); });
    }
    static void call(const auto& vk, vkCreateSemaphore& a) { a.ret = vk.vkCreateSemaphore(a.device, a.pCreateInfo, a.pAllocator, a.pSemaphore); }
};
struct vkDestroySemaphore {
    static constexpr std::int32_t kNumber = 41;
    VkDevice device {};
    VkSemaphore semaphore {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.semaphore); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroySemaphore& a) { vk.vkDestroySemaphore(a.device, a.semaphore, a.pAllocator); }
};
struct vkCreateEvent {
    static constexpr std::int32_t kNumber = 42;
    VkResult ret {};
    VkDevice device {};
    const VkEventCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkEvent* pEvent {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pEvent); });
    }
    static void call(const auto& vk, vkCreateEvent& a) { a.ret = vk.vkCreateEvent(a.device, a.pCreateInfo, a.pAllocator, a.pEvent); }
};
struct vkDestroyEvent {
    static constexpr std::int32_t kNumber = 43;
    VkDevice device {};
    VkEvent event {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.event); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyEvent& a) { vk.vkDestroyEvent(a.device, a.event, a.pAllocator); }
};
struct vkGetEventStatus {
    static constexpr std::int32_t kNumber = 44;
    VkResult ret {};
    VkDevice device {};
    VkEvent event {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.event); });
    }
    static void call(const auto& vk, vkGetEventStatus& a) { a.ret = vk.vkGetEventStatus(a.device, a.event); }
};
struct vkSetEvent {
    static constexpr std::int32_t kNumber = 45;
    VkResult ret {};
    VkDevice device {};
    VkEvent event {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.event); });
    }
    static void call(const auto& vk, vkSetEvent& a) { a.ret = vk.vkSetEvent(a.device, a.event); }
};
struct vkResetEvent {
    static constexpr std::int32_t kNumber = 46;
    VkResult ret {};
    VkDevice device {};
    VkEvent event {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.event); });
    }
    static void call(const auto& vk, vkResetEvent& a) { a.ret = vk.vkResetEvent(a.device, a.event); }
};
struct vkCreateQueryPool {
    static constexpr std::int32_t kNumber = 47;
    VkResult ret {};
    VkDevice device {};
    const VkQueryPoolCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkQueryPool* pQueryPool {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pQueryPool); });
    }
    static void call(const auto& vk, vkCreateQueryPool& a) { a.ret = vk.vkCreateQueryPool(a.device, a.pCreateInfo, a.pAllocator, a.pQueryPool); }
};
struct vkDestroyQueryPool {
    static constexpr std::int32_t kNumber = 48;
    VkDevice device {};
    VkQueryPool queryPool {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.queryPool); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyQueryPool& a) { vk.vkDestroyQueryPool(a.device, a.queryPool, a.pAllocator); }
};
struct vkGetQueryPoolResults {
    static constexpr std::int32_t kNumber = 49;
    VkResult ret {};
    VkDevice device {};
    VkQueryPool queryPool {};
    uint32_t firstQuery {};
    uint32_t queryCount {};
    size_t dataSize {};
    void* pData {};
    VkDeviceSize stride {};
    VkQueryResultFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.queryPool, a.firstQuery, a.queryCount); c.length(a.dataSize); });
        c.out([&] { c.bytes(a.pData, a.dataSize); });
        c.in([&] { c(a.stride, a.flags); });
    }
    static void call(const auto& vk, vkGetQueryPoolResults& a) { a.ret = vk.vkGetQueryPoolResults(a.device, a.queryPool, a.firstQuery, a.queryCount, a.dataSize, a.pData, a.stride, a.flags); }
};
struct vkResetQueryPool {
    static constexpr std::int32_t kNumber = 171;
    VkDevice device {};
    VkQueryPool queryPool {};
    uint32_t firstQuery {};
    uint32_t queryCount {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.queryPool, a.firstQuery, a.queryCount); });
    }
    static void call(const auto& vk, vkResetQueryPool& a) { vk.vkResetQueryPool(a.device, a.queryPool, a.firstQuery, a.queryCount); }
};
struct vkCreateBuffer {
    static constexpr std::int32_t kNumber = 50;
    VkResult ret {};
    VkDevice device {};
    const VkBufferCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkBuffer* pBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pBuffer); });
    }
    static void call(const auto& vk, vkCreateBuffer& a) { a.ret = vk.vkCreateBuffer(a.device, a.pCreateInfo, a.pAllocator, a.pBuffer); }
};
struct vkDestroyBuffer {
    static constexpr std::int32_t kNumber = 51;
    VkDevice device {};
    VkBuffer buffer {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.buffer); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyBuffer& a) { vk.vkDestroyBuffer(a.device, a.buffer, a.pAllocator); }
};
struct vkCreateBufferView {
    static constexpr std::int32_t kNumber = 52;
    VkResult ret {};
    VkDevice device {};
    const VkBufferViewCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkBufferView* pView {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pView); });
    }
    static void call(const auto& vk, vkCreateBufferView& a) { a.ret = vk.vkCreateBufferView(a.device, a.pCreateInfo, a.pAllocator, a.pView); }
};
struct vkDestroyBufferView {
    static constexpr std::int32_t kNumber = 53;
    VkDevice device {};
    VkBufferView bufferView {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.bufferView); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyBufferView& a) { vk.vkDestroyBufferView(a.device, a.bufferView, a.pAllocator); }
};
struct vkCreateImage {
    static constexpr std::int32_t kNumber = 54;
    VkResult ret {};
    VkDevice device {};
    const VkImageCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkImage* pImage {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pImage); });
    }
    static void call(const auto& vk, vkCreateImage& a) { a.ret = vk.vkCreateImage(a.device, a.pCreateInfo, a.pAllocator, a.pImage); }
};
struct vkDestroyImage {
    static constexpr std::int32_t kNumber = 55;
    VkDevice device {};
    VkImage image {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyImage& a) { vk.vkDestroyImage(a.device, a.image, a.pAllocator); }
};
struct vkGetImageSubresourceLayout {
    static constexpr std::int32_t kNumber = 56;
    VkDevice device {};
    VkImage image {};
    const VkImageSubresource* pSubresource {};
    VkSubresourceLayout* pLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image); c.one(a.pSubresource); });
        c.out([&] { c.one(a.pLayout); });
    }
    static void call(const auto& vk, vkGetImageSubresourceLayout& a) { vk.vkGetImageSubresourceLayout(a.device, a.image, a.pSubresource, a.pLayout); }
};
struct vkCreateImageView {
    static constexpr std::int32_t kNumber = 57;
    VkResult ret {};
    VkDevice device {};
    const VkImageViewCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkImageView* pView {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pView); });
    }
    static void call(const auto& vk, vkCreateImageView& a) { a.ret = vk.vkCreateImageView(a.device, a.pCreateInfo, a.pAllocator, a.pView); }
};
struct vkDestroyImageView {
    static constexpr std::int32_t kNumber = 58;
    VkDevice device {};
    VkImageView imageView {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.imageView); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyImageView& a) { vk.vkDestroyImageView(a.device, a.imageView, a.pAllocator); }
};
struct vkCreateShaderModule {
    static constexpr std::int32_t kNumber = 59;
    VkResult ret {};
    VkDevice device {};
    const VkShaderModuleCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkShaderModule* pShaderModule {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pShaderModule); });
    }
    static void call(const auto& vk, vkCreateShaderModule& a) { a.ret = vk.vkCreateShaderModule(a.device, a.pCreateInfo, a.pAllocator, a.pShaderModule); }
};
struct vkDestroyShaderModule {
    static constexpr std::int32_t kNumber = 60;
    VkDevice device {};
    VkShaderModule shaderModule {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.shaderModule); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyShaderModule& a) { vk.vkDestroyShaderModule(a.device, a.shaderModule, a.pAllocator); }
};
struct vkCreatePipelineCache {
    static constexpr std::int32_t kNumber = 61;
    VkResult ret {};
    VkDevice device {};
    const VkPipelineCacheCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkPipelineCache* pPipelineCache {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pPipelineCache); });
    }
    static void call(const auto& vk, vkCreatePipelineCache& a) { a.ret = vk.vkCreatePipelineCache(a.device, a.pCreateInfo, a.pAllocator, a.pPipelineCache); }
};
struct vkDestroyPipelineCache {
    static constexpr std::int32_t kNumber = 62;
    VkDevice device {};
    VkPipelineCache pipelineCache {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.pipelineCache); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyPipelineCache& a) { vk.vkDestroyPipelineCache(a.device, a.pipelineCache, a.pAllocator); }
};
struct vkGetPipelineCacheData {
    static constexpr std::int32_t kNumber = 63;
    VkResult ret {};
    VkDevice device {};
    VkPipelineCache pipelineCache {};
    size_t* pDataSize {};
    void* pData {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.pipelineCache); });
        c.both([&] { c.one(a.pDataSize); });
        c.out([&] { c.maybe_bytes(a.pData, (a.pDataSize ? *a.pDataSize : 0)); });
    }
    static void call(const auto& vk, vkGetPipelineCacheData& a) { a.ret = vk.vkGetPipelineCacheData(a.device, a.pipelineCache, a.pDataSize, a.pData); }
};
struct vkMergePipelineCaches {
    static constexpr std::int32_t kNumber = 64;
    VkResult ret {};
    VkDevice device {};
    VkPipelineCache dstCache {};
    uint32_t srcCacheCount {};
    const VkPipelineCache* pSrcCaches {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.dstCache); c.length(a.srcCacheCount); c.many(a.pSrcCaches, a.srcCacheCount); });
    }
    static void call(const auto& vk, vkMergePipelineCaches& a) { a.ret = vk.vkMergePipelineCaches(a.device, a.dstCache, a.srcCacheCount, a.pSrcCaches); }
};
struct vkCreateGraphicsPipelines {
    static constexpr std::int32_t kNumber = 65;
    VkResult ret {};
    VkDevice device {};
    VkPipelineCache pipelineCache {};
    uint32_t createInfoCount {};
    const VkGraphicsPipelineCreateInfo* pCreateInfos {};
    const VkAllocationCallbacks* pAllocator {};
    VkPipeline* pPipelines {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.device, a.pipelineCache);
            c.length(a.createInfoCount);
            c.many(a.pCreateInfos, a.createInfoCount);
            c.never(a.pAllocator);
        });
        c.out([&] { c.many(a.pPipelines, a.createInfoCount); });
    }
    static void call(const auto& vk, vkCreateGraphicsPipelines& a) { a.ret = vk.vkCreateGraphicsPipelines(a.device, a.pipelineCache, a.createInfoCount, a.pCreateInfos, a.pAllocator, a.pPipelines); }
};
struct vkCreateComputePipelines {
    static constexpr std::int32_t kNumber = 66;
    VkResult ret {};
    VkDevice device {};
    VkPipelineCache pipelineCache {};
    uint32_t createInfoCount {};
    const VkComputePipelineCreateInfo* pCreateInfos {};
    const VkAllocationCallbacks* pAllocator {};
    VkPipeline* pPipelines {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.device, a.pipelineCache);
            c.length(a.createInfoCount);
            c.many(a.pCreateInfos, a.createInfoCount);
            c.never(a.pAllocator);
        });
        c.out([&] { c.many(a.pPipelines, a.createInfoCount); });
    }
    static void call(const auto& vk, vkCreateComputePipelines& a) { a.ret = vk.vkCreateComputePipelines(a.device, a.pipelineCache, a.createInfoCount, a.pCreateInfos, a.pAllocator, a.pPipelines); }
};
struct vkDestroyPipeline {
    static constexpr std::int32_t kNumber = 67;
    VkDevice device {};
    VkPipeline pipeline {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.pipeline); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyPipeline& a) { vk.vkDestroyPipeline(a.device, a.pipeline, a.pAllocator); }
};
struct vkCreatePipelineLayout {
    static constexpr std::int32_t kNumber = 68;
    VkResult ret {};
    VkDevice device {};
    const VkPipelineLayoutCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkPipelineLayout* pPipelineLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pPipelineLayout); });
    }
    static void call(const auto& vk, vkCreatePipelineLayout& a) { a.ret = vk.vkCreatePipelineLayout(a.device, a.pCreateInfo, a.pAllocator, a.pPipelineLayout); }
};
struct vkDestroyPipelineLayout {
    static constexpr std::int32_t kNumber = 69;
    VkDevice device {};
    VkPipelineLayout pipelineLayout {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.pipelineLayout); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyPipelineLayout& a) { vk.vkDestroyPipelineLayout(a.device, a.pipelineLayout, a.pAllocator); }
};
struct vkCreateSampler {
    static constexpr std::int32_t kNumber = 70;
    VkResult ret {};
    VkDevice device {};
    const VkSamplerCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkSampler* pSampler {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pSampler); });
    }
    static void call(const auto& vk, vkCreateSampler& a) { a.ret = vk.vkCreateSampler(a.device, a.pCreateInfo, a.pAllocator, a.pSampler); }
};
struct vkDestroySampler {
    static constexpr std::int32_t kNumber = 71;
    VkDevice device {};
    VkSampler sampler {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.sampler); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroySampler& a) { vk.vkDestroySampler(a.device, a.sampler, a.pAllocator); }
};
struct vkCreateDescriptorSetLayout {
    static constexpr std::int32_t kNumber = 72;
    VkResult ret {};
    VkDevice device {};
    const VkDescriptorSetLayoutCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDescriptorSetLayout* pSetLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pSetLayout); });
    }
    static void call(const auto& vk, vkCreateDescriptorSetLayout& a) { a.ret = vk.vkCreateDescriptorSetLayout(a.device, a.pCreateInfo, a.pAllocator, a.pSetLayout); }
};
struct vkDestroyDescriptorSetLayout {
    static constexpr std::int32_t kNumber = 73;
    VkDevice device {};
    VkDescriptorSetLayout descriptorSetLayout {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.descriptorSetLayout); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyDescriptorSetLayout& a) { vk.vkDestroyDescriptorSetLayout(a.device, a.descriptorSetLayout, a.pAllocator); }
};
struct vkCreateDescriptorPool {
    static constexpr std::int32_t kNumber = 74;
    VkResult ret {};
    VkDevice device {};
    const VkDescriptorPoolCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDescriptorPool* pDescriptorPool {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pDescriptorPool); });
    }
    static void call(const auto& vk, vkCreateDescriptorPool& a) { a.ret = vk.vkCreateDescriptorPool(a.device, a.pCreateInfo, a.pAllocator, a.pDescriptorPool); }
};
struct vkDestroyDescriptorPool {
    static constexpr std::int32_t kNumber = 75;
    VkDevice device {};
    VkDescriptorPool descriptorPool {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.descriptorPool); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyDescriptorPool& a) { vk.vkDestroyDescriptorPool(a.device, a.descriptorPool, a.pAllocator); }
};
struct vkResetDescriptorPool {
    static constexpr std::int32_t kNumber = 76;
    VkResult ret {};
    VkDevice device {};
    VkDescriptorPool descriptorPool {};
    VkDescriptorPoolResetFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.descriptorPool, a.flags); });
    }
    static void call(const auto& vk, vkResetDescriptorPool& a) { a.ret = vk.vkResetDescriptorPool(a.device, a.descriptorPool, a.flags); }
};
struct vkAllocateDescriptorSets {
    static constexpr std::int32_t kNumber = 77;
    VkResult ret {};
    VkDevice device {};
    const VkDescriptorSetAllocateInfo* pAllocateInfo {};
    VkDescriptorSet* pDescriptorSets {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pAllocateInfo); });
        c.out([&] { c.many(a.pDescriptorSets, (a.pAllocateInfo ? a.pAllocateInfo->descriptorSetCount : 0)); });
    }
    static void call(const auto& vk, vkAllocateDescriptorSets& a) { a.ret = vk.vkAllocateDescriptorSets(a.device, a.pAllocateInfo, a.pDescriptorSets); }
};
struct vkFreeDescriptorSets {
    static constexpr std::int32_t kNumber = 78;
    VkResult ret {};
    VkDevice device {};
    VkDescriptorPool descriptorPool {};
    uint32_t descriptorSetCount {};
    const VkDescriptorSet* pDescriptorSets {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.device, a.descriptorPool);
            c.length(a.descriptorSetCount);
            c.maybe_many(a.pDescriptorSets, a.descriptorSetCount);
        });
    }
    static void call(const auto& vk, vkFreeDescriptorSets& a) { a.ret = vk.vkFreeDescriptorSets(a.device, a.descriptorPool, a.descriptorSetCount, a.pDescriptorSets); }
};
struct vkUpdateDescriptorSets {
    static constexpr std::int32_t kNumber = 79;
    VkDevice device {};
    uint32_t descriptorWriteCount {};
    const VkWriteDescriptorSet* pDescriptorWrites {};
    uint32_t descriptorCopyCount {};
    const VkCopyDescriptorSet* pDescriptorCopies {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.device);
            c.length(a.descriptorWriteCount);
            c.many(a.pDescriptorWrites, a.descriptorWriteCount);
            c.length(a.descriptorCopyCount);
            c.many(a.pDescriptorCopies, a.descriptorCopyCount);
        });
    }
    static void call(const auto& vk, vkUpdateDescriptorSets& a) { vk.vkUpdateDescriptorSets(a.device, a.descriptorWriteCount, a.pDescriptorWrites, a.descriptorCopyCount, a.pDescriptorCopies); }
};
struct vkCreateFramebuffer {
    static constexpr std::int32_t kNumber = 80;
    VkResult ret {};
    VkDevice device {};
    const VkFramebufferCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkFramebuffer* pFramebuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pFramebuffer); });
    }
    static void call(const auto& vk, vkCreateFramebuffer& a) { a.ret = vk.vkCreateFramebuffer(a.device, a.pCreateInfo, a.pAllocator, a.pFramebuffer); }
};
struct vkDestroyFramebuffer {
    static constexpr std::int32_t kNumber = 81;
    VkDevice device {};
    VkFramebuffer framebuffer {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.framebuffer); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyFramebuffer& a) { vk.vkDestroyFramebuffer(a.device, a.framebuffer, a.pAllocator); }
};
struct vkCreateRenderPass {
    static constexpr std::int32_t kNumber = 82;
    VkResult ret {};
    VkDevice device {};
    const VkRenderPassCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkRenderPass* pRenderPass {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pRenderPass); });
    }
    static void call(const auto& vk, vkCreateRenderPass& a) { a.ret = vk.vkCreateRenderPass(a.device, a.pCreateInfo, a.pAllocator, a.pRenderPass); }
};
struct vkDestroyRenderPass {
    static constexpr std::int32_t kNumber = 83;
    VkDevice device {};
    VkRenderPass renderPass {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.renderPass); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyRenderPass& a) { vk.vkDestroyRenderPass(a.device, a.renderPass, a.pAllocator); }
};
struct vkGetRenderAreaGranularity {
    static constexpr std::int32_t kNumber = 84;
    VkDevice device {};
    VkRenderPass renderPass {};
    VkExtent2D* pGranularity {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.renderPass); });
        c.out([&] { c.one(a.pGranularity); });
    }
    static void call(const auto& vk, vkGetRenderAreaGranularity& a) { vk.vkGetRenderAreaGranularity(a.device, a.renderPass, a.pGranularity); }
};
struct vkGetRenderingAreaGranularity {
    static constexpr std::int32_t kNumber = 280;
    VkDevice device {};
    const VkRenderingAreaInfo* pRenderingAreaInfo {};
    VkExtent2D* pGranularity {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pRenderingAreaInfo); });
        c.out([&] { c.one(a.pGranularity); });
    }
    static void call(const auto& vk, vkGetRenderingAreaGranularity& a) { vk.vkGetRenderingAreaGranularity(a.device, a.pRenderingAreaInfo, a.pGranularity); }
};
struct vkCreateCommandPool {
    static constexpr std::int32_t kNumber = 85;
    VkResult ret {};
    VkDevice device {};
    const VkCommandPoolCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkCommandPool* pCommandPool {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pCommandPool); });
    }
    static void call(const auto& vk, vkCreateCommandPool& a) { a.ret = vk.vkCreateCommandPool(a.device, a.pCreateInfo, a.pAllocator, a.pCommandPool); }
};
struct vkDestroyCommandPool {
    static constexpr std::int32_t kNumber = 86;
    VkDevice device {};
    VkCommandPool commandPool {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.commandPool); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyCommandPool& a) { vk.vkDestroyCommandPool(a.device, a.commandPool, a.pAllocator); }
};
struct vkResetCommandPool {
    static constexpr std::int32_t kNumber = 87;
    VkResult ret {};
    VkDevice device {};
    VkCommandPool commandPool {};
    VkCommandPoolResetFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.commandPool, a.flags); });
    }
    static void call(const auto& vk, vkResetCommandPool& a) { a.ret = vk.vkResetCommandPool(a.device, a.commandPool, a.flags); }
};
struct vkAllocateCommandBuffers {
    static constexpr std::int32_t kNumber = 88;
    VkResult ret {};
    VkDevice device {};
    const VkCommandBufferAllocateInfo* pAllocateInfo {};
    VkCommandBuffer* pCommandBuffers {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pAllocateInfo); });
        c.out([&] { c.many(a.pCommandBuffers, (a.pAllocateInfo ? a.pAllocateInfo->commandBufferCount : 0)); });
    }
    static void call(const auto& vk, vkAllocateCommandBuffers& a) { a.ret = vk.vkAllocateCommandBuffers(a.device, a.pAllocateInfo, a.pCommandBuffers); }
};
struct vkFreeCommandBuffers {
    static constexpr std::int32_t kNumber = 89;
    VkDevice device {};
    VkCommandPool commandPool {};
    uint32_t commandBufferCount {};
    const VkCommandBuffer* pCommandBuffers {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.device, a.commandPool);
            c.length(a.commandBufferCount);
            c.maybe_many(a.pCommandBuffers, a.commandBufferCount);
        });
    }
    static void call(const auto& vk, vkFreeCommandBuffers& a) { vk.vkFreeCommandBuffers(a.device, a.commandPool, a.commandBufferCount, a.pCommandBuffers); }
};
struct vkBeginCommandBuffer {
    static constexpr std::int32_t kNumber = 90;
    VkResult ret {};
    VkCommandBuffer commandBuffer {};
    const VkCommandBufferBeginInfo* pBeginInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pBeginInfo); });
    }
    static void call(const auto& vk, vkBeginCommandBuffer& a) { a.ret = vk.vkBeginCommandBuffer(a.commandBuffer, a.pBeginInfo); }
};
struct vkEndCommandBuffer {
    static constexpr std::int32_t kNumber = 91;
    VkResult ret {};
    VkCommandBuffer commandBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); });
    }
    static void call(const auto& vk, vkEndCommandBuffer& a) { a.ret = vk.vkEndCommandBuffer(a.commandBuffer); }
};
struct vkResetCommandBuffer {
    static constexpr std::int32_t kNumber = 92;
    VkResult ret {};
    VkCommandBuffer commandBuffer {};
    VkCommandBufferResetFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.flags); });
    }
    static void call(const auto& vk, vkResetCommandBuffer& a) { a.ret = vk.vkResetCommandBuffer(a.commandBuffer, a.flags); }
};
struct vkCmdBindPipeline {
    static constexpr std::int32_t kNumber = 93;
    VkCommandBuffer commandBuffer {};
    VkPipelineBindPoint pipelineBindPoint {};
    VkPipeline pipeline {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.pipelineBindPoint, a.pipeline); });
    }
    static void call(const auto& vk, vkCmdBindPipeline& a) { vk.vkCmdBindPipeline(a.commandBuffer, a.pipelineBindPoint, a.pipeline); }
};
struct vkCmdSetAttachmentFeedbackLoopEnableEXT {
    static constexpr std::int32_t kNumber = 329;
    VkCommandBuffer commandBuffer {};
    VkImageAspectFlags aspectMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.aspectMask); });
    }
    static void call(const auto& vk, vkCmdSetAttachmentFeedbackLoopEnableEXT& a) { vk.vkCmdSetAttachmentFeedbackLoopEnableEXT(a.commandBuffer, a.aspectMask); }
};
struct vkCmdSetViewport {
    static constexpr std::int32_t kNumber = 94;
    VkCommandBuffer commandBuffer {};
    uint32_t firstViewport {};
    uint32_t viewportCount {};
    const VkViewport* pViewports {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstViewport);
            c.length(a.viewportCount);
            c.many(a.pViewports, a.viewportCount);
        });
    }
    static void call(const auto& vk, vkCmdSetViewport& a) { vk.vkCmdSetViewport(a.commandBuffer, a.firstViewport, a.viewportCount, a.pViewports); }
};
struct vkCmdSetScissor {
    static constexpr std::int32_t kNumber = 95;
    VkCommandBuffer commandBuffer {};
    uint32_t firstScissor {};
    uint32_t scissorCount {};
    const VkRect2D* pScissors {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstScissor);
            c.length(a.scissorCount);
            c.many(a.pScissors, a.scissorCount);
        });
    }
    static void call(const auto& vk, vkCmdSetScissor& a) { vk.vkCmdSetScissor(a.commandBuffer, a.firstScissor, a.scissorCount, a.pScissors); }
};
struct vkCmdSetLineWidth {
    static constexpr std::int32_t kNumber = 96;
    VkCommandBuffer commandBuffer {};
    float lineWidth {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.lineWidth); });
    }
    static void call(const auto& vk, vkCmdSetLineWidth& a) { vk.vkCmdSetLineWidth(a.commandBuffer, a.lineWidth); }
};
struct vkCmdSetDepthBias {
    static constexpr std::int32_t kNumber = 97;
    VkCommandBuffer commandBuffer {};
    float depthBiasConstantFactor {};
    float depthBiasClamp {};
    float depthBiasSlopeFactor {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthBiasConstantFactor, a.depthBiasClamp, a.depthBiasSlopeFactor); });
    }
    static void call(const auto& vk, vkCmdSetDepthBias& a) { vk.vkCmdSetDepthBias(a.commandBuffer, a.depthBiasConstantFactor, a.depthBiasClamp, a.depthBiasSlopeFactor); }
};
struct vkCmdSetBlendConstants {
    static constexpr std::int32_t kNumber = 98;
    VkCommandBuffer commandBuffer {};
    const float* blendConstants {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.many(a.blendConstants, 4); });
    }
    static void call(const auto& vk, vkCmdSetBlendConstants& a) { vk.vkCmdSetBlendConstants(a.commandBuffer, a.blendConstants); }
};
struct vkCmdSetDepthBounds {
    static constexpr std::int32_t kNumber = 99;
    VkCommandBuffer commandBuffer {};
    float minDepthBounds {};
    float maxDepthBounds {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.minDepthBounds, a.maxDepthBounds); });
    }
    static void call(const auto& vk, vkCmdSetDepthBounds& a) { vk.vkCmdSetDepthBounds(a.commandBuffer, a.minDepthBounds, a.maxDepthBounds); }
};
struct vkCmdSetStencilCompareMask {
    static constexpr std::int32_t kNumber = 100;
    VkCommandBuffer commandBuffer {};
    VkStencilFaceFlags faceMask {};
    uint32_t compareMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.faceMask, a.compareMask); });
    }
    static void call(const auto& vk, vkCmdSetStencilCompareMask& a) { vk.vkCmdSetStencilCompareMask(a.commandBuffer, a.faceMask, a.compareMask); }
};
struct vkCmdSetStencilWriteMask {
    static constexpr std::int32_t kNumber = 101;
    VkCommandBuffer commandBuffer {};
    VkStencilFaceFlags faceMask {};
    uint32_t writeMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.faceMask, a.writeMask); });
    }
    static void call(const auto& vk, vkCmdSetStencilWriteMask& a) { vk.vkCmdSetStencilWriteMask(a.commandBuffer, a.faceMask, a.writeMask); }
};
struct vkCmdSetStencilReference {
    static constexpr std::int32_t kNumber = 102;
    VkCommandBuffer commandBuffer {};
    VkStencilFaceFlags faceMask {};
    uint32_t reference {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.faceMask, a.reference); });
    }
    static void call(const auto& vk, vkCmdSetStencilReference& a) { vk.vkCmdSetStencilReference(a.commandBuffer, a.faceMask, a.reference); }
};
struct vkCmdBindDescriptorSets {
    static constexpr std::int32_t kNumber = 103;
    VkCommandBuffer commandBuffer {};
    VkPipelineBindPoint pipelineBindPoint {};
    VkPipelineLayout layout {};
    uint32_t firstSet {};
    uint32_t descriptorSetCount {};
    const VkDescriptorSet* pDescriptorSets {};
    uint32_t dynamicOffsetCount {};
    const uint32_t* pDynamicOffsets {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.pipelineBindPoint, a.layout, a.firstSet);
            c.length(a.descriptorSetCount);
            c.many(a.pDescriptorSets, a.descriptorSetCount);
            c.length(a.dynamicOffsetCount);
            c.many(a.pDynamicOffsets, a.dynamicOffsetCount);
        });
    }
    static void call(const auto& vk, vkCmdBindDescriptorSets& a) { vk.vkCmdBindDescriptorSets(a.commandBuffer, a.pipelineBindPoint, a.layout, a.firstSet, a.descriptorSetCount, a.pDescriptorSets, a.dynamicOffsetCount, a.pDynamicOffsets); }
};
struct vkCmdBindIndexBuffer {
    static constexpr std::int32_t kNumber = 104;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    VkIndexType indexType {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.indexType); });
    }
    static void call(const auto& vk, vkCmdBindIndexBuffer& a) { vk.vkCmdBindIndexBuffer(a.commandBuffer, a.buffer, a.offset, a.indexType); }
};
struct vkCmdBindVertexBuffers {
    static constexpr std::int32_t kNumber = 105;
    VkCommandBuffer commandBuffer {};
    uint32_t firstBinding {};
    uint32_t bindingCount {};
    const VkBuffer* pBuffers {};
    const VkDeviceSize* pOffsets {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstBinding);
            c.length(a.bindingCount);
            c.many(a.pBuffers, a.bindingCount);
            c.many(a.pOffsets, a.bindingCount);
        });
    }
    static void call(const auto& vk, vkCmdBindVertexBuffers& a) { vk.vkCmdBindVertexBuffers(a.commandBuffer, a.firstBinding, a.bindingCount, a.pBuffers, a.pOffsets); }
};
struct vkCmdDraw {
    static constexpr std::int32_t kNumber = 106;
    VkCommandBuffer commandBuffer {};
    uint32_t vertexCount {};
    uint32_t instanceCount {};
    uint32_t firstVertex {};
    uint32_t firstInstance {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.vertexCount, a.instanceCount, a.firstVertex, a.firstInstance); });
    }
    static void call(const auto& vk, vkCmdDraw& a) { vk.vkCmdDraw(a.commandBuffer, a.vertexCount, a.instanceCount, a.firstVertex, a.firstInstance); }
};
struct vkCmdDrawIndexed {
    static constexpr std::int32_t kNumber = 107;
    VkCommandBuffer commandBuffer {};
    uint32_t indexCount {};
    uint32_t instanceCount {};
    uint32_t firstIndex {};
    int32_t vertexOffset {};
    uint32_t firstInstance {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.indexCount, a.instanceCount, a.firstIndex, a.vertexOffset, a.firstInstance);
        });
    }
    static void call(const auto& vk, vkCmdDrawIndexed& a) { vk.vkCmdDrawIndexed(a.commandBuffer, a.indexCount, a.instanceCount, a.firstIndex, a.vertexOffset, a.firstInstance); }
};
struct vkCmdDrawIndirect {
    static constexpr std::int32_t kNumber = 108;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    uint32_t drawCount {};
    uint32_t stride {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride); });
    }
    static void call(const auto& vk, vkCmdDrawIndirect& a) { vk.vkCmdDrawIndirect(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride); }
};
struct vkCmdDrawIndexedIndirect {
    static constexpr std::int32_t kNumber = 109;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    uint32_t drawCount {};
    uint32_t stride {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride); });
    }
    static void call(const auto& vk, vkCmdDrawIndexedIndirect& a) { vk.vkCmdDrawIndexedIndirect(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride); }
};
struct vkCmdDispatch {
    static constexpr std::int32_t kNumber = 110;
    VkCommandBuffer commandBuffer {};
    uint32_t groupCountX {};
    uint32_t groupCountY {};
    uint32_t groupCountZ {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.groupCountX, a.groupCountY, a.groupCountZ); });
    }
    static void call(const auto& vk, vkCmdDispatch& a) { vk.vkCmdDispatch(a.commandBuffer, a.groupCountX, a.groupCountY, a.groupCountZ); }
};
struct vkCmdDispatchIndirect {
    static constexpr std::int32_t kNumber = 111;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset); });
    }
    static void call(const auto& vk, vkCmdDispatchIndirect& a) { vk.vkCmdDispatchIndirect(a.commandBuffer, a.buffer, a.offset); }
};
struct vkCmdCopyBuffer {
    static constexpr std::int32_t kNumber = 112;
    VkCommandBuffer commandBuffer {};
    VkBuffer srcBuffer {};
    VkBuffer dstBuffer {};
    uint32_t regionCount {};
    const VkBufferCopy* pRegions {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.srcBuffer, a.dstBuffer);
            c.length(a.regionCount);
            c.many(a.pRegions, a.regionCount);
        });
    }
    static void call(const auto& vk, vkCmdCopyBuffer& a) { vk.vkCmdCopyBuffer(a.commandBuffer, a.srcBuffer, a.dstBuffer, a.regionCount, a.pRegions); }
};
struct vkCmdCopyImage {
    static constexpr std::int32_t kNumber = 113;
    VkCommandBuffer commandBuffer {};
    VkImage srcImage {};
    VkImageLayout srcImageLayout {};
    VkImage dstImage {};
    VkImageLayout dstImageLayout {};
    uint32_t regionCount {};
    const VkImageCopy* pRegions {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstImage, a.dstImageLayout);
            c.length(a.regionCount);
            c.many(a.pRegions, a.regionCount);
        });
    }
    static void call(const auto& vk, vkCmdCopyImage& a) { vk.vkCmdCopyImage(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstImage, a.dstImageLayout, a.regionCount, a.pRegions); }
};
struct vkCmdBlitImage {
    static constexpr std::int32_t kNumber = 114;
    VkCommandBuffer commandBuffer {};
    VkImage srcImage {};
    VkImageLayout srcImageLayout {};
    VkImage dstImage {};
    VkImageLayout dstImageLayout {};
    uint32_t regionCount {};
    const VkImageBlit* pRegions {};
    VkFilter filter {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstImage, a.dstImageLayout);
            c.length(a.regionCount);
            c.many(a.pRegions, a.regionCount);
            c(a.filter);
        });
    }
    static void call(const auto& vk, vkCmdBlitImage& a) { vk.vkCmdBlitImage(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstImage, a.dstImageLayout, a.regionCount, a.pRegions, a.filter); }
};
struct vkCmdCopyBufferToImage {
    static constexpr std::int32_t kNumber = 115;
    VkCommandBuffer commandBuffer {};
    VkBuffer srcBuffer {};
    VkImage dstImage {};
    VkImageLayout dstImageLayout {};
    uint32_t regionCount {};
    const VkBufferImageCopy* pRegions {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.srcBuffer, a.dstImage, a.dstImageLayout);
            c.length(a.regionCount);
            c.many(a.pRegions, a.regionCount);
        });
    }
    static void call(const auto& vk, vkCmdCopyBufferToImage& a) { vk.vkCmdCopyBufferToImage(a.commandBuffer, a.srcBuffer, a.dstImage, a.dstImageLayout, a.regionCount, a.pRegions); }
};
struct vkCmdCopyImageToBuffer {
    static constexpr std::int32_t kNumber = 116;
    VkCommandBuffer commandBuffer {};
    VkImage srcImage {};
    VkImageLayout srcImageLayout {};
    VkBuffer dstBuffer {};
    uint32_t regionCount {};
    const VkBufferImageCopy* pRegions {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstBuffer);
            c.length(a.regionCount);
            c.many(a.pRegions, a.regionCount);
        });
    }
    static void call(const auto& vk, vkCmdCopyImageToBuffer& a) { vk.vkCmdCopyImageToBuffer(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstBuffer, a.regionCount, a.pRegions); }
};
struct vkCmdUpdateBuffer {
    static constexpr std::int32_t kNumber = 117;
    VkCommandBuffer commandBuffer {};
    VkBuffer dstBuffer {};
    VkDeviceSize dstOffset {};
    VkDeviceSize dataSize {};
    const void* pData {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.dstBuffer, a.dstOffset);
            c.length(a.dataSize);
            c.bytes(a.pData, a.dataSize);
        });
    }
    static void call(const auto& vk, vkCmdUpdateBuffer& a) { vk.vkCmdUpdateBuffer(a.commandBuffer, a.dstBuffer, a.dstOffset, a.dataSize, a.pData); }
};
struct vkCmdFillBuffer {
    static constexpr std::int32_t kNumber = 118;
    VkCommandBuffer commandBuffer {};
    VkBuffer dstBuffer {};
    VkDeviceSize dstOffset {};
    VkDeviceSize size {};
    uint32_t data {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.dstBuffer, a.dstOffset, a.size, a.data); });
    }
    static void call(const auto& vk, vkCmdFillBuffer& a) { vk.vkCmdFillBuffer(a.commandBuffer, a.dstBuffer, a.dstOffset, a.size, a.data); }
};
struct vkCmdClearColorImage {
    static constexpr std::int32_t kNumber = 119;
    VkCommandBuffer commandBuffer {};
    VkImage image {};
    VkImageLayout imageLayout {};
    const VkClearColorValue* pColor {};
    uint32_t rangeCount {};
    const VkImageSubresourceRange* pRanges {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.image, a.imageLayout);
            c.maybe_one(a.pColor);
            c.length(a.rangeCount);
            c.many(a.pRanges, a.rangeCount);
        });
    }
    static void call(const auto& vk, vkCmdClearColorImage& a) { vk.vkCmdClearColorImage(a.commandBuffer, a.image, a.imageLayout, a.pColor, a.rangeCount, a.pRanges); }
};
struct vkCmdClearDepthStencilImage {
    static constexpr std::int32_t kNumber = 120;
    VkCommandBuffer commandBuffer {};
    VkImage image {};
    VkImageLayout imageLayout {};
    const VkClearDepthStencilValue* pDepthStencil {};
    uint32_t rangeCount {};
    const VkImageSubresourceRange* pRanges {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.image, a.imageLayout);
            c.one(a.pDepthStencil);
            c.length(a.rangeCount);
            c.many(a.pRanges, a.rangeCount);
        });
    }
    static void call(const auto& vk, vkCmdClearDepthStencilImage& a) { vk.vkCmdClearDepthStencilImage(a.commandBuffer, a.image, a.imageLayout, a.pDepthStencil, a.rangeCount, a.pRanges); }
};
struct vkCmdClearAttachments {
    static constexpr std::int32_t kNumber = 121;
    VkCommandBuffer commandBuffer {};
    uint32_t attachmentCount {};
    const VkClearAttachment* pAttachments {};
    uint32_t rectCount {};
    const VkClearRect* pRects {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer);
            c.length(a.attachmentCount);
            c.many(a.pAttachments, a.attachmentCount);
            c.length(a.rectCount);
            c.many(a.pRects, a.rectCount);
        });
    }
    static void call(const auto& vk, vkCmdClearAttachments& a) { vk.vkCmdClearAttachments(a.commandBuffer, a.attachmentCount, a.pAttachments, a.rectCount, a.pRects); }
};
struct vkCmdResolveImage {
    static constexpr std::int32_t kNumber = 122;
    VkCommandBuffer commandBuffer {};
    VkImage srcImage {};
    VkImageLayout srcImageLayout {};
    VkImage dstImage {};
    VkImageLayout dstImageLayout {};
    uint32_t regionCount {};
    const VkImageResolve* pRegions {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstImage, a.dstImageLayout);
            c.length(a.regionCount);
            c.many(a.pRegions, a.regionCount);
        });
    }
    static void call(const auto& vk, vkCmdResolveImage& a) { vk.vkCmdResolveImage(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstImage, a.dstImageLayout, a.regionCount, a.pRegions); }
};
struct vkCmdSetEvent {
    static constexpr std::int32_t kNumber = 123;
    VkCommandBuffer commandBuffer {};
    VkEvent event {};
    VkPipelineStageFlags stageMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.event, a.stageMask); });
    }
    static void call(const auto& vk, vkCmdSetEvent& a) { vk.vkCmdSetEvent(a.commandBuffer, a.event, a.stageMask); }
};
struct vkCmdResetEvent {
    static constexpr std::int32_t kNumber = 124;
    VkCommandBuffer commandBuffer {};
    VkEvent event {};
    VkPipelineStageFlags stageMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.event, a.stageMask); });
    }
    static void call(const auto& vk, vkCmdResetEvent& a) { vk.vkCmdResetEvent(a.commandBuffer, a.event, a.stageMask); }
};
struct vkCmdWaitEvents {
    static constexpr std::int32_t kNumber = 125;
    VkCommandBuffer commandBuffer {};
    uint32_t eventCount {};
    const VkEvent* pEvents {};
    VkPipelineStageFlags srcStageMask {};
    VkPipelineStageFlags dstStageMask {};
    uint32_t memoryBarrierCount {};
    const VkMemoryBarrier* pMemoryBarriers {};
    uint32_t bufferMemoryBarrierCount {};
    const VkBufferMemoryBarrier* pBufferMemoryBarriers {};
    uint32_t imageMemoryBarrierCount {};
    const VkImageMemoryBarrier* pImageMemoryBarriers {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer);
            c.length(a.eventCount);
            c.many(a.pEvents, a.eventCount);
            c(a.srcStageMask, a.dstStageMask);
            c.length(a.memoryBarrierCount);
            c.many(a.pMemoryBarriers, a.memoryBarrierCount);
            c.length(a.bufferMemoryBarrierCount);
            c.many(a.pBufferMemoryBarriers, a.bufferMemoryBarrierCount);
            c.length(a.imageMemoryBarrierCount);
            c.many(a.pImageMemoryBarriers, a.imageMemoryBarrierCount);
        });
    }
    static void call(const auto& vk, vkCmdWaitEvents& a) { vk.vkCmdWaitEvents(a.commandBuffer, a.eventCount, a.pEvents, a.srcStageMask, a.dstStageMask, a.memoryBarrierCount, a.pMemoryBarriers, a.bufferMemoryBarrierCount, a.pBufferMemoryBarriers, a.imageMemoryBarrierCount, a.pImageMemoryBarriers); }
};
struct vkCmdPipelineBarrier {
    static constexpr std::int32_t kNumber = 126;
    VkCommandBuffer commandBuffer {};
    VkPipelineStageFlags srcStageMask {};
    VkPipelineStageFlags dstStageMask {};
    VkDependencyFlags dependencyFlags {};
    uint32_t memoryBarrierCount {};
    const VkMemoryBarrier* pMemoryBarriers {};
    uint32_t bufferMemoryBarrierCount {};
    const VkBufferMemoryBarrier* pBufferMemoryBarriers {};
    uint32_t imageMemoryBarrierCount {};
    const VkImageMemoryBarrier* pImageMemoryBarriers {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.srcStageMask, a.dstStageMask, a.dependencyFlags);
            c.length(a.memoryBarrierCount);
            c.many(a.pMemoryBarriers, a.memoryBarrierCount);
            c.length(a.bufferMemoryBarrierCount);
            c.many(a.pBufferMemoryBarriers, a.bufferMemoryBarrierCount);
            c.length(a.imageMemoryBarrierCount);
            c.many(a.pImageMemoryBarriers, a.imageMemoryBarrierCount);
        });
    }
    static void call(const auto& vk, vkCmdPipelineBarrier& a) { vk.vkCmdPipelineBarrier(a.commandBuffer, a.srcStageMask, a.dstStageMask, a.dependencyFlags, a.memoryBarrierCount, a.pMemoryBarriers, a.bufferMemoryBarrierCount, a.pBufferMemoryBarriers, a.imageMemoryBarrierCount, a.pImageMemoryBarriers); }
};
struct vkCmdBeginQuery {
    static constexpr std::int32_t kNumber = 127;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t query {};
    VkQueryControlFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.query, a.flags); });
    }
    static void call(const auto& vk, vkCmdBeginQuery& a) { vk.vkCmdBeginQuery(a.commandBuffer, a.queryPool, a.query, a.flags); }
};
struct vkCmdEndQuery {
    static constexpr std::int32_t kNumber = 128;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t query {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.query); });
    }
    static void call(const auto& vk, vkCmdEndQuery& a) { vk.vkCmdEndQuery(a.commandBuffer, a.queryPool, a.query); }
};
struct vkCmdBeginConditionalRenderingEXT {
    static constexpr std::int32_t kNumber = 240;
    VkCommandBuffer commandBuffer {};
    const VkConditionalRenderingBeginInfoEXT* pConditionalRenderingBegin {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pConditionalRenderingBegin); });
    }
    static void call(const auto& vk, vkCmdBeginConditionalRenderingEXT& a) { vk.vkCmdBeginConditionalRenderingEXT(a.commandBuffer, a.pConditionalRenderingBegin); }
};
struct vkCmdEndConditionalRenderingEXT {
    static constexpr std::int32_t kNumber = 241;
    VkCommandBuffer commandBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); });
    }
    static void call(const auto& vk, vkCmdEndConditionalRenderingEXT& a) { vk.vkCmdEndConditionalRenderingEXT(a.commandBuffer); }
};
struct vkCmdResetQueryPool {
    static constexpr std::int32_t kNumber = 129;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t firstQuery {};
    uint32_t queryCount {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.firstQuery, a.queryCount); });
    }
    static void call(const auto& vk, vkCmdResetQueryPool& a) { vk.vkCmdResetQueryPool(a.commandBuffer, a.queryPool, a.firstQuery, a.queryCount); }
};
struct vkCmdWriteTimestamp {
    static constexpr std::int32_t kNumber = 130;
    VkCommandBuffer commandBuffer {};
    VkPipelineStageFlagBits pipelineStage {};
    VkQueryPool queryPool {};
    uint32_t query {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.pipelineStage, a.queryPool, a.query); });
    }
    static void call(const auto& vk, vkCmdWriteTimestamp& a) { vk.vkCmdWriteTimestamp(a.commandBuffer, a.pipelineStage, a.queryPool, a.query); }
};
struct vkCmdCopyQueryPoolResults {
    static constexpr std::int32_t kNumber = 131;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t firstQuery {};
    uint32_t queryCount {};
    VkBuffer dstBuffer {};
    VkDeviceSize dstOffset {};
    VkDeviceSize stride {};
    VkQueryResultFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.queryPool, a.firstQuery, a.queryCount, a.dstBuffer, a.dstOffset, a.stride, a.flags);
        });
    }
    static void call(const auto& vk, vkCmdCopyQueryPoolResults& a) { vk.vkCmdCopyQueryPoolResults(a.commandBuffer, a.queryPool, a.firstQuery, a.queryCount, a.dstBuffer, a.dstOffset, a.stride, a.flags); }
};
struct vkCmdPushConstants {
    static constexpr std::int32_t kNumber = 132;
    VkCommandBuffer commandBuffer {};
    VkPipelineLayout layout {};
    VkShaderStageFlags stageFlags {};
    uint32_t offset {};
    uint32_t size {};
    const void* pValues {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.layout, a.stageFlags, a.offset);
            c.length(a.size);
            c.bytes(a.pValues, a.size);
        });
    }
    static void call(const auto& vk, vkCmdPushConstants& a) { vk.vkCmdPushConstants(a.commandBuffer, a.layout, a.stageFlags, a.offset, a.size, a.pValues); }
};
struct vkCmdBeginRenderPass {
    static constexpr std::int32_t kNumber = 133;
    VkCommandBuffer commandBuffer {};
    const VkRenderPassBeginInfo* pRenderPassBegin {};
    VkSubpassContents contents {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pRenderPassBegin); c(a.contents); });
    }
    static void call(const auto& vk, vkCmdBeginRenderPass& a) { vk.vkCmdBeginRenderPass(a.commandBuffer, a.pRenderPassBegin, a.contents); }
};
struct vkCmdNextSubpass {
    static constexpr std::int32_t kNumber = 134;
    VkCommandBuffer commandBuffer {};
    VkSubpassContents contents {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.contents); });
    }
    static void call(const auto& vk, vkCmdNextSubpass& a) { vk.vkCmdNextSubpass(a.commandBuffer, a.contents); }
};
struct vkCmdEndRenderPass {
    static constexpr std::int32_t kNumber = 135;
    VkCommandBuffer commandBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); });
    }
    static void call(const auto& vk, vkCmdEndRenderPass& a) { vk.vkCmdEndRenderPass(a.commandBuffer); }
};
struct vkCmdExecuteCommands {
    static constexpr std::int32_t kNumber = 136;
    VkCommandBuffer commandBuffer {};
    uint32_t commandBufferCount {};
    const VkCommandBuffer* pCommandBuffers {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer);
            c.length(a.commandBufferCount);
            c.many(a.pCommandBuffers, a.commandBufferCount);
        });
    }
    static void call(const auto& vk, vkCmdExecuteCommands& a) { vk.vkCmdExecuteCommands(a.commandBuffer, a.commandBufferCount, a.pCommandBuffers); }
};
struct vkGetPhysicalDeviceFeatures2 {
    static constexpr std::int32_t kNumber = 147;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceFeatures2* pFeatures {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pFeatures); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceFeatures2& a) { vk.vkGetPhysicalDeviceFeatures2(a.physicalDevice, a.pFeatures); }
};
struct vkGetPhysicalDeviceProperties2 {
    static constexpr std::int32_t kNumber = 148;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceProperties2* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceProperties2& a) { vk.vkGetPhysicalDeviceProperties2(a.physicalDevice, a.pProperties); }
};
struct vkGetPhysicalDeviceFormatProperties2 {
    static constexpr std::int32_t kNumber = 149;
    VkPhysicalDevice physicalDevice {};
    VkFormat format {};
    VkFormatProperties2* pFormatProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice, a.format); });
        c.out([&] { c.one(a.pFormatProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceFormatProperties2& a) { vk.vkGetPhysicalDeviceFormatProperties2(a.physicalDevice, a.format, a.pFormatProperties); }
};
struct vkGetPhysicalDeviceImageFormatProperties2 {
    static constexpr std::int32_t kNumber = 150;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceImageFormatInfo2* pImageFormatInfo {};
    VkImageFormatProperties2* pImageFormatProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pImageFormatInfo); });
        c.out([&] { c.one(a.pImageFormatProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceImageFormatProperties2& a) { a.ret = vk.vkGetPhysicalDeviceImageFormatProperties2(a.physicalDevice, a.pImageFormatInfo, a.pImageFormatProperties); }
};
struct vkGetPhysicalDeviceQueueFamilyProperties2 {
    static constexpr std::int32_t kNumber = 151;
    VkPhysicalDevice physicalDevice {};
    uint32_t* pQueueFamilyPropertyCount {};
    VkQueueFamilyProperties2* pQueueFamilyProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pQueueFamilyPropertyCount); });
        c.out([&] {
            c.maybe_many(a.pQueueFamilyProperties, (a.pQueueFamilyPropertyCount ? *a.pQueueFamilyPropertyCount : 0));
        });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceQueueFamilyProperties2& a) { vk.vkGetPhysicalDeviceQueueFamilyProperties2(a.physicalDevice, a.pQueueFamilyPropertyCount, a.pQueueFamilyProperties); }
};
struct vkGetPhysicalDeviceMemoryProperties2 {
    static constexpr std::int32_t kNumber = 152;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceMemoryProperties2* pMemoryProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pMemoryProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceMemoryProperties2& a) { vk.vkGetPhysicalDeviceMemoryProperties2(a.physicalDevice, a.pMemoryProperties); }
};
struct vkGetPhysicalDeviceSparseImageFormatProperties2 {
    static constexpr std::int32_t kNumber = 153;
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceSparseImageFormatInfo2* pFormatInfo {};
    uint32_t* pPropertyCount {};
    VkSparseImageFormatProperties2* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pFormatInfo); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceSparseImageFormatProperties2& a) { vk.vkGetPhysicalDeviceSparseImageFormatProperties2(a.physicalDevice, a.pFormatInfo, a.pPropertyCount, a.pProperties); }
};
struct vkCmdPushDescriptorSet {
    static constexpr std::int32_t kNumber = 249;
    VkCommandBuffer commandBuffer {};
    VkPipelineBindPoint pipelineBindPoint {};
    VkPipelineLayout layout {};
    uint32_t set {};
    uint32_t descriptorWriteCount {};
    const VkWriteDescriptorSet* pDescriptorWrites {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.pipelineBindPoint, a.layout, a.set);
            c.length(a.descriptorWriteCount);
            c.many(a.pDescriptorWrites, a.descriptorWriteCount);
        });
    }
    static void call(const auto& vk, vkCmdPushDescriptorSet& a) { vk.vkCmdPushDescriptorSet(a.commandBuffer, a.pipelineBindPoint, a.layout, a.set, a.descriptorWriteCount, a.pDescriptorWrites); }
};
struct vkTrimCommandPool {
    static constexpr std::int32_t kNumber = 154;
    VkDevice device {};
    VkCommandPool commandPool {};
    VkCommandPoolTrimFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.commandPool, a.flags); });
    }
    static void call(const auto& vk, vkTrimCommandPool& a) { vk.vkTrimCommandPool(a.device, a.commandPool, a.flags); }
};
struct vkGetPhysicalDeviceExternalBufferProperties {
    static constexpr std::int32_t kNumber = 161;
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceExternalBufferInfo* pExternalBufferInfo {};
    VkExternalBufferProperties* pExternalBufferProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pExternalBufferInfo); });
        c.out([&] { c.one(a.pExternalBufferProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceExternalBufferProperties& a) { vk.vkGetPhysicalDeviceExternalBufferProperties(a.physicalDevice, a.pExternalBufferInfo, a.pExternalBufferProperties); }
};
struct vkGetPhysicalDeviceExternalSemaphoreProperties {
    static constexpr std::int32_t kNumber = 163;
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceExternalSemaphoreInfo* pExternalSemaphoreInfo {};
    VkExternalSemaphoreProperties* pExternalSemaphoreProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pExternalSemaphoreInfo); });
        c.out([&] { c.one(a.pExternalSemaphoreProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceExternalSemaphoreProperties& a) { vk.vkGetPhysicalDeviceExternalSemaphoreProperties(a.physicalDevice, a.pExternalSemaphoreInfo, a.pExternalSemaphoreProperties); }
};
struct vkGetPhysicalDeviceExternalFenceProperties {
    static constexpr std::int32_t kNumber = 162;
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceExternalFenceInfo* pExternalFenceInfo {};
    VkExternalFenceProperties* pExternalFenceProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pExternalFenceInfo); });
        c.out([&] { c.one(a.pExternalFenceProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceExternalFenceProperties& a) { vk.vkGetPhysicalDeviceExternalFenceProperties(a.physicalDevice, a.pExternalFenceInfo, a.pExternalFenceProperties); }
};
struct vkEnumeratePhysicalDeviceGroups {
    static constexpr std::int32_t kNumber = 143;
    VkResult ret {};
    VkInstance instance {};
    uint32_t* pPhysicalDeviceGroupCount {};
    VkPhysicalDeviceGroupProperties* pPhysicalDeviceGroupProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.instance); });
        c.both([&] { c.one(a.pPhysicalDeviceGroupCount); });
        c.out([&] {
            c.maybe_many(a.pPhysicalDeviceGroupProperties, (a.pPhysicalDeviceGroupCount ? *a.pPhysicalDeviceGroupCount : 0));
        });
    }
    static void call(const auto& vk, vkEnumeratePhysicalDeviceGroups& a) { a.ret = vk.vkEnumeratePhysicalDeviceGroups(a.instance, a.pPhysicalDeviceGroupCount, a.pPhysicalDeviceGroupProperties); }
};
struct vkGetDeviceGroupPeerMemoryFeatures {
    static constexpr std::int32_t kNumber = 140;
    VkDevice device {};
    uint32_t heapIndex {};
    uint32_t localDeviceIndex {};
    uint32_t remoteDeviceIndex {};
    VkPeerMemoryFeatureFlags* pPeerMemoryFeatures {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.heapIndex, a.localDeviceIndex, a.remoteDeviceIndex); });
        c.out([&] { c.one(a.pPeerMemoryFeatures); });
    }
    static void call(const auto& vk, vkGetDeviceGroupPeerMemoryFeatures& a) { vk.vkGetDeviceGroupPeerMemoryFeatures(a.device, a.heapIndex, a.localDeviceIndex, a.remoteDeviceIndex, a.pPeerMemoryFeatures); }
};
struct vkBindBufferMemory2 {
    static constexpr std::int32_t kNumber = 138;
    VkResult ret {};
    VkDevice device {};
    uint32_t bindInfoCount {};
    const VkBindBufferMemoryInfo* pBindInfos {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.bindInfoCount); c.many(a.pBindInfos, a.bindInfoCount); });
    }
    static void call(const auto& vk, vkBindBufferMemory2& a) { a.ret = vk.vkBindBufferMemory2(a.device, a.bindInfoCount, a.pBindInfos); }
};
struct vkBindImageMemory2 {
    static constexpr std::int32_t kNumber = 139;
    VkResult ret {};
    VkDevice device {};
    uint32_t bindInfoCount {};
    const VkBindImageMemoryInfo* pBindInfos {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.bindInfoCount); c.many(a.pBindInfos, a.bindInfoCount); });
    }
    static void call(const auto& vk, vkBindImageMemory2& a) { a.ret = vk.vkBindImageMemory2(a.device, a.bindInfoCount, a.pBindInfos); }
};
struct vkCmdSetDeviceMask {
    static constexpr std::int32_t kNumber = 141;
    VkCommandBuffer commandBuffer {};
    uint32_t deviceMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.deviceMask); });
    }
    static void call(const auto& vk, vkCmdSetDeviceMask& a) { vk.vkCmdSetDeviceMask(a.commandBuffer, a.deviceMask); }
};
struct vkCmdDispatchBase {
    static constexpr std::int32_t kNumber = 142;
    VkCommandBuffer commandBuffer {};
    uint32_t baseGroupX {};
    uint32_t baseGroupY {};
    uint32_t baseGroupZ {};
    uint32_t groupCountX {};
    uint32_t groupCountY {};
    uint32_t groupCountZ {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.baseGroupX, a.baseGroupY, a.baseGroupZ, a.groupCountX, a.groupCountY, a.groupCountZ);
        });
    }
    static void call(const auto& vk, vkCmdDispatchBase& a) { vk.vkCmdDispatchBase(a.commandBuffer, a.baseGroupX, a.baseGroupY, a.baseGroupZ, a.groupCountX, a.groupCountY, a.groupCountZ); }
};
struct vkCreateDescriptorUpdateTemplate {
    static constexpr std::int32_t kNumber = 158;
    VkResult ret {};
    VkDevice device {};
    const VkDescriptorUpdateTemplateCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDescriptorUpdateTemplate* pDescriptorUpdateTemplate {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pDescriptorUpdateTemplate); });
    }
    static void call(const auto& vk, vkCreateDescriptorUpdateTemplate& a) { a.ret = vk.vkCreateDescriptorUpdateTemplate(a.device, a.pCreateInfo, a.pAllocator, a.pDescriptorUpdateTemplate); }
};
struct vkDestroyDescriptorUpdateTemplate {
    static constexpr std::int32_t kNumber = 159;
    VkDevice device {};
    VkDescriptorUpdateTemplate descriptorUpdateTemplate {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.descriptorUpdateTemplate); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyDescriptorUpdateTemplate& a) { vk.vkDestroyDescriptorUpdateTemplate(a.device, a.descriptorUpdateTemplate, a.pAllocator); }
};
struct vkCmdSetSampleLocationsEXT {
    static constexpr std::int32_t kNumber = 283;
    VkCommandBuffer commandBuffer {};
    const VkSampleLocationsInfoEXT* pSampleLocationsInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pSampleLocationsInfo); });
    }
    static void call(const auto& vk, vkCmdSetSampleLocationsEXT& a) { vk.vkCmdSetSampleLocationsEXT(a.commandBuffer, a.pSampleLocationsInfo); }
};
struct vkGetPhysicalDeviceMultisamplePropertiesEXT {
    static constexpr std::int32_t kNumber = 284;
    VkPhysicalDevice physicalDevice {};
    VkSampleCountFlagBits samples {};
    VkMultisamplePropertiesEXT* pMultisampleProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice, a.samples); });
        c.out([&] { c.one(a.pMultisampleProperties); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceMultisamplePropertiesEXT& a) { vk.vkGetPhysicalDeviceMultisamplePropertiesEXT(a.physicalDevice, a.samples, a.pMultisampleProperties); }
};
struct vkGetBufferMemoryRequirements2 {
    static constexpr std::int32_t kNumber = 145;
    VkDevice device {};
    const VkBufferMemoryRequirementsInfo2* pInfo {};
    VkMemoryRequirements2* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    static void call(const auto& vk, vkGetBufferMemoryRequirements2& a) { vk.vkGetBufferMemoryRequirements2(a.device, a.pInfo, a.pMemoryRequirements); }
};
struct vkGetImageMemoryRequirements2 {
    static constexpr std::int32_t kNumber = 144;
    VkDevice device {};
    const VkImageMemoryRequirementsInfo2* pInfo {};
    VkMemoryRequirements2* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    static void call(const auto& vk, vkGetImageMemoryRequirements2& a) { vk.vkGetImageMemoryRequirements2(a.device, a.pInfo, a.pMemoryRequirements); }
};
struct vkGetImageSparseMemoryRequirements2 {
    static constexpr std::int32_t kNumber = 146;
    VkDevice device {};
    const VkImageSparseMemoryRequirementsInfo2* pInfo {};
    uint32_t* pSparseMemoryRequirementCount {};
    VkSparseImageMemoryRequirements2* pSparseMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.both([&] { c.one(a.pSparseMemoryRequirementCount); });
        c.out([&] {
            c.maybe_many(a.pSparseMemoryRequirements, (a.pSparseMemoryRequirementCount ? *a.pSparseMemoryRequirementCount : 0));
        });
    }
    static void call(const auto& vk, vkGetImageSparseMemoryRequirements2& a) { vk.vkGetImageSparseMemoryRequirements2(a.device, a.pInfo, a.pSparseMemoryRequirementCount, a.pSparseMemoryRequirements); }
};
struct vkGetDeviceBufferMemoryRequirements {
    static constexpr std::int32_t kNumber = 230;
    VkDevice device {};
    const VkDeviceBufferMemoryRequirements* pInfo {};
    VkMemoryRequirements2* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    static void call(const auto& vk, vkGetDeviceBufferMemoryRequirements& a) { vk.vkGetDeviceBufferMemoryRequirements(a.device, a.pInfo, a.pMemoryRequirements); }
};
struct vkGetDeviceImageMemoryRequirements {
    static constexpr std::int32_t kNumber = 231;
    VkDevice device {};
    const VkDeviceImageMemoryRequirements* pInfo {};
    VkMemoryRequirements2* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    static void call(const auto& vk, vkGetDeviceImageMemoryRequirements& a) { vk.vkGetDeviceImageMemoryRequirements(a.device, a.pInfo, a.pMemoryRequirements); }
};
struct vkGetDeviceImageSparseMemoryRequirements {
    static constexpr std::int32_t kNumber = 232;
    VkDevice device {};
    const VkDeviceImageMemoryRequirements* pInfo {};
    uint32_t* pSparseMemoryRequirementCount {};
    VkSparseImageMemoryRequirements2* pSparseMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.both([&] { c.one(a.pSparseMemoryRequirementCount); });
        c.out([&] {
            c.maybe_many(a.pSparseMemoryRequirements, (a.pSparseMemoryRequirementCount ? *a.pSparseMemoryRequirementCount : 0));
        });
    }
    static void call(const auto& vk, vkGetDeviceImageSparseMemoryRequirements& a) { vk.vkGetDeviceImageSparseMemoryRequirements(a.device, a.pInfo, a.pSparseMemoryRequirementCount, a.pSparseMemoryRequirements); }
};
struct vkCreateSamplerYcbcrConversion {
    static constexpr std::int32_t kNumber = 156;
    VkResult ret {};
    VkDevice device {};
    const VkSamplerYcbcrConversionCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkSamplerYcbcrConversion* pYcbcrConversion {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pYcbcrConversion); });
    }
    static void call(const auto& vk, vkCreateSamplerYcbcrConversion& a) { a.ret = vk.vkCreateSamplerYcbcrConversion(a.device, a.pCreateInfo, a.pAllocator, a.pYcbcrConversion); }
};
struct vkDestroySamplerYcbcrConversion {
    static constexpr std::int32_t kNumber = 157;
    VkDevice device {};
    VkSamplerYcbcrConversion ycbcrConversion {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.ycbcrConversion); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroySamplerYcbcrConversion& a) { vk.vkDestroySamplerYcbcrConversion(a.device, a.ycbcrConversion, a.pAllocator); }
};
struct vkGetDeviceQueue2 {
    static constexpr std::int32_t kNumber = 155;
    VkDevice device {};
    const VkDeviceQueueInfo2* pQueueInfo {};
    VkQueue* pQueue {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pQueueInfo); });
        c.out([&] { c.one(a.pQueue); });
    }
    static void call(const auto& vk, vkGetDeviceQueue2& a) { vk.vkGetDeviceQueue2(a.device, a.pQueueInfo, a.pQueue); }
};
struct vkGetDescriptorSetLayoutSupport {
    static constexpr std::int32_t kNumber = 164;
    VkDevice device {};
    const VkDescriptorSetLayoutCreateInfo* pCreateInfo {};
    VkDescriptorSetLayoutSupport* pSupport {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); });
        c.out([&] { c.one(a.pSupport); });
    }
    static void call(const auto& vk, vkGetDescriptorSetLayoutSupport& a) { vk.vkGetDescriptorSetLayoutSupport(a.device, a.pCreateInfo, a.pSupport); }
};
struct vkGetPhysicalDeviceCalibrateableTimeDomainsKHR {
    static constexpr std::int32_t kNumber = 235;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    uint32_t* pTimeDomainCount {};
    VkTimeDomainKHR* pTimeDomains {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pTimeDomainCount); });
        c.out([&] { c.maybe_many(a.pTimeDomains, (a.pTimeDomainCount ? *a.pTimeDomainCount : 0)); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceCalibrateableTimeDomainsKHR& a) { a.ret = vk.vkGetPhysicalDeviceCalibrateableTimeDomainsKHR(a.physicalDevice, a.pTimeDomainCount, a.pTimeDomains); }
};
struct vkGetCalibratedTimestampsKHR {
    static constexpr std::int32_t kNumber = 236;
    VkResult ret {};
    VkDevice device {};
    uint32_t timestampCount {};
    const VkCalibratedTimestampInfoKHR* pTimestampInfos {};
    uint64_t* pTimestamps {};
    uint64_t* pMaxDeviation {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.timestampCount); c.many(a.pTimestampInfos, a.timestampCount); });
        c.out([&] { c.many(a.pTimestamps, a.timestampCount); c.one(a.pMaxDeviation); });
    }
    static void call(const auto& vk, vkGetCalibratedTimestampsKHR& a) { a.ret = vk.vkGetCalibratedTimestampsKHR(a.device, a.timestampCount, a.pTimestampInfos, a.pTimestamps, a.pMaxDeviation); }
};
struct vkCreateRenderPass2 {
    static constexpr std::int32_t kNumber = 167;
    VkResult ret {};
    VkDevice device {};
    const VkRenderPassCreateInfo2* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkRenderPass* pRenderPass {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pRenderPass); });
    }
    static void call(const auto& vk, vkCreateRenderPass2& a) { a.ret = vk.vkCreateRenderPass2(a.device, a.pCreateInfo, a.pAllocator, a.pRenderPass); }
};
struct vkCmdBeginRenderPass2 {
    static constexpr std::int32_t kNumber = 168;
    VkCommandBuffer commandBuffer {};
    const VkRenderPassBeginInfo* pRenderPassBegin {};
    const VkSubpassBeginInfo* pSubpassBeginInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pRenderPassBegin); c.one(a.pSubpassBeginInfo); });
    }
    static void call(const auto& vk, vkCmdBeginRenderPass2& a) { vk.vkCmdBeginRenderPass2(a.commandBuffer, a.pRenderPassBegin, a.pSubpassBeginInfo); }
};
struct vkCmdNextSubpass2 {
    static constexpr std::int32_t kNumber = 169;
    VkCommandBuffer commandBuffer {};
    const VkSubpassBeginInfo* pSubpassBeginInfo {};
    const VkSubpassEndInfo* pSubpassEndInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pSubpassBeginInfo); c.one(a.pSubpassEndInfo); });
    }
    static void call(const auto& vk, vkCmdNextSubpass2& a) { vk.vkCmdNextSubpass2(a.commandBuffer, a.pSubpassBeginInfo, a.pSubpassEndInfo); }
};
struct vkCmdEndRenderPass2 {
    static constexpr std::int32_t kNumber = 170;
    VkCommandBuffer commandBuffer {};
    const VkSubpassEndInfo* pSubpassEndInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pSubpassEndInfo); });
    }
    static void call(const auto& vk, vkCmdEndRenderPass2& a) { vk.vkCmdEndRenderPass2(a.commandBuffer, a.pSubpassEndInfo); }
};
struct vkGetSemaphoreCounterValue {
    static constexpr std::int32_t kNumber = 172;
    VkResult ret {};
    VkDevice device {};
    VkSemaphore semaphore {};
    uint64_t* pValue {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.semaphore); });
        c.out([&] { c.one(a.pValue); });
    }
    static void call(const auto& vk, vkGetSemaphoreCounterValue& a) { a.ret = vk.vkGetSemaphoreCounterValue(a.device, a.semaphore, a.pValue); }
};
struct vkWaitSemaphores {
    static constexpr std::int32_t kNumber = 173;
    VkResult ret {};
    VkDevice device {};
    const VkSemaphoreWaitInfo* pWaitInfo {};
    uint64_t timeout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pWaitInfo); c(a.timeout); });
    }
    static void call(const auto& vk, vkWaitSemaphores& a) { a.ret = vk.vkWaitSemaphores(a.device, a.pWaitInfo, a.timeout); }
};
struct vkSignalSemaphore {
    static constexpr std::int32_t kNumber = 174;
    VkResult ret {};
    VkDevice device {};
    const VkSemaphoreSignalInfo* pSignalInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pSignalInfo); });
    }
    static void call(const auto& vk, vkSignalSemaphore& a) { a.ret = vk.vkSignalSemaphore(a.device, a.pSignalInfo); }
};
struct vkCmdDrawIndirectCount {
    static constexpr std::int32_t kNumber = 165;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    VkBuffer countBuffer {};
    VkDeviceSize countBufferOffset {};
    uint32_t maxDrawCount {};
    uint32_t stride {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.buffer, a.offset, a.countBuffer, a.countBufferOffset, a.maxDrawCount, a.stride);
        });
    }
    static void call(const auto& vk, vkCmdDrawIndirectCount& a) { vk.vkCmdDrawIndirectCount(a.commandBuffer, a.buffer, a.offset, a.countBuffer, a.countBufferOffset, a.maxDrawCount, a.stride); }
};
struct vkCmdDrawIndexedIndirectCount {
    static constexpr std::int32_t kNumber = 166;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    VkBuffer countBuffer {};
    VkDeviceSize countBufferOffset {};
    uint32_t maxDrawCount {};
    uint32_t stride {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.buffer, a.offset, a.countBuffer, a.countBufferOffset, a.maxDrawCount, a.stride);
        });
    }
    static void call(const auto& vk, vkCmdDrawIndexedIndirectCount& a) { vk.vkCmdDrawIndexedIndirectCount(a.commandBuffer, a.buffer, a.offset, a.countBuffer, a.countBufferOffset, a.maxDrawCount, a.stride); }
};
struct vkCmdBindTransformFeedbackBuffersEXT {
    static constexpr std::int32_t kNumber = 181;
    VkCommandBuffer commandBuffer {};
    uint32_t firstBinding {};
    uint32_t bindingCount {};
    const VkBuffer* pBuffers {};
    const VkDeviceSize* pOffsets {};
    const VkDeviceSize* pSizes {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstBinding);
            c.length(a.bindingCount);
            c.many(a.pBuffers, a.bindingCount);
            c.many(a.pOffsets, a.bindingCount);
            c.maybe_many(a.pSizes, a.bindingCount);
        });
    }
    static void call(const auto& vk, vkCmdBindTransformFeedbackBuffersEXT& a) { vk.vkCmdBindTransformFeedbackBuffersEXT(a.commandBuffer, a.firstBinding, a.bindingCount, a.pBuffers, a.pOffsets, a.pSizes); }
};
struct vkCmdBeginTransformFeedbackEXT {
    static constexpr std::int32_t kNumber = 182;
    VkCommandBuffer commandBuffer {};
    uint32_t firstCounterBuffer {};
    uint32_t counterBufferCount {};
    const VkBuffer* pCounterBuffers {};
    const VkDeviceSize* pCounterBufferOffsets {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstCounterBuffer);
            c.length(a.counterBufferCount);
            c.maybe_many(a.pCounterBuffers, a.counterBufferCount);
            c.maybe_many(a.pCounterBufferOffsets, a.counterBufferCount);
        });
    }
    static void call(const auto& vk, vkCmdBeginTransformFeedbackEXT& a) { vk.vkCmdBeginTransformFeedbackEXT(a.commandBuffer, a.firstCounterBuffer, a.counterBufferCount, a.pCounterBuffers, a.pCounterBufferOffsets); }
};
struct vkCmdEndTransformFeedbackEXT {
    static constexpr std::int32_t kNumber = 183;
    VkCommandBuffer commandBuffer {};
    uint32_t firstCounterBuffer {};
    uint32_t counterBufferCount {};
    const VkBuffer* pCounterBuffers {};
    const VkDeviceSize* pCounterBufferOffsets {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstCounterBuffer);
            c.length(a.counterBufferCount);
            c.maybe_many(a.pCounterBuffers, a.counterBufferCount);
            c.maybe_many(a.pCounterBufferOffsets, a.counterBufferCount);
        });
    }
    static void call(const auto& vk, vkCmdEndTransformFeedbackEXT& a) { vk.vkCmdEndTransformFeedbackEXT(a.commandBuffer, a.firstCounterBuffer, a.counterBufferCount, a.pCounterBuffers, a.pCounterBufferOffsets); }
};
struct vkCmdBeginQueryIndexedEXT {
    static constexpr std::int32_t kNumber = 184;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t query {};
    VkQueryControlFlags flags {};
    uint32_t index {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.query, a.flags, a.index); });
    }
    static void call(const auto& vk, vkCmdBeginQueryIndexedEXT& a) { vk.vkCmdBeginQueryIndexedEXT(a.commandBuffer, a.queryPool, a.query, a.flags, a.index); }
};
struct vkCmdEndQueryIndexedEXT {
    static constexpr std::int32_t kNumber = 185;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t query {};
    uint32_t index {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.query, a.index); });
    }
    static void call(const auto& vk, vkCmdEndQueryIndexedEXT& a) { vk.vkCmdEndQueryIndexedEXT(a.commandBuffer, a.queryPool, a.query, a.index); }
};
struct vkCmdDrawIndirectByteCountEXT {
    static constexpr std::int32_t kNumber = 186;
    VkCommandBuffer commandBuffer {};
    uint32_t instanceCount {};
    uint32_t firstInstance {};
    VkBuffer counterBuffer {};
    VkDeviceSize counterBufferOffset {};
    uint32_t counterOffset {};
    uint32_t vertexStride {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.instanceCount, a.firstInstance, a.counterBuffer, a.counterBufferOffset, a.counterOffset);
            c(a.vertexStride);
        });
    }
    static void call(const auto& vk, vkCmdDrawIndirectByteCountEXT& a) { vk.vkCmdDrawIndirectByteCountEXT(a.commandBuffer, a.instanceCount, a.firstInstance, a.counterBuffer, a.counterBufferOffset, a.counterOffset, a.vertexStride); }
};
struct vkCmdDrawMeshTasksEXT {
    static constexpr std::int32_t kNumber = 332;
    VkCommandBuffer commandBuffer {};
    uint32_t groupCountX {};
    uint32_t groupCountY {};
    uint32_t groupCountZ {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.groupCountX, a.groupCountY, a.groupCountZ); });
    }
    static void call(const auto& vk, vkCmdDrawMeshTasksEXT& a) { vk.vkCmdDrawMeshTasksEXT(a.commandBuffer, a.groupCountX, a.groupCountY, a.groupCountZ); }
};
struct vkCmdDrawMeshTasksIndirectEXT {
    static constexpr std::int32_t kNumber = 333;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    uint32_t drawCount {};
    uint32_t stride {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride); });
    }
    static void call(const auto& vk, vkCmdDrawMeshTasksIndirectEXT& a) { vk.vkCmdDrawMeshTasksIndirectEXT(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride); }
};
struct vkGetBufferOpaqueCaptureAddress {
    static constexpr std::int32_t kNumber = 176;
    uint64_t ret {};
    VkDevice device {};
    const VkBufferDeviceAddressInfo* pInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
    }
    static void call(const auto& vk, vkGetBufferOpaqueCaptureAddress& a) { a.ret = vk.vkGetBufferOpaqueCaptureAddress(a.device, a.pInfo); }
};
struct vkGetBufferDeviceAddress {
    static constexpr std::int32_t kNumber = 175;
    VkDeviceAddress ret {};
    VkDevice device {};
    const VkBufferDeviceAddressInfo* pInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
    }
    static void call(const auto& vk, vkGetBufferDeviceAddress& a) { a.ret = vk.vkGetBufferDeviceAddress(a.device, a.pInfo); }
};
struct vkGetDeviceMemoryOpaqueCaptureAddress {
    static constexpr std::int32_t kNumber = 177;
    uint64_t ret {};
    VkDevice device {};
    const VkDeviceMemoryOpaqueCaptureAddressInfo* pInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
    }
    static void call(const auto& vk, vkGetDeviceMemoryOpaqueCaptureAddress& a) { a.ret = vk.vkGetDeviceMemoryOpaqueCaptureAddress(a.device, a.pInfo); }
};
struct vkCmdSetLineStipple {
    static constexpr std::int32_t kNumber = 237;
    VkCommandBuffer commandBuffer {};
    uint32_t lineStippleFactor {};
    uint16_t lineStipplePattern {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.lineStippleFactor, a.lineStipplePattern); });
    }
    static void call(const auto& vk, vkCmdSetLineStipple& a) { vk.vkCmdSetLineStipple(a.commandBuffer, a.lineStippleFactor, a.lineStipplePattern); }
};
struct vkGetPhysicalDeviceToolProperties {
    static constexpr std::int32_t kNumber = 196;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    uint32_t* pToolCount {};
    VkPhysicalDeviceToolProperties* pToolProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pToolCount); });
        c.out([&] { c.maybe_many(a.pToolProperties, (a.pToolCount ? *a.pToolCount : 0)); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceToolProperties& a) { a.ret = vk.vkGetPhysicalDeviceToolProperties(a.physicalDevice, a.pToolCount, a.pToolProperties); }
};
struct vkCmdSetCullMode {
    static constexpr std::int32_t kNumber = 215;
    VkCommandBuffer commandBuffer {};
    VkCullModeFlags cullMode {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.cullMode); });
    }
    static void call(const auto& vk, vkCmdSetCullMode& a) { vk.vkCmdSetCullMode(a.commandBuffer, a.cullMode); }
};
struct vkCmdSetFrontFace {
    static constexpr std::int32_t kNumber = 216;
    VkCommandBuffer commandBuffer {};
    VkFrontFace frontFace {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.frontFace); });
    }
    static void call(const auto& vk, vkCmdSetFrontFace& a) { vk.vkCmdSetFrontFace(a.commandBuffer, a.frontFace); }
};
struct vkCmdSetPrimitiveTopology {
    static constexpr std::int32_t kNumber = 217;
    VkCommandBuffer commandBuffer {};
    VkPrimitiveTopology primitiveTopology {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.primitiveTopology); });
    }
    static void call(const auto& vk, vkCmdSetPrimitiveTopology& a) { vk.vkCmdSetPrimitiveTopology(a.commandBuffer, a.primitiveTopology); }
};
struct vkCmdSetViewportWithCount {
    static constexpr std::int32_t kNumber = 218;
    VkCommandBuffer commandBuffer {};
    uint32_t viewportCount {};
    const VkViewport* pViewports {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.length(a.viewportCount); c.many(a.pViewports, a.viewportCount); });
    }
    static void call(const auto& vk, vkCmdSetViewportWithCount& a) { vk.vkCmdSetViewportWithCount(a.commandBuffer, a.viewportCount, a.pViewports); }
};
struct vkCmdSetScissorWithCount {
    static constexpr std::int32_t kNumber = 219;
    VkCommandBuffer commandBuffer {};
    uint32_t scissorCount {};
    const VkRect2D* pScissors {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.length(a.scissorCount); c.many(a.pScissors, a.scissorCount); });
    }
    static void call(const auto& vk, vkCmdSetScissorWithCount& a) { vk.vkCmdSetScissorWithCount(a.commandBuffer, a.scissorCount, a.pScissors); }
};
struct vkCmdBindIndexBuffer2 {
    static constexpr std::int32_t kNumber = 279;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    VkDeviceSize size {};
    VkIndexType indexType {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.size, a.indexType); });
    }
    static void call(const auto& vk, vkCmdBindIndexBuffer2& a) { vk.vkCmdBindIndexBuffer2(a.commandBuffer, a.buffer, a.offset, a.size, a.indexType); }
};
struct vkCmdBindVertexBuffers2 {
    static constexpr std::int32_t kNumber = 220;
    VkCommandBuffer commandBuffer {};
    uint32_t firstBinding {};
    uint32_t bindingCount {};
    const VkBuffer* pBuffers {};
    const VkDeviceSize* pOffsets {};
    const VkDeviceSize* pSizes {};
    const VkDeviceSize* pStrides {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstBinding);
            c.length(a.bindingCount);
            c.many(a.pBuffers, a.bindingCount);
            c.many(a.pOffsets, a.bindingCount);
            c.maybe_many(a.pSizes, a.bindingCount);
            c.maybe_many(a.pStrides, a.bindingCount);
        });
    }
    static void call(const auto& vk, vkCmdBindVertexBuffers2& a) { vk.vkCmdBindVertexBuffers2(a.commandBuffer, a.firstBinding, a.bindingCount, a.pBuffers, a.pOffsets, a.pSizes, a.pStrides); }
};
struct vkCmdSetDepthTestEnable {
    static constexpr std::int32_t kNumber = 221;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthTestEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthTestEnable); });
    }
    static void call(const auto& vk, vkCmdSetDepthTestEnable& a) { vk.vkCmdSetDepthTestEnable(a.commandBuffer, a.depthTestEnable); }
};
struct vkCmdSetDepthWriteEnable {
    static constexpr std::int32_t kNumber = 222;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthWriteEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthWriteEnable); });
    }
    static void call(const auto& vk, vkCmdSetDepthWriteEnable& a) { vk.vkCmdSetDepthWriteEnable(a.commandBuffer, a.depthWriteEnable); }
};
struct vkCmdSetDepthCompareOp {
    static constexpr std::int32_t kNumber = 223;
    VkCommandBuffer commandBuffer {};
    VkCompareOp depthCompareOp {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthCompareOp); });
    }
    static void call(const auto& vk, vkCmdSetDepthCompareOp& a) { vk.vkCmdSetDepthCompareOp(a.commandBuffer, a.depthCompareOp); }
};
struct vkCmdSetDepthBoundsTestEnable {
    static constexpr std::int32_t kNumber = 224;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthBoundsTestEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthBoundsTestEnable); });
    }
    static void call(const auto& vk, vkCmdSetDepthBoundsTestEnable& a) { vk.vkCmdSetDepthBoundsTestEnable(a.commandBuffer, a.depthBoundsTestEnable); }
};
struct vkCmdSetStencilTestEnable {
    static constexpr std::int32_t kNumber = 225;
    VkCommandBuffer commandBuffer {};
    VkBool32 stencilTestEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.stencilTestEnable); });
    }
    static void call(const auto& vk, vkCmdSetStencilTestEnable& a) { vk.vkCmdSetStencilTestEnable(a.commandBuffer, a.stencilTestEnable); }
};
struct vkCmdSetStencilOp {
    static constexpr std::int32_t kNumber = 226;
    VkCommandBuffer commandBuffer {};
    VkStencilFaceFlags faceMask {};
    VkStencilOp failOp {};
    VkStencilOp passOp {};
    VkStencilOp depthFailOp {};
    VkCompareOp compareOp {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.faceMask, a.failOp, a.passOp, a.depthFailOp, a.compareOp); });
    }
    static void call(const auto& vk, vkCmdSetStencilOp& a) { vk.vkCmdSetStencilOp(a.commandBuffer, a.faceMask, a.failOp, a.passOp, a.depthFailOp, a.compareOp); }
};
struct vkCmdSetRasterizerDiscardEnable {
    static constexpr std::int32_t kNumber = 227;
    VkCommandBuffer commandBuffer {};
    VkBool32 rasterizerDiscardEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.rasterizerDiscardEnable); });
    }
    static void call(const auto& vk, vkCmdSetRasterizerDiscardEnable& a) { vk.vkCmdSetRasterizerDiscardEnable(a.commandBuffer, a.rasterizerDiscardEnable); }
};
struct vkCmdSetDepthBiasEnable {
    static constexpr std::int32_t kNumber = 228;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthBiasEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthBiasEnable); });
    }
    static void call(const auto& vk, vkCmdSetDepthBiasEnable& a) { vk.vkCmdSetDepthBiasEnable(a.commandBuffer, a.depthBiasEnable); }
};
struct vkCmdSetPrimitiveRestartEnable {
    static constexpr std::int32_t kNumber = 229;
    VkCommandBuffer commandBuffer {};
    VkBool32 primitiveRestartEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.primitiveRestartEnable); });
    }
    static void call(const auto& vk, vkCmdSetPrimitiveRestartEnable& a) { vk.vkCmdSetPrimitiveRestartEnable(a.commandBuffer, a.primitiveRestartEnable); }
};
struct vkCmdSetDepthClampEnableEXT {
    static constexpr std::int32_t kNumber = 257;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthClampEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthClampEnable); });
    }
    static void call(const auto& vk, vkCmdSetDepthClampEnableEXT& a) { vk.vkCmdSetDepthClampEnableEXT(a.commandBuffer, a.depthClampEnable); }
};
struct vkCmdSetPolygonModeEXT {
    static constexpr std::int32_t kNumber = 258;
    VkCommandBuffer commandBuffer {};
    VkPolygonMode polygonMode {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.polygonMode); });
    }
    static void call(const auto& vk, vkCmdSetPolygonModeEXT& a) { vk.vkCmdSetPolygonModeEXT(a.commandBuffer, a.polygonMode); }
};
struct vkCmdSetRasterizationSamplesEXT {
    static constexpr std::int32_t kNumber = 259;
    VkCommandBuffer commandBuffer {};
    VkSampleCountFlagBits rasterizationSamples {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.rasterizationSamples); });
    }
    static void call(const auto& vk, vkCmdSetRasterizationSamplesEXT& a) { vk.vkCmdSetRasterizationSamplesEXT(a.commandBuffer, a.rasterizationSamples); }
};
struct vkCmdSetSampleMaskEXT {
    static constexpr std::int32_t kNumber = 260;
    VkCommandBuffer commandBuffer {};
    VkSampleCountFlagBits samples {};
    const VkSampleMask* pSampleMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.length(a.samples); c.maybe_many(a.pSampleMask, (a.samples + 31) / 32); });
    }
    static void call(const auto& vk, vkCmdSetSampleMaskEXT& a) { vk.vkCmdSetSampleMaskEXT(a.commandBuffer, a.samples, a.pSampleMask); }
};
struct vkCmdSetAlphaToCoverageEnableEXT {
    static constexpr std::int32_t kNumber = 261;
    VkCommandBuffer commandBuffer {};
    VkBool32 alphaToCoverageEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.alphaToCoverageEnable); });
    }
    static void call(const auto& vk, vkCmdSetAlphaToCoverageEnableEXT& a) { vk.vkCmdSetAlphaToCoverageEnableEXT(a.commandBuffer, a.alphaToCoverageEnable); }
};
struct vkCmdSetAlphaToOneEnableEXT {
    static constexpr std::int32_t kNumber = 262;
    VkCommandBuffer commandBuffer {};
    VkBool32 alphaToOneEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.alphaToOneEnable); });
    }
    static void call(const auto& vk, vkCmdSetAlphaToOneEnableEXT& a) { vk.vkCmdSetAlphaToOneEnableEXT(a.commandBuffer, a.alphaToOneEnable); }
};
struct vkCmdSetLogicOpEnableEXT {
    static constexpr std::int32_t kNumber = 263;
    VkCommandBuffer commandBuffer {};
    VkBool32 logicOpEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.logicOpEnable); });
    }
    static void call(const auto& vk, vkCmdSetLogicOpEnableEXT& a) { vk.vkCmdSetLogicOpEnableEXT(a.commandBuffer, a.logicOpEnable); }
};
struct vkCmdSetColorBlendEnableEXT {
    static constexpr std::int32_t kNumber = 264;
    VkCommandBuffer commandBuffer {};
    uint32_t firstAttachment {};
    uint32_t attachmentCount {};
    const VkBool32* pColorBlendEnables {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstAttachment);
            c.length(a.attachmentCount);
            c.many(a.pColorBlendEnables, a.attachmentCount);
        });
    }
    static void call(const auto& vk, vkCmdSetColorBlendEnableEXT& a) { vk.vkCmdSetColorBlendEnableEXT(a.commandBuffer, a.firstAttachment, a.attachmentCount, a.pColorBlendEnables); }
};
struct vkCmdSetColorBlendEquationEXT {
    static constexpr std::int32_t kNumber = 265;
    VkCommandBuffer commandBuffer {};
    uint32_t firstAttachment {};
    uint32_t attachmentCount {};
    const VkColorBlendEquationEXT* pColorBlendEquations {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstAttachment);
            c.length(a.attachmentCount);
            c.many(a.pColorBlendEquations, a.attachmentCount);
        });
    }
    static void call(const auto& vk, vkCmdSetColorBlendEquationEXT& a) { vk.vkCmdSetColorBlendEquationEXT(a.commandBuffer, a.firstAttachment, a.attachmentCount, a.pColorBlendEquations); }
};
struct vkCmdSetColorWriteMaskEXT {
    static constexpr std::int32_t kNumber = 266;
    VkCommandBuffer commandBuffer {};
    uint32_t firstAttachment {};
    uint32_t attachmentCount {};
    const VkColorComponentFlags* pColorWriteMasks {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstAttachment);
            c.length(a.attachmentCount);
            c.many(a.pColorWriteMasks, a.attachmentCount);
        });
    }
    static void call(const auto& vk, vkCmdSetColorWriteMaskEXT& a) { vk.vkCmdSetColorWriteMaskEXT(a.commandBuffer, a.firstAttachment, a.attachmentCount, a.pColorWriteMasks); }
};
struct vkCmdSetRasterizationStreamEXT {
    static constexpr std::int32_t kNumber = 267;
    VkCommandBuffer commandBuffer {};
    uint32_t rasterizationStream {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.rasterizationStream); });
    }
    static void call(const auto& vk, vkCmdSetRasterizationStreamEXT& a) { vk.vkCmdSetRasterizationStreamEXT(a.commandBuffer, a.rasterizationStream); }
};
struct vkCmdSetConservativeRasterizationModeEXT {
    static constexpr std::int32_t kNumber = 268;
    VkCommandBuffer commandBuffer {};
    VkConservativeRasterizationModeEXT conservativeRasterizationMode {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.conservativeRasterizationMode); });
    }
    static void call(const auto& vk, vkCmdSetConservativeRasterizationModeEXT& a) { vk.vkCmdSetConservativeRasterizationModeEXT(a.commandBuffer, a.conservativeRasterizationMode); }
};
struct vkCmdSetExtraPrimitiveOverestimationSizeEXT {
    static constexpr std::int32_t kNumber = 269;
    VkCommandBuffer commandBuffer {};
    float extraPrimitiveOverestimationSize {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.extraPrimitiveOverestimationSize); });
    }
    static void call(const auto& vk, vkCmdSetExtraPrimitiveOverestimationSizeEXT& a) { vk.vkCmdSetExtraPrimitiveOverestimationSizeEXT(a.commandBuffer, a.extraPrimitiveOverestimationSize); }
};
struct vkCmdSetDepthClipEnableEXT {
    static constexpr std::int32_t kNumber = 270;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthClipEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthClipEnable); });
    }
    static void call(const auto& vk, vkCmdSetDepthClipEnableEXT& a) { vk.vkCmdSetDepthClipEnableEXT(a.commandBuffer, a.depthClipEnable); }
};
struct vkCmdSetSampleLocationsEnableEXT {
    static constexpr std::int32_t kNumber = 271;
    VkCommandBuffer commandBuffer {};
    VkBool32 sampleLocationsEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.sampleLocationsEnable); });
    }
    static void call(const auto& vk, vkCmdSetSampleLocationsEnableEXT& a) { vk.vkCmdSetSampleLocationsEnableEXT(a.commandBuffer, a.sampleLocationsEnable); }
};
struct vkCmdSetColorBlendAdvancedEXT {
    static constexpr std::int32_t kNumber = 272;
    VkCommandBuffer commandBuffer {};
    uint32_t firstAttachment {};
    uint32_t attachmentCount {};
    const VkColorBlendAdvancedEXT* pColorBlendAdvanced {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer, a.firstAttachment);
            c.length(a.attachmentCount);
            c.many(a.pColorBlendAdvanced, a.attachmentCount);
        });
    }
    static void call(const auto& vk, vkCmdSetColorBlendAdvancedEXT& a) { vk.vkCmdSetColorBlendAdvancedEXT(a.commandBuffer, a.firstAttachment, a.attachmentCount, a.pColorBlendAdvanced); }
};
struct vkCmdSetProvokingVertexModeEXT {
    static constexpr std::int32_t kNumber = 273;
    VkCommandBuffer commandBuffer {};
    VkProvokingVertexModeEXT provokingVertexMode {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.provokingVertexMode); });
    }
    static void call(const auto& vk, vkCmdSetProvokingVertexModeEXT& a) { vk.vkCmdSetProvokingVertexModeEXT(a.commandBuffer, a.provokingVertexMode); }
};
struct vkCmdSetDepthClipNegativeOneToOneEXT {
    static constexpr std::int32_t kNumber = 276;
    VkCommandBuffer commandBuffer {};
    VkBool32 negativeOneToOne {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.negativeOneToOne); });
    }
    static void call(const auto& vk, vkCmdSetDepthClipNegativeOneToOneEXT& a) { vk.vkCmdSetDepthClipNegativeOneToOneEXT(a.commandBuffer, a.negativeOneToOne); }
};
struct vkCreatePrivateDataSlot {
    static constexpr std::int32_t kNumber = 197;
    VkResult ret {};
    VkDevice device {};
    const VkPrivateDataSlotCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkPrivateDataSlot* pPrivateDataSlot {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pPrivateDataSlot); });
    }
    static void call(const auto& vk, vkCreatePrivateDataSlot& a) { a.ret = vk.vkCreatePrivateDataSlot(a.device, a.pCreateInfo, a.pAllocator, a.pPrivateDataSlot); }
};
struct vkDestroyPrivateDataSlot {
    static constexpr std::int32_t kNumber = 198;
    VkDevice device {};
    VkPrivateDataSlot privateDataSlot {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.privateDataSlot); c.never(a.pAllocator); });
    }
    static void call(const auto& vk, vkDestroyPrivateDataSlot& a) { vk.vkDestroyPrivateDataSlot(a.device, a.privateDataSlot, a.pAllocator); }
};
struct vkSetPrivateData {
    static constexpr std::int32_t kNumber = 199;
    VkResult ret {};
    VkDevice device {};
    VkObjectType objectType {};
    uint64_t objectHandle {};
    VkPrivateDataSlot privateDataSlot {};
    uint64_t data {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.objectType, a.objectHandle, a.privateDataSlot, a.data); });
    }
    static void call(const auto& vk, vkSetPrivateData& a) { a.ret = vk.vkSetPrivateData(a.device, a.objectType, a.objectHandle, a.privateDataSlot, a.data); }
};
struct vkGetPrivateData {
    static constexpr std::int32_t kNumber = 200;
    VkDevice device {};
    VkObjectType objectType {};
    uint64_t objectHandle {};
    VkPrivateDataSlot privateDataSlot {};
    uint64_t* pData {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.objectType, a.objectHandle, a.privateDataSlot); });
        c.out([&] { c.one(a.pData); });
    }
    static void call(const auto& vk, vkGetPrivateData& a) { vk.vkGetPrivateData(a.device, a.objectType, a.objectHandle, a.privateDataSlot, a.pData); }
};
struct vkCmdCopyBuffer2 {
    static constexpr std::int32_t kNumber = 207;
    VkCommandBuffer commandBuffer {};
    const VkCopyBufferInfo2* pCopyBufferInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pCopyBufferInfo); });
    }
    static void call(const auto& vk, vkCmdCopyBuffer2& a) { vk.vkCmdCopyBuffer2(a.commandBuffer, a.pCopyBufferInfo); }
};
struct vkCmdCopyImage2 {
    static constexpr std::int32_t kNumber = 208;
    VkCommandBuffer commandBuffer {};
    const VkCopyImageInfo2* pCopyImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pCopyImageInfo); });
    }
    static void call(const auto& vk, vkCmdCopyImage2& a) { vk.vkCmdCopyImage2(a.commandBuffer, a.pCopyImageInfo); }
};
struct vkCmdBlitImage2 {
    static constexpr std::int32_t kNumber = 211;
    VkCommandBuffer commandBuffer {};
    const VkBlitImageInfo2* pBlitImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pBlitImageInfo); });
    }
    static void call(const auto& vk, vkCmdBlitImage2& a) { vk.vkCmdBlitImage2(a.commandBuffer, a.pBlitImageInfo); }
};
struct vkCmdCopyBufferToImage2 {
    static constexpr std::int32_t kNumber = 209;
    VkCommandBuffer commandBuffer {};
    const VkCopyBufferToImageInfo2* pCopyBufferToImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pCopyBufferToImageInfo); });
    }
    static void call(const auto& vk, vkCmdCopyBufferToImage2& a) { vk.vkCmdCopyBufferToImage2(a.commandBuffer, a.pCopyBufferToImageInfo); }
};
struct vkCmdCopyImageToBuffer2 {
    static constexpr std::int32_t kNumber = 210;
    VkCommandBuffer commandBuffer {};
    const VkCopyImageToBufferInfo2* pCopyImageToBufferInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pCopyImageToBufferInfo); });
    }
    static void call(const auto& vk, vkCmdCopyImageToBuffer2& a) { vk.vkCmdCopyImageToBuffer2(a.commandBuffer, a.pCopyImageToBufferInfo); }
};
struct vkCmdResolveImage2 {
    static constexpr std::int32_t kNumber = 212;
    VkCommandBuffer commandBuffer {};
    const VkResolveImageInfo2* pResolveImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pResolveImageInfo); });
    }
    static void call(const auto& vk, vkCmdResolveImage2& a) { vk.vkCmdResolveImage2(a.commandBuffer, a.pResolveImageInfo); }
};
struct vkCmdSetFragmentShadingRateKHR {
    static constexpr std::int32_t kNumber = 278;
    VkCommandBuffer commandBuffer {};
    const VkExtent2D* pFragmentSize {};
    const VkFragmentShadingRateCombinerOpKHR* combinerOps {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pFragmentSize); c.many(a.combinerOps, 2); });
    }
    static void call(const auto& vk, vkCmdSetFragmentShadingRateKHR& a) { vk.vkCmdSetFragmentShadingRateKHR(a.commandBuffer, a.pFragmentSize, a.combinerOps); }
};
struct vkGetPhysicalDeviceFragmentShadingRatesKHR {
    static constexpr std::int32_t kNumber = 277;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    uint32_t* pFragmentShadingRateCount {};
    VkPhysicalDeviceFragmentShadingRateKHR* pFragmentShadingRates {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pFragmentShadingRateCount); });
        c.out([&] {
            c.maybe_many(a.pFragmentShadingRates, (a.pFragmentShadingRateCount ? *a.pFragmentShadingRateCount : 0));
        });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceFragmentShadingRatesKHR& a) { a.ret = vk.vkGetPhysicalDeviceFragmentShadingRatesKHR(a.physicalDevice, a.pFragmentShadingRateCount, a.pFragmentShadingRates); }
};
struct vkCmdSetVertexInputEXT {
    static constexpr std::int32_t kNumber = 255;
    VkCommandBuffer commandBuffer {};
    uint32_t vertexBindingDescriptionCount {};
    const VkVertexInputBindingDescription2EXT* pVertexBindingDescriptions {};
    uint32_t vertexAttributeDescriptionCount {};
    const VkVertexInputAttributeDescription2EXT* pVertexAttributeDescriptions {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer);
            c.length(a.vertexBindingDescriptionCount);
            c.many(a.pVertexBindingDescriptions, a.vertexBindingDescriptionCount);
            c.length(a.vertexAttributeDescriptionCount);
            c.many(a.pVertexAttributeDescriptions, a.vertexAttributeDescriptionCount);
        });
    }
    static void call(const auto& vk, vkCmdSetVertexInputEXT& a) { vk.vkCmdSetVertexInputEXT(a.commandBuffer, a.vertexBindingDescriptionCount, a.pVertexBindingDescriptions, a.vertexAttributeDescriptionCount, a.pVertexAttributeDescriptions); }
};
struct vkCmdSetColorWriteEnableEXT {
    static constexpr std::int32_t kNumber = 254;
    VkCommandBuffer commandBuffer {};
    uint32_t attachmentCount {};
    const VkBool32* pColorWriteEnables {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer);
            c.length(a.attachmentCount);
            c.many(a.pColorWriteEnables, a.attachmentCount);
        });
    }
    static void call(const auto& vk, vkCmdSetColorWriteEnableEXT& a) { vk.vkCmdSetColorWriteEnableEXT(a.commandBuffer, a.attachmentCount, a.pColorWriteEnables); }
};
struct vkCmdSetEvent2 {
    static constexpr std::int32_t kNumber = 201;
    VkCommandBuffer commandBuffer {};
    VkEvent event {};
    const VkDependencyInfo* pDependencyInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.event); c.one(a.pDependencyInfo); });
    }
    static void call(const auto& vk, vkCmdSetEvent2& a) { vk.vkCmdSetEvent2(a.commandBuffer, a.event, a.pDependencyInfo); }
};
struct vkCmdResetEvent2 {
    static constexpr std::int32_t kNumber = 202;
    VkCommandBuffer commandBuffer {};
    VkEvent event {};
    VkPipelineStageFlags2 stageMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.event, a.stageMask); });
    }
    static void call(const auto& vk, vkCmdResetEvent2& a) { vk.vkCmdResetEvent2(a.commandBuffer, a.event, a.stageMask); }
};
struct vkCmdWaitEvents2 {
    static constexpr std::int32_t kNumber = 203;
    VkCommandBuffer commandBuffer {};
    uint32_t eventCount {};
    const VkEvent* pEvents {};
    const VkDependencyInfo* pDependencyInfos {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c(a.commandBuffer);
            c.length(a.eventCount);
            c.many(a.pEvents, a.eventCount);
            c.many(a.pDependencyInfos, a.eventCount);
        });
    }
    static void call(const auto& vk, vkCmdWaitEvents2& a) { vk.vkCmdWaitEvents2(a.commandBuffer, a.eventCount, a.pEvents, a.pDependencyInfos); }
};
struct vkCmdPipelineBarrier2 {
    static constexpr std::int32_t kNumber = 204;
    VkCommandBuffer commandBuffer {};
    const VkDependencyInfo* pDependencyInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pDependencyInfo); });
    }
    static void call(const auto& vk, vkCmdPipelineBarrier2& a) { vk.vkCmdPipelineBarrier2(a.commandBuffer, a.pDependencyInfo); }
};
struct vkQueueSubmit2 {
    static constexpr std::int32_t kNumber = 206;
    VkResult ret {};
    VkQueue queue {};
    uint32_t submitCount {};
    const VkSubmitInfo2* pSubmits {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.queue); c.length(a.submitCount); c.many(a.pSubmits, a.submitCount); c(a.fence); });
    }
    static void call(const auto& vk, vkQueueSubmit2& a) { a.ret = vk.vkQueueSubmit2(a.queue, a.submitCount, a.pSubmits, a.fence); }
};
struct vkCmdWriteTimestamp2 {
    static constexpr std::int32_t kNumber = 205;
    VkCommandBuffer commandBuffer {};
    VkPipelineStageFlags2 stage {};
    VkQueryPool queryPool {};
    uint32_t query {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.stage, a.queryPool, a.query); });
    }
    static void call(const auto& vk, vkCmdWriteTimestamp2& a) { vk.vkCmdWriteTimestamp2(a.commandBuffer, a.stage, a.queryPool, a.query); }
};
struct vkCopyImageToImage {
    static constexpr std::int32_t kNumber = 295;
    VkResult ret {};
    VkDevice device {};
    const VkCopyImageToImageInfo* pCopyImageToImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCopyImageToImageInfo); });
    }
    static void call(const auto& vk, vkCopyImageToImage& a) { a.ret = vk.vkCopyImageToImage(a.device, a.pCopyImageToImageInfo); }
};
struct vkTransitionImageLayout {
    static constexpr std::int32_t kNumber = 296;
    VkResult ret {};
    VkDevice device {};
    uint32_t transitionCount {};
    const VkHostImageLayoutTransitionInfo* pTransitions {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.transitionCount); c.many(a.pTransitions, a.transitionCount); });
    }
    static void call(const auto& vk, vkTransitionImageLayout& a) { a.ret = vk.vkTransitionImageLayout(a.device, a.transitionCount, a.pTransitions); }
};
struct vkCmdBeginRendering {
    static constexpr std::int32_t kNumber = 213;
    VkCommandBuffer commandBuffer {};
    const VkRenderingInfo* pRenderingInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pRenderingInfo); });
    }
    static void call(const auto& vk, vkCmdBeginRendering& a) { vk.vkCmdBeginRendering(a.commandBuffer, a.pRenderingInfo); }
};
struct vkCmdEndRendering {
    static constexpr std::int32_t kNumber = 214;
    VkCommandBuffer commandBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); });
    }
    static void call(const auto& vk, vkCmdEndRendering& a) { vk.vkCmdEndRendering(a.commandBuffer); }
};
struct vkGetImageSubresourceLayout2 {
    static constexpr std::int32_t kNumber = 282;
    VkDevice device {};
    VkImage image {};
    const VkImageSubresource2* pSubresource {};
    VkSubresourceLayout2* pLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image); c.one(a.pSubresource); });
        c.out([&] { c.one(a.pLayout); });
    }
    static void call(const auto& vk, vkGetImageSubresourceLayout2& a) { vk.vkGetImageSubresourceLayout2(a.device, a.image, a.pSubresource, a.pLayout); }
};
struct vkCmdSetDepthBias2EXT {
    static constexpr std::int32_t kNumber = 328;
    VkCommandBuffer commandBuffer {};
    const VkDepthBiasInfoEXT* pDepthBiasInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pDepthBiasInfo); });
    }
    static void call(const auto& vk, vkCmdSetDepthBias2EXT& a) { vk.vkCmdSetDepthBias2EXT(a.commandBuffer, a.pDepthBiasInfo); }
};
struct vkGetDeviceImageSubresourceLayout {
    static constexpr std::int32_t kNumber = 281;
    VkDevice device {};
    const VkDeviceImageSubresourceInfo* pInfo {};
    VkSubresourceLayout2* pLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pLayout); });
    }
    static void call(const auto& vk, vkGetDeviceImageSubresourceLayout& a) { vk.vkGetDeviceImageSubresourceLayout(a.device, a.pInfo, a.pLayout); }
};
struct vkUnmapMemory2 {
    static constexpr std::int32_t kNumber = 286;
    VkResult ret {};
    VkDevice device {};
    const VkMemoryUnmapInfo* pMemoryUnmapInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pMemoryUnmapInfo); });
    }
    static void call(const auto& vk, vkUnmapMemory2& a) { a.ret = vk.vkUnmapMemory2(a.device, a.pMemoryUnmapInfo); }
};
struct vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR {
    static constexpr std::int32_t kNumber = 331;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    uint32_t* pPropertyCount {};
    VkCooperativeMatrixPropertiesKHR* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    static void call(const auto& vk, vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR& a) { a.ret = vk.vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR(a.physicalDevice, a.pPropertyCount, a.pProperties); }
};
struct vkCmdBindDescriptorSets2 {
    static constexpr std::int32_t kNumber = 289;
    VkCommandBuffer commandBuffer {};
    const VkBindDescriptorSetsInfo* pBindDescriptorSetsInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pBindDescriptorSetsInfo); });
    }
    static void call(const auto& vk, vkCmdBindDescriptorSets2& a) { vk.vkCmdBindDescriptorSets2(a.commandBuffer, a.pBindDescriptorSetsInfo); }
};
struct vkCmdPushConstants2 {
    static constexpr std::int32_t kNumber = 290;
    VkCommandBuffer commandBuffer {};
    const VkPushConstantsInfo* pPushConstantsInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pPushConstantsInfo); });
    }
    static void call(const auto& vk, vkCmdPushConstants2& a) { vk.vkCmdPushConstants2(a.commandBuffer, a.pPushConstantsInfo); }
};
struct vkCmdPushDescriptorSet2 {
    static constexpr std::int32_t kNumber = 291;
    VkCommandBuffer commandBuffer {};
    const VkPushDescriptorSetInfo* pPushDescriptorSetInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pPushDescriptorSetInfo); });
    }
    static void call(const auto& vk, vkCmdPushDescriptorSet2& a) { vk.vkCmdPushDescriptorSet2(a.commandBuffer, a.pPushDescriptorSetInfo); }
};
struct vkCmdSetRenderingAttachmentLocations {
    static constexpr std::int32_t kNumber = 287;
    VkCommandBuffer commandBuffer {};
    const VkRenderingAttachmentLocationInfo* pLocationInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pLocationInfo); });
    }
    static void call(const auto& vk, vkCmdSetRenderingAttachmentLocations& a) { vk.vkCmdSetRenderingAttachmentLocations(a.commandBuffer, a.pLocationInfo); }
};
struct vkCmdSetRenderingInputAttachmentIndices {
    static constexpr std::int32_t kNumber = 288;
    VkCommandBuffer commandBuffer {};
    const VkRenderingInputAttachmentIndexInfo* pInputAttachmentIndexInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pInputAttachmentIndexInfo); });
    }
    static void call(const auto& vk, vkCmdSetRenderingInputAttachmentIndices& a) { vk.vkCmdSetRenderingInputAttachmentIndices(a.commandBuffer, a.pInputAttachmentIndexInfo); }
};
struct vkCmdSetDepthClampRangeEXT {
    static constexpr std::int32_t kNumber = 330;
    VkCommandBuffer commandBuffer {};
    VkDepthClampModeEXT depthClampMode {};
    const VkDepthClampRangeEXT* pDepthClampRange {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthClampMode); c.maybe_one(a.pDepthClampRange); });
    }
    static void call(const auto& vk, vkCmdSetDepthClampRangeEXT& a) { vk.vkCmdSetDepthClampRangeEXT(a.commandBuffer, a.depthClampMode, a.pDepthClampRange); }
};
struct vkSetReplyCommandStreamMESA {
    static constexpr std::int32_t kNumber = 178;
    const VkCommandStreamDescriptionMESA* pStream {};
    static void each(auto& c, auto& a) {
        c.in([&] { c.one(a.pStream); });
    }
};
struct vkSeekReplyCommandStreamMESA {
    static constexpr std::int32_t kNumber = 179;
    size_t position {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.position); });
    }
};
struct vkExecuteCommandStreamsMESA {
    static constexpr std::int32_t kNumber = 180;
    uint32_t streamCount {};
    const VkCommandStreamDescriptionMESA* pStreams {};
    const size_t* pReplyPositions {};
    uint32_t dependencyCount {};
    const VkCommandStreamDependencyMESA* pDependencies {};
    VkFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] {
            c.length(a.streamCount);
            c.many(a.pStreams, a.streamCount);
            c.maybe_many(a.pReplyPositions, a.streamCount);
            c.length(a.dependencyCount);
            c.many(a.pDependencies, a.dependencyCount);
            c(a.flags);
        });
    }
};
struct vkCreateRingMESA {
    static constexpr std::int32_t kNumber = 188;
    uint64_t ring {};
    const VkRingCreateInfoMESA* pCreateInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring); c.one(a.pCreateInfo); });
    }
};
struct vkDestroyRingMESA {
    static constexpr std::int32_t kNumber = 189;
    uint64_t ring {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring); });
    }
};
struct vkNotifyRingMESA {
    static constexpr std::int32_t kNumber = 190;
    uint64_t ring {};
    uint32_t seqno {};
    VkFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring, a.seqno, a.flags); });
    }
};
struct vkWriteRingExtraMESA {
    static constexpr std::int32_t kNumber = 191;
    uint64_t ring {};
    size_t offset {};
    uint32_t value {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring, a.offset, a.value); });
    }
};
struct vkGetMemoryResourcePropertiesMESA {
    static constexpr std::int32_t kNumber = 192;
    VkResult ret {};
    VkDevice device {};
    uint32_t resourceId {};
    VkMemoryResourcePropertiesMESA* pMemoryResourceProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.resourceId); });
        c.out([&] { c.one(a.pMemoryResourceProperties); });
    }
};
struct vkResetFenceResourceMESA {
    static constexpr std::int32_t kNumber = 244;
    VkDevice device {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.fence); });
    }
};
struct vkWaitSemaphoreResourceMESA {
    static constexpr std::int32_t kNumber = 245;
    VkDevice device {};
    VkSemaphore semaphore {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.semaphore); });
    }
};
struct vkImportSemaphoreResourceMESA {
    static constexpr std::int32_t kNumber = 246;
    VkDevice device {};
    const VkImportSemaphoreResourceInfoMESA* pImportSemaphoreResourceInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pImportSemaphoreResourceInfo); });
    }
};
struct vkSubmitVirtqueueSeqnoMESA {
    static constexpr std::int32_t kNumber = 251;
    uint64_t ring {};
    uint64_t seqno {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring, a.seqno); });
    }
};
struct vkWaitVirtqueueSeqnoMESA {
    static constexpr std::int32_t kNumber = 252;
    uint64_t seqno {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.seqno); });
    }
};
struct vkWaitRingSeqnoMESA {
    static constexpr std::int32_t kNumber = 253;
    uint64_t ring {};
    uint64_t seqno {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring, a.seqno); });
    }
};
struct vkCopyImageToMemoryMESA {
    static constexpr std::int32_t kNumber = 297;
    VkResult ret {};
    VkDevice device {};
    const VkCopyImageToMemoryInfoMESA* pCopyImageToMemoryInfo {};
    size_t dataSize {};
    void* pData {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCopyImageToMemoryInfo); c.length(a.dataSize); });
        c.out([&] { c.bytes(a.pData, a.dataSize); });
    }
};
struct vkCopyMemoryToImageMESA {
    static constexpr std::int32_t kNumber = 298;
    VkResult ret {};
    VkDevice device {};
    const VkCopyMemoryToImageInfoMESA* pCopyMemoryToImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCopyMemoryToImageInfo); });
    }
};
struct vkWriteSamplerDescriptorMESA {
    static constexpr std::int32_t kNumber = 335;
    VkResult ret {};
    VkDevice device {};
    const VkSamplerCreateInfo* pSampler {};
    size_t dataSize {};
    void* pData {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pSampler); c.length(a.dataSize); });
        c.out([&] { c.bytes(a.pData, a.dataSize); });
    }
};
struct vkWriteResourceDescriptorMESA {
    static constexpr std::int32_t kNumber = 336;
    VkResult ret {};
    VkDevice device {};
    const VkResourceDescriptorInfoEXT* pResource {};
    size_t dataSize {};
    void* pData {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pResource); c.length(a.dataSize); });
        c.out([&] { c.bytes(a.pData, a.dataSize); });
    }
};

// Every one of them.
using All = Types<vkCreateInstance, vkDestroyInstance, vkEnumeratePhysicalDevices, vkGetPhysicalDeviceProperties,
    vkGetPhysicalDeviceQueueFamilyProperties, vkGetPhysicalDeviceMemoryProperties, vkGetPhysicalDeviceFeatures,
    vkGetPhysicalDeviceFormatProperties, vkGetPhysicalDeviceImageFormatProperties, vkCreateDevice, vkDestroyDevice,
    vkEnumerateInstanceVersion, vkEnumerateInstanceLayerProperties, vkEnumerateInstanceExtensionProperties,
    vkEnumerateDeviceLayerProperties, vkEnumerateDeviceExtensionProperties, vkGetDeviceQueue, vkQueueSubmit,
    vkQueueWaitIdle, vkDeviceWaitIdle, vkAllocateMemory, vkFreeMemory, vkUnmapMemory, vkFlushMappedMemoryRanges,
    vkInvalidateMappedMemoryRanges, vkGetDeviceMemoryCommitment, vkGetBufferMemoryRequirements, vkBindBufferMemory,
    vkGetImageMemoryRequirements, vkBindImageMemory, vkGetImageSparseMemoryRequirements,
    vkGetPhysicalDeviceSparseImageFormatProperties, vkQueueBindSparse, vkCreateFence, vkDestroyFence, vkResetFences,
    vkGetFenceStatus, vkWaitForFences, vkCreateSemaphore, vkDestroySemaphore, vkCreateEvent, vkDestroyEvent,
    vkGetEventStatus, vkSetEvent, vkResetEvent, vkCreateQueryPool, vkDestroyQueryPool, vkGetQueryPoolResults,
    vkResetQueryPool, vkCreateBuffer, vkDestroyBuffer, vkCreateBufferView, vkDestroyBufferView, vkCreateImage,
    vkDestroyImage, vkGetImageSubresourceLayout, vkCreateImageView, vkDestroyImageView, vkCreateShaderModule,
    vkDestroyShaderModule, vkCreatePipelineCache, vkDestroyPipelineCache, vkGetPipelineCacheData, vkMergePipelineCaches,
    vkCreateGraphicsPipelines, vkCreateComputePipelines, vkDestroyPipeline, vkCreatePipelineLayout,
    vkDestroyPipelineLayout, vkCreateSampler, vkDestroySampler, vkCreateDescriptorSetLayout, vkDestroyDescriptorSetLayout,
    vkCreateDescriptorPool, vkDestroyDescriptorPool, vkResetDescriptorPool, vkAllocateDescriptorSets, vkFreeDescriptorSets,
    vkUpdateDescriptorSets, vkCreateFramebuffer, vkDestroyFramebuffer, vkCreateRenderPass, vkDestroyRenderPass,
    vkGetRenderAreaGranularity, vkGetRenderingAreaGranularity, vkCreateCommandPool, vkDestroyCommandPool,
    vkResetCommandPool, vkAllocateCommandBuffers, vkFreeCommandBuffers, vkBeginCommandBuffer, vkEndCommandBuffer,
    vkResetCommandBuffer, vkCmdBindPipeline, vkCmdSetAttachmentFeedbackLoopEnableEXT, vkCmdSetViewport, vkCmdSetScissor,
    vkCmdSetLineWidth, vkCmdSetDepthBias, vkCmdSetBlendConstants, vkCmdSetDepthBounds, vkCmdSetStencilCompareMask,
    vkCmdSetStencilWriteMask, vkCmdSetStencilReference, vkCmdBindDescriptorSets, vkCmdBindIndexBuffer,
    vkCmdBindVertexBuffers, vkCmdDraw, vkCmdDrawIndexed, vkCmdDrawIndirect, vkCmdDrawIndexedIndirect, vkCmdDispatch,
    vkCmdDispatchIndirect, vkCmdCopyBuffer, vkCmdCopyImage, vkCmdBlitImage, vkCmdCopyBufferToImage, vkCmdCopyImageToBuffer,
    vkCmdUpdateBuffer, vkCmdFillBuffer, vkCmdClearColorImage, vkCmdClearDepthStencilImage, vkCmdClearAttachments,
    vkCmdResolveImage, vkCmdSetEvent, vkCmdResetEvent, vkCmdWaitEvents, vkCmdPipelineBarrier, vkCmdBeginQuery,
    vkCmdEndQuery, vkCmdBeginConditionalRenderingEXT, vkCmdEndConditionalRenderingEXT, vkCmdResetQueryPool,
    vkCmdWriteTimestamp, vkCmdCopyQueryPoolResults, vkCmdPushConstants, vkCmdBeginRenderPass, vkCmdNextSubpass,
    vkCmdEndRenderPass, vkCmdExecuteCommands, vkGetPhysicalDeviceFeatures2, vkGetPhysicalDeviceProperties2,
    vkGetPhysicalDeviceFormatProperties2, vkGetPhysicalDeviceImageFormatProperties2,
    vkGetPhysicalDeviceQueueFamilyProperties2, vkGetPhysicalDeviceMemoryProperties2,
    vkGetPhysicalDeviceSparseImageFormatProperties2, vkCmdPushDescriptorSet, vkTrimCommandPool,
    vkGetPhysicalDeviceExternalBufferProperties, vkGetPhysicalDeviceExternalSemaphoreProperties,
    vkGetPhysicalDeviceExternalFenceProperties, vkEnumeratePhysicalDeviceGroups, vkGetDeviceGroupPeerMemoryFeatures,
    vkBindBufferMemory2, vkBindImageMemory2, vkCmdSetDeviceMask, vkCmdDispatchBase, vkCreateDescriptorUpdateTemplate,
    vkDestroyDescriptorUpdateTemplate, vkCmdSetSampleLocationsEXT, vkGetPhysicalDeviceMultisamplePropertiesEXT,
    vkGetBufferMemoryRequirements2, vkGetImageMemoryRequirements2, vkGetImageSparseMemoryRequirements2,
    vkGetDeviceBufferMemoryRequirements, vkGetDeviceImageMemoryRequirements, vkGetDeviceImageSparseMemoryRequirements,
    vkCreateSamplerYcbcrConversion, vkDestroySamplerYcbcrConversion, vkGetDeviceQueue2, vkGetDescriptorSetLayoutSupport,
    vkGetPhysicalDeviceCalibrateableTimeDomainsKHR, vkGetCalibratedTimestampsKHR, vkCreateRenderPass2,
    vkCmdBeginRenderPass2, vkCmdNextSubpass2, vkCmdEndRenderPass2, vkGetSemaphoreCounterValue, vkWaitSemaphores,
    vkSignalSemaphore, vkCmdDrawIndirectCount, vkCmdDrawIndexedIndirectCount, vkCmdBindTransformFeedbackBuffersEXT,
    vkCmdBeginTransformFeedbackEXT, vkCmdEndTransformFeedbackEXT, vkCmdBeginQueryIndexedEXT, vkCmdEndQueryIndexedEXT,
    vkCmdDrawIndirectByteCountEXT, vkCmdDrawMeshTasksEXT, vkCmdDrawMeshTasksIndirectEXT, vkGetBufferOpaqueCaptureAddress,
    vkGetBufferDeviceAddress, vkGetDeviceMemoryOpaqueCaptureAddress, vkCmdSetLineStipple,
    vkGetPhysicalDeviceToolProperties, vkCmdSetCullMode, vkCmdSetFrontFace, vkCmdSetPrimitiveTopology,
    vkCmdSetViewportWithCount, vkCmdSetScissorWithCount, vkCmdBindIndexBuffer2, vkCmdBindVertexBuffers2,
    vkCmdSetDepthTestEnable, vkCmdSetDepthWriteEnable, vkCmdSetDepthCompareOp, vkCmdSetDepthBoundsTestEnable,
    vkCmdSetStencilTestEnable, vkCmdSetStencilOp, vkCmdSetRasterizerDiscardEnable, vkCmdSetDepthBiasEnable,
    vkCmdSetPrimitiveRestartEnable, vkCmdSetDepthClampEnableEXT, vkCmdSetPolygonModeEXT, vkCmdSetRasterizationSamplesEXT,
    vkCmdSetSampleMaskEXT, vkCmdSetAlphaToCoverageEnableEXT, vkCmdSetAlphaToOneEnableEXT, vkCmdSetLogicOpEnableEXT,
    vkCmdSetColorBlendEnableEXT, vkCmdSetColorBlendEquationEXT, vkCmdSetColorWriteMaskEXT, vkCmdSetRasterizationStreamEXT,
    vkCmdSetConservativeRasterizationModeEXT, vkCmdSetExtraPrimitiveOverestimationSizeEXT, vkCmdSetDepthClipEnableEXT,
    vkCmdSetSampleLocationsEnableEXT, vkCmdSetColorBlendAdvancedEXT, vkCmdSetProvokingVertexModeEXT,
    vkCmdSetDepthClipNegativeOneToOneEXT, vkCreatePrivateDataSlot, vkDestroyPrivateDataSlot, vkSetPrivateData,
    vkGetPrivateData, vkCmdCopyBuffer2, vkCmdCopyImage2, vkCmdBlitImage2, vkCmdCopyBufferToImage2, vkCmdCopyImageToBuffer2,
    vkCmdResolveImage2, vkCmdSetFragmentShadingRateKHR, vkGetPhysicalDeviceFragmentShadingRatesKHR, vkCmdSetVertexInputEXT,
    vkCmdSetColorWriteEnableEXT, vkCmdSetEvent2, vkCmdResetEvent2, vkCmdWaitEvents2, vkCmdPipelineBarrier2, vkQueueSubmit2,
    vkCmdWriteTimestamp2, vkCopyImageToImage, vkTransitionImageLayout, vkCmdBeginRendering, vkCmdEndRendering,
    vkGetImageSubresourceLayout2, vkCmdSetDepthBias2EXT, vkGetDeviceImageSubresourceLayout, vkUnmapMemory2,
    vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR, vkCmdBindDescriptorSets2, vkCmdPushConstants2,
    vkCmdPushDescriptorSet2, vkCmdSetRenderingAttachmentLocations, vkCmdSetRenderingInputAttachmentIndices,
    vkCmdSetDepthClampRangeEXT, vkSetReplyCommandStreamMESA, vkSeekReplyCommandStreamMESA, vkExecuteCommandStreamsMESA,
    vkCreateRingMESA, vkDestroyRingMESA, vkNotifyRingMESA, vkWriteRingExtraMESA, vkGetMemoryResourcePropertiesMESA,
    vkResetFenceResourceMESA, vkWaitSemaphoreResourceMESA, vkImportSemaphoreResourceMESA, vkSubmitVirtqueueSeqnoMESA,
    vkWaitVirtqueueSeqnoMESA, vkWaitRingSeqnoMESA, vkCopyImageToMemoryMESA, vkCopyMemoryToImageMESA,
    vkWriteSamplerDescriptorMESA, vkWriteResourceDescriptorMESA>;

}  // namespace luban::venus::command

export namespace luban::venus {

// A driver's functions, by their names.
struct Functions {
    PFN_vkCreateInstance vkCreateInstance {};
    PFN_vkDestroyInstance vkDestroyInstance {};
    PFN_vkEnumeratePhysicalDevices vkEnumeratePhysicalDevices {};
    PFN_vkGetPhysicalDeviceProperties vkGetPhysicalDeviceProperties {};
    PFN_vkGetPhysicalDeviceQueueFamilyProperties vkGetPhysicalDeviceQueueFamilyProperties {};
    PFN_vkGetPhysicalDeviceMemoryProperties vkGetPhysicalDeviceMemoryProperties {};
    PFN_vkGetPhysicalDeviceFeatures vkGetPhysicalDeviceFeatures {};
    PFN_vkGetPhysicalDeviceFormatProperties vkGetPhysicalDeviceFormatProperties {};
    PFN_vkGetPhysicalDeviceImageFormatProperties vkGetPhysicalDeviceImageFormatProperties {};
    PFN_vkCreateDevice vkCreateDevice {};
    PFN_vkDestroyDevice vkDestroyDevice {};
    PFN_vkEnumerateInstanceVersion vkEnumerateInstanceVersion {};
    PFN_vkEnumerateInstanceLayerProperties vkEnumerateInstanceLayerProperties {};
    PFN_vkEnumerateInstanceExtensionProperties vkEnumerateInstanceExtensionProperties {};
    PFN_vkEnumerateDeviceLayerProperties vkEnumerateDeviceLayerProperties {};
    PFN_vkEnumerateDeviceExtensionProperties vkEnumerateDeviceExtensionProperties {};
    PFN_vkGetDeviceQueue vkGetDeviceQueue {};
    PFN_vkQueueSubmit vkQueueSubmit {};
    PFN_vkQueueWaitIdle vkQueueWaitIdle {};
    PFN_vkDeviceWaitIdle vkDeviceWaitIdle {};
    PFN_vkAllocateMemory vkAllocateMemory {};
    PFN_vkFreeMemory vkFreeMemory {};
    PFN_vkUnmapMemory vkUnmapMemory {};
    PFN_vkFlushMappedMemoryRanges vkFlushMappedMemoryRanges {};
    PFN_vkInvalidateMappedMemoryRanges vkInvalidateMappedMemoryRanges {};
    PFN_vkGetDeviceMemoryCommitment vkGetDeviceMemoryCommitment {};
    PFN_vkGetBufferMemoryRequirements vkGetBufferMemoryRequirements {};
    PFN_vkBindBufferMemory vkBindBufferMemory {};
    PFN_vkGetImageMemoryRequirements vkGetImageMemoryRequirements {};
    PFN_vkBindImageMemory vkBindImageMemory {};
    PFN_vkGetImageSparseMemoryRequirements vkGetImageSparseMemoryRequirements {};
    PFN_vkGetPhysicalDeviceSparseImageFormatProperties vkGetPhysicalDeviceSparseImageFormatProperties {};
    PFN_vkQueueBindSparse vkQueueBindSparse {};
    PFN_vkCreateFence vkCreateFence {};
    PFN_vkDestroyFence vkDestroyFence {};
    PFN_vkResetFences vkResetFences {};
    PFN_vkGetFenceStatus vkGetFenceStatus {};
    PFN_vkWaitForFences vkWaitForFences {};
    PFN_vkCreateSemaphore vkCreateSemaphore {};
    PFN_vkDestroySemaphore vkDestroySemaphore {};
    PFN_vkCreateEvent vkCreateEvent {};
    PFN_vkDestroyEvent vkDestroyEvent {};
    PFN_vkGetEventStatus vkGetEventStatus {};
    PFN_vkSetEvent vkSetEvent {};
    PFN_vkResetEvent vkResetEvent {};
    PFN_vkCreateQueryPool vkCreateQueryPool {};
    PFN_vkDestroyQueryPool vkDestroyQueryPool {};
    PFN_vkGetQueryPoolResults vkGetQueryPoolResults {};
    PFN_vkResetQueryPool vkResetQueryPool {};
    PFN_vkCreateBuffer vkCreateBuffer {};
    PFN_vkDestroyBuffer vkDestroyBuffer {};
    PFN_vkCreateBufferView vkCreateBufferView {};
    PFN_vkDestroyBufferView vkDestroyBufferView {};
    PFN_vkCreateImage vkCreateImage {};
    PFN_vkDestroyImage vkDestroyImage {};
    PFN_vkGetImageSubresourceLayout vkGetImageSubresourceLayout {};
    PFN_vkCreateImageView vkCreateImageView {};
    PFN_vkDestroyImageView vkDestroyImageView {};
    PFN_vkCreateShaderModule vkCreateShaderModule {};
    PFN_vkDestroyShaderModule vkDestroyShaderModule {};
    PFN_vkCreatePipelineCache vkCreatePipelineCache {};
    PFN_vkDestroyPipelineCache vkDestroyPipelineCache {};
    PFN_vkGetPipelineCacheData vkGetPipelineCacheData {};
    PFN_vkMergePipelineCaches vkMergePipelineCaches {};
    PFN_vkCreateGraphicsPipelines vkCreateGraphicsPipelines {};
    PFN_vkCreateComputePipelines vkCreateComputePipelines {};
    PFN_vkDestroyPipeline vkDestroyPipeline {};
    PFN_vkCreatePipelineLayout vkCreatePipelineLayout {};
    PFN_vkDestroyPipelineLayout vkDestroyPipelineLayout {};
    PFN_vkCreateSampler vkCreateSampler {};
    PFN_vkDestroySampler vkDestroySampler {};
    PFN_vkCreateDescriptorSetLayout vkCreateDescriptorSetLayout {};
    PFN_vkDestroyDescriptorSetLayout vkDestroyDescriptorSetLayout {};
    PFN_vkCreateDescriptorPool vkCreateDescriptorPool {};
    PFN_vkDestroyDescriptorPool vkDestroyDescriptorPool {};
    PFN_vkResetDescriptorPool vkResetDescriptorPool {};
    PFN_vkAllocateDescriptorSets vkAllocateDescriptorSets {};
    PFN_vkFreeDescriptorSets vkFreeDescriptorSets {};
    PFN_vkUpdateDescriptorSets vkUpdateDescriptorSets {};
    PFN_vkCreateFramebuffer vkCreateFramebuffer {};
    PFN_vkDestroyFramebuffer vkDestroyFramebuffer {};
    PFN_vkCreateRenderPass vkCreateRenderPass {};
    PFN_vkDestroyRenderPass vkDestroyRenderPass {};
    PFN_vkGetRenderAreaGranularity vkGetRenderAreaGranularity {};
    PFN_vkGetRenderingAreaGranularity vkGetRenderingAreaGranularity {};
    PFN_vkCreateCommandPool vkCreateCommandPool {};
    PFN_vkDestroyCommandPool vkDestroyCommandPool {};
    PFN_vkResetCommandPool vkResetCommandPool {};
    PFN_vkAllocateCommandBuffers vkAllocateCommandBuffers {};
    PFN_vkFreeCommandBuffers vkFreeCommandBuffers {};
    PFN_vkBeginCommandBuffer vkBeginCommandBuffer {};
    PFN_vkEndCommandBuffer vkEndCommandBuffer {};
    PFN_vkResetCommandBuffer vkResetCommandBuffer {};
    PFN_vkCmdBindPipeline vkCmdBindPipeline {};
    PFN_vkCmdSetAttachmentFeedbackLoopEnableEXT vkCmdSetAttachmentFeedbackLoopEnableEXT {};
    PFN_vkCmdSetViewport vkCmdSetViewport {};
    PFN_vkCmdSetScissor vkCmdSetScissor {};
    PFN_vkCmdSetLineWidth vkCmdSetLineWidth {};
    PFN_vkCmdSetDepthBias vkCmdSetDepthBias {};
    PFN_vkCmdSetBlendConstants vkCmdSetBlendConstants {};
    PFN_vkCmdSetDepthBounds vkCmdSetDepthBounds {};
    PFN_vkCmdSetStencilCompareMask vkCmdSetStencilCompareMask {};
    PFN_vkCmdSetStencilWriteMask vkCmdSetStencilWriteMask {};
    PFN_vkCmdSetStencilReference vkCmdSetStencilReference {};
    PFN_vkCmdBindDescriptorSets vkCmdBindDescriptorSets {};
    PFN_vkCmdBindIndexBuffer vkCmdBindIndexBuffer {};
    PFN_vkCmdBindVertexBuffers vkCmdBindVertexBuffers {};
    PFN_vkCmdDraw vkCmdDraw {};
    PFN_vkCmdDrawIndexed vkCmdDrawIndexed {};
    PFN_vkCmdDrawIndirect vkCmdDrawIndirect {};
    PFN_vkCmdDrawIndexedIndirect vkCmdDrawIndexedIndirect {};
    PFN_vkCmdDispatch vkCmdDispatch {};
    PFN_vkCmdDispatchIndirect vkCmdDispatchIndirect {};
    PFN_vkCmdCopyBuffer vkCmdCopyBuffer {};
    PFN_vkCmdCopyImage vkCmdCopyImage {};
    PFN_vkCmdBlitImage vkCmdBlitImage {};
    PFN_vkCmdCopyBufferToImage vkCmdCopyBufferToImage {};
    PFN_vkCmdCopyImageToBuffer vkCmdCopyImageToBuffer {};
    PFN_vkCmdUpdateBuffer vkCmdUpdateBuffer {};
    PFN_vkCmdFillBuffer vkCmdFillBuffer {};
    PFN_vkCmdClearColorImage vkCmdClearColorImage {};
    PFN_vkCmdClearDepthStencilImage vkCmdClearDepthStencilImage {};
    PFN_vkCmdClearAttachments vkCmdClearAttachments {};
    PFN_vkCmdResolveImage vkCmdResolveImage {};
    PFN_vkCmdSetEvent vkCmdSetEvent {};
    PFN_vkCmdResetEvent vkCmdResetEvent {};
    PFN_vkCmdWaitEvents vkCmdWaitEvents {};
    PFN_vkCmdPipelineBarrier vkCmdPipelineBarrier {};
    PFN_vkCmdBeginQuery vkCmdBeginQuery {};
    PFN_vkCmdEndQuery vkCmdEndQuery {};
    PFN_vkCmdBeginConditionalRenderingEXT vkCmdBeginConditionalRenderingEXT {};
    PFN_vkCmdEndConditionalRenderingEXT vkCmdEndConditionalRenderingEXT {};
    PFN_vkCmdResetQueryPool vkCmdResetQueryPool {};
    PFN_vkCmdWriteTimestamp vkCmdWriteTimestamp {};
    PFN_vkCmdCopyQueryPoolResults vkCmdCopyQueryPoolResults {};
    PFN_vkCmdPushConstants vkCmdPushConstants {};
    PFN_vkCmdBeginRenderPass vkCmdBeginRenderPass {};
    PFN_vkCmdNextSubpass vkCmdNextSubpass {};
    PFN_vkCmdEndRenderPass vkCmdEndRenderPass {};
    PFN_vkCmdExecuteCommands vkCmdExecuteCommands {};
    PFN_vkGetPhysicalDeviceFeatures2 vkGetPhysicalDeviceFeatures2 {};
    PFN_vkGetPhysicalDeviceProperties2 vkGetPhysicalDeviceProperties2 {};
    PFN_vkGetPhysicalDeviceFormatProperties2 vkGetPhysicalDeviceFormatProperties2 {};
    PFN_vkGetPhysicalDeviceImageFormatProperties2 vkGetPhysicalDeviceImageFormatProperties2 {};
    PFN_vkGetPhysicalDeviceQueueFamilyProperties2 vkGetPhysicalDeviceQueueFamilyProperties2 {};
    PFN_vkGetPhysicalDeviceMemoryProperties2 vkGetPhysicalDeviceMemoryProperties2 {};
    PFN_vkGetPhysicalDeviceSparseImageFormatProperties2 vkGetPhysicalDeviceSparseImageFormatProperties2 {};
    PFN_vkCmdPushDescriptorSet vkCmdPushDescriptorSet {};
    PFN_vkTrimCommandPool vkTrimCommandPool {};
    PFN_vkGetPhysicalDeviceExternalBufferProperties vkGetPhysicalDeviceExternalBufferProperties {};
    PFN_vkGetPhysicalDeviceExternalSemaphoreProperties vkGetPhysicalDeviceExternalSemaphoreProperties {};
    PFN_vkGetPhysicalDeviceExternalFenceProperties vkGetPhysicalDeviceExternalFenceProperties {};
    PFN_vkEnumeratePhysicalDeviceGroups vkEnumeratePhysicalDeviceGroups {};
    PFN_vkGetDeviceGroupPeerMemoryFeatures vkGetDeviceGroupPeerMemoryFeatures {};
    PFN_vkBindBufferMemory2 vkBindBufferMemory2 {};
    PFN_vkBindImageMemory2 vkBindImageMemory2 {};
    PFN_vkCmdSetDeviceMask vkCmdSetDeviceMask {};
    PFN_vkCmdDispatchBase vkCmdDispatchBase {};
    PFN_vkCreateDescriptorUpdateTemplate vkCreateDescriptorUpdateTemplate {};
    PFN_vkDestroyDescriptorUpdateTemplate vkDestroyDescriptorUpdateTemplate {};
    PFN_vkCmdSetSampleLocationsEXT vkCmdSetSampleLocationsEXT {};
    PFN_vkGetPhysicalDeviceMultisamplePropertiesEXT vkGetPhysicalDeviceMultisamplePropertiesEXT {};
    PFN_vkGetBufferMemoryRequirements2 vkGetBufferMemoryRequirements2 {};
    PFN_vkGetImageMemoryRequirements2 vkGetImageMemoryRequirements2 {};
    PFN_vkGetImageSparseMemoryRequirements2 vkGetImageSparseMemoryRequirements2 {};
    PFN_vkGetDeviceBufferMemoryRequirements vkGetDeviceBufferMemoryRequirements {};
    PFN_vkGetDeviceImageMemoryRequirements vkGetDeviceImageMemoryRequirements {};
    PFN_vkGetDeviceImageSparseMemoryRequirements vkGetDeviceImageSparseMemoryRequirements {};
    PFN_vkCreateSamplerYcbcrConversion vkCreateSamplerYcbcrConversion {};
    PFN_vkDestroySamplerYcbcrConversion vkDestroySamplerYcbcrConversion {};
    PFN_vkGetDeviceQueue2 vkGetDeviceQueue2 {};
    PFN_vkGetDescriptorSetLayoutSupport vkGetDescriptorSetLayoutSupport {};
    PFN_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR vkGetPhysicalDeviceCalibrateableTimeDomainsKHR {};
    PFN_vkGetCalibratedTimestampsKHR vkGetCalibratedTimestampsKHR {};
    PFN_vkCreateRenderPass2 vkCreateRenderPass2 {};
    PFN_vkCmdBeginRenderPass2 vkCmdBeginRenderPass2 {};
    PFN_vkCmdNextSubpass2 vkCmdNextSubpass2 {};
    PFN_vkCmdEndRenderPass2 vkCmdEndRenderPass2 {};
    PFN_vkGetSemaphoreCounterValue vkGetSemaphoreCounterValue {};
    PFN_vkWaitSemaphores vkWaitSemaphores {};
    PFN_vkSignalSemaphore vkSignalSemaphore {};
    PFN_vkCmdDrawIndirectCount vkCmdDrawIndirectCount {};
    PFN_vkCmdDrawIndexedIndirectCount vkCmdDrawIndexedIndirectCount {};
    PFN_vkCmdBindTransformFeedbackBuffersEXT vkCmdBindTransformFeedbackBuffersEXT {};
    PFN_vkCmdBeginTransformFeedbackEXT vkCmdBeginTransformFeedbackEXT {};
    PFN_vkCmdEndTransformFeedbackEXT vkCmdEndTransformFeedbackEXT {};
    PFN_vkCmdBeginQueryIndexedEXT vkCmdBeginQueryIndexedEXT {};
    PFN_vkCmdEndQueryIndexedEXT vkCmdEndQueryIndexedEXT {};
    PFN_vkCmdDrawIndirectByteCountEXT vkCmdDrawIndirectByteCountEXT {};
    PFN_vkCmdDrawMeshTasksEXT vkCmdDrawMeshTasksEXT {};
    PFN_vkCmdDrawMeshTasksIndirectEXT vkCmdDrawMeshTasksIndirectEXT {};
    PFN_vkGetBufferOpaqueCaptureAddress vkGetBufferOpaqueCaptureAddress {};
    PFN_vkGetBufferDeviceAddress vkGetBufferDeviceAddress {};
    PFN_vkGetDeviceMemoryOpaqueCaptureAddress vkGetDeviceMemoryOpaqueCaptureAddress {};
    PFN_vkCmdSetLineStipple vkCmdSetLineStipple {};
    PFN_vkGetPhysicalDeviceToolProperties vkGetPhysicalDeviceToolProperties {};
    PFN_vkCmdSetCullMode vkCmdSetCullMode {};
    PFN_vkCmdSetFrontFace vkCmdSetFrontFace {};
    PFN_vkCmdSetPrimitiveTopology vkCmdSetPrimitiveTopology {};
    PFN_vkCmdSetViewportWithCount vkCmdSetViewportWithCount {};
    PFN_vkCmdSetScissorWithCount vkCmdSetScissorWithCount {};
    PFN_vkCmdBindIndexBuffer2 vkCmdBindIndexBuffer2 {};
    PFN_vkCmdBindVertexBuffers2 vkCmdBindVertexBuffers2 {};
    PFN_vkCmdSetDepthTestEnable vkCmdSetDepthTestEnable {};
    PFN_vkCmdSetDepthWriteEnable vkCmdSetDepthWriteEnable {};
    PFN_vkCmdSetDepthCompareOp vkCmdSetDepthCompareOp {};
    PFN_vkCmdSetDepthBoundsTestEnable vkCmdSetDepthBoundsTestEnable {};
    PFN_vkCmdSetStencilTestEnable vkCmdSetStencilTestEnable {};
    PFN_vkCmdSetStencilOp vkCmdSetStencilOp {};
    PFN_vkCmdSetRasterizerDiscardEnable vkCmdSetRasterizerDiscardEnable {};
    PFN_vkCmdSetDepthBiasEnable vkCmdSetDepthBiasEnable {};
    PFN_vkCmdSetPrimitiveRestartEnable vkCmdSetPrimitiveRestartEnable {};
    PFN_vkCmdSetDepthClampEnableEXT vkCmdSetDepthClampEnableEXT {};
    PFN_vkCmdSetPolygonModeEXT vkCmdSetPolygonModeEXT {};
    PFN_vkCmdSetRasterizationSamplesEXT vkCmdSetRasterizationSamplesEXT {};
    PFN_vkCmdSetSampleMaskEXT vkCmdSetSampleMaskEXT {};
    PFN_vkCmdSetAlphaToCoverageEnableEXT vkCmdSetAlphaToCoverageEnableEXT {};
    PFN_vkCmdSetAlphaToOneEnableEXT vkCmdSetAlphaToOneEnableEXT {};
    PFN_vkCmdSetLogicOpEnableEXT vkCmdSetLogicOpEnableEXT {};
    PFN_vkCmdSetColorBlendEnableEXT vkCmdSetColorBlendEnableEXT {};
    PFN_vkCmdSetColorBlendEquationEXT vkCmdSetColorBlendEquationEXT {};
    PFN_vkCmdSetColorWriteMaskEXT vkCmdSetColorWriteMaskEXT {};
    PFN_vkCmdSetRasterizationStreamEXT vkCmdSetRasterizationStreamEXT {};
    PFN_vkCmdSetConservativeRasterizationModeEXT vkCmdSetConservativeRasterizationModeEXT {};
    PFN_vkCmdSetExtraPrimitiveOverestimationSizeEXT vkCmdSetExtraPrimitiveOverestimationSizeEXT {};
    PFN_vkCmdSetDepthClipEnableEXT vkCmdSetDepthClipEnableEXT {};
    PFN_vkCmdSetSampleLocationsEnableEXT vkCmdSetSampleLocationsEnableEXT {};
    PFN_vkCmdSetColorBlendAdvancedEXT vkCmdSetColorBlendAdvancedEXT {};
    PFN_vkCmdSetProvokingVertexModeEXT vkCmdSetProvokingVertexModeEXT {};
    PFN_vkCmdSetDepthClipNegativeOneToOneEXT vkCmdSetDepthClipNegativeOneToOneEXT {};
    PFN_vkCreatePrivateDataSlot vkCreatePrivateDataSlot {};
    PFN_vkDestroyPrivateDataSlot vkDestroyPrivateDataSlot {};
    PFN_vkSetPrivateData vkSetPrivateData {};
    PFN_vkGetPrivateData vkGetPrivateData {};
    PFN_vkCmdCopyBuffer2 vkCmdCopyBuffer2 {};
    PFN_vkCmdCopyImage2 vkCmdCopyImage2 {};
    PFN_vkCmdBlitImage2 vkCmdBlitImage2 {};
    PFN_vkCmdCopyBufferToImage2 vkCmdCopyBufferToImage2 {};
    PFN_vkCmdCopyImageToBuffer2 vkCmdCopyImageToBuffer2 {};
    PFN_vkCmdResolveImage2 vkCmdResolveImage2 {};
    PFN_vkCmdSetFragmentShadingRateKHR vkCmdSetFragmentShadingRateKHR {};
    PFN_vkGetPhysicalDeviceFragmentShadingRatesKHR vkGetPhysicalDeviceFragmentShadingRatesKHR {};
    PFN_vkCmdSetVertexInputEXT vkCmdSetVertexInputEXT {};
    PFN_vkCmdSetColorWriteEnableEXT vkCmdSetColorWriteEnableEXT {};
    PFN_vkCmdSetEvent2 vkCmdSetEvent2 {};
    PFN_vkCmdResetEvent2 vkCmdResetEvent2 {};
    PFN_vkCmdWaitEvents2 vkCmdWaitEvents2 {};
    PFN_vkCmdPipelineBarrier2 vkCmdPipelineBarrier2 {};
    PFN_vkQueueSubmit2 vkQueueSubmit2 {};
    PFN_vkCmdWriteTimestamp2 vkCmdWriteTimestamp2 {};
    PFN_vkCopyImageToImage vkCopyImageToImage {};
    PFN_vkTransitionImageLayout vkTransitionImageLayout {};
    PFN_vkCmdBeginRendering vkCmdBeginRendering {};
    PFN_vkCmdEndRendering vkCmdEndRendering {};
    PFN_vkGetImageSubresourceLayout2 vkGetImageSubresourceLayout2 {};
    PFN_vkCmdSetDepthBias2EXT vkCmdSetDepthBias2EXT {};
    PFN_vkGetDeviceImageSubresourceLayout vkGetDeviceImageSubresourceLayout {};
    PFN_vkUnmapMemory2 vkUnmapMemory2 {};
    PFN_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR {};
    PFN_vkCmdBindDescriptorSets2 vkCmdBindDescriptorSets2 {};
    PFN_vkCmdPushConstants2 vkCmdPushConstants2 {};
    PFN_vkCmdPushDescriptorSet2 vkCmdPushDescriptorSet2 {};
    PFN_vkCmdSetRenderingAttachmentLocations vkCmdSetRenderingAttachmentLocations {};
    PFN_vkCmdSetRenderingInputAttachmentIndices vkCmdSetRenderingInputAttachmentIndices {};
    PFN_vkCmdSetDepthClampRangeEXT vkCmdSetDepthClampRangeEXT {};

    // Each with its name: `find("vkCreateBuffer", function)`.
    void each(auto find) {
        find("vkCreateInstance", vkCreateInstance);
        find("vkDestroyInstance", vkDestroyInstance);
        find("vkEnumeratePhysicalDevices", vkEnumeratePhysicalDevices);
        find("vkGetPhysicalDeviceProperties", vkGetPhysicalDeviceProperties);
        find("vkGetPhysicalDeviceQueueFamilyProperties", vkGetPhysicalDeviceQueueFamilyProperties);
        find("vkGetPhysicalDeviceMemoryProperties", vkGetPhysicalDeviceMemoryProperties);
        find("vkGetPhysicalDeviceFeatures", vkGetPhysicalDeviceFeatures);
        find("vkGetPhysicalDeviceFormatProperties", vkGetPhysicalDeviceFormatProperties);
        find("vkGetPhysicalDeviceImageFormatProperties", vkGetPhysicalDeviceImageFormatProperties);
        find("vkCreateDevice", vkCreateDevice);
        find("vkDestroyDevice", vkDestroyDevice);
        find("vkEnumerateInstanceVersion", vkEnumerateInstanceVersion);
        find("vkEnumerateInstanceLayerProperties", vkEnumerateInstanceLayerProperties);
        find("vkEnumerateInstanceExtensionProperties", vkEnumerateInstanceExtensionProperties);
        find("vkEnumerateDeviceLayerProperties", vkEnumerateDeviceLayerProperties);
        find("vkEnumerateDeviceExtensionProperties", vkEnumerateDeviceExtensionProperties);
        find("vkGetDeviceQueue", vkGetDeviceQueue);
        find("vkQueueSubmit", vkQueueSubmit);
        find("vkQueueWaitIdle", vkQueueWaitIdle);
        find("vkDeviceWaitIdle", vkDeviceWaitIdle);
        find("vkAllocateMemory", vkAllocateMemory);
        find("vkFreeMemory", vkFreeMemory);
        find("vkUnmapMemory", vkUnmapMemory);
        find("vkFlushMappedMemoryRanges", vkFlushMappedMemoryRanges);
        find("vkInvalidateMappedMemoryRanges", vkInvalidateMappedMemoryRanges);
        find("vkGetDeviceMemoryCommitment", vkGetDeviceMemoryCommitment);
        find("vkGetBufferMemoryRequirements", vkGetBufferMemoryRequirements);
        find("vkBindBufferMemory", vkBindBufferMemory);
        find("vkGetImageMemoryRequirements", vkGetImageMemoryRequirements);
        find("vkBindImageMemory", vkBindImageMemory);
        find("vkGetImageSparseMemoryRequirements", vkGetImageSparseMemoryRequirements);
        find("vkGetPhysicalDeviceSparseImageFormatProperties", vkGetPhysicalDeviceSparseImageFormatProperties);
        find("vkQueueBindSparse", vkQueueBindSparse);
        find("vkCreateFence", vkCreateFence);
        find("vkDestroyFence", vkDestroyFence);
        find("vkResetFences", vkResetFences);
        find("vkGetFenceStatus", vkGetFenceStatus);
        find("vkWaitForFences", vkWaitForFences);
        find("vkCreateSemaphore", vkCreateSemaphore);
        find("vkDestroySemaphore", vkDestroySemaphore);
        find("vkCreateEvent", vkCreateEvent);
        find("vkDestroyEvent", vkDestroyEvent);
        find("vkGetEventStatus", vkGetEventStatus);
        find("vkSetEvent", vkSetEvent);
        find("vkResetEvent", vkResetEvent);
        find("vkCreateQueryPool", vkCreateQueryPool);
        find("vkDestroyQueryPool", vkDestroyQueryPool);
        find("vkGetQueryPoolResults", vkGetQueryPoolResults);
        find("vkResetQueryPool", vkResetQueryPool);
        find("vkCreateBuffer", vkCreateBuffer);
        find("vkDestroyBuffer", vkDestroyBuffer);
        find("vkCreateBufferView", vkCreateBufferView);
        find("vkDestroyBufferView", vkDestroyBufferView);
        find("vkCreateImage", vkCreateImage);
        find("vkDestroyImage", vkDestroyImage);
        find("vkGetImageSubresourceLayout", vkGetImageSubresourceLayout);
        find("vkCreateImageView", vkCreateImageView);
        find("vkDestroyImageView", vkDestroyImageView);
        find("vkCreateShaderModule", vkCreateShaderModule);
        find("vkDestroyShaderModule", vkDestroyShaderModule);
        find("vkCreatePipelineCache", vkCreatePipelineCache);
        find("vkDestroyPipelineCache", vkDestroyPipelineCache);
        find("vkGetPipelineCacheData", vkGetPipelineCacheData);
        find("vkMergePipelineCaches", vkMergePipelineCaches);
        find("vkCreateGraphicsPipelines", vkCreateGraphicsPipelines);
        find("vkCreateComputePipelines", vkCreateComputePipelines);
        find("vkDestroyPipeline", vkDestroyPipeline);
        find("vkCreatePipelineLayout", vkCreatePipelineLayout);
        find("vkDestroyPipelineLayout", vkDestroyPipelineLayout);
        find("vkCreateSampler", vkCreateSampler);
        find("vkDestroySampler", vkDestroySampler);
        find("vkCreateDescriptorSetLayout", vkCreateDescriptorSetLayout);
        find("vkDestroyDescriptorSetLayout", vkDestroyDescriptorSetLayout);
        find("vkCreateDescriptorPool", vkCreateDescriptorPool);
        find("vkDestroyDescriptorPool", vkDestroyDescriptorPool);
        find("vkResetDescriptorPool", vkResetDescriptorPool);
        find("vkAllocateDescriptorSets", vkAllocateDescriptorSets);
        find("vkFreeDescriptorSets", vkFreeDescriptorSets);
        find("vkUpdateDescriptorSets", vkUpdateDescriptorSets);
        find("vkCreateFramebuffer", vkCreateFramebuffer);
        find("vkDestroyFramebuffer", vkDestroyFramebuffer);
        find("vkCreateRenderPass", vkCreateRenderPass);
        find("vkDestroyRenderPass", vkDestroyRenderPass);
        find("vkGetRenderAreaGranularity", vkGetRenderAreaGranularity);
        find("vkGetRenderingAreaGranularity", vkGetRenderingAreaGranularity);
        find("vkCreateCommandPool", vkCreateCommandPool);
        find("vkDestroyCommandPool", vkDestroyCommandPool);
        find("vkResetCommandPool", vkResetCommandPool);
        find("vkAllocateCommandBuffers", vkAllocateCommandBuffers);
        find("vkFreeCommandBuffers", vkFreeCommandBuffers);
        find("vkBeginCommandBuffer", vkBeginCommandBuffer);
        find("vkEndCommandBuffer", vkEndCommandBuffer);
        find("vkResetCommandBuffer", vkResetCommandBuffer);
        find("vkCmdBindPipeline", vkCmdBindPipeline);
        find("vkCmdSetAttachmentFeedbackLoopEnableEXT", vkCmdSetAttachmentFeedbackLoopEnableEXT);
        find("vkCmdSetViewport", vkCmdSetViewport);
        find("vkCmdSetScissor", vkCmdSetScissor);
        find("vkCmdSetLineWidth", vkCmdSetLineWidth);
        find("vkCmdSetDepthBias", vkCmdSetDepthBias);
        find("vkCmdSetBlendConstants", vkCmdSetBlendConstants);
        find("vkCmdSetDepthBounds", vkCmdSetDepthBounds);
        find("vkCmdSetStencilCompareMask", vkCmdSetStencilCompareMask);
        find("vkCmdSetStencilWriteMask", vkCmdSetStencilWriteMask);
        find("vkCmdSetStencilReference", vkCmdSetStencilReference);
        find("vkCmdBindDescriptorSets", vkCmdBindDescriptorSets);
        find("vkCmdBindIndexBuffer", vkCmdBindIndexBuffer);
        find("vkCmdBindVertexBuffers", vkCmdBindVertexBuffers);
        find("vkCmdDraw", vkCmdDraw);
        find("vkCmdDrawIndexed", vkCmdDrawIndexed);
        find("vkCmdDrawIndirect", vkCmdDrawIndirect);
        find("vkCmdDrawIndexedIndirect", vkCmdDrawIndexedIndirect);
        find("vkCmdDispatch", vkCmdDispatch);
        find("vkCmdDispatchIndirect", vkCmdDispatchIndirect);
        find("vkCmdCopyBuffer", vkCmdCopyBuffer);
        find("vkCmdCopyImage", vkCmdCopyImage);
        find("vkCmdBlitImage", vkCmdBlitImage);
        find("vkCmdCopyBufferToImage", vkCmdCopyBufferToImage);
        find("vkCmdCopyImageToBuffer", vkCmdCopyImageToBuffer);
        find("vkCmdUpdateBuffer", vkCmdUpdateBuffer);
        find("vkCmdFillBuffer", vkCmdFillBuffer);
        find("vkCmdClearColorImage", vkCmdClearColorImage);
        find("vkCmdClearDepthStencilImage", vkCmdClearDepthStencilImage);
        find("vkCmdClearAttachments", vkCmdClearAttachments);
        find("vkCmdResolveImage", vkCmdResolveImage);
        find("vkCmdSetEvent", vkCmdSetEvent);
        find("vkCmdResetEvent", vkCmdResetEvent);
        find("vkCmdWaitEvents", vkCmdWaitEvents);
        find("vkCmdPipelineBarrier", vkCmdPipelineBarrier);
        find("vkCmdBeginQuery", vkCmdBeginQuery);
        find("vkCmdEndQuery", vkCmdEndQuery);
        find("vkCmdBeginConditionalRenderingEXT", vkCmdBeginConditionalRenderingEXT);
        find("vkCmdEndConditionalRenderingEXT", vkCmdEndConditionalRenderingEXT);
        find("vkCmdResetQueryPool", vkCmdResetQueryPool);
        find("vkCmdWriteTimestamp", vkCmdWriteTimestamp);
        find("vkCmdCopyQueryPoolResults", vkCmdCopyQueryPoolResults);
        find("vkCmdPushConstants", vkCmdPushConstants);
        find("vkCmdBeginRenderPass", vkCmdBeginRenderPass);
        find("vkCmdNextSubpass", vkCmdNextSubpass);
        find("vkCmdEndRenderPass", vkCmdEndRenderPass);
        find("vkCmdExecuteCommands", vkCmdExecuteCommands);
        find("vkGetPhysicalDeviceFeatures2", vkGetPhysicalDeviceFeatures2);
        find("vkGetPhysicalDeviceProperties2", vkGetPhysicalDeviceProperties2);
        find("vkGetPhysicalDeviceFormatProperties2", vkGetPhysicalDeviceFormatProperties2);
        find("vkGetPhysicalDeviceImageFormatProperties2", vkGetPhysicalDeviceImageFormatProperties2);
        find("vkGetPhysicalDeviceQueueFamilyProperties2", vkGetPhysicalDeviceQueueFamilyProperties2);
        find("vkGetPhysicalDeviceMemoryProperties2", vkGetPhysicalDeviceMemoryProperties2);
        find("vkGetPhysicalDeviceSparseImageFormatProperties2", vkGetPhysicalDeviceSparseImageFormatProperties2);
        find("vkCmdPushDescriptorSet", vkCmdPushDescriptorSet);
        find("vkTrimCommandPool", vkTrimCommandPool);
        find("vkGetPhysicalDeviceExternalBufferProperties", vkGetPhysicalDeviceExternalBufferProperties);
        find("vkGetPhysicalDeviceExternalSemaphoreProperties", vkGetPhysicalDeviceExternalSemaphoreProperties);
        find("vkGetPhysicalDeviceExternalFenceProperties", vkGetPhysicalDeviceExternalFenceProperties);
        find("vkEnumeratePhysicalDeviceGroups", vkEnumeratePhysicalDeviceGroups);
        find("vkGetDeviceGroupPeerMemoryFeatures", vkGetDeviceGroupPeerMemoryFeatures);
        find("vkBindBufferMemory2", vkBindBufferMemory2);
        find("vkBindImageMemory2", vkBindImageMemory2);
        find("vkCmdSetDeviceMask", vkCmdSetDeviceMask);
        find("vkCmdDispatchBase", vkCmdDispatchBase);
        find("vkCreateDescriptorUpdateTemplate", vkCreateDescriptorUpdateTemplate);
        find("vkDestroyDescriptorUpdateTemplate", vkDestroyDescriptorUpdateTemplate);
        find("vkCmdSetSampleLocationsEXT", vkCmdSetSampleLocationsEXT);
        find("vkGetPhysicalDeviceMultisamplePropertiesEXT", vkGetPhysicalDeviceMultisamplePropertiesEXT);
        find("vkGetBufferMemoryRequirements2", vkGetBufferMemoryRequirements2);
        find("vkGetImageMemoryRequirements2", vkGetImageMemoryRequirements2);
        find("vkGetImageSparseMemoryRequirements2", vkGetImageSparseMemoryRequirements2);
        find("vkGetDeviceBufferMemoryRequirements", vkGetDeviceBufferMemoryRequirements);
        find("vkGetDeviceImageMemoryRequirements", vkGetDeviceImageMemoryRequirements);
        find("vkGetDeviceImageSparseMemoryRequirements", vkGetDeviceImageSparseMemoryRequirements);
        find("vkCreateSamplerYcbcrConversion", vkCreateSamplerYcbcrConversion);
        find("vkDestroySamplerYcbcrConversion", vkDestroySamplerYcbcrConversion);
        find("vkGetDeviceQueue2", vkGetDeviceQueue2);
        find("vkGetDescriptorSetLayoutSupport", vkGetDescriptorSetLayoutSupport);
        find("vkGetPhysicalDeviceCalibrateableTimeDomainsKHR", vkGetPhysicalDeviceCalibrateableTimeDomainsKHR);
        find("vkGetCalibratedTimestampsKHR", vkGetCalibratedTimestampsKHR);
        find("vkCreateRenderPass2", vkCreateRenderPass2);
        find("vkCmdBeginRenderPass2", vkCmdBeginRenderPass2);
        find("vkCmdNextSubpass2", vkCmdNextSubpass2);
        find("vkCmdEndRenderPass2", vkCmdEndRenderPass2);
        find("vkGetSemaphoreCounterValue", vkGetSemaphoreCounterValue);
        find("vkWaitSemaphores", vkWaitSemaphores);
        find("vkSignalSemaphore", vkSignalSemaphore);
        find("vkCmdDrawIndirectCount", vkCmdDrawIndirectCount);
        find("vkCmdDrawIndexedIndirectCount", vkCmdDrawIndexedIndirectCount);
        find("vkCmdBindTransformFeedbackBuffersEXT", vkCmdBindTransformFeedbackBuffersEXT);
        find("vkCmdBeginTransformFeedbackEXT", vkCmdBeginTransformFeedbackEXT);
        find("vkCmdEndTransformFeedbackEXT", vkCmdEndTransformFeedbackEXT);
        find("vkCmdBeginQueryIndexedEXT", vkCmdBeginQueryIndexedEXT);
        find("vkCmdEndQueryIndexedEXT", vkCmdEndQueryIndexedEXT);
        find("vkCmdDrawIndirectByteCountEXT", vkCmdDrawIndirectByteCountEXT);
        find("vkCmdDrawMeshTasksEXT", vkCmdDrawMeshTasksEXT);
        find("vkCmdDrawMeshTasksIndirectEXT", vkCmdDrawMeshTasksIndirectEXT);
        find("vkGetBufferOpaqueCaptureAddress", vkGetBufferOpaqueCaptureAddress);
        find("vkGetBufferDeviceAddress", vkGetBufferDeviceAddress);
        find("vkGetDeviceMemoryOpaqueCaptureAddress", vkGetDeviceMemoryOpaqueCaptureAddress);
        find("vkCmdSetLineStipple", vkCmdSetLineStipple);
        find("vkGetPhysicalDeviceToolProperties", vkGetPhysicalDeviceToolProperties);
        find("vkCmdSetCullMode", vkCmdSetCullMode);
        find("vkCmdSetFrontFace", vkCmdSetFrontFace);
        find("vkCmdSetPrimitiveTopology", vkCmdSetPrimitiveTopology);
        find("vkCmdSetViewportWithCount", vkCmdSetViewportWithCount);
        find("vkCmdSetScissorWithCount", vkCmdSetScissorWithCount);
        find("vkCmdBindIndexBuffer2", vkCmdBindIndexBuffer2);
        find("vkCmdBindVertexBuffers2", vkCmdBindVertexBuffers2);
        find("vkCmdSetDepthTestEnable", vkCmdSetDepthTestEnable);
        find("vkCmdSetDepthWriteEnable", vkCmdSetDepthWriteEnable);
        find("vkCmdSetDepthCompareOp", vkCmdSetDepthCompareOp);
        find("vkCmdSetDepthBoundsTestEnable", vkCmdSetDepthBoundsTestEnable);
        find("vkCmdSetStencilTestEnable", vkCmdSetStencilTestEnable);
        find("vkCmdSetStencilOp", vkCmdSetStencilOp);
        find("vkCmdSetRasterizerDiscardEnable", vkCmdSetRasterizerDiscardEnable);
        find("vkCmdSetDepthBiasEnable", vkCmdSetDepthBiasEnable);
        find("vkCmdSetPrimitiveRestartEnable", vkCmdSetPrimitiveRestartEnable);
        find("vkCmdSetDepthClampEnableEXT", vkCmdSetDepthClampEnableEXT);
        find("vkCmdSetPolygonModeEXT", vkCmdSetPolygonModeEXT);
        find("vkCmdSetRasterizationSamplesEXT", vkCmdSetRasterizationSamplesEXT);
        find("vkCmdSetSampleMaskEXT", vkCmdSetSampleMaskEXT);
        find("vkCmdSetAlphaToCoverageEnableEXT", vkCmdSetAlphaToCoverageEnableEXT);
        find("vkCmdSetAlphaToOneEnableEXT", vkCmdSetAlphaToOneEnableEXT);
        find("vkCmdSetLogicOpEnableEXT", vkCmdSetLogicOpEnableEXT);
        find("vkCmdSetColorBlendEnableEXT", vkCmdSetColorBlendEnableEXT);
        find("vkCmdSetColorBlendEquationEXT", vkCmdSetColorBlendEquationEXT);
        find("vkCmdSetColorWriteMaskEXT", vkCmdSetColorWriteMaskEXT);
        find("vkCmdSetRasterizationStreamEXT", vkCmdSetRasterizationStreamEXT);
        find("vkCmdSetConservativeRasterizationModeEXT", vkCmdSetConservativeRasterizationModeEXT);
        find("vkCmdSetExtraPrimitiveOverestimationSizeEXT", vkCmdSetExtraPrimitiveOverestimationSizeEXT);
        find("vkCmdSetDepthClipEnableEXT", vkCmdSetDepthClipEnableEXT);
        find("vkCmdSetSampleLocationsEnableEXT", vkCmdSetSampleLocationsEnableEXT);
        find("vkCmdSetColorBlendAdvancedEXT", vkCmdSetColorBlendAdvancedEXT);
        find("vkCmdSetProvokingVertexModeEXT", vkCmdSetProvokingVertexModeEXT);
        find("vkCmdSetDepthClipNegativeOneToOneEXT", vkCmdSetDepthClipNegativeOneToOneEXT);
        find("vkCreatePrivateDataSlot", vkCreatePrivateDataSlot);
        find("vkDestroyPrivateDataSlot", vkDestroyPrivateDataSlot);
        find("vkSetPrivateData", vkSetPrivateData);
        find("vkGetPrivateData", vkGetPrivateData);
        find("vkCmdCopyBuffer2", vkCmdCopyBuffer2);
        find("vkCmdCopyImage2", vkCmdCopyImage2);
        find("vkCmdBlitImage2", vkCmdBlitImage2);
        find("vkCmdCopyBufferToImage2", vkCmdCopyBufferToImage2);
        find("vkCmdCopyImageToBuffer2", vkCmdCopyImageToBuffer2);
        find("vkCmdResolveImage2", vkCmdResolveImage2);
        find("vkCmdSetFragmentShadingRateKHR", vkCmdSetFragmentShadingRateKHR);
        find("vkGetPhysicalDeviceFragmentShadingRatesKHR", vkGetPhysicalDeviceFragmentShadingRatesKHR);
        find("vkCmdSetVertexInputEXT", vkCmdSetVertexInputEXT);
        find("vkCmdSetColorWriteEnableEXT", vkCmdSetColorWriteEnableEXT);
        find("vkCmdSetEvent2", vkCmdSetEvent2);
        find("vkCmdResetEvent2", vkCmdResetEvent2);
        find("vkCmdWaitEvents2", vkCmdWaitEvents2);
        find("vkCmdPipelineBarrier2", vkCmdPipelineBarrier2);
        find("vkQueueSubmit2", vkQueueSubmit2);
        find("vkCmdWriteTimestamp2", vkCmdWriteTimestamp2);
        find("vkCopyImageToImage", vkCopyImageToImage);
        find("vkTransitionImageLayout", vkTransitionImageLayout);
        find("vkCmdBeginRendering", vkCmdBeginRendering);
        find("vkCmdEndRendering", vkCmdEndRendering);
        find("vkGetImageSubresourceLayout2", vkGetImageSubresourceLayout2);
        find("vkCmdSetDepthBias2EXT", vkCmdSetDepthBias2EXT);
        find("vkGetDeviceImageSubresourceLayout", vkGetDeviceImageSubresourceLayout);
        find("vkUnmapMemory2", vkUnmapMemory2);
        find("vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR", vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR);
        find("vkCmdBindDescriptorSets2", vkCmdBindDescriptorSets2);
        find("vkCmdPushConstants2", vkCmdPushConstants2);
        find("vkCmdPushDescriptorSet2", vkCmdPushDescriptorSet2);
        find("vkCmdSetRenderingAttachmentLocations", vkCmdSetRenderingAttachmentLocations);
        find("vkCmdSetRenderingInputAttachmentIndices", vkCmdSetRenderingInputAttachmentIndices);
        find("vkCmdSetDepthClampRangeEXT", vkCmdSetDepthClampRangeEXT);
    }
};

}  // namespace luban::venus
