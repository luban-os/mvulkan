// luban.mvulkan.ring: a ring of commands as its writer has it, and the one way a command is given to the provider: `give`,
// which nobody waits for, and `ask`, which comes back with what the command answers.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.ring;

import std;
import luban.mvulkan.provider;
export import luban.venus;

export namespace luban::mvulkan {

// Memory the provider reads commands from or writes replies to, used again when it is done with.
class Room {
public:
    explicit Room(std::shared_ptr<Provider> provider) : provider_(std::move(provider)) {}

    std::shared_ptr<Shared> take(std::size_t bytes);
    // Given back at once, or when `done` says that it is no longer read.
    void give(std::shared_ptr<Shared> memory, std::function<bool()> done = {});

private:
    struct Kept {
        std::shared_ptr<Shared> memory;
        std::function<bool()>   done;
    };
    static constexpr std::size_t kLeast = 16384, kKept = 32;
    std::shared_ptr<Provider>    provider_;
    std::mutex                   mutex_;
    std::vector<Kept>            free_;
};

class Ring {
public:
    // Nothing when the provider has gone.
    static std::shared_ptr<Ring> make(std::shared_ptr<Provider> provider, std::shared_ptr<Room> room, std::size_t bytes);
    ~Ring();

    // Whole commands, which come one after another in the order of the calls. The position behind them. Where they name
    // memory, the ring waits first until the provider knows of it: `Shared::known`.
    std::uint32_t write(std::span<const std::byte> commands, std::uint64_t known = 0);
    void          know(std::uint64_t known);    // that alone
    // After everything another ring was given until now.
    void after(const Ring& other);
    bool wait(std::uint32_t position);    // until they are carried out; false when the provider is gone
    bool done(std::uint32_t position) const { return openhal::gpu::reached(word(kHead).load(), position); }
    std::uint32_t written() const { return tail_.load(); }
    const std::shared_ptr<Room>& room() const { return room_; }

    // `c` is carried out, and what it answers is in it. False when the provider is gone.
    template <class C, class Ids>
    bool ask(C& c, Ids& ids) {
        auto& [bytes, shape] = scratch();
        // The reply is as long as what is written of the same command when it has been answered: no longer than of this one.
        shape.clear();
        venus::Writer<Ids, true>(shape, ids).reply(std::as_const(c));
        auto to = room_->take(shape.size());
        if (!to) return false;
        const venus::VkCommandStreamDescriptionMESA all{.resourceId = to->id(), .offset = 0, .size = to->bytes().size()};
        bytes.clear();
        venus::Writer<Ids> out(bytes, ids);
        out.command(venus::command::vkSetReplyCommandStreamMESA{.pStream = &all});
        out.command(std::as_const(c), venus::kWantsReply);
        bool good = wait(write(bytes, to->known()));
        if (good) {
            venus::Reply_reader in(to->bytes().first(shape.size()));
            in.reply(c);
            good = in.good();
        }
        room_->give(std::move(to));
        return good;
    }
    template <class C, class Ids>
    std::uint32_t give(const C& c, Ids& ids, std::uint64_t known = 0) {
        auto& bytes = scratch().first;
        bytes.clear();
        venus::Writer<Ids>(bytes, ids).command(c);
        return write(bytes, known);
    }

private:
    Ring() = default;
    // For the bytes of one call: of a thread, and kept between calls.
    static std::pair<std::vector<std::byte>, std::vector<std::byte>>& scratch();
    // Its memory: three words, each on a cache line of its own, and the bytes.
    static constexpr std::size_t kHead = 0, kTail = 64, kStatus = 128, kBytes = 4096;
    std::atomic_ref<std::uint32_t> word(std::size_t at) const { return std::atomic_ref(*reinterpret_cast<std::uint32_t*>(memory_->bytes().data() + at)); }
    void put(std::span<const std::byte> commands);    // with the lock
    void learn(std::uint64_t messages);               // with the lock
    void wake();

    std::shared_ptr<Provider>  provider_;
    std::shared_ptr<Room>      room_;
    std::shared_ptr<Shared>    memory_;
    std::uint64_t              number_ { 0 };
    std::size_t                size_ { 0 };
    std::mutex                 mutex_;
    std::atomic<std::uint32_t> tail_ { 0 };
    std::uint64_t              known_ { 0 };     // how many of the connection's messages it has waited for
};

}  // namespace luban::mvulkan

module :private;

namespace luban::mvulkan {

namespace command = luban::venus::command;

namespace {

struct None {
    template <class T> std::uint64_t number_of(T) const { return 0; }
};
template <class C>
std::vector<std::byte> bytes_of(const C& c) {
    std::vector<std::byte> bytes;
    None                   none;
    venus::Writer(bytes, none).command(c);
    return bytes;
}
std::atomic<std::uint64_t> next_number{1};

}  // namespace

std::shared_ptr<Shared> Room::take(std::size_t bytes) {
    {
        const std::lock_guard lock(mutex_);
        for (auto at = free_.begin(); at != free_.end(); ++at)
            if (at->memory->bytes().size() >= bytes && (!at->done || at->done())) {
                auto found = std::move(at->memory);
                free_.erase(at);
                return found;
            }
    }
    return provider_->share(std::bit_ceil(std::max(bytes, kLeast)));
}

void Room::give(std::shared_ptr<Shared> memory, std::function<bool()> done) {
    const std::lock_guard lock(mutex_);
    free_.push_back({std::move(memory), std::move(done)});
    // The largest go first when there are many: they are rarely asked for again.
    if (free_.size() <= kKept) return;
    const auto last = std::ranges::max_element(free_, {}, [](const Kept& k) { return !k.done || k.done() ? k.memory->bytes().size() : 0; });
    if (!last->done || last->done()) free_.erase(last);
}

std::shared_ptr<Ring> Ring::make(std::shared_ptr<Provider> provider, std::shared_ptr<Room> room, std::size_t bytes) {
    std::shared_ptr<Ring> made(new Ring());
    made->memory_ = provider->share(kBytes + bytes);
    if (!made->memory_) return nullptr;
    made->provider_ = std::move(provider);
    made->room_     = std::move(room);
    made->number_   = next_number++;
    made->size_     = bytes;
    const venus::VkRingCreateInfoMESA info{.sType = venus::Listed<venus::VkRingCreateInfoMESA>::type, .resourceId = made->memory_->id(),
                                           .size = kBytes + bytes, .idleTimeout = 100'000, .headOffset = kHead, .tailOffset = kTail,
                                           .statusOffset = kStatus, .bufferOffset = kBytes, .bufferSize = bytes, .extraOffset = kBytes, .extraSize = 0};
    // What was sent before the message that makes the ring is known to it.
    made->known_ = made->provider_->say(bytes_of(command::vkCreateRingMESA{.ring = made->number_, .pCreateInfo = &info}));
    return made;
}

Ring::~Ring() { provider_->say(bytes_of(command::vkDestroyRingMESA{.ring = number_})); }

void Ring::wake() {
    if (word(kStatus).load() & 1u) provider_->say(bytes_of(command::vkNotifyRingMESA{.ring = number_, .seqno = tail_.load()}));
}

void Ring::put(std::span<const std::byte> commands) {
    const auto tail = tail_.load(std::memory_order_relaxed);
    const auto size = static_cast<std::uint32_t>(commands.size());
    // Room first: the head has to be so far that what is written ends within one round of it.
    const auto from = tail + size - static_cast<std::uint32_t>(size_);
    if (!done(from) && !wait(from)) return;
    const auto to = memory_->bytes().subspan(kBytes, size_);
    const auto at = tail & (size_ - 1), first = std::min<std::size_t>(size, size_ - at);
    std::memcpy(to.data() + at, commands.data(), first);
    std::memcpy(to.data(), commands.data() + first, size - first);
    tail_.store(tail + size);
    word(kTail).store(tail + size);
    wake();
}

std::pair<std::vector<std::byte>, std::vector<std::byte>>& Ring::scratch() {
    thread_local std::pair<std::vector<std::byte>, std::vector<std::byte>> of_thread;
    return of_thread;
}

std::uint32_t Ring::write(std::span<const std::byte> commands, std::uint64_t known) {
    if (commands.size() <= size_ / 4) {
        const std::lock_guard lock(mutex_);
        learn(known);
        put(commands);
        return tail_;
    }
    // Too many for the ring: they lie beside it, and it is told where.
    auto beside = room_->take(commands.size());
    if (!beside) return tail_ + 1;    // which never comes
    std::ranges::copy(commands, beside->bytes().begin());
    const venus::VkCommandStreamDescriptionMESA all{.resourceId = beside->id(), .offset = 0, .size = commands.size()};
    const auto position = write(bytes_of(command::vkExecuteCommandStreamsMESA{.streamCount = 1, .pStreams = &all}), std::max(known, beside->known()));
    // The ring may end before the room does; its memory says how far it came.
    room_->give(std::move(beside), [memory = memory_, position] {
        return openhal::gpu::reached(std::atomic_ref(*reinterpret_cast<std::uint32_t*>(memory->bytes().data() + kHead)).load(), position);
    });
    return position;
}

// A message and what is written here come by two ways: the ring waits for the message.
void Ring::learn(std::uint64_t messages) {
    if (messages <= known_) return;
    known_ = provider_->said();
    provider_->say(bytes_of(command::vkSubmitVirtqueueSeqnoMESA{.ring = number_, .seqno = known_}));
    put(bytes_of(command::vkWaitVirtqueueSeqnoMESA{.seqno = known_}));
}

void Ring::know(std::uint64_t known) {
    const std::lock_guard lock(mutex_);
    learn(known);
}

void Ring::after(const Ring& other) {
    const std::lock_guard lock(mutex_);
    put(bytes_of(command::vkWaitRingSeqnoMESA{.ring = other.number_, .seqno = other.tail_.load()}));
}

bool Ring::wait(std::uint32_t position) {
    // Most are carried out before it would pay to sleep.
    const auto until = std::chrono::steady_clock::now() + std::chrono::microseconds(50);
    do
        for (int i = 0; i < 64; ++i)
            if (done(position)) return true;
    while (!provider_->lost() && std::chrono::steady_clock::now() < until);
    return provider_->wait(number_, position, [&] { return done(position); });
}

}  // namespace luban::mvulkan
