// The driver beside its pictures: which functions there are, several threads, commands larger than a ring, and a provider that
// goes away or never was one.
#include <vulkan/vulkan_core.h>
import std;
import luban.mvulkan;
import luban.mvulkan.test.scenes;
import luban.venus;
import mcpplibs.mtest;
import openhal.gpu;
import openkal.conn;
import openkal.fs;
import openkal.types;

using namespace mcpplibs::mtest;
namespace mvulkan = luban::mvulkan;
namespace scenes  = luban::mvulkan::test;
namespace gpu     = openhal::gpu;
namespace provider = openhal::provider;

namespace {

constexpr auto kGet = &mvulkan::get_instance_proc_addr;

// A card of the provider OPENHAL_GPU names; without one the case is skipped.
struct Card : scenes::Card {
    explicit Card(std::uint32_t version = VK_API_VERSION_1_3) : scenes::Card(kGet, version) {
        if (!std::getenv("OPENHAL_GPU") && !instance) skip("OPENHAL_GPU names no provider: " + mvulkan::trouble());
        expect(fatal(error.empty())) << error << mvulkan::trouble();
    }
};

// The other end of a connection, where a test says what a provider says.
struct Pretended {
    kal_conn mine{}, theirs{};
    Pretended() { expect(fatal(kal_conn_pair(kal::conn::messages_with_handles.bits, &mine, &theirs) == kal_ok)); }

    void say(const gpu::Message& message) const { say(mine, message); }
    static void say(kal_conn to, const gpu::Message& message) {
        auto              bytes = gpu::encode(message);
        const kal_message out{sizeof(kal_message), bytes.data(), bytes.size(), nullptr, 0};
        kal_uintptr       sent = 0;
        kal_conn_send(to, &out, &sent);
    }
    // The first words of a provider that takes these commands.
    void greet(const gpu::Takes& takes) const { greet(mine, takes); }
    static void greet(kal_conn to, const gpu::Takes& takes) {
        say(to, provider::Hello{.interfaces = {std::string(gpu::kInterface)}});
        say(to, takes);
    }
    // Reads until something is asked to be told, and closes what came beside it.
    bool until_asked() const { return until_asked(mine); }
    static bool until_asked(kal_conn from) {
        std::array<std::byte, openhal::wire::kMaxMessage> bytes;
        std::array<kal_handle, 4>               handles;
        for (;;) {
            kal_message in{sizeof(kal_message), bytes.data(), bytes.size(), handles.data(), handles.size()};
            if (kal_conn_recv(from, &in) != kal_ok) return false;
            for (const auto& h : std::span(handles).first(in.count)) kal_close(h);
            const auto message = gpu::decode(std::span(bytes).first(in.len));
            if (message && std::holds_alternative<gpu::Tell>(*message)) return true;
        }
    }
};

VkResult an_instance() {
    const auto                 create = reinterpret_cast<PFN_vkCreateInstance>(kGet(nullptr, "vkCreateInstance"));
    const VkInstanceCreateInfo info{.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    VkInstance                 made{};
    return create(&info, nullptr, &made);
}

}  // namespace

UTest Driver__AFunctionIsThereByItsVersionOrItsExtension{"Driver.AFunctionIsThereByItsVersionOrItsExtension", tag{"gpu"}, clause{"DRIVER-FUNCTIONS"}, [] {
    expect(kGet(nullptr, "vkCreateInstance") && kGet(nullptr, "vkEnumerateInstanceVersion") && kGet(nullptr, "vkGetInstanceProcAddr"));
    expect(!kGet(nullptr, "vkDestroyInstance") && !kGet(nullptr, "vkCmdDraw") && !kGet(nullptr, "vkNoSuchFunction"));
    Card       card(VK_API_VERSION_1_1);
    const auto of = reinterpret_cast<PFN_vkGetDeviceProcAddr>(kGet(card.instance, "vkGetDeviceProcAddr"));
    expect(fatal(of != nullptr));
    expect(kGet(card.instance, "vkCmdDraw") && of(card.device, "vkCmdDraw") && of(card.device, "vkMapMemory") && of(card.device, "vkGetBufferMemoryRequirements2"));
    // Of a later version than the program asked for, of an extension it did not enable, and not of a device at all.
    expect(!of(card.device, "vkCmdBeginRendering") && !of(card.device, "vkCmdBeginRenderingKHR"));
    expect(!of(card.device, "vkGetPhysicalDeviceProperties") && !of(card.device, "vkCreateInstance") && !of(card.device, "vkNoSuchFunction"));
    // Every command there is has a function, or is known to have none.
    constexpr std::array<std::string_view, 8> kNone{"vkCopyMemoryToImage", "vkCopyImageToMemory", "vkCopyMemoryToImageEXT", "vkCopyImageToMemoryEXT"};
    for (const auto& n : luban::venus::kNames)
        expect((kGet(card.instance, n.name) != nullptr) == !std::ranges::contains(kNone, n.name)) << n.name;
}};

UTest Driver__WhatIsNotThereIsNotPromised{"Driver.WhatIsNotThereIsNotPromised", tag{"gpu"}, clause{"DRIVER-FUNCTIONS"}, [] {
    const auto  create  = reinterpret_cast<PFN_vkCreateInstance>(kGet(nullptr, "vkCreateInstance"));
    const char* unknown = "VK_EXT_no_such_extension";
    const char* layer   = "VK_LAYER_no_such_layer";
    VkInstance  made{};
    const VkInstanceCreateInfo extended{.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .enabledExtensionCount = 1, .ppEnabledExtensionNames = &unknown};
    const VkInstanceCreateInfo layered{.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .enabledLayerCount = 1, .ppEnabledLayerNames = &layer};
    expect(eq(int{create(&extended, nullptr, &made)}, int{VK_ERROR_EXTENSION_NOT_PRESENT}) and eq(int{create(&layered, nullptr, &made)}, int{VK_ERROR_LAYER_NOT_PRESENT}));

    Card          card;
    std::uint32_t count = 0;
    card.vk.vkEnumerateDeviceExtensionProperties(card.card, nullptr, &count, nullptr);
    std::vector<VkExtensionProperties> all(count);
    card.vk.vkEnumerateDeviceExtensionProperties(card.card, nullptr, &count, all.data());
    // Neither what only a program beside its driver can do, nor what is handed to somebody outside of Vulkan.
    for (const auto& e : all)
        for (const std::string_view none : {"VK_EXT_external_memory_host", "VK_KHR_external_memory_fd", "VK_EXT_host_image_copy", "VK_EXT_debug_utils"})
            expect(none != e.extensionName) << none;
}};

UTest Driver__ThreadsRecordAndWaitBesideEachOther{"Driver.ThreadsRecordAndWaitBesideEachOther", tag{"gpu"}, clause{"DRIVER-WAITING"}, [] {
    Card                     card;
    const auto&              vk = card.vk;
    constexpr std::uint32_t  kThreads = 6, kRounds = 20;
    std::mutex               queue;
    std::vector<std::string> wrong(kThreads);
    {
        std::vector<std::jthread> threads;
        for (std::uint32_t t = 0; t < kThreads; ++t)
            threads.emplace_back([&, t] {
                std::mutex own;
                const auto well = [&](VkResult r, const char* what) {
                    if (r != VK_SUCCESS && wrong[t].empty()) wrong[t] = std::format("{} answers {}", what, static_cast<int>(r));
                    return wrong[t].empty();
                };
                const VkBufferCreateInfo size{.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = 4096, .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT};
                VkBuffer                 buffer{};
                if (!well(vk.vkCreateBuffer(card.device, &size, nullptr, &buffer), "vkCreateBuffer")) return;
                VkMemoryRequirements needs{};
                vk.vkGetBufferMemoryRequirements(card.device, buffer, &needs);
                std::uint32_t type = 0;
                constexpr auto kMapped = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
                while (!(needs.memoryTypeBits >> type & 1) || (card.memory.memoryTypes[type].propertyFlags & kMapped) != kMapped) ++type;
                const VkMemoryAllocateInfo take{.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = needs.size, .memoryTypeIndex = type};
                VkDeviceMemory             memory{};
                void*                      at = nullptr;
                if (!well(vk.vkAllocateMemory(card.device, &take, nullptr, &memory), "vkAllocateMemory") || !well(vk.vkBindBufferMemory(card.device, buffer, memory, 0), "vkBindBufferMemory")
                    || !well(card.map(card.device, memory, 0, VK_WHOLE_SIZE, 0, &at), "vkMapMemory"))
                    return;
                const VkCommandPoolCreateInfo pool_info{.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, .queueFamilyIndex = card.family};
                VkCommandPool                 pool{};
                if (!well(vk.vkCreateCommandPool(card.device, &pool_info, nullptr, &pool), "vkCreateCommandPool")) return;
                const VkCommandBufferAllocateInfo one{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = pool, .commandBufferCount = 1};
                VkCommandBuffer                   commands{};
                if (!well(vk.vkAllocateCommandBuffers(card.device, &one, &commands), "vkAllocateCommandBuffers")) return;
                const VkFenceCreateInfo plain{.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
                VkFence                 done{};
                if (!well(vk.vkCreateFence(card.device, &plain, nullptr, &done), "vkCreateFence")) return;
                for (std::uint32_t i = 0; i < kRounds && wrong[t].empty(); ++i) {
                    const std::uint32_t            value = t << 16 | i;
                    const VkCommandBufferBeginInfo begin{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
                    well(vk.vkResetCommandPool(card.device, pool, 0), "vkResetCommandPool");
                    well(vk.vkBeginCommandBuffer(commands, &begin), "vkBeginCommandBuffer");
                    vk.vkCmdFillBuffer(commands, buffer, 0, VK_WHOLE_SIZE, value);
                    well(vk.vkEndCommandBuffer(commands), "vkEndCommandBuffer");
                    const VkSubmitInfo submit{.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .commandBufferCount = 1, .pCommandBuffers = &commands};
                    {
                        const std::lock_guard lock(queue);
                        well(vk.vkQueueSubmit(card.queue, 1, &submit, done), "vkQueueSubmit");
                    }
                    well(vk.vkWaitForFences(card.device, 1, &done, VK_TRUE, 60'000'000'000), "vkWaitForFences");
                    well(vk.vkResetFences(card.device, 1, &done), "vkResetFences");
                    std::array<std::uint32_t, 1024> got;
                    std::memcpy(got.data(), at, sizeof got);
                    if (std::ranges::any_of(got, [&](std::uint32_t v) { return v != value; })) wrong[t] = std::format("round {} left {:x}", i, got[0]);
                }
                vk.vkDestroyFence(card.device, done, nullptr);
                vk.vkDestroyCommandPool(card.device, pool, nullptr);
                vk.vkDestroyBuffer(card.device, buffer, nullptr);
                vk.vkFreeMemory(card.device, memory, nullptr);
            });
    }
    for (const auto& w : wrong) expect(w.empty()) << w;
}};

UTest Driver__OneWhoWaitsHoldsBackNobody{"Driver.OneWhoWaitsHoldsBackNobody", tag{"gpu"}, clause{"DRIVER-WAITING"}, [] {
    Card card;
    if (card.about.apiVersion < VK_API_VERSION_1_2) skip("the card has no timelines");
    const auto&                     vk = card.vk;
    const VkSemaphoreTypeCreateInfo timeline{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO, .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE};
    const VkSemaphoreCreateInfo     info{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, .pNext = &timeline};
    VkSemaphore                     semaphore{};
    expect(fatal(eq(int{vk.vkCreateSemaphore(card.device, &info, nullptr, &semaphore)}, int{VK_SUCCESS})));
    const std::uint64_t       one = 1;
    const VkSemaphoreWaitInfo wait{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO, .semaphoreCount = 1, .pSemaphores = &semaphore, .pValues = &one};
    // It comes back when its time is over, and says so.
    expect(eq(int{vk.vkWaitSemaphores(card.device, &wait, 0)}, int{VK_TIMEOUT}) and eq(int{vk.vkWaitSemaphores(card.device, &wait, 2'000'000)}, int{VK_TIMEOUT}));

    std::atomic<int> answer{VK_NOT_READY};
    std::jthread     waits([&] { answer = vk.vkWaitSemaphores(card.device, &wait, 60'000'000'000); });
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    // While it waits this thread makes and draws as if it were alone.
    auto beside = card.buffer(65536, VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    expect(card.once([&](VkCommandBuffer b) { vk.vkCmdFillBuffer(b, beside.buffer, 0, VK_WHOLE_SIZE, 7); })) << card.error;
    expect(eq(std::to_integer<int>(beside.bytes[0]), 7) and eq(answer.load(), int{VK_NOT_READY}));
    const VkSemaphoreSignalInfo signal{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SIGNAL_INFO, .semaphore = semaphore, .value = 1};
    expect(eq(int{vk.vkSignalSemaphore(card.device, &signal)}, int{VK_SUCCESS}));
    waits.join();
    expect(eq(answer.load(), int{VK_SUCCESS}));
    card.free(beside);
    vk.vkDestroySemaphore(card.device, semaphore, nullptr);
}};

UTest Driver__CommandsLargerThanARing{"Driver.CommandsLargerThanARing", tag{"gpu"}, clause{"DRIVER-LARGE"}, [] {
    Card                    card;
    const auto&             vk = card.vk;
    constexpr std::uint32_t kPiece = 65536, kPieces = 80;    // of one command, and more than the ring in all
    auto                    to = card.buffer(kPiece * kPieces, VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    std::vector<std::uint32_t> numbers(kPiece / 4 * kPieces);
    std::ranges::generate(numbers, [n = 1u]() mutable { return n = n * 1664525u + 1013904223u; });
    expect(card.once([&](VkCommandBuffer b) {
        for (std::uint32_t i = 0; i < kPieces; ++i) vk.vkCmdUpdateBuffer(b, to.buffer, i * kPiece, kPiece, numbers.data() + i * (kPiece / 4));
    })) << card.error;
    expect(fatal(eq(to.bytes.size(), numbers.size() * 4)));
    expect(std::ranges::equal(to.bytes, std::as_bytes(std::span(numbers))));
    // One command larger than the ring by itself: a cache of nothing a driver knows, which it may refuse or not.
    std::vector<std::byte>          large(3u << 20, std::byte{1});
    const VkPipelineCacheCreateInfo info{.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO, .initialDataSize = large.size(), .pInitialData = large.data()};
    VkPipelineCache                 cache{};
    expect(eq(int{vk.vkCreatePipelineCache(card.device, &info, nullptr, &cache)}, int{VK_SUCCESS}));
    vk.vkDestroyPipelineCache(card.device, cache, nullptr);
    card.free(to);
}};

UTest Driver__WhatHasNoResultIsLeftAsItWas{"Driver.WhatHasNoResultIsLeftAsItWas", tag{"gpu"}, clause{"DRIVER-SAME"}, [] {
    Card        card;
    const auto& vk = card.vk;
    const VkQueryPoolCreateInfo info{.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO, .queryType = VK_QUERY_TYPE_TIMESTAMP, .queryCount = 4};
    VkQueryPool                 pool{};
    expect(fatal(eq(int{vk.vkCreateQueryPool(card.device, &info, nullptr, &pool)}, int{VK_SUCCESS})));
    expect(card.once([&](VkCommandBuffer b) {
        vk.vkCmdResetQueryPool(b, pool, 0, 4);
        vk.vkCmdWriteTimestamp(b, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, pool, 1);
        vk.vkCmdWriteTimestamp(b, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, pool, 3);
    })) << card.error;
    // Two have a result and two have none, for which nothing is written but, where it was asked for, that there is none.
    constexpr std::uint64_t       kBefore = 0x1111'2222'3333'4444;
    std::array<std::uint64_t, 12> got;
    got.fill(kBefore);
    const auto answer = vk.vkGetQueryPoolResults(card.device, pool, 0, 4, sizeof got, got.data(), 24, VK_QUERY_RESULT_64_BIT);
    expect(eq(int{answer}, int{VK_NOT_READY}));
    for (std::size_t i = 0; i < got.size(); ++i) expect((got[i] == kBefore) == (i != 3 && i != 9)) << i;
    got.fill(kBefore);
    vk.vkGetQueryPoolResults(card.device, pool, 0, 4, sizeof got, got.data(), 24, VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WITH_AVAILABILITY_BIT);
    expect(got[0] == kBefore && got[1] == 0 && got[3] != kBefore && got[4] != 0 && got[6] == kBefore && got[7] == 0);
    vk.vkDestroyQueryPool(card.device, pool, nullptr);
}};

UTest Driver__ALayoutMayGoBeforeItsRecordingEnds{"Driver.ALayoutMayGoBeforeItsRecordingEnds", tag{"gpu"}, clause{"DRIVER-SAME"}, [] {
    Card card;
    auto to = card.buffer(4096, VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    expect(card.once([&](VkCommandBuffer b) {
        const std::uint32_t value  = 5;
        const auto          layout = card.layout({}, {VK_SHADER_STAGE_COMPUTE_BIT, 0, 4});
        card.vk.vkCmdPushConstants(b, layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, 4, &value);
        card.vk.vkDestroyPipelineLayout(card.device, layout, nullptr);
        card.vk.vkCmdFillBuffer(b, to.buffer, 0, VK_WHOLE_SIZE, 9);
    })) << card.error << mvulkan::trouble();
    expect(eq(std::to_integer<int>(to.bytes[0]), 9));
    card.free(to);
}};

UTest Driver__AGroupIsOneCard{"Driver.AGroupIsOneCard", tag{"gpu"}, clause{"DRIVER-FUNCTIONS"}, [] {
    Card          card;
    std::uint32_t count = 0;
    expect(eq(int{card.vk.vkEnumeratePhysicalDeviceGroups(card.instance, &count, nullptr)}, int{VK_SUCCESS}) and ge(count, 1u));
    std::vector<VkPhysicalDeviceGroupProperties> groups(count, {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GROUP_PROPERTIES});
    expect(eq(int{card.vk.vkEnumeratePhysicalDeviceGroups(card.instance, &count, groups.data())}, int{VK_SUCCESS}));
    expect(fatal(eq(groups[0].physicalDeviceCount, 1u)));
    const VkDeviceGroupDeviceCreateInfo of{.sType = VK_STRUCTURE_TYPE_DEVICE_GROUP_DEVICE_CREATE_INFO, .physicalDeviceCount = 1, .pPhysicalDevices = groups[0].physicalDevices};
    const float                         priority = 1;
    const VkDeviceQueueCreateInfo       queue{.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, .queueFamilyIndex = card.family, .queueCount = 1, .pQueuePriorities = &priority};
    const VkDeviceCreateInfo            info{.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, .pNext = &of, .queueCreateInfoCount = 1, .pQueueCreateInfos = &queue};
    VkDevice                            device{};
    expect(eq(int{card.vk.vkCreateDevice(groups[0].physicalDevices[0], &info, nullptr, &device)}, int{VK_SUCCESS}));
    card.vk.vkDestroyDevice(device, nullptr);
}};

UTest Driver__AProviderThatGoesIsALostDevice{"Driver.AProviderThatGoesIsALostDevice", tag{"gpu"}, clause{"DRIVER-LOST"}, [] {
    // One that says nothing before it goes, and one that says why.
    for (const std::string why : {"", "the card was taken out"}) {
        Pretended    other;
        std::jthread provider([&] {
            other.greet({.format = 1, .registry = 1});
            other.until_asked();
            if (!why.empty()) other.say(provider::Ended{why});
            kal::conn::close(other.mine);
        });
        expect(fatal(mvulkan::use(other.theirs.h).has_value()));
        expect(eq(int{an_instance()}, int{VK_ERROR_DEVICE_LOST}));
    }
    // The next instance looks for a provider again, and where there is none it says what is missing.
    if (!std::getenv("OPENHAL_GPU")) expect(eq(int{an_instance()}, int{VK_ERROR_INCOMPATIBLE_DRIVER}) and mvulkan::trouble().contains("openhal-gpu"));
}};

// Whoever may start no provider is given a name to connect to, and hears why it is given none.
UTest Driver__AProviderIsMetAtAName{"Driver.AProviderIsMetAtAName", tag{"gpu"}, clause{"DRIVER-LOST"}, [] {
    const auto in = std::filesystem::temp_directory_path() / std::format("mvulkan-{}", std::random_device{}());
    std::filesystem::create_directories(in);
    const auto text = in.string();
    const auto at   = kal::fs::locate(text.data(), text.size());
    kal_dir    directory{};
    expect(fatal(kal_fs_open_dir(at.base, text.data() + at.rest, text.size() - at.rest, &directory) == kal_ok));
    const auto   place = kal::conn::at(directory, "gpu", 3);
    kal_listener listener{};
    expect(fatal(kal_conn_listen(kal::conn::messages_with_handles.bits, &place, &listener) == kal_ok));

    std::jthread giver([&] {
        for (const bool given : {false, true}) {
            kal_conn one{};
            if (kal_conn_accept(listener, &one) != kal_ok) return;
            if (given) Pretended::greet(one, {.format = 1, .registry = 1}), Pretended::until_asked(one);
            else Pretended::say(one, provider::Refused{{"this run was given no card"}});
            kal::conn::close(one);
        }
    });
    const auto name    = "local:" + (in / "gpu").string();
    const auto refused = mvulkan::use(name);
    expect(!refused.has_value() && eq(refused.error(), std::string("this run was given no card")));
    expect(mvulkan::use(name).has_value());
    expect(eq(int{an_instance()}, int{VK_ERROR_DEVICE_LOST}));    // it was met, and has gone
    giver.join();
    kal::conn::close(listener);
    kal::fs::close(directory);
    std::error_code ignored;
    std::filesystem::remove_all(in, ignored);
    expect(!mvulkan::use(name).has_value());
}};

UTest Driver__AProviderOfAnotherFormatIsNotUsed{"Driver.AProviderOfAnotherFormatIsNotUsed", tag{"gpu"}, clause{"DRIVER-LOST"}, [] {
    for (const auto& takes : {gpu::Takes{.commands = "virgl", .format = 1}, gpu::Takes{.format = 2}}) {
        Pretended other;
        other.greet(takes);
        const auto used = mvulkan::use(other.theirs.h);
        expect(!used.has_value() && used.error().contains("takes commands of"));
        kal::conn::close(other.mine);
    }
    // Nor one that gives other devices, or speaks another version.
    for (const auto& hello : {provider::Hello{.interfaces = {"openhal.display@0.7"}}, provider::Hello{.protocol = 2, .interfaces = {std::string(gpu::kInterface)}}}) {
        Pretended other;
        other.say(hello);
        const auto used = mvulkan::use(other.theirs.h);
        expect(!used.has_value() && used.error().contains("does not speak"));
        kal::conn::close(other.mine);
    }
}};
