// luban.mvulkan: a Vulkan driver over a graphics cards' provider (README.md). A program sees Vulkan's own functions, which
// all come from `get_instance_proc_addr`; as in every driver, that is the one thing a program or Khronos' loader has to be
// given.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan;

import std;
export import luban.mvulkan.windows;

export namespace luban::mvulkan {

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL get_instance_proc_addr(VkInstance instance, const char* name);
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL get_device_proc_addr(VkDevice device, const char* name);

// Uses the provider at the other end of an openkal connection from now on, or the one that is had at `local:<path>`. Without it
// the first instance finds one: the name or the program OPENHAL_GPU says, or `openhal-gpu` beside this one or on PATH.
std::expected<void, std::string> use(std::uintptr_t connection);
std::expected<void, std::string> use(std::string_view name);

// Begins what the first instance waits for most, the provider and its loading of the card's driver, while the program does
// something else: for a program that knows at its start that it will draw. To be called once it is said which provider, if at all.
void prepare();

// Why there is no provider, or why it has gone; empty where there is one.
std::string trouble();

}  // namespace luban::mvulkan

module :private;

import luban.mvulkan.descriptors;
import luban.mvulkan.device;
import luban.mvulkan.instance;
import luban.mvulkan.memory;
import luban.mvulkan.pipelines;
import luban.mvulkan.provider;
import luban.mvulkan.queries;
import luban.mvulkan.recording;

namespace luban::mvulkan {

namespace {

// Each function is made of its command (luban.venus.commands): what it is called with becomes the command, which the driver's
// own code carries (`carry` of the modules above), which is recorded, or which is sent as it is.

template <class C, class F = typename C::Function> struct Entry;
template <class C, class R, class... A>
struct Entry<C, R(VKAPI_PTR*)(A...)> {
    static VKAPI_ATTR R VKAPI_CALL call(A... a) {
        C c = [&] {
            if constexpr (std::is_void_v<R>) return C{a...};
            else return C{R{}, a...};
        }();
        if constexpr (requires { carry(c); }) carry(c);
        else if constexpr (std::string_view(C::kName).starts_with("vkCmd")) record(c);
        else plainly(c);
        if constexpr (!std::is_void_v<R>) return c.ret;
    }
};

struct Function {
    PFN_vkVoidFunction at { nullptr };
    venus::Level       level { venus::Level::none };
};

template <class F> PFN_vkVoidFunction as_any(F function) { return reinterpret_cast<PFN_vkVoidFunction>(function); }

// By the numbers of the commands.
const std::vector<Function>& functions() {
    static const auto all = []<class... C>(venus::Types<C...>) {
        std::vector<Function> by_number(512);
        const auto put = [&]<class T>(venus::Types<T>) {
            if constexpr (requires { T::kName; })
                by_number[static_cast<std::size_t>(T::kNumber)] = {as_any(&Entry<T>::call), venus::kLevel<typename T::Function>};
        };
        (put(venus::Types<C>{}), ...);
        // Those whose parameters have a meaning in this process alone.
        const auto own = [&](std::string_view name, auto function) {
            const auto at = std::ranges::find(venus::kNames, name, &venus::Name::name);
            by_number[static_cast<std::size_t>(at->number)] = {as_any(function), venus::Level::device};
        };
        own("vkMapMemory", &map);
        own("vkMapMemory2", &map2);
        own("vkUpdateDescriptorSetWithTemplate", &update);
        own("vkCmdPushDescriptorSetWithTemplate", &push);
        own("vkCmdPushDescriptorSetWithTemplate2", &push2);
        return by_number;
    }(command::All{});
    return all;
}

// The function of a name, where one of what gives it that name is `given`.
Function named(std::string_view name, auto given) {
    const auto rows = std::ranges::equal_range(venus::kNames, name, {}, [](const venus::Name& n) { return std::string_view(n.name); });
    if (std::ranges::none_of(rows, given)) return {};
    const auto number = rows.front().number;
    return number >= 0 && static_cast<std::size_t>(number) < functions().size() ? functions()[static_cast<std::size_t>(number)] : Function{};
}

}  // namespace

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL get_instance_proc_addr(VkInstance instance, const char* name) {
    if (std::strcmp(name, "vkGetInstanceProcAddr") == 0) return as_any(&get_instance_proc_addr);
    if (instance && std::strcmp(name, "vkGetDeviceProcAddr") == 0) return as_any(&get_device_proc_addr);
    if (const auto shows = windows_function(name); instance && shows.at) return shows.at;
    const auto found = named(name, [](const venus::Name&) { return true; });
    return instance || found.level == venus::Level::none ? found.at : nullptr;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL get_device_proc_addr(VkDevice device, const char* name) {
    if (std::strcmp(name, "vkGetDeviceProcAddr") == 0) return as_any(&get_device_proc_addr);
    // By the version the program asked for, and the extensions it enabled.
    const auto& of_device = of(device);
    const auto  minor     = VK_API_VERSION_MINOR(of_device.card->instance->version);
    if (const auto shows = windows_function(name); shows.at)
        return shows.level == venus::Level::device && std::ranges::contains(of_device.extensions, shows.extension) ? shows.at : nullptr;
    const auto  found     = named(name, [&](const venus::Name& n) {
        return n.core ? n.core - 1 <= minor : std::ranges::contains(of_device.extensions, n.extension) || std::ranges::contains(of_device.card->instance->extensions, n.extension);
    });
    return found.level == venus::Level::device ? found.at : nullptr;
}

std::expected<void, std::string> use(std::uintptr_t connection) { return Session::use(Provider::at(connection)); }
std::expected<void, std::string> use(std::string_view name) { return Session::use(Provider::at(name)); }

void prepare() { static const std::jthread once{[] { static_cast<void>(Session::current()); }}; }

std::string trouble() {
    const auto session = Session::current();
    return session ? (*session)->provider->reason() : session.error();
}

}  // namespace luban::mvulkan
