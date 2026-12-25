// luban.mvulkan.instance: what there is, and what of it a program is told: the provider's cards, with the versions and
// extensions this driver has too.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.instance;

import std;
export import luban.mvulkan.call;

export namespace luban::mvulkan {

// The commands of these the driver answers itself, or changes before they go to the provider.
void carry(command::vkEnumerateInstanceVersion& c);
void carry(command::vkEnumerateInstanceExtensionProperties& c);
void carry(command::vkEnumerateInstanceLayerProperties& c);
void carry(command::vkCreateInstance& c);
void carry(command::vkDestroyInstance& c);
void carry(command::vkEnumeratePhysicalDevices& c);
void carry(command::vkEnumeratePhysicalDeviceGroups& c);
void carry(command::vkEnumerateDeviceExtensionProperties& c);
void carry(command::vkEnumerateDeviceLayerProperties& c);
void carry(command::vkGetPhysicalDeviceProperties& c);
void carry(command::vkGetPhysicalDeviceProperties2& c);
void carry(command::vkGetPhysicalDeviceFeatures2& c);
void carry(command::vkGetPhysicalDeviceMemoryProperties& c);
void carry(command::vkGetPhysicalDeviceImageFormatProperties2& c);
void carry(command::vkGetPhysicalDeviceExternalBufferProperties& c);
void carry(command::vkGetPhysicalDeviceExternalFenceProperties& c);
void carry(command::vkGetPhysicalDeviceExternalSemaphoreProperties& c);
void carry(command::vkGetPhysicalDeviceToolProperties& c);

}  // namespace luban::mvulkan

module :private;

namespace luban::mvulkan {

namespace {

// Extensions a provider's card may have that this driver does not carry on.
constexpr std::array<std::string_view, 3> kNotHere{
    "VK_EXT_host_image_copy",                     // copies from a program's own memory
    "VK_EXT_queue_family_foreign",                // sharing outside of Vulkan
    "VK_EXT_external_memory_acquire_unmodified",
};

const venus::Extension* known(std::string_view name, bool instance) {
    const auto is = [&](const venus::Extension& e) { return e.instance == instance && name == e.name; };
    if (const auto at = std::ranges::find_if(kOwnExtensions, is); at != std::ranges::end(kOwnExtensions)) return &*at;
    const auto at = std::ranges::find_if(venus::kExtensions, is);
    return at == std::ranges::end(venus::kExtensions) || std::ranges::contains(kNotHere, name) ? nullptr : &*at;
}

VkExtensionProperties told(const venus::Extension& e) {
    VkExtensionProperties p{};
    std::strncpy(p.extensionName, e.name, sizeof p.extensionName - 1);
    p.specVersion = e.version;
    return p;
}

// A device commands of the newest version known here can be given to.
void within(VkPhysicalDeviceProperties& properties) { properties.apiVersion = std::min(properties.apiVersion, venus::kRegistry); }

}  // namespace

void carry(command::vkEnumerateInstanceVersion& c) {
    *c.pApiVersion = venus::kRegistry;
    c.ret          = VK_SUCCESS;
}

void carry(command::vkEnumerateInstanceExtensionProperties& c) {
    static const auto all = [] {
        std::vector<VkExtensionProperties> of_instance;
        for (const auto& e : venus::kExtensions)
            if (e.instance) of_instance.push_back(told(e));
        for (const auto& e : kOwnExtensions)
            if (e.instance) of_instance.push_back(told(e));
        return of_instance;
    }();
    c.ret = c.pLayerName ? VK_ERROR_LAYER_NOT_PRESENT : listed<VkExtensionProperties>(all, *c.pPropertyCount, c.pProperties);
}

void carry(command::vkEnumerateInstanceLayerProperties& c) { c.ret = listed<VkLayerProperties>({}, *c.pPropertyCount, c.pProperties); }
void carry(command::vkEnumerateDeviceLayerProperties& c) { c.ret = listed<VkLayerProperties>({}, *c.pPropertyCount, c.pProperties); }

void carry(command::vkCreateInstance& c) {
    const auto& info = *c.pCreateInfo;
    auto        made = std::make_unique<Instance>();
    if (info.enabledLayerCount) return void(c.ret = VK_ERROR_LAYER_NOT_PRESENT);
    for (const std::string_view name : std::span(info.ppEnabledExtensionNames, info.enabledExtensionCount)) {
        const auto* e = known(name, true);
        if (!e) return void(c.ret = VK_ERROR_EXTENSION_NOT_PRESENT);
        made->extensions.push_back(e->number);
    }
    if (info.pApplicationInfo && info.pApplicationInfo->apiVersion) made->version = info.pApplicationInfo->apiVersion;
    auto session = Session::current();
    if (!session) {
        if (std::getenv("MVULKAN_LOG")) std::println(std::cerr, "mvulkan: {}", session.error());
        return void(c.ret = VK_ERROR_INCOMPATIBLE_DRIVER);
    }
    made->session = *std::move(session);
    made->number  = next_number();

    // Of the provider an instance without extensions is asked for: it has the newest version there, which has them all in it.
    const VkInstanceCreateInfo plain{.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .pApplicationInfo = info.pApplicationInfo};
    VkInstance                 handle = reinterpret_cast<VkInstance>(made.get());
    command::vkCreateInstance  asked{.pCreateInfo = &plain, .pInstance = &handle};
    ask(asked, *made->session->ring);
    if ((c.ret = asked.ret) != VK_SUCCESS) return;

    command::vkEnumeratePhysicalDevices list{.instance = handle};
    std::uint32_t                       count = 0;
    list.pPhysicalDeviceCount = &count;
    ask(list, *made->session->ring);
    std::vector<VkPhysicalDevice> cards;
    for (std::uint32_t i = 0; i < count; ++i) {
        auto& card    = *made->cards.emplace_back(std::make_unique<Card>());
        card.session  = made->session;
        card.instance = made.get();
        card.number   = next_number();
        cards.push_back(reinterpret_cast<VkPhysicalDevice>(&card));
    }
    if (count) {
        list.pPhysicalDevices = cards.data();
        ask(list, *made->session->ring);
        if ((c.ret = list.ret) < 0) return;
    }
    for (const auto& card : made->cards) {
        const auto                             h = reinterpret_cast<VkPhysicalDevice>(card.get());
        command::vkGetPhysicalDeviceProperties about{.physicalDevice = h, .pProperties = &card->properties};
        ask(about, *made->session->ring);
        within(card->properties);
        command::vkGetPhysicalDeviceMemoryProperties memory{.physicalDevice = h, .pMemoryProperties = &card->memory};
        ask(memory, *made->session->ring);
        std::uint32_t                                 n = 0;
        command::vkEnumerateDeviceExtensionProperties extensions{.physicalDevice = h, .pPropertyCount = &n};
        ask(extensions, *made->session->ring);
        std::vector<VkExtensionProperties> there(n);
        extensions.pProperties = there.data();
        ask(extensions, *made->session->ring);
        for (const auto& e : std::span(there).first(n))
            if (const auto* here = known(e.extensionName, false); here && std::ranges::contains(made->session->provider->hello().extensions, here->number)) {
                card->extensions.push_back(told(*here));
                card->extensions.back().specVersion = std::min(e.specVersion, here->version);
            }
        for (const auto& e : kOwnExtensions)
            if (!e.instance) card->extensions.push_back(told(e));
    }
    *c.pInstance = reinterpret_cast<VkInstance>(made.release());
    c.ret        = VK_SUCCESS;
}

void carry(command::vkDestroyInstance& c) {
    if (!c.instance) return;
    const std::unique_ptr<Instance> last(&of(c.instance));
    last->session->ring->give(c, ids);
}

void carry(command::vkEnumeratePhysicalDevices& c) {
    std::vector<VkPhysicalDevice> all;
    for (const auto& card : of(c.instance).cards) all.push_back(reinterpret_cast<VkPhysicalDevice>(card.get()));
    c.ret = listed<VkPhysicalDevice>(all, *c.pPhysicalDeviceCount, c.pPhysicalDevices);
}

void carry(command::vkEnumeratePhysicalDeviceGroups& c) {
    const auto& cards = of(c.instance).cards;
    const auto  room  = *c.pPhysicalDeviceGroupCount;
    *c.pPhysicalDeviceGroupCount = static_cast<std::uint32_t>(cards.size());
    c.ret                        = VK_SUCCESS;
    if (!c.pPhysicalDeviceGroupProperties) return;
    if (room < cards.size()) c.ret = VK_INCOMPLETE;
    *c.pPhysicalDeviceGroupCount = std::min(room, *c.pPhysicalDeviceGroupCount);
    for (std::uint32_t i = 0; i < *c.pPhysicalDeviceGroupCount; ++i) {
        auto& group               = c.pPhysicalDeviceGroupProperties[i];
        group.physicalDeviceCount = 1;
        group.physicalDevices[0]  = reinterpret_cast<VkPhysicalDevice>(cards[i].get());
        group.subsetAllocation    = VK_FALSE;
    }
}

void carry(command::vkEnumerateDeviceExtensionProperties& c) {
    c.ret = c.pLayerName ? VK_ERROR_LAYER_NOT_PRESENT : listed<VkExtensionProperties>(of(c.physicalDevice).extensions, *c.pPropertyCount, c.pProperties);
}

void carry(command::vkGetPhysicalDeviceProperties& c) { *c.pProperties = of(c.physicalDevice).properties; }
void carry(command::vkGetPhysicalDeviceProperties2& c) {
    plainly(c);
    within(c.pProperties->properties);
}
void carry(command::vkGetPhysicalDeviceMemoryProperties& c) { *c.pMemoryProperties = of(c.physicalDevice).memory; }

void carry(command::vkGetPhysicalDeviceFeatures2& c) {
    plainly(c);
    if (auto* copy = chained<VkPhysicalDeviceHostImageCopyFeatures>(c.pFeatures->pNext)) copy->hostImageCopy = VK_FALSE;
    if (auto* v14 = chained<VkPhysicalDeviceVulkan14Features>(c.pFeatures->pNext)) v14->hostImageCopy = VK_FALSE;
    // Memory a program has is the card's to write, not to be thought of as protected from it: nothing here could map it.
    if (auto* v11 = chained<VkPhysicalDeviceVulkan11Features>(c.pFeatures->pNext)) v11->protectedMemory = VK_FALSE;
    if (auto* protect = chained<VkPhysicalDeviceProtectedMemoryFeatures>(c.pFeatures->pNext)) protect->protectedMemory = VK_FALSE;
}

// Nothing is shared with anyone outside of Vulkan.
void carry(command::vkGetPhysicalDeviceImageFormatProperties2& c) {
    const auto* outside = chained<const VkPhysicalDeviceExternalImageFormatInfo>(c.pImageFormatInfo->pNext);
    if (outside && outside->handleType) return void(c.ret = VK_ERROR_FORMAT_NOT_SUPPORTED);
    plainly(c);
}
void carry(command::vkGetPhysicalDeviceExternalBufferProperties& c) {
    auto& p = c.pExternalBufferProperties->externalMemoryProperties = {};
    p.compatibleHandleTypes = c.pExternalBufferInfo->handleType;
}
void carry(command::vkGetPhysicalDeviceExternalFenceProperties& c) {
    auto& p = *c.pExternalFenceProperties;
    p.exportFromImportedHandleTypes = 0;
    p.compatibleHandleTypes         = c.pExternalFenceInfo->handleType;
    p.externalFenceFeatures         = 0;
}
void carry(command::vkGetPhysicalDeviceExternalSemaphoreProperties& c) {
    auto& p = *c.pExternalSemaphoreProperties;
    p.exportFromImportedHandleTypes = 0;
    p.compatibleHandleTypes         = c.pExternalSemaphoreInfo->handleType;
    p.externalSemaphoreFeatures     = 0;
}
void carry(command::vkGetPhysicalDeviceToolProperties& c) { c.ret = listed<VkPhysicalDeviceToolProperties>({}, *c.pToolCount, c.pToolProperties); }

}  // namespace luban::mvulkan
