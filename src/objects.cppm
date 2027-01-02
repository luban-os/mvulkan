// luban.mvulkan.objects: what the driver keeps of an instance, a card, a device, a queue and a command buffer. Every other
// object is a number alone: its handle is the number the provider knows it by.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.objects;

import std;
export import luban.mvulkan.provider;
export import luban.mvulkan.ring;

export namespace luban::mvulkan {

// What a program uses of a provider, from its first instance on.
struct Session {
    std::shared_ptr<Provider> provider;
    std::shared_ptr<Room>     room;
    std::shared_ptr<Ring>     ring;        // of all commands but those that wait

    // The program's own, made with the first call and again when it was lost; the error is why there is none.
    static std::expected<std::shared_ptr<Session>, std::string> current();
    // From now on the provider at the other end of an openkal connection, where a program was given one.
    static std::expected<void, std::string> use(std::expected<std::shared_ptr<Provider>, std::string> provider);

    // A ring for one command that waits, behind all that was given until now: it holds back no other.
    std::shared_ptr<Ring> take_waiting();
    void                  give_waiting(std::shared_ptr<Ring> ring);

private:
    static std::expected<std::shared_ptr<Session>, std::string> made(std::expected<std::shared_ptr<Provider>, std::string> provider);
    std::mutex                         mutex_;
    std::vector<std::shared_ptr<Ring>> waiting_;
};

// What a handle commands are given to points at. The first word is the loader's.
struct Object {
    std::uintptr_t           loader { 0x01CDC0DE };
    std::uint64_t            number { 0 };
    std::shared_ptr<Session> session;
};

struct Instance;
struct Device;

struct Card : Object {
    Instance*                          instance { nullptr };
    VkPhysicalDeviceProperties         properties {};
    std::once_flag                     asked;         // of the memory: `memory_of` (call)
    VkPhysicalDeviceMemoryProperties   memory {};
    std::vector<VkExtensionProperties> extensions;    // of the provider's and this driver's
};

struct Instance : Object {
    std::uint32_t                      version { VK_API_VERSION_1_0 };    // the program asked for
    std::vector<std::uint32_t>         extensions;                        // by their numbers
    std::vector<std::unique_ptr<Card>> cards;
};

struct Queue : Object {
    Device*                 device { nullptr };
    VkDeviceQueueInfo2      which {};
};

struct Command_buffer : Object {
    Device*                device { nullptr };
    VkCommandBufferLevel   level { VK_COMMAND_BUFFER_LEVEL_PRIMARY };
    std::vector<std::byte> commands;    // what was recorded and is not sent yet
    std::uint64_t          began { 0 }; // of `Recordings`, while it is being recorded
};

// Memory of a card a program may map.
struct Memory {
    std::shared_ptr<Shared> shared;     // where the host sees it
    bool                    coherent { true };
};

// A numbered object's state, found by its handle, for all threads.
template <class T>
class Kept {
public:
    void put(std::uint64_t number, T value) {
        const std::unique_lock lock(mutex_);
        all_.insert_or_assign(number, std::move(value));
    }
    std::optional<T> take(std::uint64_t number) {
        const std::unique_lock lock(mutex_);
        auto node = all_.extract(number);
        return node ? std::optional(std::move(node.mapped())) : std::nullopt;
    }
    template <class F> auto with(std::uint64_t number, F use) const {
        const std::shared_lock lock(mutex_);
        const auto at = all_.find(number);
        return use(at == all_.end() ? nullptr : &at->second);
    }
    template <class F> void change(std::uint64_t number, F use) {
        const std::unique_lock lock(mutex_);
        if (const auto at = all_.find(number); at != all_.end()) use(at->second);
    }
    bool has(std::uint64_t number) const { return with(number, [](const T* v) { return v != nullptr; }); }

private:
    mutable std::shared_mutex            mutex_;
    std::unordered_map<std::uint64_t, T> all_;
};

// Which command buffers are being recorded, by when they began: what one of them names has to stay until all it recorded is sent.
class Recordings {
public:
    std::uint64_t begin() {
        const std::lock_guard lock(mutex_);
        open_.insert(++clock_);
        return clock_;
    }
    // One has ended, or none (0). Those that were put off and that no recording can name any more.
    std::vector<VkPipelineLayout> end(std::uint64_t began) {
        const std::lock_guard lock(mutex_);
        open_.erase(began);
        std::vector<VkPipelineLayout> out;
        while (!off_.empty() && (open_.empty() || off_.front().first < *open_.begin())) {
            out.push_back(off_.front().second);
            off_.pop_front();
        }
        return out;
    }
    void put_off(VkPipelineLayout layout) {
        const std::lock_guard lock(mutex_);
        off_.emplace_back(clock_, layout);
    }

private:
    std::mutex                                             mutex_;
    std::uint64_t                                          clock_ { 0 };
    std::set<std::uint64_t>                                open_;
    std::deque<std::pair<std::uint64_t, VkPipelineLayout>> off_;
};

struct Subpass { bool color, depth; };

// Extensions that are this driver's alone, which the provider does not know (luban.mvulkan.windows).
inline constexpr venus::Extension kOwnExtensions[]{
    {VK_KHR_SURFACE_EXTENSION_NAME, 1, VK_KHR_SURFACE_SPEC_VERSION, 0, true},
    {VK_KHR_SWAPCHAIN_EXTENSION_NAME, 2, VK_KHR_SWAPCHAIN_SPEC_VERSION, 0, false},
    {VK_KHR_INCREMENTAL_PRESENT_EXTENSION_NAME, 85, VK_KHR_INCREMENTAL_PRESENT_SPEC_VERSION, 0, false},    // what has changed, which is not looked at
    {VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME, 120, VK_KHR_GET_SURFACE_CAPABILITIES_2_SPEC_VERSION, 0, true},
    {VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME, 257, VK_EXT_HEADLESS_SURFACE_SPEC_VERSION, 0, true},
};
using Command_buffers = std::vector<std::unique_ptr<Command_buffer>>;

struct Device : Object {
    Card*                               card { nullptr };
    std::vector<std::uint32_t>          extensions;     // by their numbers
    std::mutex                          mutex;
    std::vector<std::unique_ptr<Queue>> queues;
    Kept<Memory>                        memories;
    Kept<Command_buffers>               pools;          // the command buffers of each pool
    Kept<std::monostate>                samplers;       // those there are: a descriptor may name one that has no meaning
    Recordings                          recordings;
    Kept<std::uint32_t>                 queries;        // how many values a query of each pool has
    Kept<std::vector<Subpass>>          passes;         // which attachments each subpass of a render pass has
    Kept<std::vector<VkDeviceMemory>>   swapchains;     // the memory of each one's pictures
};

template <class H> std::uint64_t bits_of(H handle) {
    if constexpr (std::is_pointer_v<H>) return reinterpret_cast<std::uintptr_t>(handle);
    else return handle;
}
template <class H> H handle_of(std::uint64_t bits) {
    if constexpr (std::is_pointer_v<H>) return reinterpret_cast<H>(static_cast<std::uintptr_t>(bits));
    else return bits;
}

inline Instance&       of(VkInstance h) { return *reinterpret_cast<Instance*>(h); }
inline Card&           of(VkPhysicalDevice h) { return *reinterpret_cast<Card*>(h); }
inline Device&         of(VkDevice h) { return *reinterpret_cast<Device*>(h); }
inline Queue&          of(VkQueue h) { return *reinterpret_cast<Queue*>(h); }
inline Command_buffer& of(VkCommandBuffer h) { return *reinterpret_cast<Command_buffer*>(h); }

std::uint64_t next_number();

// The number the provider knows an object by.
struct Ids {
    template <class T> std::uint64_t number_of(T handle) const {
        if constexpr (venus::Object<T>::dispatchable) return of(handle).number;
        else return bits_of(handle);
    }
    // Nothing is presented on the other side: an image that is to be is like any other there.
    template <std::same_as<VkImageLayout> T> T meant(T layout) const { return layout == VK_IMAGE_LAYOUT_PRESENT_SRC_KHR ? VK_IMAGE_LAYOUT_GENERAL : layout; }
};

}  // namespace luban::mvulkan

module :private;

namespace luban::mvulkan {

std::uint64_t next_number() {
    static std::atomic<std::uint64_t> next{1};
    return next++;
}

namespace {

std::mutex               one_at_a_time;
std::shared_ptr<Session> of_program;

}  // namespace

std::expected<std::shared_ptr<Session>, std::string> Session::made(std::expected<std::shared_ptr<Provider>, std::string> provider) {
    if (!provider) return std::unexpected(provider.error());
    const auto& takes = (*provider)->takes();
    if (takes.commands != openhal::gpu::kVenus || takes.format != venus::kFormat)
        return std::unexpected(std::format("the graphics cards' provider takes commands of `{}`, version {}", takes.commands, takes.format));
    auto session      = std::make_shared<Session>();
    session->provider = *std::move(provider);
    session->room     = std::make_shared<Room>(session->provider);
    session->ring     = Ring::make(session->provider, session->room, 1u << 20);
    if (!session->ring) return std::unexpected("no memory can be shared with the graphics cards' provider");
    return session;
}

std::expected<std::shared_ptr<Session>, std::string> Session::current() {
    const std::lock_guard lock(one_at_a_time);
    if (of_program && !of_program->provider->lost()) return of_program;
    auto session = made(Provider::start());
    if (session) of_program = *session;
    return session;
}

std::expected<void, std::string> Session::use(std::expected<std::shared_ptr<Provider>, std::string> provider) {
    const std::lock_guard lock(one_at_a_time);
    auto session = made(std::move(provider));
    if (!session) return std::unexpected(session.error());
    of_program = *std::move(session);
    return {};
}

std::shared_ptr<Ring> Session::take_waiting() {
    std::shared_ptr<Ring> taken;
    {
        const std::lock_guard lock(mutex_);
        if (!waiting_.empty()) {
            taken = std::move(waiting_.back());
            waiting_.pop_back();
        }
    }
    if (!taken) taken = Ring::make(provider, room, 1u << 14);
    if (taken) taken->after(*ring);
    return taken;
}

void Session::give_waiting(std::shared_ptr<Ring> ring) {
    const std::lock_guard lock(mutex_);
    waiting_.push_back(std::move(ring));
}

}  // namespace luban::mvulkan
