// luban.mvulkan.call: how any command goes to the provider. Recording appends bytes to the command buffer, which go in
// larger pieces; a command that answers nothing is written and left; one that answers is waited for.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.call;

import std;
export import luban.mvulkan.objects;

export namespace luban::mvulkan {

namespace command = luban::venus::command;

// What a command is given to: the object its first parameter is the handle of.
template <class C>
auto& target(const C& c) {
    if constexpr (requires { c.commandBuffer; }) return of(c.commandBuffer);
    else if constexpr (requires { c.queue; }) return of(c.queue);
    else if constexpr (requires { c.device; }) return of(c.device);
    else if constexpr (requires { c.physicalDevice; }) return of(c.physicalDevice);
    else return of(c.instance);
}

// Commands of which only a lack of memory can fail, and is told by what comes after: nobody waits for them.
template <class C>
inline constexpr bool kLeft = []<class... Q>(venus::Types<Q...>) { return (std::is_same_v<C, Q> || ...); }(
    venus::Types<command::vkQueueSubmit, command::vkQueueSubmit2, command::vkResetCommandPool, command::vkResetCommandBuffer,
                 command::vkResetFences, command::vkResetDescriptorPool, command::vkBindBufferMemory, command::vkBindBufferMemory2,
                 command::vkBindImageMemory, command::vkBindImageMemory2, command::vkSetEvent, command::vkResetEvent,
                 command::vkFreeDescriptorSets, command::vkSignalSemaphore>{});

// Gives a number to every object a command is to make, in the place of its handle.
template <class C>
void number(C& c) {
    auto each = [](auto& handle) {
        using H = std::remove_reference_t<decltype(handle)>;
        if constexpr (!std::is_const_v<H>)
            if constexpr (!venus::Object<H>::dispatchable) handle = handle_of<H>(next_number());
    };
    venus::Handles<true, decltype(each)> made(each);
    C::each(made, c);
}

inline Ids ids;

// Over a ring, which may be another than the session's: `c` has what it answers, or that the device is lost.
template <class C>
void ask(C& c, Ring& ring) {
    if (ring.ask(c, ids)) return;
    if constexpr (requires { c.ret; })
        if constexpr (std::is_same_v<decltype(c.ret), VkResult>) c.ret = VK_ERROR_DEVICE_LOST;
}

template <class C>
void plainly(C& c) {
    auto& ring = *target(c).session->ring;
    number(c);
    if constexpr (C::kAnswers && !kLeft<C>) ask(c, ring);
    else {
        ring.give(c, ids);
        if constexpr (kLeft<C>) c.ret = VK_SUCCESS;
    }
}

// Many commands go while more are recorded, so that they are read meanwhile. Those of several buffers may come between each other.
template <class C>
void record(const C& c) {
    constexpr std::size_t kMany = 16384;
    auto& buffer = of(c.commandBuffer);
    venus::Writer(buffer.commands, ids).command(c);
    if (buffer.commands.size() < kMany) return;
    buffer.session->ring->write(buffer.commands);
    buffer.commands.clear();
}

// A command that waits, on a ring of its own behind all that was given until now.
template <class C>
void wait(C& c) {
    auto& session = *target(c).session;
    auto  ring    = session.take_waiting();
    if (!ring) {
        c.ret = VK_ERROR_DEVICE_LOST;
        return;
    }
    ask(c, *ring);
    session.give_waiting(std::move(ring));
}

// A card's memory, asked for when it is first looked at: before a program has a device the provider has to make one to answer.
inline const VkPhysicalDeviceMemoryProperties& memory_of(Card& card) {
    std::call_once(card.asked, [&] {
        command::vkGetPhysicalDeviceMemoryProperties asked{.physicalDevice = reinterpret_cast<VkPhysicalDevice>(&card), .pMemoryProperties = &card.memory};
        ask(asked, *card.session->ring);
    });
    return card.memory;
}

// ── chains ──────────────────────────────────────────────────────────────────────────────────────────────────────────

// The struct of a type in a chain, or nothing.
template <class S>
S* chained(const void* next) {
    for (auto* at = static_cast<const VkBaseInStructure*>(next); at; at = at->pNext)
        if (at->sType == venus::Listed<std::remove_const_t<S>>::type) return const_cast<S*>(reinterpret_cast<const S*>(at));
    return nullptr;
}

// How many a program is given of a list it has room for, as Vulkan counts them.
template <class T>
VkResult listed(std::span<const T> all, std::uint32_t& count, T* into) {
    if (!into) {
        count = static_cast<std::uint32_t>(all.size());
        return VK_SUCCESS;
    }
    count = std::min(count, static_cast<std::uint32_t>(all.size()));
    for (std::uint32_t i = 0; i < count; ++i) into[i] = all[i];
    return count < all.size() ? VK_INCOMPLETE : VK_SUCCESS;
}

// The chain of a Base without its structs of one type, for one call: copies, for a program's own is not to be changed.
template <class Base>
class Without {
public:
    Without(const void* chain, VkStructureType type) {
        auto** end = &first_;
        for (auto* at = static_cast<const VkBaseInStructure*>(chain); at; at = at->pNext) {
            auto* const copy = at->sType == type ? nullptr : copied(at, typename venus::Listed<Base>::Chain{});
            if (!copy) continue;    // or of a kind nobody here knows, which is not sent either
            copy->pNext = nullptr;
            *end        = copy;
            end         = &copy->pNext;
        }
    }
    const void* next() const { return first_; }

private:
    template <class... S>
    VkBaseOutStructure* copied(const VkBaseInStructure* at, venus::Types<S...>) {
        void*      copy = nullptr;
        const auto copy_as = [&]<class T>(venus::Types<T>) {
            if (at->sType != venus::Listed<T>::type) return false;
            std::memcpy(copy = kept_.take(sizeof(T)), at, sizeof(T));
            return true;
        };
        static_cast<void>((copy_as(venus::Types<S>{}) || ...));
        return static_cast<VkBaseOutStructure*>(copy);
    }
    venus::Arena        kept_;
    VkBaseOutStructure* first_ { nullptr };
};

}  // namespace luban::mvulkan
