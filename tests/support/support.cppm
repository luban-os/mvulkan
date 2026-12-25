// luban.venus.test.support: commands made up at random, as their lists say.
module;
#include <vulkan/vulkan_core.h>
export module luban.venus.test.support;

import std;
export import luban.venus;

export namespace luban::venus::test {

// An object's number is its handle's value.
struct Ids {
    template <class T> std::uint64_t number_of(T h) { return reinterpret_cast<std::uint64_t>(h); }
    template <class T> T find(std::uint64_t n) { return reinterpret_cast<T>(n); }
    template <class T> T fresh(std::uint64_t n) { return reinterpret_cast<T>(n); }
};

// A coder that makes up what a list asks for. All of it, also what a command has yet to be given: the reply needs it.
class Filler {
public:
    Filler(Arena& arena, std::mt19937_64& random) : arena_(arena), random_(random) {}

    template <class F> void in(F part) { part(); }
    template <class F> void out(F part) { part(); }
    template <class F> void both(F part) { few_ = true; part(); few_ = false; }

    template <class... T> void operator()(T&... each) { (value(each), ...); }
    template <class... T> void length(T&... each) { ((each = static_cast<T>(below(5))), ...); }

    template <class T> void value(T& v) {
        if constexpr (Struct<T>) {
            if constexpr (Typed<T>) { v.sType = Listed<T>::type; v.pNext = static_cast<decltype(v.pNext)>(chain<T>(0)); }
            Listed<T>::each(*this, v);
        }
        else if constexpr (Handle<T>) v = reinterpret_cast<T>(below(6) ? random_() : 0);
        else if constexpr (Union<T>) chosen(v, Cases<T>::usual);
        else if constexpr (std::is_floating_point_v<T>) v = static_cast<T>(below(1000)) / 8;
        else v = static_cast<T>(few_ ? below(5) : below(3) ? below(4) : random_());
    }
    template <class U, class Tag> void chosen(U& v, Tag which) { Cases<U>::at(*this, v, static_cast<std::uint32_t>(which)); }
    void bad() { unsaid = true; }    // a number of no member of a union: nothing to compare

    template <class T> void one(T*& p) { p = make<T>(1); }
    template <class T> void maybe_one(T*& p) { p = below(4) ? make<T>(1) : nullptr; }
    template <class T> void many(T*& p, std::uint64_t n) { p = n ? make<T>(n) : nullptr; }
    template <class T> void maybe_many(T*& p, std::uint64_t n) { p = below(4) && n ? make<T>(n) : nullptr; }
    template <class T> void maybe_many(T*& p, std::uint64_t n, bool meant) { if (meant) many(p, n); else maybe_many(p, n); }
    template <class T, std::size_t N> void fixed(T (&a)[N]) { for (auto& e : a) value(e); }
    template <class V> void bytes(V*& p, std::uint64_t n) { std::uint8_t* at = nullptr; many(at, n); p = at; }
    template <class V> void maybe_bytes(V*& p, std::uint64_t n) { std::uint8_t* at = nullptr; maybe_many(at, n); p = at; }
    void text(const char*& p) {
        const auto n  = below(9);
        auto*      at = static_cast<char*>(arena_.take(n + 1));
        for (std::uint64_t i = 0; i < n; ++i) at[i] = static_cast<char>('a' + below(26));
        p = at;
    }
    void maybe_text(const char*& p) { if (below(4)) text(p); else p = nullptr; }
    void texts(const char* const*& p, std::uint64_t n) {
        auto* at = static_cast<const char**>(arena_.take(n * sizeof(char*)));
        for (std::uint64_t i = 0; i < n; ++i) text(at[i]);
        p = n ? at : nullptr;
    }
    template <class V> void never(V*& p) { p = nullptr; }

    bool unsaid { false };

private:
    std::uint64_t below(std::uint64_t n) { return random_() % n; }

    template <class T> std::remove_const_t<T>* make(std::uint64_t n) {
        using M = std::remove_const_t<T>;
        auto* const at = static_cast<M*>(arena_.take(n * sizeof(M)));
        for (std::uint64_t i = 0; i < n; ++i) value(at[i]);
        return at;
    }

    // Some of those that may follow, each at most once.
    template <class Base> void* chain(int depth) {
        if (depth == 3 || below(3) == 0) return nullptr;
        return pick<Base>(depth, typename Listed<Base>::Chain{});
    }
    template <class Base, class... S> void* pick(int depth, Types<S...>) {
        if constexpr (sizeof...(S) == 0) return nullptr;
        else {
            void*         made  = nullptr;
            const auto    which = below(sizeof...(S));
            std::uint64_t at    = 0;
            ((at++ == which ? void(made = follow<Base, S>(depth)) : void()), ...);
            return made;
        }
    }
    template <class Base, class S> void* follow(int depth) {
        auto* const v = static_cast<S*>(arena_.take(sizeof(S)));
        v->sType = Listed<S>::type;
        v->pNext = static_cast<decltype(v->pNext)>(chain<Base>(depth + 1));
        for (auto* at = static_cast<const VkBaseInStructure*>(static_cast<const void*>(v->pNext)); at; at = at->pNext)
            if (at->sType == v->sType) { v->pNext = nullptr; break; }
        Listed<S>::each(*this, *v);
        return v;
    }

    Arena&    arena_;
    std::mt19937_64& random_;
    bool             few_ { false };
};

}  // namespace luban::venus::test
