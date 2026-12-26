// luban.mvulkan.provider: the program's connection to a graphics cards' provider (openhal §11): found or started, memory
// shared with it, and waiting for what it says.
export module luban.mvulkan.provider;

import std;
export import openhal.gpu;

export namespace luban::mvulkan {

class Provider;

// Memory both sides map. The provider keeps it for as long as what was made of it lives, whatever becomes of this.
class Shared {
public:
    ~Shared();
    Shared(const Shared&) = delete;
    Shared& operator=(const Shared&) = delete;

    std::uint32_t        id() const { return id_; }
    std::span<std::byte> bytes() const { return bytes_; }
    // How many messages the provider has to have read to know of it.
    std::uint64_t        known() const { return known_; }
    // openkal's number of its file, for memory that was asked for to be shown; otherwise 0.
    std::uintptr_t       file() const { return file_; }

private:
    friend class Provider;
    Shared() = default;
    std::weak_ptr<Provider> provider_;
    std::uint32_t           id_ { 0 };
    std::span<std::byte>    bytes_;
    std::uint64_t           known_ { 0 };
    std::uintptr_t          file_ { 0 };
};

// One connection, for the whole program and all its threads.
class Provider : public std::enable_shared_from_this<Provider> {
public:
    // The program OPENHAL_GPU names, or `openhal-gpu` beside this one or on PATH, started with a connection as its input; or,
    // where that says `local:<path>`, whoever listens there (openhal §11.2). The drivers OPENHAL_GPU_DRIVER_FILES names are
    // those a program started here looks among, as VK_DRIVER_FILES says it to Khronos' loader.
    static std::expected<std::shared_ptr<Provider>, std::string> start();
    // The provider at the other end of an openkal connection, which becomes this one's.
    static std::expected<std::shared_ptr<Provider>, std::string> at(std::uintptr_t connection);
    // The one whoever listens at `local:<path>` has for each that connects.
    static std::expected<std::shared_ptr<Provider>, std::string> at(std::string_view name);
    ~Provider();

    // The commands it takes.
    const openhal::gpu::Takes& takes() const { return takes_; }

    // New memory of at least so many bytes, zero; nothing when there is none, or no provider any more. What is `to_be_shown`
    // keeps its file, which is then given to whoever shows it; of the rest a program may have more than a system has files.
    std::shared_ptr<Shared> share(std::uint64_t bytes, bool to_be_shown = false);
    // Commands to be carried out before the next message is read. How many messages were sent, with this one.
    std::uint64_t say(std::span<const std::byte> commands);
    std::uint64_t said() const { return said_.load(); }

    // Waits until a ring's head, which `reached` looks at, has come to a position. False when the provider is gone.
    bool wait(std::uint64_t ring, std::uint32_t position, const std::function<bool()>& reached);

    // It has gone, or has ended the conversation: every device is lost.
    bool        lost() const { return lost_.load(); }
    std::string reason() const;

private:
    struct Started;    // the program, where this started one
    Provider(std::uintptr_t connection, std::unique_ptr<Started> started);
    static std::expected<std::shared_ptr<Provider>, std::string> greeted(std::shared_ptr<Provider> made, std::string_view name);
    std::uint64_t send(const openhal::gpu::Message& message, const std::uintptr_t* file = nullptr);
    std::optional<openhal::gpu::Message> receive();
    void lose(std::string reason);
    void gone(std::string reason);    // with the lock
    friend class Shared;

    std::uintptr_t               connection_;
    std::unique_ptr<Started>     started_;
    std::uint64_t                unit_ { 4096 };    // what its memory is a multiple of
    openhal::gpu::Takes          takes_;
    std::mutex                   sending_;
    std::atomic<std::uint64_t>   said_ { 0 };
    std::atomic<std::uint32_t>   next_ { 1 };
    mutable std::mutex           mutex_;
    std::condition_variable      changed_;
    bool                         receiving_ { false };    // one of the waiting threads reads for all
    std::uint64_t                heard_ { 0 };            // how much it has read
    std::atomic<bool>            lost_ { false };
    std::string                  reason_;
};

}  // namespace luban::mvulkan

module :private;

import mcpplibs.os.channel;
import mcpplibs.os.env;
import mcpplibs.os.process;
import openkal.conn;
import openkal.fs;
import openkal.map;
import openkal.types;

namespace luban::mvulkan {

namespace os = mcpplibs::os;
namespace gpu = openhal::gpu;
namespace provider = openhal::provider;

struct Provider::Started {
    os::process::process program;
};

Shared::~Shared() {
    kal_map_release(bytes_.data(), bytes_.size());
    if (file_) kal_close(kal_handle{kal::kind::file, file_});
    if (const auto provider = provider_.lock()) provider->send(provider::Forget{id_});
}

namespace {

constexpr std::string_view kAtAName = "local:";

// A connection to whoever listens at that path.
std::optional<kal_conn> connected(std::string_view path) {
    const auto cut = path.find_last_of("/\\");
    if (cut == path.npos) return std::nullopt;
    const auto name = path.substr(cut + 1);
    const auto at   = kal::fs::locate(path.data(), cut + 1);
    const auto rest = at.rest > cut ? std::string_view{"."} : path.substr(at.rest, cut - at.rest);
    kal_dir    in{};
    if (at.base.h == 0 || kal_fs_open_dir(at.base, rest.data(), rest.size(), &in) != kal_ok) return std::nullopt;
    const auto place = kal::conn::at(in, name.data(), name.size());
    kal_conn   made{};
    const int  met = kal_conn_open(kal::conn::messages_with_handles.bits, &place, &made);
    kal::fs::close(in);
    return met == kal_ok ? std::optional(made) : std::nullopt;
}

std::filesystem::path program_here() {
    if (const auto* named = std::getenv("OPENHAL_GPU"); named && *named) return named;
    constexpr std::array<std::string_view, 2> kNames{"openhal-gpu", "openhal-gpu.exe"};
    std::error_code ignored;
    if (const auto image = os::env::image())
        for (const auto name : kNames)
            if (auto beside = image->parent_path() / name; std::filesystem::exists(beside, ignored)) return beside;
    for (const auto name : kNames)
        if (const auto found = os::env::find_executable(name)) return *found;
    return {};
}

}  // namespace

std::expected<std::shared_ptr<Provider>, std::string> Provider::start() {
    const auto program = program_here();
    if (const auto named = program.string(); named.starts_with(kAtAName)) return at(named);
    if (program.empty()) return std::unexpected("no graphics cards' provider: openhal-gpu is neither beside this program nor on PATH");
    kal_conn mine{}, theirs{};
    if (kal_conn_pair(kal::conn::messages_with_handles.bits, &mine, &theirs) != kal_ok)
        return std::unexpected("no connection can be made for the graphics cards' provider");
    auto given = os::channel::endpoint::adopt(theirs.h);
    os::process::spawn_options options;
    options.program        = program;
    options.input_channel  = &given;
    options.out            = os::process::stdio::null;
    options.err            = os::process::stdio::inherit;
    options.bound_lifetime = true;
    // Where this driver is what Vulkan's loader finds, the provider has to find another, and never this one.
    options.env.emplace_back("MVULKAN_BEHIND", "1");
    if (const auto* drivers = std::getenv("OPENHAL_GPU_DRIVER_FILES"); drivers && *drivers) options.env.emplace_back("VK_DRIVER_FILES", drivers);
    auto started = os::process::process::spawn(options);
    given.close();
    if (!started) {
        kal_close(kal_handle{kal::kind::conn, mine.h});
        return std::unexpected(std::format("`{}` cannot be started: {}", program.string(), started.error().message()));
    }
    return greeted(std::shared_ptr<Provider>(new Provider(mine.h, std::unique_ptr<Started>(new Started{std::move(*started)}))), program.string());
}

std::expected<std::shared_ptr<Provider>, std::string> Provider::at(std::uintptr_t connection) {
    return greeted(std::shared_ptr<Provider>(new Provider(connection, nullptr)), "the other end");
}

std::expected<std::shared_ptr<Provider>, std::string> Provider::at(std::string_view name) {
    const auto met = name.starts_with(kAtAName) ? connected(name.substr(kAtAName.size())) : std::nullopt;
    if (!met) return std::unexpected(std::format("nobody gives graphics cards at `{}`", name));
    return greeted(std::shared_ptr<Provider>(new Provider(met->h, nullptr)), name);
}

// It speaks first: what it does, and which commands it takes.
std::expected<std::shared_ptr<Provider>, std::string> Provider::greeted(std::shared_ptr<Provider> made, std::string_view name) {
    const auto first = made->receive();
    if (!first) return std::unexpected(std::format("`{}` says nothing", name));
    if (const auto* refused = std::get_if<provider::Refused>(&*first)) return std::unexpected(refused->reasons.empty() ? "" : refused->reasons.front());
    const auto* hello = std::get_if<provider::Hello>(&*first);
    if (!hello || hello->protocol != provider::kProtocol || !std::ranges::contains(hello->interfaces, gpu::kInterface))
        return std::unexpected(std::format("`{}` does not speak {}", name, gpu::kInterface));
    const auto  second = made->receive();
    const auto* takes  = second ? std::get_if<gpu::Takes>(&*second) : nullptr;
    if (!takes) return std::unexpected("the graphics cards' provider does not say what it takes");
    made->unit_  = std::max(hello->memory_unit, made->unit_);
    made->takes_ = *takes;
    return made;
}

Provider::Provider(std::uintptr_t connection, std::unique_ptr<Started> started) : connection_(connection), started_(std::move(started)) {}
Provider::~Provider() { kal_close(kal_handle{kal::kind::conn, connection_}); }

std::uint64_t Provider::send(const gpu::Message& message, const std::uintptr_t* file) {
    auto        bytes = encode(message);
    kal_handle  handle{kal::kind::file, file ? *file : 0};
    const kal_message out{sizeof(kal_message), bytes.data(), bytes.size(), &handle, file ? 1u : 0u};
    kal_uintptr sent = 0;
    const std::lock_guard lock(sending_);
    if (lost_) return said_;
    if (const int r = kal_conn_send(kal_conn{connection_}, &out, &sent); r != kal_ok)
        lose(r == kal_err_closed ? "the graphics cards' provider has gone" : std::format("nothing can be said to the graphics cards' provider (openkal condition {})", r));
    return ++said_;
}

std::uint64_t Provider::say(std::span<const std::byte> commands) {
    return send(gpu::Commands{std::vector<std::byte>(commands.begin(), commands.end())});
}

std::optional<gpu::Message> Provider::receive() {
    std::array<std::byte, openhal::wire::kMaxMessage> bytes;
    kal_message in{sizeof(kal_message), bytes.data(), bytes.size(), nullptr, 0};
    if (kal_conn_recv(kal_conn{connection_}, &in) != kal_ok) return std::nullopt;
    auto message = gpu::decode(std::span(bytes).first(in.len));
    return message ? std::optional(*std::move(message)) : std::nullopt;
}

std::shared_ptr<Shared> Provider::share(std::uint64_t bytes, bool to_be_shown) {
    // Whoever shows it may have a larger unit than who draws it: none is larger than this.
    const auto unit = to_be_shown ? std::lcm(unit_, std::uint64_t{65536}) : unit_;
    bytes = (std::max<std::uint64_t>(bytes, 1) + unit - 1) / unit * unit;
    kal_file   file{};
    void*      region = nullptr;
    const auto how    = (kal::fs::open::anonymous | kal::fs::open::read | kal::fs::open::write).bits;
    if (lost_ || kal_fs_open(kal_dir{}, nullptr, 0, how, &file) != kal_ok) return nullptr;
    const bool mapped = kal_fs_truncate(file, bytes) == kal_ok
                        && kal_map_file(file, 0, bytes, (kal::map::write | kal::map::shared).bits, &region) == kal_ok;
    std::shared_ptr<Shared> made;
    if (mapped) {
        made.reset(new Shared());
        made->provider_ = weak_from_this();
        made->id_       = next_++;
        made->bytes_    = {static_cast<std::byte*>(region), static_cast<std::size_t>(bytes)};
        made->known_    = send(provider::Memory{made->id_, bytes}, &file.h);
        if (to_be_shown) made->file_ = std::exchange(file.h, 0);
    }
    if (file.h) kal_close(kal_handle{kal::kind::file, file.h});
    return made;
}

bool Provider::wait(std::uint64_t ring, std::uint32_t position, const std::function<bool()>& reached) {
    send(gpu::Tell{ring, position});
    std::unique_lock lock(mutex_);
    while (!reached()) {
        if (lost_) return false;
        if (receiving_) {
            changed_.wait(lock, [&, heard = heard_] { return heard_ != heard || !receiving_ || lost_; });
            continue;
        }
        receiving_ = true;
        lock.unlock();
        const auto message = receive();
        lock.lock();
        receiving_ = false;
        ++heard_;
        if (!message || !std::holds_alternative<gpu::Reached>(*message)) {
            const auto* ended = message ? std::get_if<provider::Ended>(&*message) : nullptr;
            gone(ended ? ended->reason : "the graphics cards' provider has gone");
        }
        changed_.notify_all();
    }
    return true;
}

void Provider::lose(std::string reason) {
    const std::lock_guard lock(mutex_);
    if (lost_) return;
    // It may have said why before it went; and where it is still there it is not to be waited for: it ends with the connection.
    kal_conn_shutdown(kal_conn{connection_}, static_cast<int>(kal::conn::shut::write));
    while (const auto last = receiving_ ? std::nullopt : receive())
        if (const auto* ended = std::get_if<provider::Ended>(&*last)) reason = ended->reason;
    gone(std::move(reason));
    changed_.notify_all();
}

void Provider::gone(std::string reason) {
    if (lost_.exchange(true)) return;
    reason_ = std::move(reason);
    if (std::getenv("MVULKAN_LOG")) std::println(std::cerr, "mvulkan: {}", reason_);
}

std::string Provider::reason() const {
    const std::lock_guard lock(mutex_);
    return reason_;
}

}  // namespace luban::mvulkan
