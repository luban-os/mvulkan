// luban.venus.coder: what is written is read back, and what is not a command is refused.
#include <vulkan/vulkan_core.h>

import std;
import mcpplibs.mtest;
import luban.venus.test.support;

using namespace mcpplibs::mtest;
namespace venus = luban::venus;
using venus::test::Filler, venus::test::Ids;

namespace {

using Bytes = std::vector<std::byte>;

// Calls `f` with each command there is, by its type.
template <class F, class... C>
void each_command(F f, venus::Types<C...>) { (f(std::type_identity<C>{}), ...); }

template <class C>
std::optional<C> made_up(venus::Arena& arena, std::mt19937_64& random) {
    Filler filler{arena, random};
    C      c {};
    if constexpr (requires { c.ret; }) filler.value(c.ret);
    C::each(filler, c);
    return filler.unsaid ? std::nullopt : std::optional{c};
}

template <class C>
Bytes command_of(const C& c) {
    Ids   ids;
    Bytes out;
    venus::Writer{out, ids}.command(c, venus::kWantsReply);
    return out;
}

template <class C>
Bytes reply_of(const C& c) {
    Ids   ids;
    Bytes out;
    venus::Writer<Ids, true>{out, ids}.reply(c);
    return out;
}

// Reads bytes as a command, and what was read, for it to be looked at while its arena is there.
template <class C>
bool read(std::span<const std::byte> bytes, venus::Arena& arena, C& into) {
    Ids                ids;
    venus::Reader<Ids> reader{bytes, arena, ids};
    if (reader.head().number != C::kNumber) return false;
    into = reader.template command<C>();
    return reader.good() && reader.left() == 0;
}

}  // namespace

UTest Coder__EveryCommandIsReadAsItWasWritten{"Coder.EveryCommandIsReadAsItWasWritten", clause{"VENUS-ROUND"}, [] {
    std::mt19937_64 random{11};
    int             commands = 0;
    each_command([&]<class C>(std::type_identity<C>) {
        for (int i = 0; i < 40; ++i) {
            venus::Arena arena, other;
            const auto   c = made_up<C>(arena, random);
            if (!c) continue;
            const auto bytes = command_of(*c);
            C          again {};
            expect(fatal(read(bytes, other, again))) << "command" << C::kNumber;
            expect(fatal(command_of(again) == bytes)) << "command" << C::kNumber;
        }
        ++commands;
    }, venus::command::All{});
    expect(ge(commands, 280));
}};

UTest Coder__AReplyIsReadIntoWhatWasGivenForIt{"Coder.AReplyIsReadIntoWhatWasGivenForIt", clause{"VENUS-ROUND"}, [] {
    std::mt19937_64 random{12};
    each_command([&]<class C>(std::type_identity<C>) {
        for (int i = 0; i < 40; ++i) {
            venus::Arena arena;
            auto         c = made_up<C>(arena, random);
            if (!c) continue;
            const auto          bytes = reply_of(*c);
            venus::Reply_reader reader{bytes};
            reader.reply(*c);
            expect(fatal(reader.good() && reader.left() == 0)) << "command" << C::kNumber;
            expect(fatal(reply_of(*c) == bytes)) << "command" << C::kNumber;
        }
    }, venus::command::All{});
}};

UTest Coder__OfWhatIsYetToBeGivenOnlyTheShapeGoes{"Coder.OfWhatIsYetToBeGivenOnlyTheShapeGoes", clause{"VENUS-SHAPE"}, [] {
    VkPhysicalDeviceVulkan12Properties more {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_PROPERTIES};
    VkPhysicalDeviceProperties2        all {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, &more};
    all.properties.vendorID = 0xabcd;
    const venus::command::vkGetPhysicalDeviceProperties2 asked {.physicalDevice = reinterpret_cast<VkPhysicalDevice>(7), .pProperties = &all};
    const auto bytes = command_of(asked);
    expect(lt(bytes.size(), 100uz));

    venus::Arena                            arena;
    venus::command::vkGetPhysicalDeviceProperties2 got;
    expect(fatal(read(bytes, arena, got)));
    expect(eq(got.pProperties->properties.vendorID, 0u));
    const auto* chained = static_cast<const VkPhysicalDeviceVulkan12Properties*>(got.pProperties->pNext);
    expect(fatal(chained != nullptr && chained->sType == more.sType && chained->pNext == nullptr));

    // The reply brings the rest, into the structs the caller has.
    got.pProperties->properties.vendorID = 0x10de;
    const_cast<VkPhysicalDeviceVulkan12Properties*>(chained)->maxTimelineSemaphoreValueDifference = 99;
    const auto                              answer = reply_of(got);
    venus::command::vkGetPhysicalDeviceProperties2 mine {asked};
    venus::Reply_reader                     reader{answer};
    reader.reply(mine);
    expect(reader.good());
    expect(eq(all.properties.vendorID, 0x10deu));
    expect(eq(more.maxTimelineSemaphoreValueDifference, 99u));
}};

UTest Coder__AStructNobodyKnowsIsPassedOver{"Coder.AStructNobodyKnowsIsPassedOver", clause{"VENUS-CHAIN"}, [] {
    VkExternalMemoryBufferCreateInfo known {VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_BUFFER_CREATE_INFO, nullptr, 5};
    VkBaseInStructure                unknown {static_cast<VkStructureType>(1999999000), reinterpret_cast<const VkBaseInStructure*>(&known)};
    VkBufferCreateInfo               info {VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, &unknown};
    VkBuffer                         buffer = reinterpret_cast<VkBuffer>(3);
    venus::Arena                     arena;
    venus::command::vkCreateBuffer   got;
    expect(fatal(read(command_of(venus::command::vkCreateBuffer{.pCreateInfo = &info, .pBuffer = &buffer}), arena, got)));
    const auto* next = static_cast<const VkExternalMemoryBufferCreateInfo*>(got.pCreateInfo->pNext);
    expect(fatal(next != nullptr));
    expect(next->sType == known.sType && next->handleTypes == 5u && next->pNext == nullptr);
}};

// What is sent is not trusted: whatever the bytes are, a reader ends, within them and within its arena.
UTest Coder__AChainOfEveryKindThereIs{"Coder.AChainOfEveryKindThereIs", clause{"VENUS-CHAIN"}, [] {
    // Every struct of features in one chain, as a program asks for all there is to know at once.
    luban::venus::Arena                     from, to;
    VkPhysicalDeviceFeatures2 all{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    int                       kinds = 0;
    [&]<class... S>(luban::venus::Types<S...>) {
        const auto link = [&]<class T>(luban::venus::Types<T>) {
            auto* one  = static_cast<T*>(from.take(sizeof(T)));
            one->sType = luban::venus::Listed<T>::type;
            one->pNext = std::exchange(all.pNext, one);
            ++kinds;
        };
        (link(luban::venus::Types<S>{}), ...);
    }(luban::venus::Listed<VkPhysicalDeviceFeatures2>::Chain{});
    expect(kinds > 64);
    Ids                                   ids;
    std::vector<std::byte>                bytes;
    luban::venus::command::vkGetPhysicalDeviceFeatures2 c{.physicalDevice = ids.find<VkPhysicalDevice>(1), .pFeatures = &all};
    luban::venus::Writer(bytes, ids).command(c);
    luban::venus::Reader in(bytes, to, ids);
    in.head();
    const auto read = in.command<luban::venus::command::vkGetPhysicalDeviceFeatures2>();
    expect(fatal(in.good() && in.left() == 0));
    int found = 0;
    for (auto* at = static_cast<const VkBaseInStructure*>(read.pFeatures->pNext); at; at = at->pNext) ++found;
    expect(eq(found, kinds));
}};

UTest Coder__RandomInputReachesNothingOutside{"Coder.RandomInputReachesNothingOutside", clause{"VENUS-UNTRUSTED"}, [] {
    std::mt19937_64 random{13};
    int             refused = 0, read_all = 0;
    each_command([&]<class C>(std::type_identity<C>) {
        for (int i = 0; i < 60; ++i) {
            venus::Arena arena, small{std::size_t{1} << 20};
            const auto   c = made_up<C>(arena, random);
            if (!c) continue;
            auto bytes = command_of(*c);
            // Bytes of its own memory, so that a tool that watches memory sees a read beyond them.
            for (auto n = 1 + random() % 4; n-- > 0 && bytes.size() > 8;) {
                const auto at = 8 + random() % (bytes.size() - 8);
                bytes[at] = static_cast<std::byte>(random() % 3 ? random() : 0xff);
            }
            if (random() % 3 == 0) bytes.resize(8 + random() % (bytes.size() - 7));
            const auto exact = std::make_unique<std::byte[]>(bytes.size());
            std::ranges::copy(bytes, exact.get());
            C got {};
            read(std::span<const std::byte>{exact.get(), bytes.size()}, small, got) ? ++read_all : ++refused;
        }
    }, venus::command::All{});
    expect(gt(refused, 1000));
    expect(gt(read_all, 100));
}};

UTest Coder__ACountBeyondWhatThereIsIsNotAsked{"Coder.ACountBeyondWhatThereIsIsNotAsked", clause{"VENUS-UNTRUSTED"}, [] {
    Bytes      bytes;
    const auto put = [&](auto v) { const auto b = std::as_bytes(std::span{&v, 1}); bytes.insert(bytes.end(), b.begin(), b.end()); };
    using C = venus::command::vkGetPipelineCacheData;
    put(C::kNumber); put(1u);                                      // the command, a reply wanted
    put(std::uint64_t{1}); put(std::uint64_t{2});                  // device, cache
    put(std::uint64_t{1}); put(std::uint64_t{1} << 40);            // room for a terabyte
    put(std::uint64_t{1} << 40);
    venus::Arena arena{std::size_t{1} << 20};
    C            got {};
    expect(!read(bytes, arena, got));
}};
