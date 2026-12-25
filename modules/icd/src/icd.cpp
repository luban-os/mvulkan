// What Khronos' loader asks of a driver (Vulkan-Loader's LoaderDriverInterface.md), version 5: its functions by their names.
#include <vulkan/vk_icd.h>
import std;
import luban.mvulkan;

extern "C" {

VKAPI_ATTR VkResult VKAPI_CALL vk_icdNegotiateLoaderICDInterfaceVersion(std::uint32_t* version) {
    // In a provider this driver would ask itself.
    if (*version < 2 || std::getenv("MVULKAN_BEHIND")) return VK_ERROR_INCOMPATIBLE_DRIVER;
    *version = std::min(*version, 5u);
    return VK_SUCCESS;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetInstanceProcAddr(VkInstance instance, const char* name) {
    return luban::mvulkan::get_instance_proc_addr(instance, name);
}

}
