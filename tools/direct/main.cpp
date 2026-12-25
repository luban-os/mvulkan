// direct <directory>: writes there what each scene gives by the system's Vulkan loader and driver, a file each.
#include <vulkan/vulkan_core.h>
import std;
import luban.mvulkan.test.scenes;

namespace scenes = luban::mvulkan::test;

int main(int argc, char** argv) {
    if (argc != 2) return std::println(std::cerr, "usage: direct <directory>"), 2;
    std::filesystem::create_directories(argv[1]);
    int failed = 0;
    for (const auto& [name, made] : {std::pair{"triangle", scenes::triangle(vkGetInstanceProcAddr)}, std::pair{"triangles", scenes::triangle(vkGetInstanceProcAddr, 1000)},
                                     std::pair{"mesh", scenes::mesh(vkGetInstanceProcAddr)}, std::pair{"sums", scenes::sums(vkGetInstanceProcAddr)}}) {
        if (!made) {
            std::println(std::cerr, "{}: {}", name, made.error());
            ++failed;
            continue;
        }
        std::ofstream file(std::filesystem::path(argv[1]) / name, std::ios::binary);
        file.write(reinterpret_cast<const char*>(made->data()), static_cast<std::streamsize>(made->size()));
        std::println("{}: {} bytes", name, made->size());
    }
    return failed ? 1 : 0;
}
