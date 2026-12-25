// luban.venus.coder: Vulkan's commands and structs as bytes, in the format of Mesa's Venus
// (VK_EXT_command_serialization, version 1): little-endian, in units of four bytes.
//
// The members of each struct are listed once (`Listed`, made from Khronos' registry), and each way through them is a class
// here: a command written and read, its reply written and read. A command goes to whoever carries it out with what its
// caller gave; of what the caller is to be given only the shape goes (`partial`): the types in a chain, how many there is
// room for, and the numbers of objects, which the caller's side chooses. The reply has the values.
//
// What is read is not trusted. A reader that meets something else than a list says is no longer `good`: it gives zeros from
// then on, and never goes beyond its bytes or its arena.
module;
#include <vulkan/vulkan_core.h>
export module luban.venus.coder;

import std;

export namespace luban::venus {

// The members of a struct in the order of the wire, `each(coder, struct)`; its `type`, where it has one, and the `Chain` of
// those that may follow it.
template <class S> struct Listed;
// A union: which member is meant where nothing says so (`usual`), and each by its number (`at`).
template <class U> struct Cases;
// A handle: the kind of object it names (`type`).
template <class H> struct Object;
template <class... T> struct Types { static constexpr int kCount = sizeof...(T); };

template <class T> concept Handle = requires { Object<std::remove_const_t<T>>::type; };
template <class T> concept Struct = requires { typename Listed<std::remove_const_t<T>>::Chain; };
template <class T> concept Typed  = Struct<T> && requires { Listed<std::remove_const_t<T>>::type; };
template <class T> concept Union  = requires { Cases<std::remove_const_t<T>>::usual; };
template <class T> concept Scalar = std::is_arithmetic_v<T> || std::is_enum_v<T>;

// To what a function of Vulkan is given: to nothing, to an instance or a card, or to a device and what a device has.
enum class Level { none, instance, device };
template <class F> inline constexpr Level kLevel = Level::none;
template <class R, class First, class... Rest>
inline constexpr Level kLevel<R(VKAPI_PTR*)(First, Rest...)> =
    std::is_same_v<First, VkInstance> || std::is_same_v<First, VkPhysicalDevice> ? Level::instance
    : std::is_same_v<First, VkDevice> || std::is_same_v<First, VkQueue> || std::is_same_v<First, VkCommandBuffer> ? Level::device : Level::none;

inline constexpr std::uint32_t kWantsReply = 1;    // a command's flag: whoever carries it out writes a reply

// Memory for what a command points to, given back all at once, and never more than its limit.
class Arena {
public:
    explicit Arena(std::size_t limit = 256u << 20) : limit_(limit) {}

    // Zeroed, and aligned for any type; nothing beyond the limit.
    void* take(std::size_t bytes) {
        if (bytes > limit_ - used_) return nullptr;
        const auto units = std::max<std::size_t>(1, (bytes + sizeof(Unit) - 1) / sizeof(Unit));
        used_ += std::min(units * sizeof(Unit), limit_ - used_);
        if (units > block_.size() - at_) {
            if (!block_.empty()) full_.push_back(std::move(block_));
            block_ = std::vector<Unit>(std::max(units, kBlock));
            at_    = 0;
        }
        auto* const given = block_.data() + at_;
        at_ += units;
        std::fill_n(given, units, Unit{});
        return given;
    }
    void clear() { full_.clear(); at_ = used_ = 0; }

private:
    struct alignas(16) Unit { std::byte of[16]; };
    static constexpr std::size_t   kBlock = 4096;    // units
    std::vector<std::vector<Unit>> full_;
    std::vector<Unit>              block_;
    std::size_t                    at_ { 0 }, used_ { 0 }, limit_;
};

// What each coder has: which of a command's parts it goes through, and whether only the shape of one.
template <class Self, bool Reply>
class Coder {
public:
    // Of a command: what its caller gave, what the caller is given, and what is both.
    template <class F> void in(F part) { if constexpr (!Reply) part(); }
    template <class F> void out(F part) {
        partial_ = !Reply;
        part();
        partial_ = false;
    }
    template <class F> void both(F part) { part(); }

    // Members that lie in the struct itself.
    template <class... T> void operator()(T&... each) { (self().value(each), ...); }
    // How many of something there are, which is known also where that is yet to be given.
    template <class... T> void length(T&... each) {
        const bool before = std::exchange(partial_, false);
        (self().value(each), ...);
        partial_ = before;
    }

protected:
    Self& self() { return static_cast<Self&>(*this); }
    // Whether anything of a T goes: of what is yet to be given, the shape of a struct and the number of an object.
    template <class T> bool goes() const { return !partial_ || Struct<T> || Handle<T>; }

    bool partial_ { false };
};

// Writes a command, or with `Reply` what it answers. `ids` gives the number of an object by its handle, and may say what a
// value of an enumeration means on the other side (`meant`).
template <class Ids, bool Reply = false>
class Writer : public Coder<Writer<Ids, Reply>, Reply> {
public:
    Writer(std::vector<std::byte>& out, Ids& ids) : out_(out), ids_(ids) {}

    template <class C> void command(const C& c, std::uint32_t flags = 0) {
        number(C::kNumber);
        number(flags);
        C::each(*this, c);
    }
    template <class C> void reply(const C& c) {
        number(C::kNumber);
        if constexpr (requires { c.ret; }) value(c.ret);
        C::each(*this, c);
    }

    template <class T> void value(const T& v) {
        if constexpr (Struct<T>) {
            if constexpr (Typed<T>) {
                number(static_cast<std::int32_t>(Listed<T>::type));
                chain<T>(v.pNext);
            }
            Listed<T>::each(*this, v);
        }
        else if (!this->template goes<T>()) return;
        else if constexpr (Handle<T>) number(v ? ids_.number_of(v) : std::uint64_t{0});
        else if constexpr (Union<T>) chosen(v, Cases<T>::usual);
        else if constexpr (requires { ids_.meant(v); }) number(ids_.meant(v));
        else number(v);
    }
    template <class U, class Tag> void chosen(const U& v, Tag which) {
        if (this->partial_) return;
        number(static_cast<std::uint32_t>(which));
        Cases<U>::at(*this, v, static_cast<std::uint32_t>(which));
    }

    template <class T> void one(const T* p) {
        number(std::uint64_t{p != nullptr});
        if (p && this->template goes<T>()) value(*p);
    }
    template <class T> void maybe_one(const T* p) { one(p); }
    template <class T> void many(const T* p, std::uint64_t n) {
        number(p ? n : 0);
        if (p && this->template goes<T>()) items(p, n);
    }
    template <class T> void maybe_many(const T* p, std::uint64_t n, bool meant = true) { many(meant ? p : nullptr, n); }
    template <class T, std::size_t N> void fixed(const T (&a)[N]) {
        if (!this->template goes<T>()) return;
        number(std::uint64_t{N});
        items(a, N);
    }
    void bytes(const void* p, std::uint64_t n) { many(static_cast<const std::byte*>(p), n); }
    void maybe_bytes(const void* p, std::uint64_t n) { bytes(p, n); }
    void text(const char* p) { many(p, p ? std::strlen(p) + 1 : 0); }
    void maybe_text(const char* p) { text(p); }
    void texts(const char* const* p, std::uint64_t n) {
        number(p ? n : 0);
        for (std::uint64_t i = 0; p && i < n; ++i) text(p[i]);
    }
    void never(const void*) { number(std::uint64_t{0}); }    // what has no meaning on the other side

private:
    template <class T> void items(const T* p, std::uint64_t n) {
        if constexpr (Scalar<T> || std::is_same_v<T, std::byte>) {
            const auto from = std::as_bytes(std::span{p, static_cast<std::size_t>(n)});
            out_.insert(out_.end(), from.begin(), from.end());
            out_.resize((out_.size() + 3) & ~std::size_t{3});
        }
        else for (std::uint64_t i = 0; i < n; ++i) value(p[i]);
    }
    template <class T> void number(T v) {
        // One smaller than a unit takes a whole one, and it is zero beyond it.
        const auto at = out_.size();
        out_.resize(at + (sizeof v < 4 ? 4 : sizeof v));
        std::memcpy(out_.data() + at, &v, sizeof v);
    }

    // Those that may follow a `Base`; another is of no meaning to the other side, and passed over as Vulkan asks.
    template <class Base> void chain(const void* next) {
        for (auto* at = static_cast<const VkBaseInStructure*>(next); at; at = at->pNext)
            if (link<Base>(at, typename Listed<Base>::Chain{})) return;
        number(std::uint64_t{0});
    }
    template <class Base, class... S> bool link(const VkBaseInStructure* at, Types<S...>) {
        return ((at->sType == Listed<S>::type && (follow<Base>(*reinterpret_cast<const S*>(at)), true)) || ...);
    }
    template <class Base, class S> void follow(const S& v) {
        number(std::uint64_t{1});
        number(static_cast<std::int32_t>(Listed<S>::type));
        chain<Base>(v.pNext);
        Listed<S>::each(*this, v);
    }

    std::vector<std::byte>& out_;
    Ids&                    ids_;
};

// The bytes a reader reads, in order.
class Input {
public:
    explicit Input(std::span<const std::byte> in) : in_(in) {}

    bool        good() const { return good_; }
    std::size_t left() const { return in_.size(); }
    void        bad() { good_ = false; in_ = {}; }

protected:
    template <class T> T number() {
        T v {};
        const auto unit = std::max<std::size_t>(4, sizeof v);
        if (in_.size() < unit) { bad(); return v; }
        std::memcpy(&v, in_.data(), sizeof v);
        in_ = in_.subspan(unit);
        return v;
    }
    // So many bytes, and the rest of their last unit.
    std::span<const std::byte> packed(std::uint64_t bytes) {
        if (bytes > in_.size() || ((bytes + 3) & ~std::uint64_t{3}) > in_.size()) { bad(); return {}; }
        const auto of = in_.first(static_cast<std::size_t>(bytes));
        in_ = in_.subspan((of.size() + 3) & ~std::size_t{3});
        return of;
    }

private:
    std::span<const std::byte> in_;
    bool                       good_ { true };
};

// Reads a command as whoever carries it out: what it points to is in the arena. `objects` gives the handle an object's number
// is of, by its type (`find`), or for one that is yet to be made its number in the place of the handle (`fresh`).
template <class Objects>
class Reader : public Input, public Coder<Reader<Objects>, false> {
public:
    Reader(std::span<const std::byte> in, Arena& arena, Objects& objects) : Input(in), arena_(arena), objects_(objects) {}

    struct Head { std::int32_t number; std::uint32_t flags; };
    Head head() { const auto n = number<std::int32_t>(); return {n, number<std::uint32_t>()}; }
    // After its head.
    template <class C> C command() {
        C c {};
        C::each(*this, c);
        return c;
    }

    template <class T> void value(T& v) {
        if constexpr (Struct<T>) {
            if constexpr (Typed<T>) {
                v.sType = Listed<T>::type;
                if (number<std::int32_t>() != static_cast<std::int32_t>(v.sType)) bad();
                v.pNext = chain<T>(0);
            }
            Listed<T>::each(*this, v);
        }
        else if (!this->template goes<T>()) return;
        else if constexpr (Handle<T>) {
            const auto n = number<std::uint64_t>();
            if (this->partial_) v = objects_.template fresh<T>(n);
            else if (n && !(v = objects_.template find<T>(n))) bad();
        }
        else if constexpr (Union<T>) chosen(v, Cases<T>::usual);
        else v = number<T>();
    }
    template <class U, class Tag> void chosen(U& v, Tag) {
        if (!this->partial_) Cases<U>::at(*this, v, number<std::uint32_t>());
    }

    template <class T> void one(T*& p) {
        maybe_one(p);
        if (!p) bad();
    }
    template <class T> void maybe_one(T*& p) {
        p = nullptr;
        if (number<std::uint64_t>() == 0) return;
        auto* const made = make<T>(1);
        if (made && this->template goes<T>()) value(*made);
        p = made;
    }
    template <class T> void many(T*& p, std::uint64_t n) {
        maybe_many(p, n);
        if (!p && n) bad();
    }
    template <class T> void maybe_many(T*& p, std::uint64_t n, bool = true) {
        p = nullptr;
        const auto size = number<std::uint64_t>();
        if (size == 0) return;
        // Of what is written no element takes less than a byte, so more than there are bytes is not a count.
        if (size != n || (!this->partial_ && size > left())) return bad();
        auto* const made = make<T>(size);
        if (made && this->template goes<T>()) items(made, size);
        p = made;
    }
    template <class T, std::size_t N> void fixed(T (&a)[N]) {
        if (!this->template goes<T>()) return;
        if (number<std::uint64_t>() != N) return bad();
        items(a, N);
    }
    template <class V> void bytes(V*& p, std::uint64_t n) {
        maybe_bytes(p, n);
        if (!p && n) bad();
    }
    template <class V> void maybe_bytes(V*& p, std::uint64_t n) {
        std::byte* at = nullptr;
        maybe_many(at, n);
        p = at;
    }
    void text(const char*& p) {
        maybe_text(p);
        if (!p) bad();
    }
    void maybe_text(const char*& p) {
        p = nullptr;
        const auto size = number<std::uint64_t>();
        if (size == 0) return;
        const auto of   = packed(size);
        auto*      made = of.empty() ? nullptr : make<char>(size);
        if (!made) return;
        std::memcpy(made, of.data(), of.size());
        if (made[size - 1] != '\0') return bad();
        p = made;
    }
    void texts(const char* const*& p, std::uint64_t n) {
        p = nullptr;
        const auto size = number<std::uint64_t>();
        if (size != n || size > left()) return bad();
        if (size == 0) return;
        auto* const made = make<const char*>(size);
        for (std::uint64_t i = 0; made && i < size; ++i) text(made[i]);
        p = made;
    }
    template <class V> void never(V*& p) {
        p = nullptr;
        if (number<std::uint64_t>() != 0) bad();
    }

private:
    template <class T> std::remove_const_t<T>* make(std::uint64_t n) {
        using M = std::remove_const_t<T>;
        void* const at = n > std::numeric_limits<std::uint32_t>::max() || !good() ? nullptr : arena_.take(static_cast<std::size_t>(n) * sizeof(M));
        if (!at) bad();
        return static_cast<M*>(at);
    }
    template <class T> void items(T* p, std::uint64_t n) {
        if constexpr (Scalar<T> || std::is_same_v<T, std::byte>) {
            const auto of = packed(n * sizeof(T));
            if (!of.empty()) std::memcpy(p, of.data(), of.size());
        }
        else for (std::uint64_t i = 0; i < n && good(); ++i) value(p[i]);
    }

    template <class Base> void* chain(int depth) {
        if (number<std::uint64_t>() == 0) return nullptr;
        const auto type = number<std::int32_t>();
        void*      made = nullptr;
        // Each kind of struct is in a chain once at most.
        if (depth == Listed<Base>::Chain::kCount || !link<Base>(type, depth, made, typename Listed<Base>::Chain{})) bad();
        return made;
    }
    template <class Base, class... S> bool link(std::int32_t type, int depth, void*& made, Types<S...>) {
        return ((type == static_cast<std::int32_t>(Listed<S>::type) && (made = follow<Base, S>(depth), true)) || ...);
    }
    template <class Base, class S> S* follow(int depth) {
        auto* const v = make<S>(1);
        if (!v) return nullptr;
        v->sType = Listed<S>::type;
        v->pNext = static_cast<decltype(v->pNext)>(chain<Base>(depth + 1));
        Listed<S>::each(*this, *v);
        return v;
    }

    Arena&   arena_;
    Objects& objects_;
};

// Reads a reply into what the caller of the command gave for it: nothing is made. A handle, which the caller chose, stays as
// it is, or is none where none was made.
class Reply_reader : public Input, public Coder<Reply_reader, true> {
public:
    using Input::Input;

    template <class C> void reply(C& c) {
        if (number<std::int32_t>() != C::kNumber) return bad();
        if constexpr (requires { c.ret; }) value(c.ret);
        C::each(*this, c);
    }

    template <class T> void value(T& v) {
        if constexpr (Struct<T>) {
            if constexpr (Typed<T>) {
                if (number<std::int32_t>() != static_cast<std::int32_t>(Listed<T>::type)) return bad();
                chain<T>(const_cast<void*>(static_cast<const void*>(v.pNext)));
            }
            Listed<T>::each(*this, v);
        }
        else if constexpr (Handle<T>) {
            if (number<std::uint64_t>() == 0) v = {};
        }
        else if constexpr (Union<T>) chosen(v, Cases<T>::usual);
        else v = number<T>();
    }
    template <class U, class Tag> void chosen(U& v, Tag) { Cases<U>::at(*this, v, number<std::uint32_t>()); }

    template <class T> void one(T* p) { many(p, number<std::uint64_t>(), 1); }
    template <class T> void maybe_one(T* p) { one(p); }
    template <class T> void many(T* p, std::uint64_t n) { many(p, number<std::uint64_t>(), n); }
    template <class T> void maybe_many(T* p, std::uint64_t n, bool = true) { many(p, n); }
    template <class T, std::size_t N> void fixed(T (&a)[N]) { many(a, number<std::uint64_t>(), N); }
    void bytes(void* p, std::uint64_t n) { many(static_cast<std::byte*>(p), n); }
    void maybe_bytes(void* p, std::uint64_t n) { bytes(p, n); }
    // None of these is ever answered with, and nothing that is const.
    void bytes(const void*, std::uint64_t) { bad(); }
    void maybe_bytes(const void*, std::uint64_t) { bad(); }
    void text(const char*) { bad(); }
    void maybe_text(const char*) { bad(); }
    void texts(const char* const*, std::uint64_t) { bad(); }
    void never(const void*) { if (number<std::uint64_t>() != 0) bad(); }

private:
    template <class T> void many(T* p, std::uint64_t size, std::uint64_t n) {
        if (size == 0) return;
        if (size != n || !p || size > left()) return bad();
        if constexpr (std::is_const_v<T>) bad();
        else if constexpr (Scalar<T> || std::is_same_v<T, std::byte>) {
            const auto of = packed(size * sizeof(T));
            if (!of.empty()) std::memcpy(p, of.data(), of.size());
        }
        else for (std::uint64_t i = 0; i < size && good(); ++i) value(p[i]);
    }

    template <class Base> void chain(void* mine) {
        if (number<std::uint64_t>() == 0) return;
        const auto type = number<std::int32_t>();
        auto*      at   = static_cast<VkBaseOutStructure*>(mine);
        while (at && static_cast<std::int32_t>(at->sType) != type) at = at->pNext;
        if (!at || !link<Base>(at, typename Listed<Base>::Chain{})) bad();
    }
    template <class Base, class... S> bool link(VkBaseOutStructure* at, Types<S...>) {
        return ((at->sType == Listed<S>::type && (follow<Base>(*reinterpret_cast<S*>(at)), true)) || ...);
    }
    template <class Base, class S> void follow(S& v) {
        chain<Base>(const_cast<void*>(static_cast<const void*>(v.pNext)));
        Listed<S>::each(*this, v);
    }
};

// Goes through a command for the handles that lie in it, by themselves or in a list: with `Given` those of what it makes,
// otherwise those of what it is given. `visit` is called with each in its place.
template <bool Given, class Visit>
class Handles {
public:
    explicit Handles(Visit visit) : visit_(visit) {}
    template <class F> void in(F part) { if constexpr (!Given) part(); }
    template <class F> void out(F part) { if constexpr (Given) part(); }
    template <class F> void both(F) {}
    template <class... T> void operator()(T&... each) { (one(&each), ...); }
    void length(auto&...) {}
    template <class T> void one(T* p) { many(p, 1); }
    void maybe_one(auto* p) { one(p); }
    template <class T> void many(T* p, std::uint64_t n) {
        if constexpr (Handle<T>)
            for (std::uint64_t i = 0; p && i < n; ++i) visit_(p[i]);
    }
    void maybe_many(auto* p, std::uint64_t n, bool = true) { many(p, n); }
    void fixed(auto&) {}
    void bytes(const void*, std::uint64_t) {}
    void maybe_bytes(const void*, std::uint64_t) {}
    void text(const char*) {}
    void maybe_text(const char*) {}
    void texts(const char* const*, std::uint64_t) {}
    void never(const void*) {}
    void chosen(auto&, auto) {}

private:
    Visit visit_;
};

}  // namespace luban::venus
