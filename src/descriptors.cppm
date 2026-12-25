// luban.mvulkan.descriptors: descriptors. Vulkan has a program leave out what a descriptor's type gives no meaning to, and
// it may have left anything there: that is not sent. A template, by which a program writes many at once from memory of its
// own shape, is expanded here.
module;
#include <vulkan/vulkan_core.h>
export module luban.mvulkan.descriptors;

import std;
export import luban.mvulkan.call;

export namespace luban::mvulkan {

// The commands of these the driver answers itself, or changes before they go to the provider.
void carry(command::vkCreateSampler& c);
void carry(command::vkDestroySampler& c);
void carry(command::vkCreateDescriptorSetLayout& c);
void carry(command::vkGetDescriptorSetLayoutSupport& c);
void carry(command::vkUpdateDescriptorSets& c);
void carry(command::vkCmdPushDescriptorSet& c);
void carry(command::vkCmdPushDescriptorSet2& c);
void carry(command::vkCreateDescriptorUpdateTemplate& c);
void carry(command::vkDestroyDescriptorUpdateTemplate& c);
VKAPI_ATTR void VKAPI_CALL update(VkDevice device, VkDescriptorSet set, VkDescriptorUpdateTemplate with, const void* data);
VKAPI_ATTR void VKAPI_CALL push(VkCommandBuffer buffer, VkDescriptorUpdateTemplate with, VkPipelineLayout layout, std::uint32_t set, const void* data);
VKAPI_ATTR void VKAPI_CALL push2(VkCommandBuffer buffer, const VkPushDescriptorSetWithTemplateInfo* info);

// Writes to descriptors without what their types leave out: as many as were given, for one call.
class Meant {
public:
    Meant(const Device& device, std::span<const VkWriteDescriptorSet> writes);
    std::uint32_t                size() const { return static_cast<std::uint32_t>(writes_.size()); }
    const VkWriteDescriptorSet*  data() const { return writes_.data(); }

private:
    std::vector<VkWriteDescriptorSet>  writes_;
    std::deque<std::vector<VkDescriptorImageInfo>> images_;
};

}  // namespace luban::mvulkan

module :private;

namespace luban::mvulkan {

namespace {

enum class Of { image, buffer, texels, bytes, none };
Of what(VkDescriptorType type) {
    switch (type) {
        case VK_DESCRIPTOR_TYPE_SAMPLER:
        case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
        case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
        case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
        case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:       return Of::image;
        case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
        case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:   return Of::texels;
        case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
        case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
        case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC:
        case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC: return Of::buffer;
        case VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK:   return Of::bytes;
        default:                                        return Of::none;
    }
}
bool samples(VkDescriptorType type) { return type == VK_DESCRIPTOR_TYPE_SAMPLER || type == VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; }

// A template as the driver keeps it: its handle is where it is.
struct Template {
    std::vector<VkDescriptorUpdateTemplateEntry> entries;
    VkPipelineBindPoint                          point;    // where one that pushes pushes to

    // The writes it stands for. `kept` holds what they point to.
    struct Room {
        std::deque<std::vector<VkDescriptorImageInfo>>         images;
        std::deque<std::vector<VkDescriptorBufferInfo>>        buffers;
        std::deque<std::vector<VkBufferView>>                  views;
        std::deque<VkWriteDescriptorSetInlineUniformBlock>     blocks;
    };
    std::vector<VkWriteDescriptorSet> writes(VkDescriptorSet set, const void* data, Room& room) const {
        std::vector<VkWriteDescriptorSet> out;
        const auto gather = [&]<class T>(std::deque<std::vector<T>>& into, const VkDescriptorUpdateTemplateEntry& e) {
            auto& all = into.emplace_back(e.descriptorCount);
            for (std::uint32_t i = 0; i < e.descriptorCount; ++i)
                std::memcpy(&all[i], static_cast<const std::byte*>(data) + e.offset + i * e.stride, sizeof(T));
            return all.data();
        };
        for (const auto& e : entries) {
            auto& w = out.emplace_back(VkWriteDescriptorSet{.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = set, .dstBinding = e.dstBinding,
                                                            .dstArrayElement = e.dstArrayElement, .descriptorCount = e.descriptorCount, .descriptorType = e.descriptorType});
            switch (what(e.descriptorType)) {
                case Of::image:  w.pImageInfo = gather(room.images, e); break;
                case Of::buffer: w.pBufferInfo = gather(room.buffers, e); break;
                case Of::texels: w.pTexelBufferView = gather(room.views, e); break;
                case Of::bytes:
                    w.pNext = &room.blocks.emplace_back(VkWriteDescriptorSetInlineUniformBlock{
                        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_INLINE_UNIFORM_BLOCK, .dataSize = e.descriptorCount,
                        .pData = static_cast<const std::byte*>(data) + e.offset});
                    break;
                case Of::none: break;
            }
        }
        return out;
    }
};
const Template& templated(VkDescriptorUpdateTemplate handle) { return *reinterpret_cast<const Template*>(bits_of(handle)); }

// Samplers a layout has in it have a meaning for the types that sample alone.
struct Layout {
    VkDescriptorSetLayoutCreateInfo           info;
    std::vector<VkDescriptorSetLayoutBinding> bindings;
    explicit Layout(const VkDescriptorSetLayoutCreateInfo& from) : info(from), bindings(from.pBindings, from.pBindings + from.bindingCount) {
        for (auto& b : bindings)
            if (!samples(b.descriptorType)) b.pImmutableSamplers = nullptr;
        info.pBindings = bindings.data();
    }
};

}  // namespace

Meant::Meant(const Device& device, std::span<const VkWriteDescriptorSet> writes) : writes_(writes.begin(), writes.end()) {
    for (auto& w : writes_) {
        const auto of = what(w.descriptorType);
        if (of != Of::buffer) w.pBufferInfo = nullptr;
        if (of != Of::texels) w.pTexelBufferView = nullptr;
        if (of != Of::image || !w.pImageInfo) {
            w.pImageInfo = nullptr;
            continue;
        }
        auto& images = images_.emplace_back(w.pImageInfo, w.pImageInfo + w.descriptorCount);
        for (auto& i : images) {
            if (w.descriptorType == VK_DESCRIPTOR_TYPE_SAMPLER) {
                i.imageView   = {};
                i.imageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
            }
            // Where the layout has its own samplers this one has no meaning, and may be none at all.
            if (!samples(w.descriptorType) || !device.samplers.has(bits_of(i.sampler))) i.sampler = {};
        }
        w.pImageInfo = images.data();
    }
}

void carry(command::vkCreateSampler& c) {
    plainly(c);
    if (c.ret == VK_SUCCESS) of(c.device).samplers.put(bits_of(*c.pSampler), {});
}
void carry(command::vkDestroySampler& c) {
    of(c.device).samplers.take(bits_of(c.sampler));
    plainly(c);
}

void carry(command::vkCreateDescriptorSetLayout& c) {
    const Layout layout(*c.pCreateInfo);
    c.pCreateInfo = &layout.info;
    plainly(c);
}
void carry(command::vkGetDescriptorSetLayoutSupport& c) {
    const Layout layout(*c.pCreateInfo);
    c.pCreateInfo = &layout.info;
    plainly(c);
}

void carry(command::vkUpdateDescriptorSets& c) {
    const Meant meant(of(c.device), {c.pDescriptorWrites, c.descriptorWriteCount});
    c.pDescriptorWrites = meant.data();
    plainly(c);
}

void carry(command::vkCmdPushDescriptorSet& c) {
    const Meant meant(*of(c.commandBuffer).device, {c.pDescriptorWrites, c.descriptorWriteCount});
    c.pDescriptorWrites = meant.data();
    record(c);
}
void carry(command::vkCmdPushDescriptorSet2& c) {
    auto        info = *c.pPushDescriptorSetInfo;
    const Meant meant(*of(c.commandBuffer).device, {info.pDescriptorWrites, info.descriptorWriteCount});
    info.pDescriptorWrites = meant.data();
    record(command::vkCmdPushDescriptorSet2{.commandBuffer = c.commandBuffer, .pPushDescriptorSetInfo = &info});
}

void carry(command::vkCreateDescriptorUpdateTemplate& c) {
    const auto& info = *c.pCreateInfo;
    auto*       made = new Template{{info.pDescriptorUpdateEntries, info.pDescriptorUpdateEntries + info.descriptorUpdateEntryCount}, info.pipelineBindPoint};
    *c.pDescriptorUpdateTemplate = handle_of<VkDescriptorUpdateTemplate>(reinterpret_cast<std::uintptr_t>(made));
    c.ret                        = VK_SUCCESS;
}
void carry(command::vkDestroyDescriptorUpdateTemplate& c) {
    if (c.descriptorUpdateTemplate) delete &templated(c.descriptorUpdateTemplate);
}

VKAPI_ATTR void VKAPI_CALL update(VkDevice device, VkDescriptorSet set, VkDescriptorUpdateTemplate with, const void* data) {
    Template::Room room;
    const auto     writes = templated(with).writes(set, data, room);
    command::vkUpdateDescriptorSets c{.device = device, .descriptorWriteCount = static_cast<std::uint32_t>(writes.size()), .pDescriptorWrites = writes.data()};
    carry(c);
}
VKAPI_ATTR void VKAPI_CALL push(VkCommandBuffer buffer, VkDescriptorUpdateTemplate with, VkPipelineLayout layout, std::uint32_t set, const void* data) {
    Template::Room room;
    const auto     writes = templated(with).writes({}, data, room);
    command::vkCmdPushDescriptorSet c{.commandBuffer = buffer, .pipelineBindPoint = templated(with).point, .layout = layout, .set = set,
                                      .descriptorWriteCount = static_cast<std::uint32_t>(writes.size()), .pDescriptorWrites = writes.data()};
    carry(c);
}
VKAPI_ATTR void VKAPI_CALL push2(VkCommandBuffer buffer, const VkPushDescriptorSetWithTemplateInfo* info) {
    push(buffer, info->descriptorUpdateTemplate, info->layout, info->set, info->pData);
}

}  // namespace luban::mvulkan
