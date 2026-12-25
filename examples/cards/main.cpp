// Each graphics card with its driver and its memory. Of mvulkan the program names one function; the rest is Vulkan-Hpp.
import std;
import vulkan;
import luban.mvulkan;

int main() try {
    vk::detail::DispatchLoaderDynamic of(luban::mvulkan::get_instance_proc_addr);
    const vk::ApplicationInfo app("cards", 1, nullptr, 0, vk::ApiVersion13);
    const auto instance = vk::createInstanceUnique({{}, &app}, nullptr, of);
    of.init(*instance);
    for (const auto card : instance->enumeratePhysicalDevices(of)) {
        const auto  about  = card.getProperties2<vk::PhysicalDeviceProperties2, vk::PhysicalDeviceDriverProperties>(of);
        const auto& p      = about.get<vk::PhysicalDeviceProperties2>().properties;
        const auto  memory = card.getMemoryProperties(of);
        std::println("{} ({}), {}, Vulkan {}.{}", p.deviceName.data(), vk::to_string(p.deviceType), about.get<vk::PhysicalDeviceDriverProperties>().driverName.data(),
                     vk::apiVersionMajor(p.apiVersion), vk::apiVersionMinor(p.apiVersion));
        for (const auto& type : std::span(memory.memoryTypes).first(memory.memoryTypeCount))
            std::println("  heap {} of {} MiB: {}", type.heapIndex, memory.memoryHeaps[type.heapIndex].size >> 20, vk::to_string(type.propertyFlags));
    }
} catch (const std::exception& error) {
    std::println(std::cerr, "cards: {} {}", error.what(), luban::mvulkan::trouble());
    return 1;
}
