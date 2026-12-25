// Fills every command of luban.venus at random, as its list says, and holds the bytes it is written as against the
// reference's: compare.sh.
#include <vulkan/vulkan_core.h>
import std;
import luban.venus.test.support;

extern "C" std::size_t reference_command(int number, std::uint32_t flags, const void* of, std::uint8_t* at, std::size_t room);
extern "C" std::size_t reference_reply(int number, const void* of, std::uint8_t* at, std::size_t room);

namespace venus = luban::venus;
using venus::test::Filler, venus::test::Ids;

namespace {

struct Tally { std::uint64_t compared { 0 }, bytes { 0 }, wrong { 0 }; };

bool same(std::string_view what, std::int32_t number, std::span<const std::byte> ours, std::span<const std::uint8_t> theirs, Tally& tally) {
    ++tally.compared;
    tally.bytes += ours.size();
    const auto other = std::as_bytes(theirs);
    if (std::ranges::equal(ours, other)) return true;
    if (tally.wrong++ < 12) {
        const auto at = std::ranges::mismatch(ours, other).in1 - ours.begin();
        std::println("{} of command {}: ours {} bytes, the reference's {}; they part at {}", what, number, ours.size(), other.size(), at);
    }
    return false;
}

// What the reference writes, one after another: of all commands together, for there are hundreds.
std::vector<std::uint8_t> theirs(64u << 20);

template <class C>
void compare(std::mt19937_64& random, int times, Tally& tally) {
    venus::Arena arena, read;
    Ids          ids;
    for (int i = 0; i < times; ++i) {
        arena.clear();
        read.clear();
        Filler filler{arena, random};
        C      c {};
        if constexpr (requires { c.ret; }) filler.value(c.ret);
        C::each(filler, c);
        if (filler.unsaid) continue;

        std::vector<std::byte> bytes;
        venus::Writer          writer{bytes, ids};
        const auto             flags = static_cast<std::uint32_t>(random() % 2);
        writer.command(c, flags);
        const auto n = reference_command(C::kNumber, flags, &c, theirs.data(), theirs.size());
        if (n == std::size_t(-1)) return;
        if (!same("the bytes", C::kNumber, bytes, {theirs.data(), n}, tally)) continue;

        // What was read is written again as it was.
        venus::Reader<Ids> reader{bytes, read, ids};
        (void)reader.head();
        const auto again = reader.template command<C>();
        if (!reader.good() || reader.left() != 0) { ++tally.wrong; std::println("command {} is not read back", C::kNumber); continue; }

        std::vector<std::byte>   answer;
        venus::Writer<Ids, true> replier{answer, ids};
        replier.reply(c);
        const auto m = reference_reply(C::kNumber, &c, theirs.data(), theirs.size());
        if (m == std::size_t(-1)) continue;
        if (!same("the reply", C::kNumber, answer, {theirs.data(), m}, tally)) continue;

        // The reply is read into what was given for it, and what was given says the same then.
        venus::Reply_reader back{answer};
        back.reply(c);
        std::vector<std::byte>   twice;
        venus::Writer<Ids, true> once_more{twice, ids};
        once_more.reply(c);
        if (!back.good() || back.left() != 0 || twice != answer) { ++tally.wrong; std::println("the reply of command {} is not read back", C::kNumber); }
    }
}

template <class... C>
void all(venus::Types<C...>, std::uint64_t seed, int times, Tally& tally) {
    std::mt19937_64 random{seed};
    (compare<C>(random, times, tally), ...);
}

}  // namespace

int main(int argc, char** argv) {
    const int  times = argc > 1 ? std::atoi(argv[1]) : 200;
    const auto seed  = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 1;
    Tally tally;
    all(venus::command::All{}, seed, times, tally);
    std::println("{} compared, {:.1f} MB, {} not the same", tally.compared, static_cast<double>(tally.bytes) / 1e6, tally.wrong);
    return tally.wrong != 0;
}
