// Made from Khronos' registry, version 1.4.357, by tools/generate/generate.py; not written by hand.
//
// luban.venus.commands: each command of Vulkan as a struct of what it is given and gives (`kAnswers`: whether it gives
// anything), by the command's own name. `each` goes through it for a coder (luban.venus.coder); `call` has a driver's function
// carry it out, and says whether it has one.
module;
#include <vulkan/vulkan_core.h>
export module luban.venus.commands;

import std;
import luban.venus.coder;
import luban.venus.structs;

export namespace luban::venus::command {

struct vkCreateInstance {
    static constexpr std::int32_t kNumber = 0;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    const VkInstanceCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkInstance* pInstance {};
    static void each(auto& c, auto& a) {
        c.in([&] { c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pInstance); });
    }
    using Function = PFN_vkCreateInstance;
    static constexpr const char* kName = "vkCreateInstance";
    static bool call(const auto& vk, vkCreateInstance& a) {
        return vk.vkCreateInstance && (a.ret = vk.vkCreateInstance(a.pCreateInfo, a.pAllocator, a.pInstance), true);
    }
};
struct vkDestroyInstance {
    static constexpr std::int32_t kNumber = 1;
    static constexpr bool kAnswers = false;
    VkInstance instance {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.instance); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyInstance;
    static constexpr const char* kName = "vkDestroyInstance";
    static bool call(const auto& vk, vkDestroyInstance& a) {
        return vk.vkDestroyInstance && (vk.vkDestroyInstance(a.instance, a.pAllocator), true);
    }
};
struct vkEnumeratePhysicalDevices {
    static constexpr std::int32_t kNumber = 2;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkInstance instance {};
    uint32_t* pPhysicalDeviceCount {};
    VkPhysicalDevice* pPhysicalDevices {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.instance); });
        c.both([&] { c.one(a.pPhysicalDeviceCount); });
        c.out([&] { c.maybe_many(a.pPhysicalDevices, (a.pPhysicalDeviceCount ? *a.pPhysicalDeviceCount : 0)); });
    }
    using Function = PFN_vkEnumeratePhysicalDevices;
    static constexpr const char* kName = "vkEnumeratePhysicalDevices";
    static bool call(const auto& vk, vkEnumeratePhysicalDevices& a) {
        return vk.vkEnumeratePhysicalDevices && (a.ret = vk.vkEnumeratePhysicalDevices(a.instance, a.pPhysicalDeviceCount, a.pPhysicalDevices), true);
    }
};
struct vkGetPhysicalDeviceProperties {
    static constexpr std::int32_t kNumber = 6;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceProperties& a) {
        return vk.vkGetPhysicalDeviceProperties && (vk.vkGetPhysicalDeviceProperties(a.physicalDevice, a.pProperties), true);
    }
};
struct vkGetPhysicalDeviceQueueFamilyProperties {
    static constexpr std::int32_t kNumber = 7;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetPhysicalDeviceQueueFamilyProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceQueueFamilyProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceQueueFamilyProperties& a) {
        return vk.vkGetPhysicalDeviceQueueFamilyProperties && (vk.vkGetPhysicalDeviceQueueFamilyProperties(a.physicalDevice, a.pQueueFamilyPropertyCount, a.pQueueFamilyProperties), true);
    }
};
struct vkGetPhysicalDeviceMemoryProperties {
    static constexpr std::int32_t kNumber = 8;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceMemoryProperties* pMemoryProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pMemoryProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceMemoryProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceMemoryProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceMemoryProperties& a) {
        return vk.vkGetPhysicalDeviceMemoryProperties && (vk.vkGetPhysicalDeviceMemoryProperties(a.physicalDevice, a.pMemoryProperties), true);
    }
};
struct vkGetPhysicalDeviceFeatures {
    static constexpr std::int32_t kNumber = 3;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceFeatures* pFeatures {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pFeatures); });
    }
    using Function = PFN_vkGetPhysicalDeviceFeatures;
    static constexpr const char* kName = "vkGetPhysicalDeviceFeatures";
    static bool call(const auto& vk, vkGetPhysicalDeviceFeatures& a) {
        return vk.vkGetPhysicalDeviceFeatures && (vk.vkGetPhysicalDeviceFeatures(a.physicalDevice, a.pFeatures), true);
    }
};
struct vkGetPhysicalDeviceFormatProperties {
    static constexpr std::int32_t kNumber = 4;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    VkFormat format {};
    VkFormatProperties* pFormatProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice, a.format); });
        c.out([&] { c.one(a.pFormatProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceFormatProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceFormatProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceFormatProperties& a) {
        return vk.vkGetPhysicalDeviceFormatProperties && (vk.vkGetPhysicalDeviceFormatProperties(a.physicalDevice, a.format, a.pFormatProperties), true);
    }
};
struct vkGetPhysicalDeviceImageFormatProperties {
    static constexpr std::int32_t kNumber = 5;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetPhysicalDeviceImageFormatProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceImageFormatProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceImageFormatProperties& a) {
        return vk.vkGetPhysicalDeviceImageFormatProperties && (a.ret = vk.vkGetPhysicalDeviceImageFormatProperties(a.physicalDevice, a.format, a.type, a.tiling, a.usage, a.flags, a.pImageFormatProperties), true);
    }
};
struct vkCreateDevice {
    static constexpr std::int32_t kNumber = 11;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    const VkDeviceCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDevice* pDevice {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pDevice); });
    }
    using Function = PFN_vkCreateDevice;
    static constexpr const char* kName = "vkCreateDevice";
    static bool call(const auto& vk, vkCreateDevice& a) {
        return vk.vkCreateDevice && (a.ret = vk.vkCreateDevice(a.physicalDevice, a.pCreateInfo, a.pAllocator, a.pDevice), true);
    }
};
struct vkDestroyDevice {
    static constexpr std::int32_t kNumber = 12;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyDevice;
    static constexpr const char* kName = "vkDestroyDevice";
    static bool call(const auto& vk, vkDestroyDevice& a) {
        return vk.vkDestroyDevice && (vk.vkDestroyDevice(a.device, a.pAllocator), true);
    }
};
struct vkEnumerateInstanceVersion {
    static constexpr std::int32_t kNumber = 137;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    uint32_t* pApiVersion {};
    static void each(auto& c, auto& a) {
        c.out([&] { c.one(a.pApiVersion); });
    }
    using Function = PFN_vkEnumerateInstanceVersion;
    static constexpr const char* kName = "vkEnumerateInstanceVersion";
    static bool call(const auto& vk, vkEnumerateInstanceVersion& a) {
        return vk.vkEnumerateInstanceVersion && (a.ret = vk.vkEnumerateInstanceVersion(a.pApiVersion), true);
    }
};
struct vkEnumerateInstanceLayerProperties {
    static constexpr std::int32_t kNumber = 15;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    uint32_t* pPropertyCount {};
    VkLayerProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    using Function = PFN_vkEnumerateInstanceLayerProperties;
    static constexpr const char* kName = "vkEnumerateInstanceLayerProperties";
    static bool call(const auto& vk, vkEnumerateInstanceLayerProperties& a) {
        return vk.vkEnumerateInstanceLayerProperties && (a.ret = vk.vkEnumerateInstanceLayerProperties(a.pPropertyCount, a.pProperties), true);
    }
};
struct vkEnumerateInstanceExtensionProperties {
    static constexpr std::int32_t kNumber = 13;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    const char* pLayerName {};
    uint32_t* pPropertyCount {};
    VkExtensionProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c.maybe_text(a.pLayerName); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    using Function = PFN_vkEnumerateInstanceExtensionProperties;
    static constexpr const char* kName = "vkEnumerateInstanceExtensionProperties";
    static bool call(const auto& vk, vkEnumerateInstanceExtensionProperties& a) {
        return vk.vkEnumerateInstanceExtensionProperties && (a.ret = vk.vkEnumerateInstanceExtensionProperties(a.pLayerName, a.pPropertyCount, a.pProperties), true);
    }
};
struct vkEnumerateDeviceLayerProperties {
    static constexpr std::int32_t kNumber = 16;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    uint32_t* pPropertyCount {};
    VkLayerProperties* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    using Function = PFN_vkEnumerateDeviceLayerProperties;
    static constexpr const char* kName = "vkEnumerateDeviceLayerProperties";
    static bool call(const auto& vk, vkEnumerateDeviceLayerProperties& a) {
        return vk.vkEnumerateDeviceLayerProperties && (a.ret = vk.vkEnumerateDeviceLayerProperties(a.physicalDevice, a.pPropertyCount, a.pProperties), true);
    }
};
struct vkEnumerateDeviceExtensionProperties {
    static constexpr std::int32_t kNumber = 14;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkEnumerateDeviceExtensionProperties;
    static constexpr const char* kName = "vkEnumerateDeviceExtensionProperties";
    static bool call(const auto& vk, vkEnumerateDeviceExtensionProperties& a) {
        return vk.vkEnumerateDeviceExtensionProperties && (a.ret = vk.vkEnumerateDeviceExtensionProperties(a.physicalDevice, a.pLayerName, a.pPropertyCount, a.pProperties), true);
    }
};
struct vkGetDeviceQueue {
    static constexpr std::int32_t kNumber = 17;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    uint32_t queueFamilyIndex {};
    uint32_t queueIndex {};
    VkQueue* pQueue {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.queueFamilyIndex, a.queueIndex); });
        c.out([&] { c.one(a.pQueue); });
    }
    using Function = PFN_vkGetDeviceQueue;
    static constexpr const char* kName = "vkGetDeviceQueue";
    static bool call(const auto& vk, vkGetDeviceQueue& a) {
        return vk.vkGetDeviceQueue && (vk.vkGetDeviceQueue(a.device, a.queueFamilyIndex, a.queueIndex, a.pQueue), true);
    }
};
struct vkQueueSubmit {
    static constexpr std::int32_t kNumber = 18;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkQueue queue {};
    uint32_t submitCount {};
    const VkSubmitInfo* pSubmits {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.queue); c.length(a.submitCount); c.many(a.pSubmits, a.submitCount); c(a.fence); });
    }
    using Function = PFN_vkQueueSubmit;
    static constexpr const char* kName = "vkQueueSubmit";
    static bool call(const auto& vk, vkQueueSubmit& a) {
        return vk.vkQueueSubmit && (a.ret = vk.vkQueueSubmit(a.queue, a.submitCount, a.pSubmits, a.fence), true);
    }
};
struct vkQueueWaitIdle {
    static constexpr std::int32_t kNumber = 19;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkQueue queue {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.queue); });
    }
    using Function = PFN_vkQueueWaitIdle;
    static constexpr const char* kName = "vkQueueWaitIdle";
    static bool call(const auto& vk, vkQueueWaitIdle& a) {
        return vk.vkQueueWaitIdle && (a.ret = vk.vkQueueWaitIdle(a.queue), true);
    }
};
struct vkDeviceWaitIdle {
    static constexpr std::int32_t kNumber = 20;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); });
    }
    using Function = PFN_vkDeviceWaitIdle;
    static constexpr const char* kName = "vkDeviceWaitIdle";
    static bool call(const auto& vk, vkDeviceWaitIdle& a) {
        return vk.vkDeviceWaitIdle && (a.ret = vk.vkDeviceWaitIdle(a.device), true);
    }
};
struct vkAllocateMemory {
    static constexpr std::int32_t kNumber = 21;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkMemoryAllocateInfo* pAllocateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDeviceMemory* pMemory {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pAllocateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pMemory); });
    }
    using Function = PFN_vkAllocateMemory;
    static constexpr const char* kName = "vkAllocateMemory";
    static bool call(const auto& vk, vkAllocateMemory& a) {
        return vk.vkAllocateMemory && (a.ret = vk.vkAllocateMemory(a.device, a.pAllocateInfo, a.pAllocator, a.pMemory), true);
    }
};
struct vkFreeMemory {
    static constexpr std::int32_t kNumber = 22;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkDeviceMemory memory {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.memory); c.never(a.pAllocator); });
    }
    using Function = PFN_vkFreeMemory;
    static constexpr const char* kName = "vkFreeMemory";
    static bool call(const auto& vk, vkFreeMemory& a) {
        return vk.vkFreeMemory && (vk.vkFreeMemory(a.device, a.memory, a.pAllocator), true);
    }
};
struct vkUnmapMemory {
    static constexpr std::int32_t kNumber = 24;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkDeviceMemory memory {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.memory); });
    }
    using Function = PFN_vkUnmapMemory;
    static constexpr const char* kName = "vkUnmapMemory";
    static bool call(const auto& vk, vkUnmapMemory& a) {
        return vk.vkUnmapMemory && (vk.vkUnmapMemory(a.device, a.memory), true);
    }
};
struct vkFlushMappedMemoryRanges {
    static constexpr std::int32_t kNumber = 25;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    uint32_t memoryRangeCount {};
    const VkMappedMemoryRange* pMemoryRanges {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.memoryRangeCount); c.many(a.pMemoryRanges, a.memoryRangeCount); });
    }
    using Function = PFN_vkFlushMappedMemoryRanges;
    static constexpr const char* kName = "vkFlushMappedMemoryRanges";
    static bool call(const auto& vk, vkFlushMappedMemoryRanges& a) {
        return vk.vkFlushMappedMemoryRanges && (a.ret = vk.vkFlushMappedMemoryRanges(a.device, a.memoryRangeCount, a.pMemoryRanges), true);
    }
};
struct vkInvalidateMappedMemoryRanges {
    static constexpr std::int32_t kNumber = 26;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    uint32_t memoryRangeCount {};
    const VkMappedMemoryRange* pMemoryRanges {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.memoryRangeCount); c.many(a.pMemoryRanges, a.memoryRangeCount); });
    }
    using Function = PFN_vkInvalidateMappedMemoryRanges;
    static constexpr const char* kName = "vkInvalidateMappedMemoryRanges";
    static bool call(const auto& vk, vkInvalidateMappedMemoryRanges& a) {
        return vk.vkInvalidateMappedMemoryRanges && (a.ret = vk.vkInvalidateMappedMemoryRanges(a.device, a.memoryRangeCount, a.pMemoryRanges), true);
    }
};
struct vkGetDeviceMemoryCommitment {
    static constexpr std::int32_t kNumber = 27;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    VkDeviceMemory memory {};
    VkDeviceSize* pCommittedMemoryInBytes {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.memory); });
        c.out([&] { c.one(a.pCommittedMemoryInBytes); });
    }
    using Function = PFN_vkGetDeviceMemoryCommitment;
    static constexpr const char* kName = "vkGetDeviceMemoryCommitment";
    static bool call(const auto& vk, vkGetDeviceMemoryCommitment& a) {
        return vk.vkGetDeviceMemoryCommitment && (vk.vkGetDeviceMemoryCommitment(a.device, a.memory, a.pCommittedMemoryInBytes), true);
    }
};
struct vkGetBufferMemoryRequirements {
    static constexpr std::int32_t kNumber = 30;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    VkBuffer buffer {};
    VkMemoryRequirements* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.buffer); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    using Function = PFN_vkGetBufferMemoryRequirements;
    static constexpr const char* kName = "vkGetBufferMemoryRequirements";
    static bool call(const auto& vk, vkGetBufferMemoryRequirements& a) {
        return vk.vkGetBufferMemoryRequirements && (vk.vkGetBufferMemoryRequirements(a.device, a.buffer, a.pMemoryRequirements), true);
    }
};
struct vkBindBufferMemory {
    static constexpr std::int32_t kNumber = 28;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkBuffer buffer {};
    VkDeviceMemory memory {};
    VkDeviceSize memoryOffset {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.buffer, a.memory, a.memoryOffset); });
    }
    using Function = PFN_vkBindBufferMemory;
    static constexpr const char* kName = "vkBindBufferMemory";
    static bool call(const auto& vk, vkBindBufferMemory& a) {
        return vk.vkBindBufferMemory && (a.ret = vk.vkBindBufferMemory(a.device, a.buffer, a.memory, a.memoryOffset), true);
    }
};
struct vkGetImageMemoryRequirements {
    static constexpr std::int32_t kNumber = 31;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    VkImage image {};
    VkMemoryRequirements* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    using Function = PFN_vkGetImageMemoryRequirements;
    static constexpr const char* kName = "vkGetImageMemoryRequirements";
    static bool call(const auto& vk, vkGetImageMemoryRequirements& a) {
        return vk.vkGetImageMemoryRequirements && (vk.vkGetImageMemoryRequirements(a.device, a.image, a.pMemoryRequirements), true);
    }
};
struct vkBindImageMemory {
    static constexpr std::int32_t kNumber = 29;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkImage image {};
    VkDeviceMemory memory {};
    VkDeviceSize memoryOffset {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image, a.memory, a.memoryOffset); });
    }
    using Function = PFN_vkBindImageMemory;
    static constexpr const char* kName = "vkBindImageMemory";
    static bool call(const auto& vk, vkBindImageMemory& a) {
        return vk.vkBindImageMemory && (a.ret = vk.vkBindImageMemory(a.device, a.image, a.memory, a.memoryOffset), true);
    }
};
struct vkGetImageSparseMemoryRequirements {
    static constexpr std::int32_t kNumber = 32;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetImageSparseMemoryRequirements;
    static constexpr const char* kName = "vkGetImageSparseMemoryRequirements";
    static bool call(const auto& vk, vkGetImageSparseMemoryRequirements& a) {
        return vk.vkGetImageSparseMemoryRequirements && (vk.vkGetImageSparseMemoryRequirements(a.device, a.image, a.pSparseMemoryRequirementCount, a.pSparseMemoryRequirements), true);
    }
};
struct vkGetPhysicalDeviceSparseImageFormatProperties {
    static constexpr std::int32_t kNumber = 33;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetPhysicalDeviceSparseImageFormatProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceSparseImageFormatProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceSparseImageFormatProperties& a) {
        return vk.vkGetPhysicalDeviceSparseImageFormatProperties && (vk.vkGetPhysicalDeviceSparseImageFormatProperties(a.physicalDevice, a.format, a.type, a.samples, a.usage, a.tiling, a.pPropertyCount, a.pProperties), true);
    }
};
struct vkQueueBindSparse {
    static constexpr std::int32_t kNumber = 34;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkQueue queue {};
    uint32_t bindInfoCount {};
    const VkBindSparseInfo* pBindInfo {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.queue); c.length(a.bindInfoCount); c.many(a.pBindInfo, a.bindInfoCount); c(a.fence); });
    }
    using Function = PFN_vkQueueBindSparse;
    static constexpr const char* kName = "vkQueueBindSparse";
    static bool call(const auto& vk, vkQueueBindSparse& a) {
        return vk.vkQueueBindSparse && (a.ret = vk.vkQueueBindSparse(a.queue, a.bindInfoCount, a.pBindInfo, a.fence), true);
    }
};
struct vkCreateFence {
    static constexpr std::int32_t kNumber = 35;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkFenceCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkFence* pFence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pFence); });
    }
    using Function = PFN_vkCreateFence;
    static constexpr const char* kName = "vkCreateFence";
    static bool call(const auto& vk, vkCreateFence& a) {
        return vk.vkCreateFence && (a.ret = vk.vkCreateFence(a.device, a.pCreateInfo, a.pAllocator, a.pFence), true);
    }
};
struct vkDestroyFence {
    static constexpr std::int32_t kNumber = 36;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkFence fence {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.fence); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyFence;
    static constexpr const char* kName = "vkDestroyFence";
    static bool call(const auto& vk, vkDestroyFence& a) {
        return vk.vkDestroyFence && (vk.vkDestroyFence(a.device, a.fence, a.pAllocator), true);
    }
};
struct vkResetFences {
    static constexpr std::int32_t kNumber = 37;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    uint32_t fenceCount {};
    const VkFence* pFences {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.fenceCount); c.many(a.pFences, a.fenceCount); });
    }
    using Function = PFN_vkResetFences;
    static constexpr const char* kName = "vkResetFences";
    static bool call(const auto& vk, vkResetFences& a) {
        return vk.vkResetFences && (a.ret = vk.vkResetFences(a.device, a.fenceCount, a.pFences), true);
    }
};
struct vkGetFenceStatus {
    static constexpr std::int32_t kNumber = 38;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.fence); });
    }
    using Function = PFN_vkGetFenceStatus;
    static constexpr const char* kName = "vkGetFenceStatus";
    static bool call(const auto& vk, vkGetFenceStatus& a) {
        return vk.vkGetFenceStatus && (a.ret = vk.vkGetFenceStatus(a.device, a.fence), true);
    }
};
struct vkWaitForFences {
    static constexpr std::int32_t kNumber = 39;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkWaitForFences;
    static constexpr const char* kName = "vkWaitForFences";
    static bool call(const auto& vk, vkWaitForFences& a) {
        return vk.vkWaitForFences && (a.ret = vk.vkWaitForFences(a.device, a.fenceCount, a.pFences, a.waitAll, a.timeout), true);
    }
};
struct vkCreateSemaphore {
    static constexpr std::int32_t kNumber = 40;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkSemaphoreCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkSemaphore* pSemaphore {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pSemaphore); });
    }
    using Function = PFN_vkCreateSemaphore;
    static constexpr const char* kName = "vkCreateSemaphore";
    static bool call(const auto& vk, vkCreateSemaphore& a) {
        return vk.vkCreateSemaphore && (a.ret = vk.vkCreateSemaphore(a.device, a.pCreateInfo, a.pAllocator, a.pSemaphore), true);
    }
};
struct vkDestroySemaphore {
    static constexpr std::int32_t kNumber = 41;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkSemaphore semaphore {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.semaphore); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroySemaphore;
    static constexpr const char* kName = "vkDestroySemaphore";
    static bool call(const auto& vk, vkDestroySemaphore& a) {
        return vk.vkDestroySemaphore && (vk.vkDestroySemaphore(a.device, a.semaphore, a.pAllocator), true);
    }
};
struct vkCreateEvent {
    static constexpr std::int32_t kNumber = 42;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkEventCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkEvent* pEvent {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pEvent); });
    }
    using Function = PFN_vkCreateEvent;
    static constexpr const char* kName = "vkCreateEvent";
    static bool call(const auto& vk, vkCreateEvent& a) {
        return vk.vkCreateEvent && (a.ret = vk.vkCreateEvent(a.device, a.pCreateInfo, a.pAllocator, a.pEvent), true);
    }
};
struct vkDestroyEvent {
    static constexpr std::int32_t kNumber = 43;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkEvent event {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.event); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyEvent;
    static constexpr const char* kName = "vkDestroyEvent";
    static bool call(const auto& vk, vkDestroyEvent& a) {
        return vk.vkDestroyEvent && (vk.vkDestroyEvent(a.device, a.event, a.pAllocator), true);
    }
};
struct vkGetEventStatus {
    static constexpr std::int32_t kNumber = 44;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkEvent event {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.event); });
    }
    using Function = PFN_vkGetEventStatus;
    static constexpr const char* kName = "vkGetEventStatus";
    static bool call(const auto& vk, vkGetEventStatus& a) {
        return vk.vkGetEventStatus && (a.ret = vk.vkGetEventStatus(a.device, a.event), true);
    }
};
struct vkSetEvent {
    static constexpr std::int32_t kNumber = 45;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkEvent event {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.event); });
    }
    using Function = PFN_vkSetEvent;
    static constexpr const char* kName = "vkSetEvent";
    static bool call(const auto& vk, vkSetEvent& a) {
        return vk.vkSetEvent && (a.ret = vk.vkSetEvent(a.device, a.event), true);
    }
};
struct vkResetEvent {
    static constexpr std::int32_t kNumber = 46;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkEvent event {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.event); });
    }
    using Function = PFN_vkResetEvent;
    static constexpr const char* kName = "vkResetEvent";
    static bool call(const auto& vk, vkResetEvent& a) {
        return vk.vkResetEvent && (a.ret = vk.vkResetEvent(a.device, a.event), true);
    }
};
struct vkCreateQueryPool {
    static constexpr std::int32_t kNumber = 47;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkQueryPoolCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkQueryPool* pQueryPool {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pQueryPool); });
    }
    using Function = PFN_vkCreateQueryPool;
    static constexpr const char* kName = "vkCreateQueryPool";
    static bool call(const auto& vk, vkCreateQueryPool& a) {
        return vk.vkCreateQueryPool && (a.ret = vk.vkCreateQueryPool(a.device, a.pCreateInfo, a.pAllocator, a.pQueryPool), true);
    }
};
struct vkDestroyQueryPool {
    static constexpr std::int32_t kNumber = 48;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkQueryPool queryPool {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.queryPool); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyQueryPool;
    static constexpr const char* kName = "vkDestroyQueryPool";
    static bool call(const auto& vk, vkDestroyQueryPool& a) {
        return vk.vkDestroyQueryPool && (vk.vkDestroyQueryPool(a.device, a.queryPool, a.pAllocator), true);
    }
};
struct vkGetQueryPoolResults {
    static constexpr std::int32_t kNumber = 49;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetQueryPoolResults;
    static constexpr const char* kName = "vkGetQueryPoolResults";
    static bool call(const auto& vk, vkGetQueryPoolResults& a) {
        return vk.vkGetQueryPoolResults && (a.ret = vk.vkGetQueryPoolResults(a.device, a.queryPool, a.firstQuery, a.queryCount, a.dataSize, a.pData, a.stride, a.flags), true);
    }
};
struct vkResetQueryPool {
    static constexpr std::int32_t kNumber = 171;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkQueryPool queryPool {};
    uint32_t firstQuery {};
    uint32_t queryCount {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.queryPool, a.firstQuery, a.queryCount); });
    }
    using Function = PFN_vkResetQueryPool;
    static constexpr const char* kName = "vkResetQueryPool";
    static bool call(const auto& vk, vkResetQueryPool& a) {
        return vk.vkResetQueryPool && (vk.vkResetQueryPool(a.device, a.queryPool, a.firstQuery, a.queryCount), true);
    }
};
struct vkCreateBuffer {
    static constexpr std::int32_t kNumber = 50;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkBufferCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkBuffer* pBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pBuffer); });
    }
    using Function = PFN_vkCreateBuffer;
    static constexpr const char* kName = "vkCreateBuffer";
    static bool call(const auto& vk, vkCreateBuffer& a) {
        return vk.vkCreateBuffer && (a.ret = vk.vkCreateBuffer(a.device, a.pCreateInfo, a.pAllocator, a.pBuffer), true);
    }
};
struct vkDestroyBuffer {
    static constexpr std::int32_t kNumber = 51;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkBuffer buffer {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.buffer); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyBuffer;
    static constexpr const char* kName = "vkDestroyBuffer";
    static bool call(const auto& vk, vkDestroyBuffer& a) {
        return vk.vkDestroyBuffer && (vk.vkDestroyBuffer(a.device, a.buffer, a.pAllocator), true);
    }
};
struct vkCreateBufferView {
    static constexpr std::int32_t kNumber = 52;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkBufferViewCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkBufferView* pView {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pView); });
    }
    using Function = PFN_vkCreateBufferView;
    static constexpr const char* kName = "vkCreateBufferView";
    static bool call(const auto& vk, vkCreateBufferView& a) {
        return vk.vkCreateBufferView && (a.ret = vk.vkCreateBufferView(a.device, a.pCreateInfo, a.pAllocator, a.pView), true);
    }
};
struct vkDestroyBufferView {
    static constexpr std::int32_t kNumber = 53;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkBufferView bufferView {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.bufferView); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyBufferView;
    static constexpr const char* kName = "vkDestroyBufferView";
    static bool call(const auto& vk, vkDestroyBufferView& a) {
        return vk.vkDestroyBufferView && (vk.vkDestroyBufferView(a.device, a.bufferView, a.pAllocator), true);
    }
};
struct vkCreateImage {
    static constexpr std::int32_t kNumber = 54;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkImageCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkImage* pImage {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pImage); });
    }
    using Function = PFN_vkCreateImage;
    static constexpr const char* kName = "vkCreateImage";
    static bool call(const auto& vk, vkCreateImage& a) {
        return vk.vkCreateImage && (a.ret = vk.vkCreateImage(a.device, a.pCreateInfo, a.pAllocator, a.pImage), true);
    }
};
struct vkDestroyImage {
    static constexpr std::int32_t kNumber = 55;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkImage image {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyImage;
    static constexpr const char* kName = "vkDestroyImage";
    static bool call(const auto& vk, vkDestroyImage& a) {
        return vk.vkDestroyImage && (vk.vkDestroyImage(a.device, a.image, a.pAllocator), true);
    }
};
struct vkGetImageSubresourceLayout {
    static constexpr std::int32_t kNumber = 56;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    VkImage image {};
    const VkImageSubresource* pSubresource {};
    VkSubresourceLayout* pLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image); c.one(a.pSubresource); });
        c.out([&] { c.one(a.pLayout); });
    }
    using Function = PFN_vkGetImageSubresourceLayout;
    static constexpr const char* kName = "vkGetImageSubresourceLayout";
    static bool call(const auto& vk, vkGetImageSubresourceLayout& a) {
        return vk.vkGetImageSubresourceLayout && (vk.vkGetImageSubresourceLayout(a.device, a.image, a.pSubresource, a.pLayout), true);
    }
};
struct vkCreateImageView {
    static constexpr std::int32_t kNumber = 57;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkImageViewCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkImageView* pView {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pView); });
    }
    using Function = PFN_vkCreateImageView;
    static constexpr const char* kName = "vkCreateImageView";
    static bool call(const auto& vk, vkCreateImageView& a) {
        return vk.vkCreateImageView && (a.ret = vk.vkCreateImageView(a.device, a.pCreateInfo, a.pAllocator, a.pView), true);
    }
};
struct vkDestroyImageView {
    static constexpr std::int32_t kNumber = 58;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkImageView imageView {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.imageView); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyImageView;
    static constexpr const char* kName = "vkDestroyImageView";
    static bool call(const auto& vk, vkDestroyImageView& a) {
        return vk.vkDestroyImageView && (vk.vkDestroyImageView(a.device, a.imageView, a.pAllocator), true);
    }
};
struct vkCreateShaderModule {
    static constexpr std::int32_t kNumber = 59;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkShaderModuleCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkShaderModule* pShaderModule {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pShaderModule); });
    }
    using Function = PFN_vkCreateShaderModule;
    static constexpr const char* kName = "vkCreateShaderModule";
    static bool call(const auto& vk, vkCreateShaderModule& a) {
        return vk.vkCreateShaderModule && (a.ret = vk.vkCreateShaderModule(a.device, a.pCreateInfo, a.pAllocator, a.pShaderModule), true);
    }
};
struct vkDestroyShaderModule {
    static constexpr std::int32_t kNumber = 60;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkShaderModule shaderModule {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.shaderModule); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyShaderModule;
    static constexpr const char* kName = "vkDestroyShaderModule";
    static bool call(const auto& vk, vkDestroyShaderModule& a) {
        return vk.vkDestroyShaderModule && (vk.vkDestroyShaderModule(a.device, a.shaderModule, a.pAllocator), true);
    }
};
struct vkCreatePipelineCache {
    static constexpr std::int32_t kNumber = 61;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkPipelineCacheCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkPipelineCache* pPipelineCache {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pPipelineCache); });
    }
    using Function = PFN_vkCreatePipelineCache;
    static constexpr const char* kName = "vkCreatePipelineCache";
    static bool call(const auto& vk, vkCreatePipelineCache& a) {
        return vk.vkCreatePipelineCache && (a.ret = vk.vkCreatePipelineCache(a.device, a.pCreateInfo, a.pAllocator, a.pPipelineCache), true);
    }
};
struct vkDestroyPipelineCache {
    static constexpr std::int32_t kNumber = 62;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkPipelineCache pipelineCache {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.pipelineCache); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyPipelineCache;
    static constexpr const char* kName = "vkDestroyPipelineCache";
    static bool call(const auto& vk, vkDestroyPipelineCache& a) {
        return vk.vkDestroyPipelineCache && (vk.vkDestroyPipelineCache(a.device, a.pipelineCache, a.pAllocator), true);
    }
};
struct vkGetPipelineCacheData {
    static constexpr std::int32_t kNumber = 63;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetPipelineCacheData;
    static constexpr const char* kName = "vkGetPipelineCacheData";
    static bool call(const auto& vk, vkGetPipelineCacheData& a) {
        return vk.vkGetPipelineCacheData && (a.ret = vk.vkGetPipelineCacheData(a.device, a.pipelineCache, a.pDataSize, a.pData), true);
    }
};
struct vkMergePipelineCaches {
    static constexpr std::int32_t kNumber = 64;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkPipelineCache dstCache {};
    uint32_t srcCacheCount {};
    const VkPipelineCache* pSrcCaches {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.dstCache); c.length(a.srcCacheCount); c.many(a.pSrcCaches, a.srcCacheCount); });
    }
    using Function = PFN_vkMergePipelineCaches;
    static constexpr const char* kName = "vkMergePipelineCaches";
    static bool call(const auto& vk, vkMergePipelineCaches& a) {
        return vk.vkMergePipelineCaches && (a.ret = vk.vkMergePipelineCaches(a.device, a.dstCache, a.srcCacheCount, a.pSrcCaches), true);
    }
};
struct vkCreateGraphicsPipelines {
    static constexpr std::int32_t kNumber = 65;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkCreateGraphicsPipelines;
    static constexpr const char* kName = "vkCreateGraphicsPipelines";
    static bool call(const auto& vk, vkCreateGraphicsPipelines& a) {
        return vk.vkCreateGraphicsPipelines && (a.ret = vk.vkCreateGraphicsPipelines(a.device, a.pipelineCache, a.createInfoCount, a.pCreateInfos, a.pAllocator, a.pPipelines), true);
    }
};
struct vkCreateComputePipelines {
    static constexpr std::int32_t kNumber = 66;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkCreateComputePipelines;
    static constexpr const char* kName = "vkCreateComputePipelines";
    static bool call(const auto& vk, vkCreateComputePipelines& a) {
        return vk.vkCreateComputePipelines && (a.ret = vk.vkCreateComputePipelines(a.device, a.pipelineCache, a.createInfoCount, a.pCreateInfos, a.pAllocator, a.pPipelines), true);
    }
};
struct vkDestroyPipeline {
    static constexpr std::int32_t kNumber = 67;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkPipeline pipeline {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.pipeline); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyPipeline;
    static constexpr const char* kName = "vkDestroyPipeline";
    static bool call(const auto& vk, vkDestroyPipeline& a) {
        return vk.vkDestroyPipeline && (vk.vkDestroyPipeline(a.device, a.pipeline, a.pAllocator), true);
    }
};
struct vkCreatePipelineLayout {
    static constexpr std::int32_t kNumber = 68;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkPipelineLayoutCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkPipelineLayout* pPipelineLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pPipelineLayout); });
    }
    using Function = PFN_vkCreatePipelineLayout;
    static constexpr const char* kName = "vkCreatePipelineLayout";
    static bool call(const auto& vk, vkCreatePipelineLayout& a) {
        return vk.vkCreatePipelineLayout && (a.ret = vk.vkCreatePipelineLayout(a.device, a.pCreateInfo, a.pAllocator, a.pPipelineLayout), true);
    }
};
struct vkDestroyPipelineLayout {
    static constexpr std::int32_t kNumber = 69;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkPipelineLayout pipelineLayout {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.pipelineLayout); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyPipelineLayout;
    static constexpr const char* kName = "vkDestroyPipelineLayout";
    static bool call(const auto& vk, vkDestroyPipelineLayout& a) {
        return vk.vkDestroyPipelineLayout && (vk.vkDestroyPipelineLayout(a.device, a.pipelineLayout, a.pAllocator), true);
    }
};
struct vkCreateSampler {
    static constexpr std::int32_t kNumber = 70;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkSamplerCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkSampler* pSampler {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pSampler); });
    }
    using Function = PFN_vkCreateSampler;
    static constexpr const char* kName = "vkCreateSampler";
    static bool call(const auto& vk, vkCreateSampler& a) {
        return vk.vkCreateSampler && (a.ret = vk.vkCreateSampler(a.device, a.pCreateInfo, a.pAllocator, a.pSampler), true);
    }
};
struct vkDestroySampler {
    static constexpr std::int32_t kNumber = 71;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkSampler sampler {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.sampler); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroySampler;
    static constexpr const char* kName = "vkDestroySampler";
    static bool call(const auto& vk, vkDestroySampler& a) {
        return vk.vkDestroySampler && (vk.vkDestroySampler(a.device, a.sampler, a.pAllocator), true);
    }
};
struct vkCreateDescriptorSetLayout {
    static constexpr std::int32_t kNumber = 72;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkDescriptorSetLayoutCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDescriptorSetLayout* pSetLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pSetLayout); });
    }
    using Function = PFN_vkCreateDescriptorSetLayout;
    static constexpr const char* kName = "vkCreateDescriptorSetLayout";
    static bool call(const auto& vk, vkCreateDescriptorSetLayout& a) {
        return vk.vkCreateDescriptorSetLayout && (a.ret = vk.vkCreateDescriptorSetLayout(a.device, a.pCreateInfo, a.pAllocator, a.pSetLayout), true);
    }
};
struct vkDestroyDescriptorSetLayout {
    static constexpr std::int32_t kNumber = 73;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkDescriptorSetLayout descriptorSetLayout {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.descriptorSetLayout); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyDescriptorSetLayout;
    static constexpr const char* kName = "vkDestroyDescriptorSetLayout";
    static bool call(const auto& vk, vkDestroyDescriptorSetLayout& a) {
        return vk.vkDestroyDescriptorSetLayout && (vk.vkDestroyDescriptorSetLayout(a.device, a.descriptorSetLayout, a.pAllocator), true);
    }
};
struct vkCreateDescriptorPool {
    static constexpr std::int32_t kNumber = 74;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkDescriptorPoolCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDescriptorPool* pDescriptorPool {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pDescriptorPool); });
    }
    using Function = PFN_vkCreateDescriptorPool;
    static constexpr const char* kName = "vkCreateDescriptorPool";
    static bool call(const auto& vk, vkCreateDescriptorPool& a) {
        return vk.vkCreateDescriptorPool && (a.ret = vk.vkCreateDescriptorPool(a.device, a.pCreateInfo, a.pAllocator, a.pDescriptorPool), true);
    }
};
struct vkDestroyDescriptorPool {
    static constexpr std::int32_t kNumber = 75;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkDescriptorPool descriptorPool {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.descriptorPool); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyDescriptorPool;
    static constexpr const char* kName = "vkDestroyDescriptorPool";
    static bool call(const auto& vk, vkDestroyDescriptorPool& a) {
        return vk.vkDestroyDescriptorPool && (vk.vkDestroyDescriptorPool(a.device, a.descriptorPool, a.pAllocator), true);
    }
};
struct vkResetDescriptorPool {
    static constexpr std::int32_t kNumber = 76;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkDescriptorPool descriptorPool {};
    VkDescriptorPoolResetFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.descriptorPool, a.flags); });
    }
    using Function = PFN_vkResetDescriptorPool;
    static constexpr const char* kName = "vkResetDescriptorPool";
    static bool call(const auto& vk, vkResetDescriptorPool& a) {
        return vk.vkResetDescriptorPool && (a.ret = vk.vkResetDescriptorPool(a.device, a.descriptorPool, a.flags), true);
    }
};
struct vkAllocateDescriptorSets {
    static constexpr std::int32_t kNumber = 77;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkDescriptorSetAllocateInfo* pAllocateInfo {};
    VkDescriptorSet* pDescriptorSets {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pAllocateInfo); });
        c.out([&] { c.many(a.pDescriptorSets, (a.pAllocateInfo ? a.pAllocateInfo->descriptorSetCount : 0)); });
    }
    using Function = PFN_vkAllocateDescriptorSets;
    static constexpr const char* kName = "vkAllocateDescriptorSets";
    static bool call(const auto& vk, vkAllocateDescriptorSets& a) {
        return vk.vkAllocateDescriptorSets && (a.ret = vk.vkAllocateDescriptorSets(a.device, a.pAllocateInfo, a.pDescriptorSets), true);
    }
};
struct vkFreeDescriptorSets {
    static constexpr std::int32_t kNumber = 78;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkFreeDescriptorSets;
    static constexpr const char* kName = "vkFreeDescriptorSets";
    static bool call(const auto& vk, vkFreeDescriptorSets& a) {
        return vk.vkFreeDescriptorSets && (a.ret = vk.vkFreeDescriptorSets(a.device, a.descriptorPool, a.descriptorSetCount, a.pDescriptorSets), true);
    }
};
struct vkUpdateDescriptorSets {
    static constexpr std::int32_t kNumber = 79;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkUpdateDescriptorSets;
    static constexpr const char* kName = "vkUpdateDescriptorSets";
    static bool call(const auto& vk, vkUpdateDescriptorSets& a) {
        return vk.vkUpdateDescriptorSets && (vk.vkUpdateDescriptorSets(a.device, a.descriptorWriteCount, a.pDescriptorWrites, a.descriptorCopyCount, a.pDescriptorCopies), true);
    }
};
struct vkCreateFramebuffer {
    static constexpr std::int32_t kNumber = 80;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkFramebufferCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkFramebuffer* pFramebuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pFramebuffer); });
    }
    using Function = PFN_vkCreateFramebuffer;
    static constexpr const char* kName = "vkCreateFramebuffer";
    static bool call(const auto& vk, vkCreateFramebuffer& a) {
        return vk.vkCreateFramebuffer && (a.ret = vk.vkCreateFramebuffer(a.device, a.pCreateInfo, a.pAllocator, a.pFramebuffer), true);
    }
};
struct vkDestroyFramebuffer {
    static constexpr std::int32_t kNumber = 81;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkFramebuffer framebuffer {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.framebuffer); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyFramebuffer;
    static constexpr const char* kName = "vkDestroyFramebuffer";
    static bool call(const auto& vk, vkDestroyFramebuffer& a) {
        return vk.vkDestroyFramebuffer && (vk.vkDestroyFramebuffer(a.device, a.framebuffer, a.pAllocator), true);
    }
};
struct vkCreateRenderPass {
    static constexpr std::int32_t kNumber = 82;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkRenderPassCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkRenderPass* pRenderPass {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pRenderPass); });
    }
    using Function = PFN_vkCreateRenderPass;
    static constexpr const char* kName = "vkCreateRenderPass";
    static bool call(const auto& vk, vkCreateRenderPass& a) {
        return vk.vkCreateRenderPass && (a.ret = vk.vkCreateRenderPass(a.device, a.pCreateInfo, a.pAllocator, a.pRenderPass), true);
    }
};
struct vkDestroyRenderPass {
    static constexpr std::int32_t kNumber = 83;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkRenderPass renderPass {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.renderPass); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyRenderPass;
    static constexpr const char* kName = "vkDestroyRenderPass";
    static bool call(const auto& vk, vkDestroyRenderPass& a) {
        return vk.vkDestroyRenderPass && (vk.vkDestroyRenderPass(a.device, a.renderPass, a.pAllocator), true);
    }
};
struct vkGetRenderAreaGranularity {
    static constexpr std::int32_t kNumber = 84;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    VkRenderPass renderPass {};
    VkExtent2D* pGranularity {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.renderPass); });
        c.out([&] { c.one(a.pGranularity); });
    }
    using Function = PFN_vkGetRenderAreaGranularity;
    static constexpr const char* kName = "vkGetRenderAreaGranularity";
    static bool call(const auto& vk, vkGetRenderAreaGranularity& a) {
        return vk.vkGetRenderAreaGranularity && (vk.vkGetRenderAreaGranularity(a.device, a.renderPass, a.pGranularity), true);
    }
};
struct vkGetRenderingAreaGranularity {
    static constexpr std::int32_t kNumber = 280;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    const VkRenderingAreaInfo* pRenderingAreaInfo {};
    VkExtent2D* pGranularity {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pRenderingAreaInfo); });
        c.out([&] { c.one(a.pGranularity); });
    }
    using Function = PFN_vkGetRenderingAreaGranularity;
    static constexpr const char* kName = "vkGetRenderingAreaGranularity";
    static bool call(const auto& vk, vkGetRenderingAreaGranularity& a) {
        return vk.vkGetRenderingAreaGranularity && (vk.vkGetRenderingAreaGranularity(a.device, a.pRenderingAreaInfo, a.pGranularity), true);
    }
};
struct vkCreateCommandPool {
    static constexpr std::int32_t kNumber = 85;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkCommandPoolCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkCommandPool* pCommandPool {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pCommandPool); });
    }
    using Function = PFN_vkCreateCommandPool;
    static constexpr const char* kName = "vkCreateCommandPool";
    static bool call(const auto& vk, vkCreateCommandPool& a) {
        return vk.vkCreateCommandPool && (a.ret = vk.vkCreateCommandPool(a.device, a.pCreateInfo, a.pAllocator, a.pCommandPool), true);
    }
};
struct vkDestroyCommandPool {
    static constexpr std::int32_t kNumber = 86;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkCommandPool commandPool {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.commandPool); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyCommandPool;
    static constexpr const char* kName = "vkDestroyCommandPool";
    static bool call(const auto& vk, vkDestroyCommandPool& a) {
        return vk.vkDestroyCommandPool && (vk.vkDestroyCommandPool(a.device, a.commandPool, a.pAllocator), true);
    }
};
struct vkResetCommandPool {
    static constexpr std::int32_t kNumber = 87;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkCommandPool commandPool {};
    VkCommandPoolResetFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.commandPool, a.flags); });
    }
    using Function = PFN_vkResetCommandPool;
    static constexpr const char* kName = "vkResetCommandPool";
    static bool call(const auto& vk, vkResetCommandPool& a) {
        return vk.vkResetCommandPool && (a.ret = vk.vkResetCommandPool(a.device, a.commandPool, a.flags), true);
    }
};
struct vkAllocateCommandBuffers {
    static constexpr std::int32_t kNumber = 88;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkCommandBufferAllocateInfo* pAllocateInfo {};
    VkCommandBuffer* pCommandBuffers {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pAllocateInfo); });
        c.out([&] { c.many(a.pCommandBuffers, (a.pAllocateInfo ? a.pAllocateInfo->commandBufferCount : 0)); });
    }
    using Function = PFN_vkAllocateCommandBuffers;
    static constexpr const char* kName = "vkAllocateCommandBuffers";
    static bool call(const auto& vk, vkAllocateCommandBuffers& a) {
        return vk.vkAllocateCommandBuffers && (a.ret = vk.vkAllocateCommandBuffers(a.device, a.pAllocateInfo, a.pCommandBuffers), true);
    }
};
struct vkFreeCommandBuffers {
    static constexpr std::int32_t kNumber = 89;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkFreeCommandBuffers;
    static constexpr const char* kName = "vkFreeCommandBuffers";
    static bool call(const auto& vk, vkFreeCommandBuffers& a) {
        return vk.vkFreeCommandBuffers && (vk.vkFreeCommandBuffers(a.device, a.commandPool, a.commandBufferCount, a.pCommandBuffers), true);
    }
};
struct vkBeginCommandBuffer {
    static constexpr std::int32_t kNumber = 90;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkCommandBuffer commandBuffer {};
    const VkCommandBufferBeginInfo* pBeginInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pBeginInfo); });
    }
    using Function = PFN_vkBeginCommandBuffer;
    static constexpr const char* kName = "vkBeginCommandBuffer";
    static bool call(const auto& vk, vkBeginCommandBuffer& a) {
        return vk.vkBeginCommandBuffer && (a.ret = vk.vkBeginCommandBuffer(a.commandBuffer, a.pBeginInfo), true);
    }
};
struct vkEndCommandBuffer {
    static constexpr std::int32_t kNumber = 91;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkCommandBuffer commandBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); });
    }
    using Function = PFN_vkEndCommandBuffer;
    static constexpr const char* kName = "vkEndCommandBuffer";
    static bool call(const auto& vk, vkEndCommandBuffer& a) {
        return vk.vkEndCommandBuffer && (a.ret = vk.vkEndCommandBuffer(a.commandBuffer), true);
    }
};
struct vkResetCommandBuffer {
    static constexpr std::int32_t kNumber = 92;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkCommandBuffer commandBuffer {};
    VkCommandBufferResetFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.flags); });
    }
    using Function = PFN_vkResetCommandBuffer;
    static constexpr const char* kName = "vkResetCommandBuffer";
    static bool call(const auto& vk, vkResetCommandBuffer& a) {
        return vk.vkResetCommandBuffer && (a.ret = vk.vkResetCommandBuffer(a.commandBuffer, a.flags), true);
    }
};
struct vkCmdBindPipeline {
    static constexpr std::int32_t kNumber = 93;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkPipelineBindPoint pipelineBindPoint {};
    VkPipeline pipeline {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.pipelineBindPoint, a.pipeline); });
    }
    using Function = PFN_vkCmdBindPipeline;
    static constexpr const char* kName = "vkCmdBindPipeline";
    static bool call(const auto& vk, vkCmdBindPipeline& a) {
        return vk.vkCmdBindPipeline && (vk.vkCmdBindPipeline(a.commandBuffer, a.pipelineBindPoint, a.pipeline), true);
    }
};
struct vkCmdSetAttachmentFeedbackLoopEnableEXT {
    static constexpr std::int32_t kNumber = 329;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkImageAspectFlags aspectMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.aspectMask); });
    }
    using Function = PFN_vkCmdSetAttachmentFeedbackLoopEnableEXT;
    static constexpr const char* kName = "vkCmdSetAttachmentFeedbackLoopEnableEXT";
    static bool call(const auto& vk, vkCmdSetAttachmentFeedbackLoopEnableEXT& a) {
        return vk.vkCmdSetAttachmentFeedbackLoopEnableEXT && (vk.vkCmdSetAttachmentFeedbackLoopEnableEXT(a.commandBuffer, a.aspectMask), true);
    }
};
struct vkCmdSetViewport {
    static constexpr std::int32_t kNumber = 94;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdSetViewport;
    static constexpr const char* kName = "vkCmdSetViewport";
    static bool call(const auto& vk, vkCmdSetViewport& a) {
        return vk.vkCmdSetViewport && (vk.vkCmdSetViewport(a.commandBuffer, a.firstViewport, a.viewportCount, a.pViewports), true);
    }
};
struct vkCmdSetScissor {
    static constexpr std::int32_t kNumber = 95;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdSetScissor;
    static constexpr const char* kName = "vkCmdSetScissor";
    static bool call(const auto& vk, vkCmdSetScissor& a) {
        return vk.vkCmdSetScissor && (vk.vkCmdSetScissor(a.commandBuffer, a.firstScissor, a.scissorCount, a.pScissors), true);
    }
};
struct vkCmdSetLineWidth {
    static constexpr std::int32_t kNumber = 96;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    float lineWidth {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.lineWidth); });
    }
    using Function = PFN_vkCmdSetLineWidth;
    static constexpr const char* kName = "vkCmdSetLineWidth";
    static bool call(const auto& vk, vkCmdSetLineWidth& a) {
        return vk.vkCmdSetLineWidth && (vk.vkCmdSetLineWidth(a.commandBuffer, a.lineWidth), true);
    }
};
struct vkCmdSetDepthBias {
    static constexpr std::int32_t kNumber = 97;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    float depthBiasConstantFactor {};
    float depthBiasClamp {};
    float depthBiasSlopeFactor {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthBiasConstantFactor, a.depthBiasClamp, a.depthBiasSlopeFactor); });
    }
    using Function = PFN_vkCmdSetDepthBias;
    static constexpr const char* kName = "vkCmdSetDepthBias";
    static bool call(const auto& vk, vkCmdSetDepthBias& a) {
        return vk.vkCmdSetDepthBias && (vk.vkCmdSetDepthBias(a.commandBuffer, a.depthBiasConstantFactor, a.depthBiasClamp, a.depthBiasSlopeFactor), true);
    }
};
struct vkCmdSetBlendConstants {
    static constexpr std::int32_t kNumber = 98;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const float* blendConstants {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.many(a.blendConstants, 4); });
    }
    using Function = PFN_vkCmdSetBlendConstants;
    static constexpr const char* kName = "vkCmdSetBlendConstants";
    static bool call(const auto& vk, vkCmdSetBlendConstants& a) {
        return vk.vkCmdSetBlendConstants && (vk.vkCmdSetBlendConstants(a.commandBuffer, a.blendConstants), true);
    }
};
struct vkCmdSetDepthBounds {
    static constexpr std::int32_t kNumber = 99;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    float minDepthBounds {};
    float maxDepthBounds {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.minDepthBounds, a.maxDepthBounds); });
    }
    using Function = PFN_vkCmdSetDepthBounds;
    static constexpr const char* kName = "vkCmdSetDepthBounds";
    static bool call(const auto& vk, vkCmdSetDepthBounds& a) {
        return vk.vkCmdSetDepthBounds && (vk.vkCmdSetDepthBounds(a.commandBuffer, a.minDepthBounds, a.maxDepthBounds), true);
    }
};
struct vkCmdSetStencilCompareMask {
    static constexpr std::int32_t kNumber = 100;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkStencilFaceFlags faceMask {};
    uint32_t compareMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.faceMask, a.compareMask); });
    }
    using Function = PFN_vkCmdSetStencilCompareMask;
    static constexpr const char* kName = "vkCmdSetStencilCompareMask";
    static bool call(const auto& vk, vkCmdSetStencilCompareMask& a) {
        return vk.vkCmdSetStencilCompareMask && (vk.vkCmdSetStencilCompareMask(a.commandBuffer, a.faceMask, a.compareMask), true);
    }
};
struct vkCmdSetStencilWriteMask {
    static constexpr std::int32_t kNumber = 101;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkStencilFaceFlags faceMask {};
    uint32_t writeMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.faceMask, a.writeMask); });
    }
    using Function = PFN_vkCmdSetStencilWriteMask;
    static constexpr const char* kName = "vkCmdSetStencilWriteMask";
    static bool call(const auto& vk, vkCmdSetStencilWriteMask& a) {
        return vk.vkCmdSetStencilWriteMask && (vk.vkCmdSetStencilWriteMask(a.commandBuffer, a.faceMask, a.writeMask), true);
    }
};
struct vkCmdSetStencilReference {
    static constexpr std::int32_t kNumber = 102;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkStencilFaceFlags faceMask {};
    uint32_t reference {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.faceMask, a.reference); });
    }
    using Function = PFN_vkCmdSetStencilReference;
    static constexpr const char* kName = "vkCmdSetStencilReference";
    static bool call(const auto& vk, vkCmdSetStencilReference& a) {
        return vk.vkCmdSetStencilReference && (vk.vkCmdSetStencilReference(a.commandBuffer, a.faceMask, a.reference), true);
    }
};
struct vkCmdBindDescriptorSets {
    static constexpr std::int32_t kNumber = 103;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdBindDescriptorSets;
    static constexpr const char* kName = "vkCmdBindDescriptorSets";
    static bool call(const auto& vk, vkCmdBindDescriptorSets& a) {
        return vk.vkCmdBindDescriptorSets && (vk.vkCmdBindDescriptorSets(a.commandBuffer, a.pipelineBindPoint, a.layout, a.firstSet, a.descriptorSetCount, a.pDescriptorSets, a.dynamicOffsetCount, a.pDynamicOffsets), true);
    }
};
struct vkCmdBindIndexBuffer {
    static constexpr std::int32_t kNumber = 104;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    VkIndexType indexType {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.indexType); });
    }
    using Function = PFN_vkCmdBindIndexBuffer;
    static constexpr const char* kName = "vkCmdBindIndexBuffer";
    static bool call(const auto& vk, vkCmdBindIndexBuffer& a) {
        return vk.vkCmdBindIndexBuffer && (vk.vkCmdBindIndexBuffer(a.commandBuffer, a.buffer, a.offset, a.indexType), true);
    }
};
struct vkCmdBindVertexBuffers {
    static constexpr std::int32_t kNumber = 105;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdBindVertexBuffers;
    static constexpr const char* kName = "vkCmdBindVertexBuffers";
    static bool call(const auto& vk, vkCmdBindVertexBuffers& a) {
        return vk.vkCmdBindVertexBuffers && (vk.vkCmdBindVertexBuffers(a.commandBuffer, a.firstBinding, a.bindingCount, a.pBuffers, a.pOffsets), true);
    }
};
struct vkCmdDraw {
    static constexpr std::int32_t kNumber = 106;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    uint32_t vertexCount {};
    uint32_t instanceCount {};
    uint32_t firstVertex {};
    uint32_t firstInstance {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.vertexCount, a.instanceCount, a.firstVertex, a.firstInstance); });
    }
    using Function = PFN_vkCmdDraw;
    static constexpr const char* kName = "vkCmdDraw";
    static bool call(const auto& vk, vkCmdDraw& a) {
        return vk.vkCmdDraw && (vk.vkCmdDraw(a.commandBuffer, a.vertexCount, a.instanceCount, a.firstVertex, a.firstInstance), true);
    }
};
struct vkCmdDrawIndexed {
    static constexpr std::int32_t kNumber = 107;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdDrawIndexed;
    static constexpr const char* kName = "vkCmdDrawIndexed";
    static bool call(const auto& vk, vkCmdDrawIndexed& a) {
        return vk.vkCmdDrawIndexed && (vk.vkCmdDrawIndexed(a.commandBuffer, a.indexCount, a.instanceCount, a.firstIndex, a.vertexOffset, a.firstInstance), true);
    }
};
struct vkCmdDrawIndirect {
    static constexpr std::int32_t kNumber = 108;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    uint32_t drawCount {};
    uint32_t stride {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride); });
    }
    using Function = PFN_vkCmdDrawIndirect;
    static constexpr const char* kName = "vkCmdDrawIndirect";
    static bool call(const auto& vk, vkCmdDrawIndirect& a) {
        return vk.vkCmdDrawIndirect && (vk.vkCmdDrawIndirect(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride), true);
    }
};
struct vkCmdDrawIndexedIndirect {
    static constexpr std::int32_t kNumber = 109;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    uint32_t drawCount {};
    uint32_t stride {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride); });
    }
    using Function = PFN_vkCmdDrawIndexedIndirect;
    static constexpr const char* kName = "vkCmdDrawIndexedIndirect";
    static bool call(const auto& vk, vkCmdDrawIndexedIndirect& a) {
        return vk.vkCmdDrawIndexedIndirect && (vk.vkCmdDrawIndexedIndirect(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride), true);
    }
};
struct vkCmdDispatch {
    static constexpr std::int32_t kNumber = 110;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    uint32_t groupCountX {};
    uint32_t groupCountY {};
    uint32_t groupCountZ {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.groupCountX, a.groupCountY, a.groupCountZ); });
    }
    using Function = PFN_vkCmdDispatch;
    static constexpr const char* kName = "vkCmdDispatch";
    static bool call(const auto& vk, vkCmdDispatch& a) {
        return vk.vkCmdDispatch && (vk.vkCmdDispatch(a.commandBuffer, a.groupCountX, a.groupCountY, a.groupCountZ), true);
    }
};
struct vkCmdDispatchIndirect {
    static constexpr std::int32_t kNumber = 111;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset); });
    }
    using Function = PFN_vkCmdDispatchIndirect;
    static constexpr const char* kName = "vkCmdDispatchIndirect";
    static bool call(const auto& vk, vkCmdDispatchIndirect& a) {
        return vk.vkCmdDispatchIndirect && (vk.vkCmdDispatchIndirect(a.commandBuffer, a.buffer, a.offset), true);
    }
};
struct vkCmdCopyBuffer {
    static constexpr std::int32_t kNumber = 112;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdCopyBuffer;
    static constexpr const char* kName = "vkCmdCopyBuffer";
    static bool call(const auto& vk, vkCmdCopyBuffer& a) {
        return vk.vkCmdCopyBuffer && (vk.vkCmdCopyBuffer(a.commandBuffer, a.srcBuffer, a.dstBuffer, a.regionCount, a.pRegions), true);
    }
};
struct vkCmdCopyImage {
    static constexpr std::int32_t kNumber = 113;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdCopyImage;
    static constexpr const char* kName = "vkCmdCopyImage";
    static bool call(const auto& vk, vkCmdCopyImage& a) {
        return vk.vkCmdCopyImage && (vk.vkCmdCopyImage(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstImage, a.dstImageLayout, a.regionCount, a.pRegions), true);
    }
};
struct vkCmdBlitImage {
    static constexpr std::int32_t kNumber = 114;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdBlitImage;
    static constexpr const char* kName = "vkCmdBlitImage";
    static bool call(const auto& vk, vkCmdBlitImage& a) {
        return vk.vkCmdBlitImage && (vk.vkCmdBlitImage(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstImage, a.dstImageLayout, a.regionCount, a.pRegions, a.filter), true);
    }
};
struct vkCmdCopyBufferToImage {
    static constexpr std::int32_t kNumber = 115;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdCopyBufferToImage;
    static constexpr const char* kName = "vkCmdCopyBufferToImage";
    static bool call(const auto& vk, vkCmdCopyBufferToImage& a) {
        return vk.vkCmdCopyBufferToImage && (vk.vkCmdCopyBufferToImage(a.commandBuffer, a.srcBuffer, a.dstImage, a.dstImageLayout, a.regionCount, a.pRegions), true);
    }
};
struct vkCmdCopyImageToBuffer {
    static constexpr std::int32_t kNumber = 116;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdCopyImageToBuffer;
    static constexpr const char* kName = "vkCmdCopyImageToBuffer";
    static bool call(const auto& vk, vkCmdCopyImageToBuffer& a) {
        return vk.vkCmdCopyImageToBuffer && (vk.vkCmdCopyImageToBuffer(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstBuffer, a.regionCount, a.pRegions), true);
    }
};
struct vkCmdUpdateBuffer {
    static constexpr std::int32_t kNumber = 117;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdUpdateBuffer;
    static constexpr const char* kName = "vkCmdUpdateBuffer";
    static bool call(const auto& vk, vkCmdUpdateBuffer& a) {
        return vk.vkCmdUpdateBuffer && (vk.vkCmdUpdateBuffer(a.commandBuffer, a.dstBuffer, a.dstOffset, a.dataSize, a.pData), true);
    }
};
struct vkCmdFillBuffer {
    static constexpr std::int32_t kNumber = 118;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBuffer dstBuffer {};
    VkDeviceSize dstOffset {};
    VkDeviceSize size {};
    uint32_t data {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.dstBuffer, a.dstOffset, a.size, a.data); });
    }
    using Function = PFN_vkCmdFillBuffer;
    static constexpr const char* kName = "vkCmdFillBuffer";
    static bool call(const auto& vk, vkCmdFillBuffer& a) {
        return vk.vkCmdFillBuffer && (vk.vkCmdFillBuffer(a.commandBuffer, a.dstBuffer, a.dstOffset, a.size, a.data), true);
    }
};
struct vkCmdClearColorImage {
    static constexpr std::int32_t kNumber = 119;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdClearColorImage;
    static constexpr const char* kName = "vkCmdClearColorImage";
    static bool call(const auto& vk, vkCmdClearColorImage& a) {
        return vk.vkCmdClearColorImage && (vk.vkCmdClearColorImage(a.commandBuffer, a.image, a.imageLayout, a.pColor, a.rangeCount, a.pRanges), true);
    }
};
struct vkCmdClearDepthStencilImage {
    static constexpr std::int32_t kNumber = 120;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdClearDepthStencilImage;
    static constexpr const char* kName = "vkCmdClearDepthStencilImage";
    static bool call(const auto& vk, vkCmdClearDepthStencilImage& a) {
        return vk.vkCmdClearDepthStencilImage && (vk.vkCmdClearDepthStencilImage(a.commandBuffer, a.image, a.imageLayout, a.pDepthStencil, a.rangeCount, a.pRanges), true);
    }
};
struct vkCmdClearAttachments {
    static constexpr std::int32_t kNumber = 121;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdClearAttachments;
    static constexpr const char* kName = "vkCmdClearAttachments";
    static bool call(const auto& vk, vkCmdClearAttachments& a) {
        return vk.vkCmdClearAttachments && (vk.vkCmdClearAttachments(a.commandBuffer, a.attachmentCount, a.pAttachments, a.rectCount, a.pRects), true);
    }
};
struct vkCmdResolveImage {
    static constexpr std::int32_t kNumber = 122;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdResolveImage;
    static constexpr const char* kName = "vkCmdResolveImage";
    static bool call(const auto& vk, vkCmdResolveImage& a) {
        return vk.vkCmdResolveImage && (vk.vkCmdResolveImage(a.commandBuffer, a.srcImage, a.srcImageLayout, a.dstImage, a.dstImageLayout, a.regionCount, a.pRegions), true);
    }
};
struct vkCmdSetEvent {
    static constexpr std::int32_t kNumber = 123;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkEvent event {};
    VkPipelineStageFlags stageMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.event, a.stageMask); });
    }
    using Function = PFN_vkCmdSetEvent;
    static constexpr const char* kName = "vkCmdSetEvent";
    static bool call(const auto& vk, vkCmdSetEvent& a) {
        return vk.vkCmdSetEvent && (vk.vkCmdSetEvent(a.commandBuffer, a.event, a.stageMask), true);
    }
};
struct vkCmdResetEvent {
    static constexpr std::int32_t kNumber = 124;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkEvent event {};
    VkPipelineStageFlags stageMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.event, a.stageMask); });
    }
    using Function = PFN_vkCmdResetEvent;
    static constexpr const char* kName = "vkCmdResetEvent";
    static bool call(const auto& vk, vkCmdResetEvent& a) {
        return vk.vkCmdResetEvent && (vk.vkCmdResetEvent(a.commandBuffer, a.event, a.stageMask), true);
    }
};
struct vkCmdWaitEvents {
    static constexpr std::int32_t kNumber = 125;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdWaitEvents;
    static constexpr const char* kName = "vkCmdWaitEvents";
    static bool call(const auto& vk, vkCmdWaitEvents& a) {
        return vk.vkCmdWaitEvents && (vk.vkCmdWaitEvents(a.commandBuffer, a.eventCount, a.pEvents, a.srcStageMask, a.dstStageMask, a.memoryBarrierCount, a.pMemoryBarriers, a.bufferMemoryBarrierCount, a.pBufferMemoryBarriers, a.imageMemoryBarrierCount, a.pImageMemoryBarriers), true);
    }
};
struct vkCmdPipelineBarrier {
    static constexpr std::int32_t kNumber = 126;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdPipelineBarrier;
    static constexpr const char* kName = "vkCmdPipelineBarrier";
    static bool call(const auto& vk, vkCmdPipelineBarrier& a) {
        return vk.vkCmdPipelineBarrier && (vk.vkCmdPipelineBarrier(a.commandBuffer, a.srcStageMask, a.dstStageMask, a.dependencyFlags, a.memoryBarrierCount, a.pMemoryBarriers, a.bufferMemoryBarrierCount, a.pBufferMemoryBarriers, a.imageMemoryBarrierCount, a.pImageMemoryBarriers), true);
    }
};
struct vkCmdBeginQuery {
    static constexpr std::int32_t kNumber = 127;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t query {};
    VkQueryControlFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.query, a.flags); });
    }
    using Function = PFN_vkCmdBeginQuery;
    static constexpr const char* kName = "vkCmdBeginQuery";
    static bool call(const auto& vk, vkCmdBeginQuery& a) {
        return vk.vkCmdBeginQuery && (vk.vkCmdBeginQuery(a.commandBuffer, a.queryPool, a.query, a.flags), true);
    }
};
struct vkCmdEndQuery {
    static constexpr std::int32_t kNumber = 128;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t query {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.query); });
    }
    using Function = PFN_vkCmdEndQuery;
    static constexpr const char* kName = "vkCmdEndQuery";
    static bool call(const auto& vk, vkCmdEndQuery& a) {
        return vk.vkCmdEndQuery && (vk.vkCmdEndQuery(a.commandBuffer, a.queryPool, a.query), true);
    }
};
struct vkCmdBeginConditionalRenderingEXT {
    static constexpr std::int32_t kNumber = 240;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkConditionalRenderingBeginInfoEXT* pConditionalRenderingBegin {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pConditionalRenderingBegin); });
    }
    using Function = PFN_vkCmdBeginConditionalRenderingEXT;
    static constexpr const char* kName = "vkCmdBeginConditionalRenderingEXT";
    static bool call(const auto& vk, vkCmdBeginConditionalRenderingEXT& a) {
        return vk.vkCmdBeginConditionalRenderingEXT && (vk.vkCmdBeginConditionalRenderingEXT(a.commandBuffer, a.pConditionalRenderingBegin), true);
    }
};
struct vkCmdEndConditionalRenderingEXT {
    static constexpr std::int32_t kNumber = 241;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); });
    }
    using Function = PFN_vkCmdEndConditionalRenderingEXT;
    static constexpr const char* kName = "vkCmdEndConditionalRenderingEXT";
    static bool call(const auto& vk, vkCmdEndConditionalRenderingEXT& a) {
        return vk.vkCmdEndConditionalRenderingEXT && (vk.vkCmdEndConditionalRenderingEXT(a.commandBuffer), true);
    }
};
struct vkCmdResetQueryPool {
    static constexpr std::int32_t kNumber = 129;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t firstQuery {};
    uint32_t queryCount {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.firstQuery, a.queryCount); });
    }
    using Function = PFN_vkCmdResetQueryPool;
    static constexpr const char* kName = "vkCmdResetQueryPool";
    static bool call(const auto& vk, vkCmdResetQueryPool& a) {
        return vk.vkCmdResetQueryPool && (vk.vkCmdResetQueryPool(a.commandBuffer, a.queryPool, a.firstQuery, a.queryCount), true);
    }
};
struct vkCmdWriteTimestamp {
    static constexpr std::int32_t kNumber = 130;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkPipelineStageFlagBits pipelineStage {};
    VkQueryPool queryPool {};
    uint32_t query {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.pipelineStage, a.queryPool, a.query); });
    }
    using Function = PFN_vkCmdWriteTimestamp;
    static constexpr const char* kName = "vkCmdWriteTimestamp";
    static bool call(const auto& vk, vkCmdWriteTimestamp& a) {
        return vk.vkCmdWriteTimestamp && (vk.vkCmdWriteTimestamp(a.commandBuffer, a.pipelineStage, a.queryPool, a.query), true);
    }
};
struct vkCmdCopyQueryPoolResults {
    static constexpr std::int32_t kNumber = 131;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdCopyQueryPoolResults;
    static constexpr const char* kName = "vkCmdCopyQueryPoolResults";
    static bool call(const auto& vk, vkCmdCopyQueryPoolResults& a) {
        return vk.vkCmdCopyQueryPoolResults && (vk.vkCmdCopyQueryPoolResults(a.commandBuffer, a.queryPool, a.firstQuery, a.queryCount, a.dstBuffer, a.dstOffset, a.stride, a.flags), true);
    }
};
struct vkCmdPushConstants {
    static constexpr std::int32_t kNumber = 132;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdPushConstants;
    static constexpr const char* kName = "vkCmdPushConstants";
    static bool call(const auto& vk, vkCmdPushConstants& a) {
        return vk.vkCmdPushConstants && (vk.vkCmdPushConstants(a.commandBuffer, a.layout, a.stageFlags, a.offset, a.size, a.pValues), true);
    }
};
struct vkCmdBeginRenderPass {
    static constexpr std::int32_t kNumber = 133;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkRenderPassBeginInfo* pRenderPassBegin {};
    VkSubpassContents contents {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pRenderPassBegin); c(a.contents); });
    }
    using Function = PFN_vkCmdBeginRenderPass;
    static constexpr const char* kName = "vkCmdBeginRenderPass";
    static bool call(const auto& vk, vkCmdBeginRenderPass& a) {
        return vk.vkCmdBeginRenderPass && (vk.vkCmdBeginRenderPass(a.commandBuffer, a.pRenderPassBegin, a.contents), true);
    }
};
struct vkCmdNextSubpass {
    static constexpr std::int32_t kNumber = 134;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkSubpassContents contents {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.contents); });
    }
    using Function = PFN_vkCmdNextSubpass;
    static constexpr const char* kName = "vkCmdNextSubpass";
    static bool call(const auto& vk, vkCmdNextSubpass& a) {
        return vk.vkCmdNextSubpass && (vk.vkCmdNextSubpass(a.commandBuffer, a.contents), true);
    }
};
struct vkCmdEndRenderPass {
    static constexpr std::int32_t kNumber = 135;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); });
    }
    using Function = PFN_vkCmdEndRenderPass;
    static constexpr const char* kName = "vkCmdEndRenderPass";
    static bool call(const auto& vk, vkCmdEndRenderPass& a) {
        return vk.vkCmdEndRenderPass && (vk.vkCmdEndRenderPass(a.commandBuffer), true);
    }
};
struct vkCmdExecuteCommands {
    static constexpr std::int32_t kNumber = 136;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdExecuteCommands;
    static constexpr const char* kName = "vkCmdExecuteCommands";
    static bool call(const auto& vk, vkCmdExecuteCommands& a) {
        return vk.vkCmdExecuteCommands && (vk.vkCmdExecuteCommands(a.commandBuffer, a.commandBufferCount, a.pCommandBuffers), true);
    }
};
struct vkGetPhysicalDeviceFeatures2 {
    static constexpr std::int32_t kNumber = 147;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceFeatures2* pFeatures {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pFeatures); });
    }
    using Function = PFN_vkGetPhysicalDeviceFeatures2;
    static constexpr const char* kName = "vkGetPhysicalDeviceFeatures2";
    static bool call(const auto& vk, vkGetPhysicalDeviceFeatures2& a) {
        return vk.vkGetPhysicalDeviceFeatures2 && (vk.vkGetPhysicalDeviceFeatures2(a.physicalDevice, a.pFeatures), true);
    }
};
struct vkGetPhysicalDeviceProperties2 {
    static constexpr std::int32_t kNumber = 148;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceProperties2* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceProperties2;
    static constexpr const char* kName = "vkGetPhysicalDeviceProperties2";
    static bool call(const auto& vk, vkGetPhysicalDeviceProperties2& a) {
        return vk.vkGetPhysicalDeviceProperties2 && (vk.vkGetPhysicalDeviceProperties2(a.physicalDevice, a.pProperties), true);
    }
};
struct vkGetPhysicalDeviceFormatProperties2 {
    static constexpr std::int32_t kNumber = 149;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    VkFormat format {};
    VkFormatProperties2* pFormatProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice, a.format); });
        c.out([&] { c.one(a.pFormatProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceFormatProperties2;
    static constexpr const char* kName = "vkGetPhysicalDeviceFormatProperties2";
    static bool call(const auto& vk, vkGetPhysicalDeviceFormatProperties2& a) {
        return vk.vkGetPhysicalDeviceFormatProperties2 && (vk.vkGetPhysicalDeviceFormatProperties2(a.physicalDevice, a.format, a.pFormatProperties), true);
    }
};
struct vkGetPhysicalDeviceImageFormatProperties2 {
    static constexpr std::int32_t kNumber = 150;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceImageFormatInfo2* pImageFormatInfo {};
    VkImageFormatProperties2* pImageFormatProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pImageFormatInfo); });
        c.out([&] { c.one(a.pImageFormatProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceImageFormatProperties2;
    static constexpr const char* kName = "vkGetPhysicalDeviceImageFormatProperties2";
    static bool call(const auto& vk, vkGetPhysicalDeviceImageFormatProperties2& a) {
        return vk.vkGetPhysicalDeviceImageFormatProperties2 && (a.ret = vk.vkGetPhysicalDeviceImageFormatProperties2(a.physicalDevice, a.pImageFormatInfo, a.pImageFormatProperties), true);
    }
};
struct vkGetPhysicalDeviceQueueFamilyProperties2 {
    static constexpr std::int32_t kNumber = 151;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetPhysicalDeviceQueueFamilyProperties2;
    static constexpr const char* kName = "vkGetPhysicalDeviceQueueFamilyProperties2";
    static bool call(const auto& vk, vkGetPhysicalDeviceQueueFamilyProperties2& a) {
        return vk.vkGetPhysicalDeviceQueueFamilyProperties2 && (vk.vkGetPhysicalDeviceQueueFamilyProperties2(a.physicalDevice, a.pQueueFamilyPropertyCount, a.pQueueFamilyProperties), true);
    }
};
struct vkGetPhysicalDeviceMemoryProperties2 {
    static constexpr std::int32_t kNumber = 152;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    VkPhysicalDeviceMemoryProperties2* pMemoryProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.out([&] { c.one(a.pMemoryProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceMemoryProperties2;
    static constexpr const char* kName = "vkGetPhysicalDeviceMemoryProperties2";
    static bool call(const auto& vk, vkGetPhysicalDeviceMemoryProperties2& a) {
        return vk.vkGetPhysicalDeviceMemoryProperties2 && (vk.vkGetPhysicalDeviceMemoryProperties2(a.physicalDevice, a.pMemoryProperties), true);
    }
};
struct vkGetPhysicalDeviceSparseImageFormatProperties2 {
    static constexpr std::int32_t kNumber = 153;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceSparseImageFormatInfo2* pFormatInfo {};
    uint32_t* pPropertyCount {};
    VkSparseImageFormatProperties2* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pFormatInfo); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    using Function = PFN_vkGetPhysicalDeviceSparseImageFormatProperties2;
    static constexpr const char* kName = "vkGetPhysicalDeviceSparseImageFormatProperties2";
    static bool call(const auto& vk, vkGetPhysicalDeviceSparseImageFormatProperties2& a) {
        return vk.vkGetPhysicalDeviceSparseImageFormatProperties2 && (vk.vkGetPhysicalDeviceSparseImageFormatProperties2(a.physicalDevice, a.pFormatInfo, a.pPropertyCount, a.pProperties), true);
    }
};
struct vkCmdPushDescriptorSet {
    static constexpr std::int32_t kNumber = 249;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdPushDescriptorSet;
    static constexpr const char* kName = "vkCmdPushDescriptorSet";
    static bool call(const auto& vk, vkCmdPushDescriptorSet& a) {
        return vk.vkCmdPushDescriptorSet && (vk.vkCmdPushDescriptorSet(a.commandBuffer, a.pipelineBindPoint, a.layout, a.set, a.descriptorWriteCount, a.pDescriptorWrites), true);
    }
};
struct vkTrimCommandPool {
    static constexpr std::int32_t kNumber = 154;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkCommandPool commandPool {};
    VkCommandPoolTrimFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.commandPool, a.flags); });
    }
    using Function = PFN_vkTrimCommandPool;
    static constexpr const char* kName = "vkTrimCommandPool";
    static bool call(const auto& vk, vkTrimCommandPool& a) {
        return vk.vkTrimCommandPool && (vk.vkTrimCommandPool(a.device, a.commandPool, a.flags), true);
    }
};
struct vkGetPhysicalDeviceExternalBufferProperties {
    static constexpr std::int32_t kNumber = 161;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceExternalBufferInfo* pExternalBufferInfo {};
    VkExternalBufferProperties* pExternalBufferProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pExternalBufferInfo); });
        c.out([&] { c.one(a.pExternalBufferProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceExternalBufferProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceExternalBufferProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceExternalBufferProperties& a) {
        return vk.vkGetPhysicalDeviceExternalBufferProperties && (vk.vkGetPhysicalDeviceExternalBufferProperties(a.physicalDevice, a.pExternalBufferInfo, a.pExternalBufferProperties), true);
    }
};
struct vkGetPhysicalDeviceExternalSemaphoreProperties {
    static constexpr std::int32_t kNumber = 163;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceExternalSemaphoreInfo* pExternalSemaphoreInfo {};
    VkExternalSemaphoreProperties* pExternalSemaphoreProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pExternalSemaphoreInfo); });
        c.out([&] { c.one(a.pExternalSemaphoreProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceExternalSemaphoreProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceExternalSemaphoreProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceExternalSemaphoreProperties& a) {
        return vk.vkGetPhysicalDeviceExternalSemaphoreProperties && (vk.vkGetPhysicalDeviceExternalSemaphoreProperties(a.physicalDevice, a.pExternalSemaphoreInfo, a.pExternalSemaphoreProperties), true);
    }
};
struct vkGetPhysicalDeviceExternalFenceProperties {
    static constexpr std::int32_t kNumber = 162;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    const VkPhysicalDeviceExternalFenceInfo* pExternalFenceInfo {};
    VkExternalFenceProperties* pExternalFenceProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); c.one(a.pExternalFenceInfo); });
        c.out([&] { c.one(a.pExternalFenceProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceExternalFenceProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceExternalFenceProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceExternalFenceProperties& a) {
        return vk.vkGetPhysicalDeviceExternalFenceProperties && (vk.vkGetPhysicalDeviceExternalFenceProperties(a.physicalDevice, a.pExternalFenceInfo, a.pExternalFenceProperties), true);
    }
};
struct vkEnumeratePhysicalDeviceGroups {
    static constexpr std::int32_t kNumber = 143;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkEnumeratePhysicalDeviceGroups;
    static constexpr const char* kName = "vkEnumeratePhysicalDeviceGroups";
    static bool call(const auto& vk, vkEnumeratePhysicalDeviceGroups& a) {
        return vk.vkEnumeratePhysicalDeviceGroups && (a.ret = vk.vkEnumeratePhysicalDeviceGroups(a.instance, a.pPhysicalDeviceGroupCount, a.pPhysicalDeviceGroupProperties), true);
    }
};
struct vkGetDeviceGroupPeerMemoryFeatures {
    static constexpr std::int32_t kNumber = 140;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    uint32_t heapIndex {};
    uint32_t localDeviceIndex {};
    uint32_t remoteDeviceIndex {};
    VkPeerMemoryFeatureFlags* pPeerMemoryFeatures {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.heapIndex, a.localDeviceIndex, a.remoteDeviceIndex); });
        c.out([&] { c.one(a.pPeerMemoryFeatures); });
    }
    using Function = PFN_vkGetDeviceGroupPeerMemoryFeatures;
    static constexpr const char* kName = "vkGetDeviceGroupPeerMemoryFeatures";
    static bool call(const auto& vk, vkGetDeviceGroupPeerMemoryFeatures& a) {
        return vk.vkGetDeviceGroupPeerMemoryFeatures && (vk.vkGetDeviceGroupPeerMemoryFeatures(a.device, a.heapIndex, a.localDeviceIndex, a.remoteDeviceIndex, a.pPeerMemoryFeatures), true);
    }
};
struct vkBindBufferMemory2 {
    static constexpr std::int32_t kNumber = 138;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    uint32_t bindInfoCount {};
    const VkBindBufferMemoryInfo* pBindInfos {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.bindInfoCount); c.many(a.pBindInfos, a.bindInfoCount); });
    }
    using Function = PFN_vkBindBufferMemory2;
    static constexpr const char* kName = "vkBindBufferMemory2";
    static bool call(const auto& vk, vkBindBufferMemory2& a) {
        return vk.vkBindBufferMemory2 && (a.ret = vk.vkBindBufferMemory2(a.device, a.bindInfoCount, a.pBindInfos), true);
    }
};
struct vkBindImageMemory2 {
    static constexpr std::int32_t kNumber = 139;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    uint32_t bindInfoCount {};
    const VkBindImageMemoryInfo* pBindInfos {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.bindInfoCount); c.many(a.pBindInfos, a.bindInfoCount); });
    }
    using Function = PFN_vkBindImageMemory2;
    static constexpr const char* kName = "vkBindImageMemory2";
    static bool call(const auto& vk, vkBindImageMemory2& a) {
        return vk.vkBindImageMemory2 && (a.ret = vk.vkBindImageMemory2(a.device, a.bindInfoCount, a.pBindInfos), true);
    }
};
struct vkCmdSetDeviceMask {
    static constexpr std::int32_t kNumber = 141;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    uint32_t deviceMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.deviceMask); });
    }
    using Function = PFN_vkCmdSetDeviceMask;
    static constexpr const char* kName = "vkCmdSetDeviceMask";
    static bool call(const auto& vk, vkCmdSetDeviceMask& a) {
        return vk.vkCmdSetDeviceMask && (vk.vkCmdSetDeviceMask(a.commandBuffer, a.deviceMask), true);
    }
};
struct vkCmdDispatchBase {
    static constexpr std::int32_t kNumber = 142;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdDispatchBase;
    static constexpr const char* kName = "vkCmdDispatchBase";
    static bool call(const auto& vk, vkCmdDispatchBase& a) {
        return vk.vkCmdDispatchBase && (vk.vkCmdDispatchBase(a.commandBuffer, a.baseGroupX, a.baseGroupY, a.baseGroupZ, a.groupCountX, a.groupCountY, a.groupCountZ), true);
    }
};
struct vkCreateDescriptorUpdateTemplate {
    static constexpr std::int32_t kNumber = 158;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkDescriptorUpdateTemplateCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkDescriptorUpdateTemplate* pDescriptorUpdateTemplate {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pDescriptorUpdateTemplate); });
    }
    using Function = PFN_vkCreateDescriptorUpdateTemplate;
    static constexpr const char* kName = "vkCreateDescriptorUpdateTemplate";
    static bool call(const auto& vk, vkCreateDescriptorUpdateTemplate& a) {
        return vk.vkCreateDescriptorUpdateTemplate && (a.ret = vk.vkCreateDescriptorUpdateTemplate(a.device, a.pCreateInfo, a.pAllocator, a.pDescriptorUpdateTemplate), true);
    }
};
struct vkDestroyDescriptorUpdateTemplate {
    static constexpr std::int32_t kNumber = 159;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkDescriptorUpdateTemplate descriptorUpdateTemplate {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.descriptorUpdateTemplate); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyDescriptorUpdateTemplate;
    static constexpr const char* kName = "vkDestroyDescriptorUpdateTemplate";
    static bool call(const auto& vk, vkDestroyDescriptorUpdateTemplate& a) {
        return vk.vkDestroyDescriptorUpdateTemplate && (vk.vkDestroyDescriptorUpdateTemplate(a.device, a.descriptorUpdateTemplate, a.pAllocator), true);
    }
};
struct vkCmdSetSampleLocationsEXT {
    static constexpr std::int32_t kNumber = 283;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkSampleLocationsInfoEXT* pSampleLocationsInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pSampleLocationsInfo); });
    }
    using Function = PFN_vkCmdSetSampleLocationsEXT;
    static constexpr const char* kName = "vkCmdSetSampleLocationsEXT";
    static bool call(const auto& vk, vkCmdSetSampleLocationsEXT& a) {
        return vk.vkCmdSetSampleLocationsEXT && (vk.vkCmdSetSampleLocationsEXT(a.commandBuffer, a.pSampleLocationsInfo), true);
    }
};
struct vkGetPhysicalDeviceMultisamplePropertiesEXT {
    static constexpr std::int32_t kNumber = 284;
    static constexpr bool kAnswers = true;
    VkPhysicalDevice physicalDevice {};
    VkSampleCountFlagBits samples {};
    VkMultisamplePropertiesEXT* pMultisampleProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice, a.samples); });
        c.out([&] { c.one(a.pMultisampleProperties); });
    }
    using Function = PFN_vkGetPhysicalDeviceMultisamplePropertiesEXT;
    static constexpr const char* kName = "vkGetPhysicalDeviceMultisamplePropertiesEXT";
    static bool call(const auto& vk, vkGetPhysicalDeviceMultisamplePropertiesEXT& a) {
        return vk.vkGetPhysicalDeviceMultisamplePropertiesEXT && (vk.vkGetPhysicalDeviceMultisamplePropertiesEXT(a.physicalDevice, a.samples, a.pMultisampleProperties), true);
    }
};
struct vkGetBufferMemoryRequirements2 {
    static constexpr std::int32_t kNumber = 145;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    const VkBufferMemoryRequirementsInfo2* pInfo {};
    VkMemoryRequirements2* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    using Function = PFN_vkGetBufferMemoryRequirements2;
    static constexpr const char* kName = "vkGetBufferMemoryRequirements2";
    static bool call(const auto& vk, vkGetBufferMemoryRequirements2& a) {
        return vk.vkGetBufferMemoryRequirements2 && (vk.vkGetBufferMemoryRequirements2(a.device, a.pInfo, a.pMemoryRequirements), true);
    }
};
struct vkGetImageMemoryRequirements2 {
    static constexpr std::int32_t kNumber = 144;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    const VkImageMemoryRequirementsInfo2* pInfo {};
    VkMemoryRequirements2* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    using Function = PFN_vkGetImageMemoryRequirements2;
    static constexpr const char* kName = "vkGetImageMemoryRequirements2";
    static bool call(const auto& vk, vkGetImageMemoryRequirements2& a) {
        return vk.vkGetImageMemoryRequirements2 && (vk.vkGetImageMemoryRequirements2(a.device, a.pInfo, a.pMemoryRequirements), true);
    }
};
struct vkGetImageSparseMemoryRequirements2 {
    static constexpr std::int32_t kNumber = 146;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetImageSparseMemoryRequirements2;
    static constexpr const char* kName = "vkGetImageSparseMemoryRequirements2";
    static bool call(const auto& vk, vkGetImageSparseMemoryRequirements2& a) {
        return vk.vkGetImageSparseMemoryRequirements2 && (vk.vkGetImageSparseMemoryRequirements2(a.device, a.pInfo, a.pSparseMemoryRequirementCount, a.pSparseMemoryRequirements), true);
    }
};
struct vkGetDeviceBufferMemoryRequirements {
    static constexpr std::int32_t kNumber = 230;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    const VkDeviceBufferMemoryRequirements* pInfo {};
    VkMemoryRequirements2* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    using Function = PFN_vkGetDeviceBufferMemoryRequirements;
    static constexpr const char* kName = "vkGetDeviceBufferMemoryRequirements";
    static bool call(const auto& vk, vkGetDeviceBufferMemoryRequirements& a) {
        return vk.vkGetDeviceBufferMemoryRequirements && (vk.vkGetDeviceBufferMemoryRequirements(a.device, a.pInfo, a.pMemoryRequirements), true);
    }
};
struct vkGetDeviceImageMemoryRequirements {
    static constexpr std::int32_t kNumber = 231;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    const VkDeviceImageMemoryRequirements* pInfo {};
    VkMemoryRequirements2* pMemoryRequirements {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pMemoryRequirements); });
    }
    using Function = PFN_vkGetDeviceImageMemoryRequirements;
    static constexpr const char* kName = "vkGetDeviceImageMemoryRequirements";
    static bool call(const auto& vk, vkGetDeviceImageMemoryRequirements& a) {
        return vk.vkGetDeviceImageMemoryRequirements && (vk.vkGetDeviceImageMemoryRequirements(a.device, a.pInfo, a.pMemoryRequirements), true);
    }
};
struct vkGetDeviceImageSparseMemoryRequirements {
    static constexpr std::int32_t kNumber = 232;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetDeviceImageSparseMemoryRequirements;
    static constexpr const char* kName = "vkGetDeviceImageSparseMemoryRequirements";
    static bool call(const auto& vk, vkGetDeviceImageSparseMemoryRequirements& a) {
        return vk.vkGetDeviceImageSparseMemoryRequirements && (vk.vkGetDeviceImageSparseMemoryRequirements(a.device, a.pInfo, a.pSparseMemoryRequirementCount, a.pSparseMemoryRequirements), true);
    }
};
struct vkCreateSamplerYcbcrConversion {
    static constexpr std::int32_t kNumber = 156;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkSamplerYcbcrConversionCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkSamplerYcbcrConversion* pYcbcrConversion {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pYcbcrConversion); });
    }
    using Function = PFN_vkCreateSamplerYcbcrConversion;
    static constexpr const char* kName = "vkCreateSamplerYcbcrConversion";
    static bool call(const auto& vk, vkCreateSamplerYcbcrConversion& a) {
        return vk.vkCreateSamplerYcbcrConversion && (a.ret = vk.vkCreateSamplerYcbcrConversion(a.device, a.pCreateInfo, a.pAllocator, a.pYcbcrConversion), true);
    }
};
struct vkDestroySamplerYcbcrConversion {
    static constexpr std::int32_t kNumber = 157;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkSamplerYcbcrConversion ycbcrConversion {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.ycbcrConversion); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroySamplerYcbcrConversion;
    static constexpr const char* kName = "vkDestroySamplerYcbcrConversion";
    static bool call(const auto& vk, vkDestroySamplerYcbcrConversion& a) {
        return vk.vkDestroySamplerYcbcrConversion && (vk.vkDestroySamplerYcbcrConversion(a.device, a.ycbcrConversion, a.pAllocator), true);
    }
};
struct vkGetDeviceQueue2 {
    static constexpr std::int32_t kNumber = 155;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    const VkDeviceQueueInfo2* pQueueInfo {};
    VkQueue* pQueue {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pQueueInfo); });
        c.out([&] { c.one(a.pQueue); });
    }
    using Function = PFN_vkGetDeviceQueue2;
    static constexpr const char* kName = "vkGetDeviceQueue2";
    static bool call(const auto& vk, vkGetDeviceQueue2& a) {
        return vk.vkGetDeviceQueue2 && (vk.vkGetDeviceQueue2(a.device, a.pQueueInfo, a.pQueue), true);
    }
};
struct vkGetDescriptorSetLayoutSupport {
    static constexpr std::int32_t kNumber = 164;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    const VkDescriptorSetLayoutCreateInfo* pCreateInfo {};
    VkDescriptorSetLayoutSupport* pSupport {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); });
        c.out([&] { c.one(a.pSupport); });
    }
    using Function = PFN_vkGetDescriptorSetLayoutSupport;
    static constexpr const char* kName = "vkGetDescriptorSetLayoutSupport";
    static bool call(const auto& vk, vkGetDescriptorSetLayoutSupport& a) {
        return vk.vkGetDescriptorSetLayoutSupport && (vk.vkGetDescriptorSetLayoutSupport(a.device, a.pCreateInfo, a.pSupport), true);
    }
};
struct vkGetPhysicalDeviceCalibrateableTimeDomainsKHR {
    static constexpr std::int32_t kNumber = 235;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    uint32_t* pTimeDomainCount {};
    VkTimeDomainKHR* pTimeDomains {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pTimeDomainCount); });
        c.out([&] { c.maybe_many(a.pTimeDomains, (a.pTimeDomainCount ? *a.pTimeDomainCount : 0)); });
    }
    using Function = PFN_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR;
    static constexpr const char* kName = "vkGetPhysicalDeviceCalibrateableTimeDomainsKHR";
    static bool call(const auto& vk, vkGetPhysicalDeviceCalibrateableTimeDomainsKHR& a) {
        return vk.vkGetPhysicalDeviceCalibrateableTimeDomainsKHR && (a.ret = vk.vkGetPhysicalDeviceCalibrateableTimeDomainsKHR(a.physicalDevice, a.pTimeDomainCount, a.pTimeDomains), true);
    }
};
struct vkGetCalibratedTimestampsKHR {
    static constexpr std::int32_t kNumber = 236;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetCalibratedTimestampsKHR;
    static constexpr const char* kName = "vkGetCalibratedTimestampsKHR";
    static bool call(const auto& vk, vkGetCalibratedTimestampsKHR& a) {
        return vk.vkGetCalibratedTimestampsKHR && (a.ret = vk.vkGetCalibratedTimestampsKHR(a.device, a.timestampCount, a.pTimestampInfos, a.pTimestamps, a.pMaxDeviation), true);
    }
};
struct vkCreateRenderPass2 {
    static constexpr std::int32_t kNumber = 167;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkRenderPassCreateInfo2* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkRenderPass* pRenderPass {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pRenderPass); });
    }
    using Function = PFN_vkCreateRenderPass2;
    static constexpr const char* kName = "vkCreateRenderPass2";
    static bool call(const auto& vk, vkCreateRenderPass2& a) {
        return vk.vkCreateRenderPass2 && (a.ret = vk.vkCreateRenderPass2(a.device, a.pCreateInfo, a.pAllocator, a.pRenderPass), true);
    }
};
struct vkCmdBeginRenderPass2 {
    static constexpr std::int32_t kNumber = 168;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkRenderPassBeginInfo* pRenderPassBegin {};
    const VkSubpassBeginInfo* pSubpassBeginInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pRenderPassBegin); c.one(a.pSubpassBeginInfo); });
    }
    using Function = PFN_vkCmdBeginRenderPass2;
    static constexpr const char* kName = "vkCmdBeginRenderPass2";
    static bool call(const auto& vk, vkCmdBeginRenderPass2& a) {
        return vk.vkCmdBeginRenderPass2 && (vk.vkCmdBeginRenderPass2(a.commandBuffer, a.pRenderPassBegin, a.pSubpassBeginInfo), true);
    }
};
struct vkCmdNextSubpass2 {
    static constexpr std::int32_t kNumber = 169;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkSubpassBeginInfo* pSubpassBeginInfo {};
    const VkSubpassEndInfo* pSubpassEndInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pSubpassBeginInfo); c.one(a.pSubpassEndInfo); });
    }
    using Function = PFN_vkCmdNextSubpass2;
    static constexpr const char* kName = "vkCmdNextSubpass2";
    static bool call(const auto& vk, vkCmdNextSubpass2& a) {
        return vk.vkCmdNextSubpass2 && (vk.vkCmdNextSubpass2(a.commandBuffer, a.pSubpassBeginInfo, a.pSubpassEndInfo), true);
    }
};
struct vkCmdEndRenderPass2 {
    static constexpr std::int32_t kNumber = 170;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkSubpassEndInfo* pSubpassEndInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pSubpassEndInfo); });
    }
    using Function = PFN_vkCmdEndRenderPass2;
    static constexpr const char* kName = "vkCmdEndRenderPass2";
    static bool call(const auto& vk, vkCmdEndRenderPass2& a) {
        return vk.vkCmdEndRenderPass2 && (vk.vkCmdEndRenderPass2(a.commandBuffer, a.pSubpassEndInfo), true);
    }
};
struct vkGetSemaphoreCounterValue {
    static constexpr std::int32_t kNumber = 172;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkSemaphore semaphore {};
    uint64_t* pValue {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.semaphore); });
        c.out([&] { c.one(a.pValue); });
    }
    using Function = PFN_vkGetSemaphoreCounterValue;
    static constexpr const char* kName = "vkGetSemaphoreCounterValue";
    static bool call(const auto& vk, vkGetSemaphoreCounterValue& a) {
        return vk.vkGetSemaphoreCounterValue && (a.ret = vk.vkGetSemaphoreCounterValue(a.device, a.semaphore, a.pValue), true);
    }
};
struct vkWaitSemaphores {
    static constexpr std::int32_t kNumber = 173;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkSemaphoreWaitInfo* pWaitInfo {};
    uint64_t timeout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pWaitInfo); c(a.timeout); });
    }
    using Function = PFN_vkWaitSemaphores;
    static constexpr const char* kName = "vkWaitSemaphores";
    static bool call(const auto& vk, vkWaitSemaphores& a) {
        return vk.vkWaitSemaphores && (a.ret = vk.vkWaitSemaphores(a.device, a.pWaitInfo, a.timeout), true);
    }
};
struct vkSignalSemaphore {
    static constexpr std::int32_t kNumber = 174;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkSemaphoreSignalInfo* pSignalInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pSignalInfo); });
    }
    using Function = PFN_vkSignalSemaphore;
    static constexpr const char* kName = "vkSignalSemaphore";
    static bool call(const auto& vk, vkSignalSemaphore& a) {
        return vk.vkSignalSemaphore && (a.ret = vk.vkSignalSemaphore(a.device, a.pSignalInfo), true);
    }
};
struct vkCmdDrawIndirectCount {
    static constexpr std::int32_t kNumber = 165;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdDrawIndirectCount;
    static constexpr const char* kName = "vkCmdDrawIndirectCount";
    static bool call(const auto& vk, vkCmdDrawIndirectCount& a) {
        return vk.vkCmdDrawIndirectCount && (vk.vkCmdDrawIndirectCount(a.commandBuffer, a.buffer, a.offset, a.countBuffer, a.countBufferOffset, a.maxDrawCount, a.stride), true);
    }
};
struct vkCmdDrawIndexedIndirectCount {
    static constexpr std::int32_t kNumber = 166;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdDrawIndexedIndirectCount;
    static constexpr const char* kName = "vkCmdDrawIndexedIndirectCount";
    static bool call(const auto& vk, vkCmdDrawIndexedIndirectCount& a) {
        return vk.vkCmdDrawIndexedIndirectCount && (vk.vkCmdDrawIndexedIndirectCount(a.commandBuffer, a.buffer, a.offset, a.countBuffer, a.countBufferOffset, a.maxDrawCount, a.stride), true);
    }
};
struct vkCmdBindTransformFeedbackBuffersEXT {
    static constexpr std::int32_t kNumber = 181;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdBindTransformFeedbackBuffersEXT;
    static constexpr const char* kName = "vkCmdBindTransformFeedbackBuffersEXT";
    static bool call(const auto& vk, vkCmdBindTransformFeedbackBuffersEXT& a) {
        return vk.vkCmdBindTransformFeedbackBuffersEXT && (vk.vkCmdBindTransformFeedbackBuffersEXT(a.commandBuffer, a.firstBinding, a.bindingCount, a.pBuffers, a.pOffsets, a.pSizes), true);
    }
};
struct vkCmdBeginTransformFeedbackEXT {
    static constexpr std::int32_t kNumber = 182;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdBeginTransformFeedbackEXT;
    static constexpr const char* kName = "vkCmdBeginTransformFeedbackEXT";
    static bool call(const auto& vk, vkCmdBeginTransformFeedbackEXT& a) {
        return vk.vkCmdBeginTransformFeedbackEXT && (vk.vkCmdBeginTransformFeedbackEXT(a.commandBuffer, a.firstCounterBuffer, a.counterBufferCount, a.pCounterBuffers, a.pCounterBufferOffsets), true);
    }
};
struct vkCmdEndTransformFeedbackEXT {
    static constexpr std::int32_t kNumber = 183;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdEndTransformFeedbackEXT;
    static constexpr const char* kName = "vkCmdEndTransformFeedbackEXT";
    static bool call(const auto& vk, vkCmdEndTransformFeedbackEXT& a) {
        return vk.vkCmdEndTransformFeedbackEXT && (vk.vkCmdEndTransformFeedbackEXT(a.commandBuffer, a.firstCounterBuffer, a.counterBufferCount, a.pCounterBuffers, a.pCounterBufferOffsets), true);
    }
};
struct vkCmdBeginQueryIndexedEXT {
    static constexpr std::int32_t kNumber = 184;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t query {};
    VkQueryControlFlags flags {};
    uint32_t index {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.query, a.flags, a.index); });
    }
    using Function = PFN_vkCmdBeginQueryIndexedEXT;
    static constexpr const char* kName = "vkCmdBeginQueryIndexedEXT";
    static bool call(const auto& vk, vkCmdBeginQueryIndexedEXT& a) {
        return vk.vkCmdBeginQueryIndexedEXT && (vk.vkCmdBeginQueryIndexedEXT(a.commandBuffer, a.queryPool, a.query, a.flags, a.index), true);
    }
};
struct vkCmdEndQueryIndexedEXT {
    static constexpr std::int32_t kNumber = 185;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkQueryPool queryPool {};
    uint32_t query {};
    uint32_t index {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.queryPool, a.query, a.index); });
    }
    using Function = PFN_vkCmdEndQueryIndexedEXT;
    static constexpr const char* kName = "vkCmdEndQueryIndexedEXT";
    static bool call(const auto& vk, vkCmdEndQueryIndexedEXT& a) {
        return vk.vkCmdEndQueryIndexedEXT && (vk.vkCmdEndQueryIndexedEXT(a.commandBuffer, a.queryPool, a.query, a.index), true);
    }
};
struct vkCmdDrawIndirectByteCountEXT {
    static constexpr std::int32_t kNumber = 186;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdDrawIndirectByteCountEXT;
    static constexpr const char* kName = "vkCmdDrawIndirectByteCountEXT";
    static bool call(const auto& vk, vkCmdDrawIndirectByteCountEXT& a) {
        return vk.vkCmdDrawIndirectByteCountEXT && (vk.vkCmdDrawIndirectByteCountEXT(a.commandBuffer, a.instanceCount, a.firstInstance, a.counterBuffer, a.counterBufferOffset, a.counterOffset, a.vertexStride), true);
    }
};
struct vkCmdDrawMeshTasksEXT {
    static constexpr std::int32_t kNumber = 332;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    uint32_t groupCountX {};
    uint32_t groupCountY {};
    uint32_t groupCountZ {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.groupCountX, a.groupCountY, a.groupCountZ); });
    }
    using Function = PFN_vkCmdDrawMeshTasksEXT;
    static constexpr const char* kName = "vkCmdDrawMeshTasksEXT";
    static bool call(const auto& vk, vkCmdDrawMeshTasksEXT& a) {
        return vk.vkCmdDrawMeshTasksEXT && (vk.vkCmdDrawMeshTasksEXT(a.commandBuffer, a.groupCountX, a.groupCountY, a.groupCountZ), true);
    }
};
struct vkCmdDrawMeshTasksIndirectEXT {
    static constexpr std::int32_t kNumber = 333;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    uint32_t drawCount {};
    uint32_t stride {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride); });
    }
    using Function = PFN_vkCmdDrawMeshTasksIndirectEXT;
    static constexpr const char* kName = "vkCmdDrawMeshTasksIndirectEXT";
    static bool call(const auto& vk, vkCmdDrawMeshTasksIndirectEXT& a) {
        return vk.vkCmdDrawMeshTasksIndirectEXT && (vk.vkCmdDrawMeshTasksIndirectEXT(a.commandBuffer, a.buffer, a.offset, a.drawCount, a.stride), true);
    }
};
struct vkCmdDrawMeshTasksIndirectCountEXT {
    static constexpr std::int32_t kNumber = 334;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdDrawMeshTasksIndirectCountEXT;
    static constexpr const char* kName = "vkCmdDrawMeshTasksIndirectCountEXT";
    static bool call(const auto& vk, vkCmdDrawMeshTasksIndirectCountEXT& a) {
        return vk.vkCmdDrawMeshTasksIndirectCountEXT && (vk.vkCmdDrawMeshTasksIndirectCountEXT(a.commandBuffer, a.buffer, a.offset, a.countBuffer, a.countBufferOffset, a.maxDrawCount, a.stride), true);
    }
};
struct vkGetBufferOpaqueCaptureAddress {
    static constexpr std::int32_t kNumber = 176;
    static constexpr bool kAnswers = true;
    uint64_t ret {};
    VkDevice device {};
    const VkBufferDeviceAddressInfo* pInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
    }
    using Function = PFN_vkGetBufferOpaqueCaptureAddress;
    static constexpr const char* kName = "vkGetBufferOpaqueCaptureAddress";
    static bool call(const auto& vk, vkGetBufferOpaqueCaptureAddress& a) {
        return vk.vkGetBufferOpaqueCaptureAddress && (a.ret = vk.vkGetBufferOpaqueCaptureAddress(a.device, a.pInfo), true);
    }
};
struct vkGetBufferDeviceAddress {
    static constexpr std::int32_t kNumber = 175;
    static constexpr bool kAnswers = true;
    VkDeviceAddress ret {};
    VkDevice device {};
    const VkBufferDeviceAddressInfo* pInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
    }
    using Function = PFN_vkGetBufferDeviceAddress;
    static constexpr const char* kName = "vkGetBufferDeviceAddress";
    static bool call(const auto& vk, vkGetBufferDeviceAddress& a) {
        return vk.vkGetBufferDeviceAddress && (a.ret = vk.vkGetBufferDeviceAddress(a.device, a.pInfo), true);
    }
};
struct vkGetDeviceMemoryOpaqueCaptureAddress {
    static constexpr std::int32_t kNumber = 177;
    static constexpr bool kAnswers = true;
    uint64_t ret {};
    VkDevice device {};
    const VkDeviceMemoryOpaqueCaptureAddressInfo* pInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
    }
    using Function = PFN_vkGetDeviceMemoryOpaqueCaptureAddress;
    static constexpr const char* kName = "vkGetDeviceMemoryOpaqueCaptureAddress";
    static bool call(const auto& vk, vkGetDeviceMemoryOpaqueCaptureAddress& a) {
        return vk.vkGetDeviceMemoryOpaqueCaptureAddress && (a.ret = vk.vkGetDeviceMemoryOpaqueCaptureAddress(a.device, a.pInfo), true);
    }
};
struct vkCmdSetLineStipple {
    static constexpr std::int32_t kNumber = 237;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    uint32_t lineStippleFactor {};
    uint16_t lineStipplePattern {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.lineStippleFactor, a.lineStipplePattern); });
    }
    using Function = PFN_vkCmdSetLineStipple;
    static constexpr const char* kName = "vkCmdSetLineStipple";
    static bool call(const auto& vk, vkCmdSetLineStipple& a) {
        return vk.vkCmdSetLineStipple && (vk.vkCmdSetLineStipple(a.commandBuffer, a.lineStippleFactor, a.lineStipplePattern), true);
    }
};
struct vkGetPhysicalDeviceToolProperties {
    static constexpr std::int32_t kNumber = 196;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    uint32_t* pToolCount {};
    VkPhysicalDeviceToolProperties* pToolProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pToolCount); });
        c.out([&] { c.maybe_many(a.pToolProperties, (a.pToolCount ? *a.pToolCount : 0)); });
    }
    using Function = PFN_vkGetPhysicalDeviceToolProperties;
    static constexpr const char* kName = "vkGetPhysicalDeviceToolProperties";
    static bool call(const auto& vk, vkGetPhysicalDeviceToolProperties& a) {
        return vk.vkGetPhysicalDeviceToolProperties && (a.ret = vk.vkGetPhysicalDeviceToolProperties(a.physicalDevice, a.pToolCount, a.pToolProperties), true);
    }
};
struct vkCmdSetCullMode {
    static constexpr std::int32_t kNumber = 215;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkCullModeFlags cullMode {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.cullMode); });
    }
    using Function = PFN_vkCmdSetCullMode;
    static constexpr const char* kName = "vkCmdSetCullMode";
    static bool call(const auto& vk, vkCmdSetCullMode& a) {
        return vk.vkCmdSetCullMode && (vk.vkCmdSetCullMode(a.commandBuffer, a.cullMode), true);
    }
};
struct vkCmdSetFrontFace {
    static constexpr std::int32_t kNumber = 216;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkFrontFace frontFace {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.frontFace); });
    }
    using Function = PFN_vkCmdSetFrontFace;
    static constexpr const char* kName = "vkCmdSetFrontFace";
    static bool call(const auto& vk, vkCmdSetFrontFace& a) {
        return vk.vkCmdSetFrontFace && (vk.vkCmdSetFrontFace(a.commandBuffer, a.frontFace), true);
    }
};
struct vkCmdSetPrimitiveTopology {
    static constexpr std::int32_t kNumber = 217;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkPrimitiveTopology primitiveTopology {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.primitiveTopology); });
    }
    using Function = PFN_vkCmdSetPrimitiveTopology;
    static constexpr const char* kName = "vkCmdSetPrimitiveTopology";
    static bool call(const auto& vk, vkCmdSetPrimitiveTopology& a) {
        return vk.vkCmdSetPrimitiveTopology && (vk.vkCmdSetPrimitiveTopology(a.commandBuffer, a.primitiveTopology), true);
    }
};
struct vkCmdSetViewportWithCount {
    static constexpr std::int32_t kNumber = 218;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    uint32_t viewportCount {};
    const VkViewport* pViewports {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.length(a.viewportCount); c.many(a.pViewports, a.viewportCount); });
    }
    using Function = PFN_vkCmdSetViewportWithCount;
    static constexpr const char* kName = "vkCmdSetViewportWithCount";
    static bool call(const auto& vk, vkCmdSetViewportWithCount& a) {
        return vk.vkCmdSetViewportWithCount && (vk.vkCmdSetViewportWithCount(a.commandBuffer, a.viewportCount, a.pViewports), true);
    }
};
struct vkCmdSetScissorWithCount {
    static constexpr std::int32_t kNumber = 219;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    uint32_t scissorCount {};
    const VkRect2D* pScissors {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.length(a.scissorCount); c.many(a.pScissors, a.scissorCount); });
    }
    using Function = PFN_vkCmdSetScissorWithCount;
    static constexpr const char* kName = "vkCmdSetScissorWithCount";
    static bool call(const auto& vk, vkCmdSetScissorWithCount& a) {
        return vk.vkCmdSetScissorWithCount && (vk.vkCmdSetScissorWithCount(a.commandBuffer, a.scissorCount, a.pScissors), true);
    }
};
struct vkCmdBindIndexBuffer2 {
    static constexpr std::int32_t kNumber = 279;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBuffer buffer {};
    VkDeviceSize offset {};
    VkDeviceSize size {};
    VkIndexType indexType {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.buffer, a.offset, a.size, a.indexType); });
    }
    using Function = PFN_vkCmdBindIndexBuffer2;
    static constexpr const char* kName = "vkCmdBindIndexBuffer2";
    static bool call(const auto& vk, vkCmdBindIndexBuffer2& a) {
        return vk.vkCmdBindIndexBuffer2 && (vk.vkCmdBindIndexBuffer2(a.commandBuffer, a.buffer, a.offset, a.size, a.indexType), true);
    }
};
struct vkCmdBindVertexBuffers2 {
    static constexpr std::int32_t kNumber = 220;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdBindVertexBuffers2;
    static constexpr const char* kName = "vkCmdBindVertexBuffers2";
    static bool call(const auto& vk, vkCmdBindVertexBuffers2& a) {
        return vk.vkCmdBindVertexBuffers2 && (vk.vkCmdBindVertexBuffers2(a.commandBuffer, a.firstBinding, a.bindingCount, a.pBuffers, a.pOffsets, a.pSizes, a.pStrides), true);
    }
};
struct vkCmdSetDepthTestEnable {
    static constexpr std::int32_t kNumber = 221;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthTestEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthTestEnable); });
    }
    using Function = PFN_vkCmdSetDepthTestEnable;
    static constexpr const char* kName = "vkCmdSetDepthTestEnable";
    static bool call(const auto& vk, vkCmdSetDepthTestEnable& a) {
        return vk.vkCmdSetDepthTestEnable && (vk.vkCmdSetDepthTestEnable(a.commandBuffer, a.depthTestEnable), true);
    }
};
struct vkCmdSetDepthWriteEnable {
    static constexpr std::int32_t kNumber = 222;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthWriteEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthWriteEnable); });
    }
    using Function = PFN_vkCmdSetDepthWriteEnable;
    static constexpr const char* kName = "vkCmdSetDepthWriteEnable";
    static bool call(const auto& vk, vkCmdSetDepthWriteEnable& a) {
        return vk.vkCmdSetDepthWriteEnable && (vk.vkCmdSetDepthWriteEnable(a.commandBuffer, a.depthWriteEnable), true);
    }
};
struct vkCmdSetDepthCompareOp {
    static constexpr std::int32_t kNumber = 223;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkCompareOp depthCompareOp {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthCompareOp); });
    }
    using Function = PFN_vkCmdSetDepthCompareOp;
    static constexpr const char* kName = "vkCmdSetDepthCompareOp";
    static bool call(const auto& vk, vkCmdSetDepthCompareOp& a) {
        return vk.vkCmdSetDepthCompareOp && (vk.vkCmdSetDepthCompareOp(a.commandBuffer, a.depthCompareOp), true);
    }
};
struct vkCmdSetDepthBoundsTestEnable {
    static constexpr std::int32_t kNumber = 224;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthBoundsTestEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthBoundsTestEnable); });
    }
    using Function = PFN_vkCmdSetDepthBoundsTestEnable;
    static constexpr const char* kName = "vkCmdSetDepthBoundsTestEnable";
    static bool call(const auto& vk, vkCmdSetDepthBoundsTestEnable& a) {
        return vk.vkCmdSetDepthBoundsTestEnable && (vk.vkCmdSetDepthBoundsTestEnable(a.commandBuffer, a.depthBoundsTestEnable), true);
    }
};
struct vkCmdSetStencilTestEnable {
    static constexpr std::int32_t kNumber = 225;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 stencilTestEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.stencilTestEnable); });
    }
    using Function = PFN_vkCmdSetStencilTestEnable;
    static constexpr const char* kName = "vkCmdSetStencilTestEnable";
    static bool call(const auto& vk, vkCmdSetStencilTestEnable& a) {
        return vk.vkCmdSetStencilTestEnable && (vk.vkCmdSetStencilTestEnable(a.commandBuffer, a.stencilTestEnable), true);
    }
};
struct vkCmdSetStencilOp {
    static constexpr std::int32_t kNumber = 226;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkStencilFaceFlags faceMask {};
    VkStencilOp failOp {};
    VkStencilOp passOp {};
    VkStencilOp depthFailOp {};
    VkCompareOp compareOp {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.faceMask, a.failOp, a.passOp, a.depthFailOp, a.compareOp); });
    }
    using Function = PFN_vkCmdSetStencilOp;
    static constexpr const char* kName = "vkCmdSetStencilOp";
    static bool call(const auto& vk, vkCmdSetStencilOp& a) {
        return vk.vkCmdSetStencilOp && (vk.vkCmdSetStencilOp(a.commandBuffer, a.faceMask, a.failOp, a.passOp, a.depthFailOp, a.compareOp), true);
    }
};
struct vkCmdSetPatchControlPointsEXT {
    static constexpr std::int32_t kNumber = 233;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    uint32_t patchControlPoints {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.patchControlPoints); });
    }
    using Function = PFN_vkCmdSetPatchControlPointsEXT;
    static constexpr const char* kName = "vkCmdSetPatchControlPointsEXT";
    static bool call(const auto& vk, vkCmdSetPatchControlPointsEXT& a) {
        return vk.vkCmdSetPatchControlPointsEXT && (vk.vkCmdSetPatchControlPointsEXT(a.commandBuffer, a.patchControlPoints), true);
    }
};
struct vkCmdSetRasterizerDiscardEnable {
    static constexpr std::int32_t kNumber = 227;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 rasterizerDiscardEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.rasterizerDiscardEnable); });
    }
    using Function = PFN_vkCmdSetRasterizerDiscardEnable;
    static constexpr const char* kName = "vkCmdSetRasterizerDiscardEnable";
    static bool call(const auto& vk, vkCmdSetRasterizerDiscardEnable& a) {
        return vk.vkCmdSetRasterizerDiscardEnable && (vk.vkCmdSetRasterizerDiscardEnable(a.commandBuffer, a.rasterizerDiscardEnable), true);
    }
};
struct vkCmdSetDepthBiasEnable {
    static constexpr std::int32_t kNumber = 228;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthBiasEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthBiasEnable); });
    }
    using Function = PFN_vkCmdSetDepthBiasEnable;
    static constexpr const char* kName = "vkCmdSetDepthBiasEnable";
    static bool call(const auto& vk, vkCmdSetDepthBiasEnable& a) {
        return vk.vkCmdSetDepthBiasEnable && (vk.vkCmdSetDepthBiasEnable(a.commandBuffer, a.depthBiasEnable), true);
    }
};
struct vkCmdSetLogicOpEXT {
    static constexpr std::int32_t kNumber = 234;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkLogicOp logicOp {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.logicOp); });
    }
    using Function = PFN_vkCmdSetLogicOpEXT;
    static constexpr const char* kName = "vkCmdSetLogicOpEXT";
    static bool call(const auto& vk, vkCmdSetLogicOpEXT& a) {
        return vk.vkCmdSetLogicOpEXT && (vk.vkCmdSetLogicOpEXT(a.commandBuffer, a.logicOp), true);
    }
};
struct vkCmdSetPrimitiveRestartEnable {
    static constexpr std::int32_t kNumber = 229;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 primitiveRestartEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.primitiveRestartEnable); });
    }
    using Function = PFN_vkCmdSetPrimitiveRestartEnable;
    static constexpr const char* kName = "vkCmdSetPrimitiveRestartEnable";
    static bool call(const auto& vk, vkCmdSetPrimitiveRestartEnable& a) {
        return vk.vkCmdSetPrimitiveRestartEnable && (vk.vkCmdSetPrimitiveRestartEnable(a.commandBuffer, a.primitiveRestartEnable), true);
    }
};
struct vkCmdSetTessellationDomainOriginEXT {
    static constexpr std::int32_t kNumber = 256;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkTessellationDomainOrigin domainOrigin {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.domainOrigin); });
    }
    using Function = PFN_vkCmdSetTessellationDomainOriginEXT;
    static constexpr const char* kName = "vkCmdSetTessellationDomainOriginEXT";
    static bool call(const auto& vk, vkCmdSetTessellationDomainOriginEXT& a) {
        return vk.vkCmdSetTessellationDomainOriginEXT && (vk.vkCmdSetTessellationDomainOriginEXT(a.commandBuffer, a.domainOrigin), true);
    }
};
struct vkCmdSetDepthClampEnableEXT {
    static constexpr std::int32_t kNumber = 257;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthClampEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthClampEnable); });
    }
    using Function = PFN_vkCmdSetDepthClampEnableEXT;
    static constexpr const char* kName = "vkCmdSetDepthClampEnableEXT";
    static bool call(const auto& vk, vkCmdSetDepthClampEnableEXT& a) {
        return vk.vkCmdSetDepthClampEnableEXT && (vk.vkCmdSetDepthClampEnableEXT(a.commandBuffer, a.depthClampEnable), true);
    }
};
struct vkCmdSetPolygonModeEXT {
    static constexpr std::int32_t kNumber = 258;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkPolygonMode polygonMode {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.polygonMode); });
    }
    using Function = PFN_vkCmdSetPolygonModeEXT;
    static constexpr const char* kName = "vkCmdSetPolygonModeEXT";
    static bool call(const auto& vk, vkCmdSetPolygonModeEXT& a) {
        return vk.vkCmdSetPolygonModeEXT && (vk.vkCmdSetPolygonModeEXT(a.commandBuffer, a.polygonMode), true);
    }
};
struct vkCmdSetRasterizationSamplesEXT {
    static constexpr std::int32_t kNumber = 259;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkSampleCountFlagBits rasterizationSamples {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.rasterizationSamples); });
    }
    using Function = PFN_vkCmdSetRasterizationSamplesEXT;
    static constexpr const char* kName = "vkCmdSetRasterizationSamplesEXT";
    static bool call(const auto& vk, vkCmdSetRasterizationSamplesEXT& a) {
        return vk.vkCmdSetRasterizationSamplesEXT && (vk.vkCmdSetRasterizationSamplesEXT(a.commandBuffer, a.rasterizationSamples), true);
    }
};
struct vkCmdSetSampleMaskEXT {
    static constexpr std::int32_t kNumber = 260;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkSampleCountFlagBits samples {};
    const VkSampleMask* pSampleMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.length(a.samples); c.maybe_many(a.pSampleMask, (a.samples + 31) / 32); });
    }
    using Function = PFN_vkCmdSetSampleMaskEXT;
    static constexpr const char* kName = "vkCmdSetSampleMaskEXT";
    static bool call(const auto& vk, vkCmdSetSampleMaskEXT& a) {
        return vk.vkCmdSetSampleMaskEXT && (vk.vkCmdSetSampleMaskEXT(a.commandBuffer, a.samples, a.pSampleMask), true);
    }
};
struct vkCmdSetAlphaToCoverageEnableEXT {
    static constexpr std::int32_t kNumber = 261;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 alphaToCoverageEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.alphaToCoverageEnable); });
    }
    using Function = PFN_vkCmdSetAlphaToCoverageEnableEXT;
    static constexpr const char* kName = "vkCmdSetAlphaToCoverageEnableEXT";
    static bool call(const auto& vk, vkCmdSetAlphaToCoverageEnableEXT& a) {
        return vk.vkCmdSetAlphaToCoverageEnableEXT && (vk.vkCmdSetAlphaToCoverageEnableEXT(a.commandBuffer, a.alphaToCoverageEnable), true);
    }
};
struct vkCmdSetAlphaToOneEnableEXT {
    static constexpr std::int32_t kNumber = 262;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 alphaToOneEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.alphaToOneEnable); });
    }
    using Function = PFN_vkCmdSetAlphaToOneEnableEXT;
    static constexpr const char* kName = "vkCmdSetAlphaToOneEnableEXT";
    static bool call(const auto& vk, vkCmdSetAlphaToOneEnableEXT& a) {
        return vk.vkCmdSetAlphaToOneEnableEXT && (vk.vkCmdSetAlphaToOneEnableEXT(a.commandBuffer, a.alphaToOneEnable), true);
    }
};
struct vkCmdSetLogicOpEnableEXT {
    static constexpr std::int32_t kNumber = 263;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 logicOpEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.logicOpEnable); });
    }
    using Function = PFN_vkCmdSetLogicOpEnableEXT;
    static constexpr const char* kName = "vkCmdSetLogicOpEnableEXT";
    static bool call(const auto& vk, vkCmdSetLogicOpEnableEXT& a) {
        return vk.vkCmdSetLogicOpEnableEXT && (vk.vkCmdSetLogicOpEnableEXT(a.commandBuffer, a.logicOpEnable), true);
    }
};
struct vkCmdSetColorBlendEnableEXT {
    static constexpr std::int32_t kNumber = 264;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdSetColorBlendEnableEXT;
    static constexpr const char* kName = "vkCmdSetColorBlendEnableEXT";
    static bool call(const auto& vk, vkCmdSetColorBlendEnableEXT& a) {
        return vk.vkCmdSetColorBlendEnableEXT && (vk.vkCmdSetColorBlendEnableEXT(a.commandBuffer, a.firstAttachment, a.attachmentCount, a.pColorBlendEnables), true);
    }
};
struct vkCmdSetColorBlendEquationEXT {
    static constexpr std::int32_t kNumber = 265;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdSetColorBlendEquationEXT;
    static constexpr const char* kName = "vkCmdSetColorBlendEquationEXT";
    static bool call(const auto& vk, vkCmdSetColorBlendEquationEXT& a) {
        return vk.vkCmdSetColorBlendEquationEXT && (vk.vkCmdSetColorBlendEquationEXT(a.commandBuffer, a.firstAttachment, a.attachmentCount, a.pColorBlendEquations), true);
    }
};
struct vkCmdSetColorWriteMaskEXT {
    static constexpr std::int32_t kNumber = 266;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdSetColorWriteMaskEXT;
    static constexpr const char* kName = "vkCmdSetColorWriteMaskEXT";
    static bool call(const auto& vk, vkCmdSetColorWriteMaskEXT& a) {
        return vk.vkCmdSetColorWriteMaskEXT && (vk.vkCmdSetColorWriteMaskEXT(a.commandBuffer, a.firstAttachment, a.attachmentCount, a.pColorWriteMasks), true);
    }
};
struct vkCmdSetRasterizationStreamEXT {
    static constexpr std::int32_t kNumber = 267;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    uint32_t rasterizationStream {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.rasterizationStream); });
    }
    using Function = PFN_vkCmdSetRasterizationStreamEXT;
    static constexpr const char* kName = "vkCmdSetRasterizationStreamEXT";
    static bool call(const auto& vk, vkCmdSetRasterizationStreamEXT& a) {
        return vk.vkCmdSetRasterizationStreamEXT && (vk.vkCmdSetRasterizationStreamEXT(a.commandBuffer, a.rasterizationStream), true);
    }
};
struct vkCmdSetConservativeRasterizationModeEXT {
    static constexpr std::int32_t kNumber = 268;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkConservativeRasterizationModeEXT conservativeRasterizationMode {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.conservativeRasterizationMode); });
    }
    using Function = PFN_vkCmdSetConservativeRasterizationModeEXT;
    static constexpr const char* kName = "vkCmdSetConservativeRasterizationModeEXT";
    static bool call(const auto& vk, vkCmdSetConservativeRasterizationModeEXT& a) {
        return vk.vkCmdSetConservativeRasterizationModeEXT && (vk.vkCmdSetConservativeRasterizationModeEXT(a.commandBuffer, a.conservativeRasterizationMode), true);
    }
};
struct vkCmdSetExtraPrimitiveOverestimationSizeEXT {
    static constexpr std::int32_t kNumber = 269;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    float extraPrimitiveOverestimationSize {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.extraPrimitiveOverestimationSize); });
    }
    using Function = PFN_vkCmdSetExtraPrimitiveOverestimationSizeEXT;
    static constexpr const char* kName = "vkCmdSetExtraPrimitiveOverestimationSizeEXT";
    static bool call(const auto& vk, vkCmdSetExtraPrimitiveOverestimationSizeEXT& a) {
        return vk.vkCmdSetExtraPrimitiveOverestimationSizeEXT && (vk.vkCmdSetExtraPrimitiveOverestimationSizeEXT(a.commandBuffer, a.extraPrimitiveOverestimationSize), true);
    }
};
struct vkCmdSetDepthClipEnableEXT {
    static constexpr std::int32_t kNumber = 270;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 depthClipEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthClipEnable); });
    }
    using Function = PFN_vkCmdSetDepthClipEnableEXT;
    static constexpr const char* kName = "vkCmdSetDepthClipEnableEXT";
    static bool call(const auto& vk, vkCmdSetDepthClipEnableEXT& a) {
        return vk.vkCmdSetDepthClipEnableEXT && (vk.vkCmdSetDepthClipEnableEXT(a.commandBuffer, a.depthClipEnable), true);
    }
};
struct vkCmdSetSampleLocationsEnableEXT {
    static constexpr std::int32_t kNumber = 271;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 sampleLocationsEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.sampleLocationsEnable); });
    }
    using Function = PFN_vkCmdSetSampleLocationsEnableEXT;
    static constexpr const char* kName = "vkCmdSetSampleLocationsEnableEXT";
    static bool call(const auto& vk, vkCmdSetSampleLocationsEnableEXT& a) {
        return vk.vkCmdSetSampleLocationsEnableEXT && (vk.vkCmdSetSampleLocationsEnableEXT(a.commandBuffer, a.sampleLocationsEnable), true);
    }
};
struct vkCmdSetColorBlendAdvancedEXT {
    static constexpr std::int32_t kNumber = 272;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdSetColorBlendAdvancedEXT;
    static constexpr const char* kName = "vkCmdSetColorBlendAdvancedEXT";
    static bool call(const auto& vk, vkCmdSetColorBlendAdvancedEXT& a) {
        return vk.vkCmdSetColorBlendAdvancedEXT && (vk.vkCmdSetColorBlendAdvancedEXT(a.commandBuffer, a.firstAttachment, a.attachmentCount, a.pColorBlendAdvanced), true);
    }
};
struct vkCmdSetProvokingVertexModeEXT {
    static constexpr std::int32_t kNumber = 273;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkProvokingVertexModeEXT provokingVertexMode {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.provokingVertexMode); });
    }
    using Function = PFN_vkCmdSetProvokingVertexModeEXT;
    static constexpr const char* kName = "vkCmdSetProvokingVertexModeEXT";
    static bool call(const auto& vk, vkCmdSetProvokingVertexModeEXT& a) {
        return vk.vkCmdSetProvokingVertexModeEXT && (vk.vkCmdSetProvokingVertexModeEXT(a.commandBuffer, a.provokingVertexMode), true);
    }
};
struct vkCmdSetLineRasterizationModeEXT {
    static constexpr std::int32_t kNumber = 274;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkLineRasterizationMode lineRasterizationMode {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.lineRasterizationMode); });
    }
    using Function = PFN_vkCmdSetLineRasterizationModeEXT;
    static constexpr const char* kName = "vkCmdSetLineRasterizationModeEXT";
    static bool call(const auto& vk, vkCmdSetLineRasterizationModeEXT& a) {
        return vk.vkCmdSetLineRasterizationModeEXT && (vk.vkCmdSetLineRasterizationModeEXT(a.commandBuffer, a.lineRasterizationMode), true);
    }
};
struct vkCmdSetLineStippleEnableEXT {
    static constexpr std::int32_t kNumber = 275;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 stippledLineEnable {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.stippledLineEnable); });
    }
    using Function = PFN_vkCmdSetLineStippleEnableEXT;
    static constexpr const char* kName = "vkCmdSetLineStippleEnableEXT";
    static bool call(const auto& vk, vkCmdSetLineStippleEnableEXT& a) {
        return vk.vkCmdSetLineStippleEnableEXT && (vk.vkCmdSetLineStippleEnableEXT(a.commandBuffer, a.stippledLineEnable), true);
    }
};
struct vkCmdSetDepthClipNegativeOneToOneEXT {
    static constexpr std::int32_t kNumber = 276;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkBool32 negativeOneToOne {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.negativeOneToOne); });
    }
    using Function = PFN_vkCmdSetDepthClipNegativeOneToOneEXT;
    static constexpr const char* kName = "vkCmdSetDepthClipNegativeOneToOneEXT";
    static bool call(const auto& vk, vkCmdSetDepthClipNegativeOneToOneEXT& a) {
        return vk.vkCmdSetDepthClipNegativeOneToOneEXT && (vk.vkCmdSetDepthClipNegativeOneToOneEXT(a.commandBuffer, a.negativeOneToOne), true);
    }
};
struct vkCreatePrivateDataSlot {
    static constexpr std::int32_t kNumber = 197;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkPrivateDataSlotCreateInfo* pCreateInfo {};
    const VkAllocationCallbacks* pAllocator {};
    VkPrivateDataSlot* pPrivateDataSlot {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCreateInfo); c.never(a.pAllocator); });
        c.out([&] { c.one(a.pPrivateDataSlot); });
    }
    using Function = PFN_vkCreatePrivateDataSlot;
    static constexpr const char* kName = "vkCreatePrivateDataSlot";
    static bool call(const auto& vk, vkCreatePrivateDataSlot& a) {
        return vk.vkCreatePrivateDataSlot && (a.ret = vk.vkCreatePrivateDataSlot(a.device, a.pCreateInfo, a.pAllocator, a.pPrivateDataSlot), true);
    }
};
struct vkDestroyPrivateDataSlot {
    static constexpr std::int32_t kNumber = 198;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkPrivateDataSlot privateDataSlot {};
    const VkAllocationCallbacks* pAllocator {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.privateDataSlot); c.never(a.pAllocator); });
    }
    using Function = PFN_vkDestroyPrivateDataSlot;
    static constexpr const char* kName = "vkDestroyPrivateDataSlot";
    static bool call(const auto& vk, vkDestroyPrivateDataSlot& a) {
        return vk.vkDestroyPrivateDataSlot && (vk.vkDestroyPrivateDataSlot(a.device, a.privateDataSlot, a.pAllocator), true);
    }
};
struct vkSetPrivateData {
    static constexpr std::int32_t kNumber = 199;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    VkObjectType objectType {};
    uint64_t objectHandle {};
    VkPrivateDataSlot privateDataSlot {};
    uint64_t data {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.objectType, a.objectHandle, a.privateDataSlot, a.data); });
    }
    using Function = PFN_vkSetPrivateData;
    static constexpr const char* kName = "vkSetPrivateData";
    static bool call(const auto& vk, vkSetPrivateData& a) {
        return vk.vkSetPrivateData && (a.ret = vk.vkSetPrivateData(a.device, a.objectType, a.objectHandle, a.privateDataSlot, a.data), true);
    }
};
struct vkGetPrivateData {
    static constexpr std::int32_t kNumber = 200;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    VkObjectType objectType {};
    uint64_t objectHandle {};
    VkPrivateDataSlot privateDataSlot {};
    uint64_t* pData {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.objectType, a.objectHandle, a.privateDataSlot); });
        c.out([&] { c.one(a.pData); });
    }
    using Function = PFN_vkGetPrivateData;
    static constexpr const char* kName = "vkGetPrivateData";
    static bool call(const auto& vk, vkGetPrivateData& a) {
        return vk.vkGetPrivateData && (vk.vkGetPrivateData(a.device, a.objectType, a.objectHandle, a.privateDataSlot, a.pData), true);
    }
};
struct vkCmdCopyBuffer2 {
    static constexpr std::int32_t kNumber = 207;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkCopyBufferInfo2* pCopyBufferInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pCopyBufferInfo); });
    }
    using Function = PFN_vkCmdCopyBuffer2;
    static constexpr const char* kName = "vkCmdCopyBuffer2";
    static bool call(const auto& vk, vkCmdCopyBuffer2& a) {
        return vk.vkCmdCopyBuffer2 && (vk.vkCmdCopyBuffer2(a.commandBuffer, a.pCopyBufferInfo), true);
    }
};
struct vkCmdCopyImage2 {
    static constexpr std::int32_t kNumber = 208;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkCopyImageInfo2* pCopyImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pCopyImageInfo); });
    }
    using Function = PFN_vkCmdCopyImage2;
    static constexpr const char* kName = "vkCmdCopyImage2";
    static bool call(const auto& vk, vkCmdCopyImage2& a) {
        return vk.vkCmdCopyImage2 && (vk.vkCmdCopyImage2(a.commandBuffer, a.pCopyImageInfo), true);
    }
};
struct vkCmdBlitImage2 {
    static constexpr std::int32_t kNumber = 211;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkBlitImageInfo2* pBlitImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pBlitImageInfo); });
    }
    using Function = PFN_vkCmdBlitImage2;
    static constexpr const char* kName = "vkCmdBlitImage2";
    static bool call(const auto& vk, vkCmdBlitImage2& a) {
        return vk.vkCmdBlitImage2 && (vk.vkCmdBlitImage2(a.commandBuffer, a.pBlitImageInfo), true);
    }
};
struct vkCmdCopyBufferToImage2 {
    static constexpr std::int32_t kNumber = 209;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkCopyBufferToImageInfo2* pCopyBufferToImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pCopyBufferToImageInfo); });
    }
    using Function = PFN_vkCmdCopyBufferToImage2;
    static constexpr const char* kName = "vkCmdCopyBufferToImage2";
    static bool call(const auto& vk, vkCmdCopyBufferToImage2& a) {
        return vk.vkCmdCopyBufferToImage2 && (vk.vkCmdCopyBufferToImage2(a.commandBuffer, a.pCopyBufferToImageInfo), true);
    }
};
struct vkCmdCopyImageToBuffer2 {
    static constexpr std::int32_t kNumber = 210;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkCopyImageToBufferInfo2* pCopyImageToBufferInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pCopyImageToBufferInfo); });
    }
    using Function = PFN_vkCmdCopyImageToBuffer2;
    static constexpr const char* kName = "vkCmdCopyImageToBuffer2";
    static bool call(const auto& vk, vkCmdCopyImageToBuffer2& a) {
        return vk.vkCmdCopyImageToBuffer2 && (vk.vkCmdCopyImageToBuffer2(a.commandBuffer, a.pCopyImageToBufferInfo), true);
    }
};
struct vkCmdResolveImage2 {
    static constexpr std::int32_t kNumber = 212;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkResolveImageInfo2* pResolveImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pResolveImageInfo); });
    }
    using Function = PFN_vkCmdResolveImage2;
    static constexpr const char* kName = "vkCmdResolveImage2";
    static bool call(const auto& vk, vkCmdResolveImage2& a) {
        return vk.vkCmdResolveImage2 && (vk.vkCmdResolveImage2(a.commandBuffer, a.pResolveImageInfo), true);
    }
};
struct vkCmdSetFragmentShadingRateKHR {
    static constexpr std::int32_t kNumber = 278;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkExtent2D* pFragmentSize {};
    const VkFragmentShadingRateCombinerOpKHR* combinerOps {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pFragmentSize); c.many(a.combinerOps, 2); });
    }
    using Function = PFN_vkCmdSetFragmentShadingRateKHR;
    static constexpr const char* kName = "vkCmdSetFragmentShadingRateKHR";
    static bool call(const auto& vk, vkCmdSetFragmentShadingRateKHR& a) {
        return vk.vkCmdSetFragmentShadingRateKHR && (vk.vkCmdSetFragmentShadingRateKHR(a.commandBuffer, a.pFragmentSize, a.combinerOps), true);
    }
};
struct vkGetPhysicalDeviceFragmentShadingRatesKHR {
    static constexpr std::int32_t kNumber = 277;
    static constexpr bool kAnswers = true;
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
    using Function = PFN_vkGetPhysicalDeviceFragmentShadingRatesKHR;
    static constexpr const char* kName = "vkGetPhysicalDeviceFragmentShadingRatesKHR";
    static bool call(const auto& vk, vkGetPhysicalDeviceFragmentShadingRatesKHR& a) {
        return vk.vkGetPhysicalDeviceFragmentShadingRatesKHR && (a.ret = vk.vkGetPhysicalDeviceFragmentShadingRatesKHR(a.physicalDevice, a.pFragmentShadingRateCount, a.pFragmentShadingRates), true);
    }
};
struct vkCmdSetVertexInputEXT {
    static constexpr std::int32_t kNumber = 255;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdSetVertexInputEXT;
    static constexpr const char* kName = "vkCmdSetVertexInputEXT";
    static bool call(const auto& vk, vkCmdSetVertexInputEXT& a) {
        return vk.vkCmdSetVertexInputEXT && (vk.vkCmdSetVertexInputEXT(a.commandBuffer, a.vertexBindingDescriptionCount, a.pVertexBindingDescriptions, a.vertexAttributeDescriptionCount, a.pVertexAttributeDescriptions), true);
    }
};
struct vkCmdSetColorWriteEnableEXT {
    static constexpr std::int32_t kNumber = 254;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdSetColorWriteEnableEXT;
    static constexpr const char* kName = "vkCmdSetColorWriteEnableEXT";
    static bool call(const auto& vk, vkCmdSetColorWriteEnableEXT& a) {
        return vk.vkCmdSetColorWriteEnableEXT && (vk.vkCmdSetColorWriteEnableEXT(a.commandBuffer, a.attachmentCount, a.pColorWriteEnables), true);
    }
};
struct vkCmdSetEvent2 {
    static constexpr std::int32_t kNumber = 201;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkEvent event {};
    const VkDependencyInfo* pDependencyInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.event); c.one(a.pDependencyInfo); });
    }
    using Function = PFN_vkCmdSetEvent2;
    static constexpr const char* kName = "vkCmdSetEvent2";
    static bool call(const auto& vk, vkCmdSetEvent2& a) {
        return vk.vkCmdSetEvent2 && (vk.vkCmdSetEvent2(a.commandBuffer, a.event, a.pDependencyInfo), true);
    }
};
struct vkCmdResetEvent2 {
    static constexpr std::int32_t kNumber = 202;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkEvent event {};
    VkPipelineStageFlags2 stageMask {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.event, a.stageMask); });
    }
    using Function = PFN_vkCmdResetEvent2;
    static constexpr const char* kName = "vkCmdResetEvent2";
    static bool call(const auto& vk, vkCmdResetEvent2& a) {
        return vk.vkCmdResetEvent2 && (vk.vkCmdResetEvent2(a.commandBuffer, a.event, a.stageMask), true);
    }
};
struct vkCmdWaitEvents2 {
    static constexpr std::int32_t kNumber = 203;
    static constexpr bool kAnswers = false;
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
    using Function = PFN_vkCmdWaitEvents2;
    static constexpr const char* kName = "vkCmdWaitEvents2";
    static bool call(const auto& vk, vkCmdWaitEvents2& a) {
        return vk.vkCmdWaitEvents2 && (vk.vkCmdWaitEvents2(a.commandBuffer, a.eventCount, a.pEvents, a.pDependencyInfos), true);
    }
};
struct vkCmdPipelineBarrier2 {
    static constexpr std::int32_t kNumber = 204;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkDependencyInfo* pDependencyInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pDependencyInfo); });
    }
    using Function = PFN_vkCmdPipelineBarrier2;
    static constexpr const char* kName = "vkCmdPipelineBarrier2";
    static bool call(const auto& vk, vkCmdPipelineBarrier2& a) {
        return vk.vkCmdPipelineBarrier2 && (vk.vkCmdPipelineBarrier2(a.commandBuffer, a.pDependencyInfo), true);
    }
};
struct vkQueueSubmit2 {
    static constexpr std::int32_t kNumber = 206;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkQueue queue {};
    uint32_t submitCount {};
    const VkSubmitInfo2* pSubmits {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.queue); c.length(a.submitCount); c.many(a.pSubmits, a.submitCount); c(a.fence); });
    }
    using Function = PFN_vkQueueSubmit2;
    static constexpr const char* kName = "vkQueueSubmit2";
    static bool call(const auto& vk, vkQueueSubmit2& a) {
        return vk.vkQueueSubmit2 && (a.ret = vk.vkQueueSubmit2(a.queue, a.submitCount, a.pSubmits, a.fence), true);
    }
};
struct vkCmdWriteTimestamp2 {
    static constexpr std::int32_t kNumber = 205;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkPipelineStageFlags2 stage {};
    VkQueryPool queryPool {};
    uint32_t query {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.stage, a.queryPool, a.query); });
    }
    using Function = PFN_vkCmdWriteTimestamp2;
    static constexpr const char* kName = "vkCmdWriteTimestamp2";
    static bool call(const auto& vk, vkCmdWriteTimestamp2& a) {
        return vk.vkCmdWriteTimestamp2 && (vk.vkCmdWriteTimestamp2(a.commandBuffer, a.stage, a.queryPool, a.query), true);
    }
};
struct vkCopyImageToImage {
    static constexpr std::int32_t kNumber = 295;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkCopyImageToImageInfo* pCopyImageToImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCopyImageToImageInfo); });
    }
    using Function = PFN_vkCopyImageToImage;
    static constexpr const char* kName = "vkCopyImageToImage";
    static bool call(const auto& vk, vkCopyImageToImage& a) {
        return vk.vkCopyImageToImage && (a.ret = vk.vkCopyImageToImage(a.device, a.pCopyImageToImageInfo), true);
    }
};
struct vkTransitionImageLayout {
    static constexpr std::int32_t kNumber = 296;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    uint32_t transitionCount {};
    const VkHostImageLayoutTransitionInfo* pTransitions {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.length(a.transitionCount); c.many(a.pTransitions, a.transitionCount); });
    }
    using Function = PFN_vkTransitionImageLayout;
    static constexpr const char* kName = "vkTransitionImageLayout";
    static bool call(const auto& vk, vkTransitionImageLayout& a) {
        return vk.vkTransitionImageLayout && (a.ret = vk.vkTransitionImageLayout(a.device, a.transitionCount, a.pTransitions), true);
    }
};
struct vkCmdBeginRendering {
    static constexpr std::int32_t kNumber = 213;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkRenderingInfo* pRenderingInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pRenderingInfo); });
    }
    using Function = PFN_vkCmdBeginRendering;
    static constexpr const char* kName = "vkCmdBeginRendering";
    static bool call(const auto& vk, vkCmdBeginRendering& a) {
        return vk.vkCmdBeginRendering && (vk.vkCmdBeginRendering(a.commandBuffer, a.pRenderingInfo), true);
    }
};
struct vkCmdEndRendering {
    static constexpr std::int32_t kNumber = 214;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); });
    }
    using Function = PFN_vkCmdEndRendering;
    static constexpr const char* kName = "vkCmdEndRendering";
    static bool call(const auto& vk, vkCmdEndRendering& a) {
        return vk.vkCmdEndRendering && (vk.vkCmdEndRendering(a.commandBuffer), true);
    }
};
struct vkGetImageSubresourceLayout2 {
    static constexpr std::int32_t kNumber = 282;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    VkImage image {};
    const VkImageSubresource2* pSubresource {};
    VkSubresourceLayout2* pLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.image); c.one(a.pSubresource); });
        c.out([&] { c.one(a.pLayout); });
    }
    using Function = PFN_vkGetImageSubresourceLayout2;
    static constexpr const char* kName = "vkGetImageSubresourceLayout2";
    static bool call(const auto& vk, vkGetImageSubresourceLayout2& a) {
        return vk.vkGetImageSubresourceLayout2 && (vk.vkGetImageSubresourceLayout2(a.device, a.image, a.pSubresource, a.pLayout), true);
    }
};
struct vkCmdSetDepthBias2EXT {
    static constexpr std::int32_t kNumber = 328;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkDepthBiasInfoEXT* pDepthBiasInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pDepthBiasInfo); });
    }
    using Function = PFN_vkCmdSetDepthBias2EXT;
    static constexpr const char* kName = "vkCmdSetDepthBias2EXT";
    static bool call(const auto& vk, vkCmdSetDepthBias2EXT& a) {
        return vk.vkCmdSetDepthBias2EXT && (vk.vkCmdSetDepthBias2EXT(a.commandBuffer, a.pDepthBiasInfo), true);
    }
};
struct vkGetDeviceImageSubresourceLayout {
    static constexpr std::int32_t kNumber = 281;
    static constexpr bool kAnswers = true;
    VkDevice device {};
    const VkDeviceImageSubresourceInfo* pInfo {};
    VkSubresourceLayout2* pLayout {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pInfo); });
        c.out([&] { c.one(a.pLayout); });
    }
    using Function = PFN_vkGetDeviceImageSubresourceLayout;
    static constexpr const char* kName = "vkGetDeviceImageSubresourceLayout";
    static bool call(const auto& vk, vkGetDeviceImageSubresourceLayout& a) {
        return vk.vkGetDeviceImageSubresourceLayout && (vk.vkGetDeviceImageSubresourceLayout(a.device, a.pInfo, a.pLayout), true);
    }
};
struct vkUnmapMemory2 {
    static constexpr std::int32_t kNumber = 286;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkMemoryUnmapInfo* pMemoryUnmapInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pMemoryUnmapInfo); });
    }
    using Function = PFN_vkUnmapMemory2;
    static constexpr const char* kName = "vkUnmapMemory2";
    static bool call(const auto& vk, vkUnmapMemory2& a) {
        return vk.vkUnmapMemory2 && (a.ret = vk.vkUnmapMemory2(a.device, a.pMemoryUnmapInfo), true);
    }
};
struct vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR {
    static constexpr std::int32_t kNumber = 331;
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkPhysicalDevice physicalDevice {};
    uint32_t* pPropertyCount {};
    VkCooperativeMatrixPropertiesKHR* pProperties {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.physicalDevice); });
        c.both([&] { c.one(a.pPropertyCount); });
        c.out([&] { c.maybe_many(a.pProperties, (a.pPropertyCount ? *a.pPropertyCount : 0)); });
    }
    using Function = PFN_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR;
    static constexpr const char* kName = "vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR";
    static bool call(const auto& vk, vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR& a) {
        return vk.vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR && (a.ret = vk.vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR(a.physicalDevice, a.pPropertyCount, a.pProperties), true);
    }
};
struct vkCmdBindDescriptorSets2 {
    static constexpr std::int32_t kNumber = 289;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkBindDescriptorSetsInfo* pBindDescriptorSetsInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pBindDescriptorSetsInfo); });
    }
    using Function = PFN_vkCmdBindDescriptorSets2;
    static constexpr const char* kName = "vkCmdBindDescriptorSets2";
    static bool call(const auto& vk, vkCmdBindDescriptorSets2& a) {
        return vk.vkCmdBindDescriptorSets2 && (vk.vkCmdBindDescriptorSets2(a.commandBuffer, a.pBindDescriptorSetsInfo), true);
    }
};
struct vkCmdPushConstants2 {
    static constexpr std::int32_t kNumber = 290;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkPushConstantsInfo* pPushConstantsInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pPushConstantsInfo); });
    }
    using Function = PFN_vkCmdPushConstants2;
    static constexpr const char* kName = "vkCmdPushConstants2";
    static bool call(const auto& vk, vkCmdPushConstants2& a) {
        return vk.vkCmdPushConstants2 && (vk.vkCmdPushConstants2(a.commandBuffer, a.pPushConstantsInfo), true);
    }
};
struct vkCmdPushDescriptorSet2 {
    static constexpr std::int32_t kNumber = 291;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkPushDescriptorSetInfo* pPushDescriptorSetInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pPushDescriptorSetInfo); });
    }
    using Function = PFN_vkCmdPushDescriptorSet2;
    static constexpr const char* kName = "vkCmdPushDescriptorSet2";
    static bool call(const auto& vk, vkCmdPushDescriptorSet2& a) {
        return vk.vkCmdPushDescriptorSet2 && (vk.vkCmdPushDescriptorSet2(a.commandBuffer, a.pPushDescriptorSetInfo), true);
    }
};
struct vkCmdSetRenderingAttachmentLocations {
    static constexpr std::int32_t kNumber = 287;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkRenderingAttachmentLocationInfo* pLocationInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pLocationInfo); });
    }
    using Function = PFN_vkCmdSetRenderingAttachmentLocations;
    static constexpr const char* kName = "vkCmdSetRenderingAttachmentLocations";
    static bool call(const auto& vk, vkCmdSetRenderingAttachmentLocations& a) {
        return vk.vkCmdSetRenderingAttachmentLocations && (vk.vkCmdSetRenderingAttachmentLocations(a.commandBuffer, a.pLocationInfo), true);
    }
};
struct vkCmdSetRenderingInputAttachmentIndices {
    static constexpr std::int32_t kNumber = 288;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    const VkRenderingInputAttachmentIndexInfo* pInputAttachmentIndexInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer); c.one(a.pInputAttachmentIndexInfo); });
    }
    using Function = PFN_vkCmdSetRenderingInputAttachmentIndices;
    static constexpr const char* kName = "vkCmdSetRenderingInputAttachmentIndices";
    static bool call(const auto& vk, vkCmdSetRenderingInputAttachmentIndices& a) {
        return vk.vkCmdSetRenderingInputAttachmentIndices && (vk.vkCmdSetRenderingInputAttachmentIndices(a.commandBuffer, a.pInputAttachmentIndexInfo), true);
    }
};
struct vkCmdSetDepthClampRangeEXT {
    static constexpr std::int32_t kNumber = 330;
    static constexpr bool kAnswers = false;
    VkCommandBuffer commandBuffer {};
    VkDepthClampModeEXT depthClampMode {};
    const VkDepthClampRangeEXT* pDepthClampRange {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.commandBuffer, a.depthClampMode); c.maybe_one(a.pDepthClampRange); });
    }
    using Function = PFN_vkCmdSetDepthClampRangeEXT;
    static constexpr const char* kName = "vkCmdSetDepthClampRangeEXT";
    static bool call(const auto& vk, vkCmdSetDepthClampRangeEXT& a) {
        return vk.vkCmdSetDepthClampRangeEXT && (vk.vkCmdSetDepthClampRangeEXT(a.commandBuffer, a.depthClampMode, a.pDepthClampRange), true);
    }
};
struct vkSetReplyCommandStreamMESA {
    static constexpr std::int32_t kNumber = 178;
    static constexpr bool kAnswers = false;
    const VkCommandStreamDescriptionMESA* pStream {};
    static void each(auto& c, auto& a) {
        c.in([&] { c.one(a.pStream); });
    }
};
struct vkSeekReplyCommandStreamMESA {
    static constexpr std::int32_t kNumber = 179;
    static constexpr bool kAnswers = false;
    size_t position {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.position); });
    }
};
struct vkExecuteCommandStreamsMESA {
    static constexpr std::int32_t kNumber = 180;
    static constexpr bool kAnswers = false;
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
    static constexpr bool kAnswers = false;
    uint64_t ring {};
    const VkRingCreateInfoMESA* pCreateInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring); c.one(a.pCreateInfo); });
    }
};
struct vkDestroyRingMESA {
    static constexpr std::int32_t kNumber = 189;
    static constexpr bool kAnswers = false;
    uint64_t ring {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring); });
    }
};
struct vkNotifyRingMESA {
    static constexpr std::int32_t kNumber = 190;
    static constexpr bool kAnswers = false;
    uint64_t ring {};
    uint32_t seqno {};
    VkFlags flags {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring, a.seqno, a.flags); });
    }
};
struct vkWriteRingExtraMESA {
    static constexpr std::int32_t kNumber = 191;
    static constexpr bool kAnswers = false;
    uint64_t ring {};
    size_t offset {};
    uint32_t value {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring, a.offset, a.value); });
    }
};
struct vkGetMemoryResourcePropertiesMESA {
    static constexpr std::int32_t kNumber = 192;
    static constexpr bool kAnswers = true;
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
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkFence fence {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.fence); });
    }
};
struct vkWaitSemaphoreResourceMESA {
    static constexpr std::int32_t kNumber = 245;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    VkSemaphore semaphore {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device, a.semaphore); });
    }
};
struct vkImportSemaphoreResourceMESA {
    static constexpr std::int32_t kNumber = 246;
    static constexpr bool kAnswers = false;
    VkDevice device {};
    const VkImportSemaphoreResourceInfoMESA* pImportSemaphoreResourceInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pImportSemaphoreResourceInfo); });
    }
};
struct vkSubmitVirtqueueSeqnoMESA {
    static constexpr std::int32_t kNumber = 251;
    static constexpr bool kAnswers = false;
    uint64_t ring {};
    uint64_t seqno {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring, a.seqno); });
    }
};
struct vkWaitVirtqueueSeqnoMESA {
    static constexpr std::int32_t kNumber = 252;
    static constexpr bool kAnswers = false;
    uint64_t seqno {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.seqno); });
    }
};
struct vkWaitRingSeqnoMESA {
    static constexpr std::int32_t kNumber = 253;
    static constexpr bool kAnswers = false;
    uint64_t ring {};
    uint64_t seqno {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.ring, a.seqno); });
    }
};
struct vkCopyImageToMemoryMESA {
    static constexpr std::int32_t kNumber = 297;
    static constexpr bool kAnswers = true;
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
    static constexpr bool kAnswers = true;
    VkResult ret {};
    VkDevice device {};
    const VkCopyMemoryToImageInfoMESA* pCopyMemoryToImageInfo {};
    static void each(auto& c, auto& a) {
        c.in([&] { c(a.device); c.one(a.pCopyMemoryToImageInfo); });
    }
};
struct vkWriteSamplerDescriptorMESA {
    static constexpr std::int32_t kNumber = 335;
    static constexpr bool kAnswers = true;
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
    static constexpr bool kAnswers = true;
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
    vkCmdDrawIndirectByteCountEXT, vkCmdDrawMeshTasksEXT, vkCmdDrawMeshTasksIndirectEXT,
    vkCmdDrawMeshTasksIndirectCountEXT, vkGetBufferOpaqueCaptureAddress, vkGetBufferDeviceAddress,
    vkGetDeviceMemoryOpaqueCaptureAddress, vkCmdSetLineStipple, vkGetPhysicalDeviceToolProperties, vkCmdSetCullMode,
    vkCmdSetFrontFace, vkCmdSetPrimitiveTopology, vkCmdSetViewportWithCount, vkCmdSetScissorWithCount,
    vkCmdBindIndexBuffer2, vkCmdBindVertexBuffers2, vkCmdSetDepthTestEnable, vkCmdSetDepthWriteEnable,
    vkCmdSetDepthCompareOp, vkCmdSetDepthBoundsTestEnable, vkCmdSetStencilTestEnable, vkCmdSetStencilOp,
    vkCmdSetPatchControlPointsEXT, vkCmdSetRasterizerDiscardEnable, vkCmdSetDepthBiasEnable, vkCmdSetLogicOpEXT,
    vkCmdSetPrimitiveRestartEnable, vkCmdSetTessellationDomainOriginEXT, vkCmdSetDepthClampEnableEXT,
    vkCmdSetPolygonModeEXT, vkCmdSetRasterizationSamplesEXT, vkCmdSetSampleMaskEXT, vkCmdSetAlphaToCoverageEnableEXT,
    vkCmdSetAlphaToOneEnableEXT, vkCmdSetLogicOpEnableEXT, vkCmdSetColorBlendEnableEXT, vkCmdSetColorBlendEquationEXT,
    vkCmdSetColorWriteMaskEXT, vkCmdSetRasterizationStreamEXT, vkCmdSetConservativeRasterizationModeEXT,
    vkCmdSetExtraPrimitiveOverestimationSizeEXT, vkCmdSetDepthClipEnableEXT, vkCmdSetSampleLocationsEnableEXT,
    vkCmdSetColorBlendAdvancedEXT, vkCmdSetProvokingVertexModeEXT, vkCmdSetLineRasterizationModeEXT,
    vkCmdSetLineStippleEnableEXT, vkCmdSetDepthClipNegativeOneToOneEXT, vkCreatePrivateDataSlot, vkDestroyPrivateDataSlot,
    vkSetPrivateData, vkGetPrivateData, vkCmdCopyBuffer2, vkCmdCopyImage2, vkCmdBlitImage2, vkCmdCopyBufferToImage2,
    vkCmdCopyImageToBuffer2, vkCmdResolveImage2, vkCmdSetFragmentShadingRateKHR,
    vkGetPhysicalDeviceFragmentShadingRatesKHR, vkCmdSetVertexInputEXT, vkCmdSetColorWriteEnableEXT, vkCmdSetEvent2,
    vkCmdResetEvent2, vkCmdWaitEvents2, vkCmdPipelineBarrier2, vkQueueSubmit2, vkCmdWriteTimestamp2, vkCopyImageToImage,
    vkTransitionImageLayout, vkCmdBeginRendering, vkCmdEndRendering, vkGetImageSubresourceLayout2, vkCmdSetDepthBias2EXT,
    vkGetDeviceImageSubresourceLayout, vkUnmapMemory2, vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR,
    vkCmdBindDescriptorSets2, vkCmdPushConstants2, vkCmdPushDescriptorSet2, vkCmdSetRenderingAttachmentLocations,
    vkCmdSetRenderingInputAttachmentIndices, vkCmdSetDepthClampRangeEXT, vkSetReplyCommandStreamMESA,
    vkSeekReplyCommandStreamMESA, vkExecuteCommandStreamsMESA, vkCreateRingMESA, vkDestroyRingMESA, vkNotifyRingMESA,
    vkWriteRingExtraMESA, vkGetMemoryResourcePropertiesMESA, vkResetFenceResourceMESA, vkWaitSemaphoreResourceMESA,
    vkImportSemaphoreResourceMESA, vkSubmitVirtqueueSeqnoMESA, vkWaitVirtqueueSeqnoMESA, vkWaitRingSeqnoMESA,
    vkCopyImageToMemoryMESA, vkCopyMemoryToImageMESA, vkWriteSamplerDescriptorMESA, vkWriteResourceDescriptorMESA>;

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
    PFN_vkCmdDrawMeshTasksIndirectCountEXT vkCmdDrawMeshTasksIndirectCountEXT {};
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
    PFN_vkCmdSetPatchControlPointsEXT vkCmdSetPatchControlPointsEXT {};
    PFN_vkCmdSetRasterizerDiscardEnable vkCmdSetRasterizerDiscardEnable {};
    PFN_vkCmdSetDepthBiasEnable vkCmdSetDepthBiasEnable {};
    PFN_vkCmdSetLogicOpEXT vkCmdSetLogicOpEXT {};
    PFN_vkCmdSetPrimitiveRestartEnable vkCmdSetPrimitiveRestartEnable {};
    PFN_vkCmdSetTessellationDomainOriginEXT vkCmdSetTessellationDomainOriginEXT {};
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
    PFN_vkCmdSetLineRasterizationModeEXT vkCmdSetLineRasterizationModeEXT {};
    PFN_vkCmdSetLineStippleEnableEXT vkCmdSetLineStippleEnableEXT {};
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

    // Each with its command's number: `find(50, function)`.
    void each(auto find) {
        find(0, vkCreateInstance);
        find(1, vkDestroyInstance);
        find(2, vkEnumeratePhysicalDevices);
        find(6, vkGetPhysicalDeviceProperties);
        find(7, vkGetPhysicalDeviceQueueFamilyProperties);
        find(8, vkGetPhysicalDeviceMemoryProperties);
        find(3, vkGetPhysicalDeviceFeatures);
        find(4, vkGetPhysicalDeviceFormatProperties);
        find(5, vkGetPhysicalDeviceImageFormatProperties);
        find(11, vkCreateDevice);
        find(12, vkDestroyDevice);
        find(137, vkEnumerateInstanceVersion);
        find(15, vkEnumerateInstanceLayerProperties);
        find(13, vkEnumerateInstanceExtensionProperties);
        find(16, vkEnumerateDeviceLayerProperties);
        find(14, vkEnumerateDeviceExtensionProperties);
        find(17, vkGetDeviceQueue);
        find(18, vkQueueSubmit);
        find(19, vkQueueWaitIdle);
        find(20, vkDeviceWaitIdle);
        find(21, vkAllocateMemory);
        find(22, vkFreeMemory);
        find(24, vkUnmapMemory);
        find(25, vkFlushMappedMemoryRanges);
        find(26, vkInvalidateMappedMemoryRanges);
        find(27, vkGetDeviceMemoryCommitment);
        find(30, vkGetBufferMemoryRequirements);
        find(28, vkBindBufferMemory);
        find(31, vkGetImageMemoryRequirements);
        find(29, vkBindImageMemory);
        find(32, vkGetImageSparseMemoryRequirements);
        find(33, vkGetPhysicalDeviceSparseImageFormatProperties);
        find(34, vkQueueBindSparse);
        find(35, vkCreateFence);
        find(36, vkDestroyFence);
        find(37, vkResetFences);
        find(38, vkGetFenceStatus);
        find(39, vkWaitForFences);
        find(40, vkCreateSemaphore);
        find(41, vkDestroySemaphore);
        find(42, vkCreateEvent);
        find(43, vkDestroyEvent);
        find(44, vkGetEventStatus);
        find(45, vkSetEvent);
        find(46, vkResetEvent);
        find(47, vkCreateQueryPool);
        find(48, vkDestroyQueryPool);
        find(49, vkGetQueryPoolResults);
        find(171, vkResetQueryPool);
        find(50, vkCreateBuffer);
        find(51, vkDestroyBuffer);
        find(52, vkCreateBufferView);
        find(53, vkDestroyBufferView);
        find(54, vkCreateImage);
        find(55, vkDestroyImage);
        find(56, vkGetImageSubresourceLayout);
        find(57, vkCreateImageView);
        find(58, vkDestroyImageView);
        find(59, vkCreateShaderModule);
        find(60, vkDestroyShaderModule);
        find(61, vkCreatePipelineCache);
        find(62, vkDestroyPipelineCache);
        find(63, vkGetPipelineCacheData);
        find(64, vkMergePipelineCaches);
        find(65, vkCreateGraphicsPipelines);
        find(66, vkCreateComputePipelines);
        find(67, vkDestroyPipeline);
        find(68, vkCreatePipelineLayout);
        find(69, vkDestroyPipelineLayout);
        find(70, vkCreateSampler);
        find(71, vkDestroySampler);
        find(72, vkCreateDescriptorSetLayout);
        find(73, vkDestroyDescriptorSetLayout);
        find(74, vkCreateDescriptorPool);
        find(75, vkDestroyDescriptorPool);
        find(76, vkResetDescriptorPool);
        find(77, vkAllocateDescriptorSets);
        find(78, vkFreeDescriptorSets);
        find(79, vkUpdateDescriptorSets);
        find(80, vkCreateFramebuffer);
        find(81, vkDestroyFramebuffer);
        find(82, vkCreateRenderPass);
        find(83, vkDestroyRenderPass);
        find(84, vkGetRenderAreaGranularity);
        find(280, vkGetRenderingAreaGranularity);
        find(85, vkCreateCommandPool);
        find(86, vkDestroyCommandPool);
        find(87, vkResetCommandPool);
        find(88, vkAllocateCommandBuffers);
        find(89, vkFreeCommandBuffers);
        find(90, vkBeginCommandBuffer);
        find(91, vkEndCommandBuffer);
        find(92, vkResetCommandBuffer);
        find(93, vkCmdBindPipeline);
        find(329, vkCmdSetAttachmentFeedbackLoopEnableEXT);
        find(94, vkCmdSetViewport);
        find(95, vkCmdSetScissor);
        find(96, vkCmdSetLineWidth);
        find(97, vkCmdSetDepthBias);
        find(98, vkCmdSetBlendConstants);
        find(99, vkCmdSetDepthBounds);
        find(100, vkCmdSetStencilCompareMask);
        find(101, vkCmdSetStencilWriteMask);
        find(102, vkCmdSetStencilReference);
        find(103, vkCmdBindDescriptorSets);
        find(104, vkCmdBindIndexBuffer);
        find(105, vkCmdBindVertexBuffers);
        find(106, vkCmdDraw);
        find(107, vkCmdDrawIndexed);
        find(108, vkCmdDrawIndirect);
        find(109, vkCmdDrawIndexedIndirect);
        find(110, vkCmdDispatch);
        find(111, vkCmdDispatchIndirect);
        find(112, vkCmdCopyBuffer);
        find(113, vkCmdCopyImage);
        find(114, vkCmdBlitImage);
        find(115, vkCmdCopyBufferToImage);
        find(116, vkCmdCopyImageToBuffer);
        find(117, vkCmdUpdateBuffer);
        find(118, vkCmdFillBuffer);
        find(119, vkCmdClearColorImage);
        find(120, vkCmdClearDepthStencilImage);
        find(121, vkCmdClearAttachments);
        find(122, vkCmdResolveImage);
        find(123, vkCmdSetEvent);
        find(124, vkCmdResetEvent);
        find(125, vkCmdWaitEvents);
        find(126, vkCmdPipelineBarrier);
        find(127, vkCmdBeginQuery);
        find(128, vkCmdEndQuery);
        find(240, vkCmdBeginConditionalRenderingEXT);
        find(241, vkCmdEndConditionalRenderingEXT);
        find(129, vkCmdResetQueryPool);
        find(130, vkCmdWriteTimestamp);
        find(131, vkCmdCopyQueryPoolResults);
        find(132, vkCmdPushConstants);
        find(133, vkCmdBeginRenderPass);
        find(134, vkCmdNextSubpass);
        find(135, vkCmdEndRenderPass);
        find(136, vkCmdExecuteCommands);
        find(147, vkGetPhysicalDeviceFeatures2);
        find(148, vkGetPhysicalDeviceProperties2);
        find(149, vkGetPhysicalDeviceFormatProperties2);
        find(150, vkGetPhysicalDeviceImageFormatProperties2);
        find(151, vkGetPhysicalDeviceQueueFamilyProperties2);
        find(152, vkGetPhysicalDeviceMemoryProperties2);
        find(153, vkGetPhysicalDeviceSparseImageFormatProperties2);
        find(249, vkCmdPushDescriptorSet);
        find(154, vkTrimCommandPool);
        find(161, vkGetPhysicalDeviceExternalBufferProperties);
        find(163, vkGetPhysicalDeviceExternalSemaphoreProperties);
        find(162, vkGetPhysicalDeviceExternalFenceProperties);
        find(143, vkEnumeratePhysicalDeviceGroups);
        find(140, vkGetDeviceGroupPeerMemoryFeatures);
        find(138, vkBindBufferMemory2);
        find(139, vkBindImageMemory2);
        find(141, vkCmdSetDeviceMask);
        find(142, vkCmdDispatchBase);
        find(158, vkCreateDescriptorUpdateTemplate);
        find(159, vkDestroyDescriptorUpdateTemplate);
        find(283, vkCmdSetSampleLocationsEXT);
        find(284, vkGetPhysicalDeviceMultisamplePropertiesEXT);
        find(145, vkGetBufferMemoryRequirements2);
        find(144, vkGetImageMemoryRequirements2);
        find(146, vkGetImageSparseMemoryRequirements2);
        find(230, vkGetDeviceBufferMemoryRequirements);
        find(231, vkGetDeviceImageMemoryRequirements);
        find(232, vkGetDeviceImageSparseMemoryRequirements);
        find(156, vkCreateSamplerYcbcrConversion);
        find(157, vkDestroySamplerYcbcrConversion);
        find(155, vkGetDeviceQueue2);
        find(164, vkGetDescriptorSetLayoutSupport);
        find(235, vkGetPhysicalDeviceCalibrateableTimeDomainsKHR);
        find(236, vkGetCalibratedTimestampsKHR);
        find(167, vkCreateRenderPass2);
        find(168, vkCmdBeginRenderPass2);
        find(169, vkCmdNextSubpass2);
        find(170, vkCmdEndRenderPass2);
        find(172, vkGetSemaphoreCounterValue);
        find(173, vkWaitSemaphores);
        find(174, vkSignalSemaphore);
        find(165, vkCmdDrawIndirectCount);
        find(166, vkCmdDrawIndexedIndirectCount);
        find(181, vkCmdBindTransformFeedbackBuffersEXT);
        find(182, vkCmdBeginTransformFeedbackEXT);
        find(183, vkCmdEndTransformFeedbackEXT);
        find(184, vkCmdBeginQueryIndexedEXT);
        find(185, vkCmdEndQueryIndexedEXT);
        find(186, vkCmdDrawIndirectByteCountEXT);
        find(332, vkCmdDrawMeshTasksEXT);
        find(333, vkCmdDrawMeshTasksIndirectEXT);
        find(334, vkCmdDrawMeshTasksIndirectCountEXT);
        find(176, vkGetBufferOpaqueCaptureAddress);
        find(175, vkGetBufferDeviceAddress);
        find(177, vkGetDeviceMemoryOpaqueCaptureAddress);
        find(237, vkCmdSetLineStipple);
        find(196, vkGetPhysicalDeviceToolProperties);
        find(215, vkCmdSetCullMode);
        find(216, vkCmdSetFrontFace);
        find(217, vkCmdSetPrimitiveTopology);
        find(218, vkCmdSetViewportWithCount);
        find(219, vkCmdSetScissorWithCount);
        find(279, vkCmdBindIndexBuffer2);
        find(220, vkCmdBindVertexBuffers2);
        find(221, vkCmdSetDepthTestEnable);
        find(222, vkCmdSetDepthWriteEnable);
        find(223, vkCmdSetDepthCompareOp);
        find(224, vkCmdSetDepthBoundsTestEnable);
        find(225, vkCmdSetStencilTestEnable);
        find(226, vkCmdSetStencilOp);
        find(233, vkCmdSetPatchControlPointsEXT);
        find(227, vkCmdSetRasterizerDiscardEnable);
        find(228, vkCmdSetDepthBiasEnable);
        find(234, vkCmdSetLogicOpEXT);
        find(229, vkCmdSetPrimitiveRestartEnable);
        find(256, vkCmdSetTessellationDomainOriginEXT);
        find(257, vkCmdSetDepthClampEnableEXT);
        find(258, vkCmdSetPolygonModeEXT);
        find(259, vkCmdSetRasterizationSamplesEXT);
        find(260, vkCmdSetSampleMaskEXT);
        find(261, vkCmdSetAlphaToCoverageEnableEXT);
        find(262, vkCmdSetAlphaToOneEnableEXT);
        find(263, vkCmdSetLogicOpEnableEXT);
        find(264, vkCmdSetColorBlendEnableEXT);
        find(265, vkCmdSetColorBlendEquationEXT);
        find(266, vkCmdSetColorWriteMaskEXT);
        find(267, vkCmdSetRasterizationStreamEXT);
        find(268, vkCmdSetConservativeRasterizationModeEXT);
        find(269, vkCmdSetExtraPrimitiveOverestimationSizeEXT);
        find(270, vkCmdSetDepthClipEnableEXT);
        find(271, vkCmdSetSampleLocationsEnableEXT);
        find(272, vkCmdSetColorBlendAdvancedEXT);
        find(273, vkCmdSetProvokingVertexModeEXT);
        find(274, vkCmdSetLineRasterizationModeEXT);
        find(275, vkCmdSetLineStippleEnableEXT);
        find(276, vkCmdSetDepthClipNegativeOneToOneEXT);
        find(197, vkCreatePrivateDataSlot);
        find(198, vkDestroyPrivateDataSlot);
        find(199, vkSetPrivateData);
        find(200, vkGetPrivateData);
        find(207, vkCmdCopyBuffer2);
        find(208, vkCmdCopyImage2);
        find(211, vkCmdBlitImage2);
        find(209, vkCmdCopyBufferToImage2);
        find(210, vkCmdCopyImageToBuffer2);
        find(212, vkCmdResolveImage2);
        find(278, vkCmdSetFragmentShadingRateKHR);
        find(277, vkGetPhysicalDeviceFragmentShadingRatesKHR);
        find(255, vkCmdSetVertexInputEXT);
        find(254, vkCmdSetColorWriteEnableEXT);
        find(201, vkCmdSetEvent2);
        find(202, vkCmdResetEvent2);
        find(203, vkCmdWaitEvents2);
        find(204, vkCmdPipelineBarrier2);
        find(206, vkQueueSubmit2);
        find(205, vkCmdWriteTimestamp2);
        find(295, vkCopyImageToImage);
        find(296, vkTransitionImageLayout);
        find(213, vkCmdBeginRendering);
        find(214, vkCmdEndRendering);
        find(282, vkGetImageSubresourceLayout2);
        find(328, vkCmdSetDepthBias2EXT);
        find(281, vkGetDeviceImageSubresourceLayout);
        find(286, vkUnmapMemory2);
        find(331, vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR);
        find(289, vkCmdBindDescriptorSets2);
        find(290, vkCmdPushConstants2);
        find(291, vkCmdPushDescriptorSet2);
        find(287, vkCmdSetRenderingAttachmentLocations);
        find(288, vkCmdSetRenderingInputAttachmentIndices);
        find(330, vkCmdSetDepthClampRangeEXT);
    }
};

}  // namespace luban::venus
