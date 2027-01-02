// What a card draws and counts by mvulkan, to the byte what it does by the system's own driver. Two things have to be given:
// OPENHAL_GPU, the provider, and MVULKAN_DIRECT, the directory tools/direct wrote with the same driver.
#include <vulkan/vulkan_core.h>
import std;
import luban.mvulkan;
import luban.mvulkan.test.scenes;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace mvulkan = luban::mvulkan;
namespace scenes  = luban::mvulkan::test;

namespace {

void same(const scenes::Result& made, const std::string& name) {
    if (!made && !std::getenv("OPENHAL_GPU")) skip("OPENHAL_GPU names no provider: " + mvulkan::trouble());
    expect(fatal(made.has_value())) << (made ? "" : made.error()) << mvulkan::trouble();
    const auto* directory = std::getenv("MVULKAN_DIRECT");
    if (!directory) skip("MVULKAN_DIRECT names no directory to compare with");
    std::ifstream     file(std::filesystem::path(directory) / name, std::ios::binary);
    const std::string direct{std::istreambuf_iterator<char>(file), {}};
    expect(fatal(file.good() || file.eof())) << "nothing to compare with: " << name;
    expect(fatal(eq(made->size(), direct.size())));
    const auto differs = std::ranges::mismatch(*made, direct, {}, {}, [](char c) { return static_cast<std::byte>(c); });
    expect(differs.in1 == made->end()) << name << "differs first at byte" << (differs.in1 - made->begin());
}

std::uint32_t pixel(const std::vector<std::byte>& of, std::uint32_t x, std::uint32_t y) {
    std::uint32_t rgba = 0;
    std::memcpy(&rgba, of.data() + 4 * (y * scenes::kSide + x), 4);
    return rgba;
}

}  // namespace

UTest Scenes__ATriangleIsTheOneTheDriverDraws{"Scenes.ATriangleIsTheOneTheDriverDraws", tag{"gpu"}, clause{"DRIVER-SAME"}, [] {
    const auto made = scenes::triangle(&mvulkan::get_instance_proc_addr, 1, true);
    if (made) {
        expect(ne(pixel(*made, 128, 128), pixel(*made, 0, 0)));    // it is drawn at all, and not over everything
        expect(eq(pixel(*made, 0, 0), pixel(*made, 255, 0)));
    }
    same(made, "triangle");
}};

UTest Scenes__AProgramMayBeginBeforeItsInstance{"Scenes.AProgramMayBeginBeforeItsInstance", tag{"gpu"}, clause{"DRIVER-SAME"}, [] {
    mvulkan::prepare(), mvulkan::prepare();    // said twice it begins once, and an instance made meanwhile waits for it
    same(scenes::triangle(&mvulkan::get_instance_proc_addr, 1, true), "triangle");
}};

UTest Scenes__AThousandDrawsAreCarriedOutInTheirOrder{"Scenes.AThousandDrawsAreCarriedOutInTheirOrder", tag{"gpu"}, clause{"DRIVER-SAME"}, [] {
    same(scenes::triangle(&mvulkan::get_instance_proc_addr, 1000, true), "triangles");
}};

UTest Scenes__TexturesDepthAndSecondaryBuffers{"Scenes.TexturesDepthAndSecondaryBuffers", tag{"gpu"}, clause{"DRIVER-SAME"}, [] {
    same(scenes::mesh(&mvulkan::get_instance_proc_addr, true), "mesh");
}};

UTest Scenes__NumbersCountedInStepsThatWaitForEachOther{"Scenes.NumbersCountedInStepsThatWaitForEachOther", tag{"gpu"}, clause{"DRIVER-SAME"}, [] {
    same(scenes::sums(&mvulkan::get_instance_proc_addr, true), "sums");
}};
