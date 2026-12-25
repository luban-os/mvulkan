// measure: a frame of so many draws, recorded, submitted and waited for, in milliseconds: the median of the frames.
#include <vulkan/vulkan_core.h>
import std;
import luban.mvulkan;
import luban.mvulkan.test.scenes;

namespace scenes = luban::mvulkan::test;

int main() {
    std::println("{:>7}  {:<8} {:>9} {:>9} {:>9}", "draws", "driver", "record", "submit", "frame");
    for (const std::uint32_t draws : {1u, 1000u, 10000u})
        for (const auto& [name, get] : {std::pair{"direct", &vkGetInstanceProcAddr}, std::pair{"mvulkan", &luban::mvulkan::get_instance_proc_addr}}) {
            const auto t = scenes::frames(get, draws, draws == 1 ? 500 : 200);
            if (!t) return std::println(std::cerr, "{}: {} {}", name, t.error(), luban::mvulkan::trouble()), 1;
            std::println("{:>7}  {:<8} {:>9.3f} {:>9.3f} {:>9.3f}", draws, name, t->record, t->submit, t->whole);
        }
}
