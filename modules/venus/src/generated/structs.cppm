// Made from Khronos' registry, version 1.4.357, by tools/generate/generate.py; not written by hand.
//
// luban.venus.structs: what each struct and union of Vulkan holds, in the order of the wire (luban.venus.coder).
module;
#include <vulkan/vulkan_core.h>
export module luban.venus.structs;

import std;
import luban.venus.coder;

export namespace luban::venus {

enum VkCommandFlagBitsEXT : std::uint32_t {
    VK_COMMAND_GENERATE_REPLY_BIT_EXT = 0x00000001,
};
enum VkRingStatusFlagBitsMESA : std::uint32_t {
    VK_RING_STATUS_NONE_MESA = 0,
    VK_RING_STATUS_IDLE_BIT_MESA = 0x00000001,
    VK_RING_STATUS_FATAL_BIT_MESA = 0x00000002,
    VK_RING_STATUS_ALIVE_BIT_MESA = 0x00000004,
};
struct VkCommandStreamDescriptionMESA {
    uint32_t resourceId;
    size_t offset;
    size_t size;
};
struct VkCommandStreamDependencyMESA {
    uint32_t srcCommandStream;
    uint32_t dstCommandStream;
};
struct VkRingCreateInfoMESA {
    VkStructureType sType;
    const void* pNext;
    VkFlags flags;
    uint32_t resourceId;
    size_t offset;
    size_t size;
    uint64_t idleTimeout;
    size_t headOffset;
    size_t tailOffset;
    size_t statusOffset;
    size_t bufferOffset;
    size_t bufferSize;
    size_t extraOffset;
    size_t extraSize;
};
struct VkRingMonitorInfoMESA {
    VkStructureType sType;
    const void* pNext;
    uint32_t maxReportingPeriodMicroseconds;
};
struct VkRingPriorityInfoMESA {
    VkStructureType sType;
    const void* pNext;
    int32_t priority;
};
struct VkMemoryResourcePropertiesMESA {
    VkStructureType sType;
    void* pNext;
    uint32_t memoryTypeBits;
};
struct VkImportMemoryResourceInfoMESA {
    VkStructureType sType;
    const void* pNext;
    uint32_t resourceId;
};
struct VkMemoryResourceAllocationSizePropertiesMESA {
    VkStructureType sType;
    void* pNext;
    uint64_t allocationSize;
};
struct VkImportSemaphoreResourceInfoMESA {
    VkStructureType sType;
    const void* pNext;
    VkSemaphore semaphore;
    uint32_t resourceId;
};
struct VkDeviceQueueTimelineInfoMESA {
    VkStructureType sType;
    const void* pNext;
    uint32_t ringIdx;
};
struct VkCopyImageToMemoryInfoMESA {
    VkStructureType sType;
    const void* pNext;
    VkHostImageCopyFlags flags;
    VkImage srcImage;
    VkImageLayout srcImageLayout;
    uint32_t memoryRowLength;
    uint32_t memoryImageHeight;
    VkImageSubresourceLayers imageSubresource;
    VkOffset3D imageOffset;
    VkExtent3D imageExtent;
};
struct VkMemoryToImageCopyMESA {
    VkStructureType sType;
    const void* pNext;
    size_t dataSize;
    const void* pData;
    uint32_t memoryRowLength;
    uint32_t memoryImageHeight;
    VkImageSubresourceLayers imageSubresource;
    VkOffset3D imageOffset;
    VkExtent3D imageExtent;
};
struct VkCopyMemoryToImageInfoMESA {
    VkStructureType sType;
    const void* pNext;
    VkHostImageCopyFlags flags;
    VkImage dstImage;
    VkImageLayout dstImageLayout;
    uint32_t regionCount;
    const VkMemoryToImageCopyMESA* pRegions;
};

template <> struct Object<VkDescriptorUpdateTemplate> { static constexpr auto type = VK_OBJECT_TYPE_DESCRIPTOR_UPDATE_TEMPLATE; static constexpr bool dispatchable = false; };
template <> struct Object<VkSamplerYcbcrConversion> { static constexpr auto type = VK_OBJECT_TYPE_SAMPLER_YCBCR_CONVERSION; static constexpr bool dispatchable = false; };
template <> struct Object<VkPrivateDataSlot> { static constexpr auto type = VK_OBJECT_TYPE_PRIVATE_DATA_SLOT; static constexpr bool dispatchable = false; };
template <> struct Object<VkInstance> { static constexpr auto type = VK_OBJECT_TYPE_INSTANCE; static constexpr bool dispatchable = true; };
template <> struct Object<VkPhysicalDevice> { static constexpr auto type = VK_OBJECT_TYPE_PHYSICAL_DEVICE; static constexpr bool dispatchable = true; };
template <> struct Object<VkDevice> { static constexpr auto type = VK_OBJECT_TYPE_DEVICE; static constexpr bool dispatchable = true; };
template <> struct Object<VkQueue> { static constexpr auto type = VK_OBJECT_TYPE_QUEUE; static constexpr bool dispatchable = true; };
template <> struct Object<VkCommandBuffer> { static constexpr auto type = VK_OBJECT_TYPE_COMMAND_BUFFER; static constexpr bool dispatchable = true; };
template <> struct Object<VkDeviceMemory> { static constexpr auto type = VK_OBJECT_TYPE_DEVICE_MEMORY; static constexpr bool dispatchable = false; };
template <> struct Object<VkCommandPool> { static constexpr auto type = VK_OBJECT_TYPE_COMMAND_POOL; static constexpr bool dispatchable = false; };
template <> struct Object<VkBuffer> { static constexpr auto type = VK_OBJECT_TYPE_BUFFER; static constexpr bool dispatchable = false; };
template <> struct Object<VkBufferView> { static constexpr auto type = VK_OBJECT_TYPE_BUFFER_VIEW; static constexpr bool dispatchable = false; };
template <> struct Object<VkImage> { static constexpr auto type = VK_OBJECT_TYPE_IMAGE; static constexpr bool dispatchable = false; };
template <> struct Object<VkImageView> { static constexpr auto type = VK_OBJECT_TYPE_IMAGE_VIEW; static constexpr bool dispatchable = false; };
template <> struct Object<VkShaderModule> { static constexpr auto type = VK_OBJECT_TYPE_SHADER_MODULE; static constexpr bool dispatchable = false; };
template <> struct Object<VkPipeline> { static constexpr auto type = VK_OBJECT_TYPE_PIPELINE; static constexpr bool dispatchable = false; };
template <> struct Object<VkPipelineLayout> { static constexpr auto type = VK_OBJECT_TYPE_PIPELINE_LAYOUT; static constexpr bool dispatchable = false; };
template <> struct Object<VkSampler> { static constexpr auto type = VK_OBJECT_TYPE_SAMPLER; static constexpr bool dispatchable = false; };
template <> struct Object<VkDescriptorSet> { static constexpr auto type = VK_OBJECT_TYPE_DESCRIPTOR_SET; static constexpr bool dispatchable = false; };
template <> struct Object<VkDescriptorSetLayout> { static constexpr auto type = VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT; static constexpr bool dispatchable = false; };
template <> struct Object<VkDescriptorPool> { static constexpr auto type = VK_OBJECT_TYPE_DESCRIPTOR_POOL; static constexpr bool dispatchable = false; };
template <> struct Object<VkFence> { static constexpr auto type = VK_OBJECT_TYPE_FENCE; static constexpr bool dispatchable = false; };
template <> struct Object<VkSemaphore> { static constexpr auto type = VK_OBJECT_TYPE_SEMAPHORE; static constexpr bool dispatchable = false; };
template <> struct Object<VkEvent> { static constexpr auto type = VK_OBJECT_TYPE_EVENT; static constexpr bool dispatchable = false; };
template <> struct Object<VkQueryPool> { static constexpr auto type = VK_OBJECT_TYPE_QUERY_POOL; static constexpr bool dispatchable = false; };
template <> struct Object<VkFramebuffer> { static constexpr auto type = VK_OBJECT_TYPE_FRAMEBUFFER; static constexpr bool dispatchable = false; };
template <> struct Object<VkRenderPass> { static constexpr auto type = VK_OBJECT_TYPE_RENDER_PASS; static constexpr bool dispatchable = false; };
template <> struct Object<VkPipelineCache> { static constexpr auto type = VK_OBJECT_TYPE_PIPELINE_CACHE; static constexpr bool dispatchable = false; };
template <> struct Object<VkTensorARM> { static constexpr auto type = VK_OBJECT_TYPE_TENSOR_ARM; static constexpr bool dispatchable = false; };

template <> struct Listed<VkBufferUsageFlags2CreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_USAGE_FLAGS_2_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.usage);
    }
};
template <> struct Listed<VkPipelineCreateFlags2CreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
    }
};
template <> struct Listed<VkDevicePrivateDataCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_PRIVATE_DATA_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.privateDataSlotRequestCount);
    }
};
template <> struct Listed<VkPrivateDataSlotCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PRIVATE_DATA_SLOT_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
    }
};
template <> struct Listed<VkPhysicalDevicePrivateDataFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIVATE_DATA_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.privateData);
    }
};
template <> struct Listed<VkPhysicalDeviceFeatures2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    using Chain = Types<VkPhysicalDevicePrivateDataFeatures, VkPhysicalDeviceVariablePointersFeatures,
        VkPhysicalDeviceMultiviewFeatures, VkPhysicalDevice16BitStorageFeatures,
        VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures, VkPhysicalDeviceSamplerYcbcrConversionFeatures,
        VkPhysicalDeviceInlineUniformBlockFeatures, VkPhysicalDeviceMaintenance4Features,
        VkPhysicalDeviceMaintenance5Features, VkPhysicalDeviceMaintenance6Features,
        VkPhysicalDeviceShaderDrawParametersFeatures, VkPhysicalDeviceShaderFloat16Int8Features,
        VkPhysicalDeviceHostQueryResetFeatures, VkPhysicalDeviceGlobalPriorityQueryFeatures,
        VkPhysicalDeviceDescriptorIndexingFeatures, VkPhysicalDeviceTimelineSemaphoreFeatures,
        VkPhysicalDevice8BitStorageFeatures, VkPhysicalDeviceVulkanMemoryModelFeatures,
        VkPhysicalDeviceShaderAtomicInt64Features, VkPhysicalDeviceVertexAttributeDivisorFeatures,
        VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR, VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR,
        VkPhysicalDeviceScalarBlockLayoutFeatures, VkPhysicalDeviceUniformBufferStandardLayoutFeatures,
        VkPhysicalDeviceBufferDeviceAddressFeatures, VkPhysicalDeviceImagelessFramebufferFeatures,
        VkPhysicalDeviceTextureCompressionASTCHDRFeatures, VkPhysicalDeviceIndexTypeUint8Features,
        VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures, VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures,
        VkPhysicalDeviceSubgroupSizeControlFeatures, VkPhysicalDeviceLineRasterizationFeatures,
        VkPhysicalDevicePipelineCreationCacheControlFeatures, VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures,
        VkPhysicalDeviceRobustness2FeaturesKHR, VkPhysicalDeviceImageRobustnessFeatures,
        VkPhysicalDeviceShaderTerminateInvocationFeatures, VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT,
        VkPhysicalDeviceSynchronization2Features, VkPhysicalDeviceHostImageCopyFeatures,
        VkPhysicalDevicePipelineProtectedAccessFeatures, VkPhysicalDeviceShaderIntegerDotProductFeatures,
        VkPhysicalDeviceDynamicRenderingFeatures, VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT,
        VkPhysicalDevicePipelineRobustnessFeatures, VkPhysicalDeviceDepthClampZeroOneFeaturesKHR,
        VkPhysicalDeviceShaderSubgroupRotateFeatures, VkPhysicalDeviceShaderExpectAssumeFeatures,
        VkPhysicalDeviceShaderFloatControls2Features, VkPhysicalDeviceDynamicRenderingLocalReadFeatures,
        VkPhysicalDeviceProtectedMemoryFeatures, VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT,
        VkPhysicalDeviceMaintenance7FeaturesKHR, VkPhysicalDeviceMaintenance8FeaturesKHR,
        VkPhysicalDeviceMaintenance9FeaturesKHR, VkPhysicalDeviceConditionalRenderingFeaturesEXT,
        VkPhysicalDeviceShaderAtomicFloatFeaturesEXT, VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT,
        VkPhysicalDeviceTransformFeedbackFeaturesEXT, VkPhysicalDeviceMeshShaderFeaturesEXT,
        VkPhysicalDeviceDepthClipEnableFeaturesEXT, VkPhysicalDeviceYcbcrImageArraysFeaturesEXT,
        VkPhysicalDeviceShaderClockFeaturesKHR, VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT,
        VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT, VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT,
        VkPhysicalDeviceVulkan11Features, VkPhysicalDeviceVulkan12Features, VkPhysicalDeviceVulkan13Features,
        VkPhysicalDeviceVulkan14Features, VkPhysicalDeviceCustomBorderColorFeaturesEXT,
        VkPhysicalDeviceBorderColorSwizzleFeaturesEXT, VkPhysicalDeviceExtendedDynamicStateFeaturesEXT,
        VkPhysicalDeviceExtendedDynamicState2FeaturesEXT, VkPhysicalDeviceExtendedDynamicState3FeaturesEXT,
        VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR,
        VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR, VkPhysicalDevice4444FormatsFeaturesEXT,
        VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT, VkPhysicalDeviceFragmentShadingRateFeaturesKHR,
        VkPhysicalDeviceImage2DViewOf3DFeaturesEXT, VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT,
        VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT, VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT,
        VkPhysicalDeviceDepthClipControlFeaturesEXT, VkPhysicalDeviceDepthClampControlFeaturesEXT,
        VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT, VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR,
        VkPhysicalDeviceColorWriteEnableFeaturesEXT, VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR,
        VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT, VkPhysicalDeviceLegacyDitheringFeaturesEXT,
        VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT, VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT,
        VkPhysicalDeviceProvokingVertexFeaturesEXT, VkPhysicalDeviceImageViewMinLodFeaturesEXT,
        VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT, VkPhysicalDeviceNestedCommandBufferFeaturesEXT,
        VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT, VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT,
        VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT, VkPhysicalDeviceDepthBiasControlFeaturesEXT,
        VkPhysicalDeviceCooperativeMatrixFeaturesKHR, VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR,
        VkPhysicalDeviceShaderQuadControlFeaturesKHR, VkPhysicalDeviceShaderBfloat16FeaturesKHR,
        VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT, VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT>;
    static void each(auto& c, auto& v) {
        c(v.features);
    }
};
template <> struct Listed<VkPhysicalDeviceProperties2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
    using Chain = Types<VkPhysicalDevicePushDescriptorProperties, VkPhysicalDeviceDriverProperties,
        VkPhysicalDeviceIDProperties, VkPhysicalDeviceMultiviewProperties, VkPhysicalDevicePointClippingProperties,
        VkPhysicalDeviceSamplerFilterMinmaxProperties, VkPhysicalDeviceInlineUniformBlockProperties,
        VkPhysicalDeviceMaintenance3Properties, VkPhysicalDeviceMaintenance4Properties,
        VkPhysicalDeviceMaintenance5Properties, VkPhysicalDeviceMaintenance6Properties,
        VkPhysicalDeviceFloatControlsProperties, VkPhysicalDeviceDescriptorIndexingProperties,
        VkPhysicalDeviceTimelineSemaphoreProperties, VkPhysicalDeviceVertexAttributeDivisorProperties,
        VkPhysicalDeviceDepthStencilResolveProperties, VkPhysicalDeviceTexelBufferAlignmentProperties,
        VkPhysicalDeviceSubgroupSizeControlProperties, VkPhysicalDeviceLineRasterizationProperties,
        VkPhysicalDeviceRobustness2PropertiesKHR, VkPhysicalDeviceHostImageCopyProperties,
        VkPhysicalDeviceShaderIntegerDotProductProperties, VkPhysicalDevicePipelineRobustnessProperties,
        VkPhysicalDeviceSubgroupProperties, VkPhysicalDeviceProtectedMemoryProperties,
        VkPhysicalDeviceSampleLocationsPropertiesEXT, VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT,
        VkPhysicalDeviceMaintenance7PropertiesKHR, VkPhysicalDeviceMaintenance9PropertiesKHR,
        VkPhysicalDeviceConservativeRasterizationPropertiesEXT, VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT,
        VkPhysicalDeviceTransformFeedbackPropertiesEXT, VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR,
        VkPhysicalDeviceMeshShaderPropertiesEXT, VkPhysicalDeviceVulkan11Properties, VkPhysicalDeviceVulkan12Properties,
        VkPhysicalDeviceVulkan13Properties, VkPhysicalDeviceVulkan14Properties,
        VkPhysicalDeviceCustomBorderColorPropertiesEXT, VkPhysicalDeviceExtendedDynamicState3PropertiesEXT,
        VkPhysicalDeviceFragmentShadingRatePropertiesKHR, VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT,
        VkPhysicalDeviceProvokingVertexPropertiesEXT, VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR,
        VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT, VkPhysicalDeviceNestedCommandBufferPropertiesEXT,
        VkPhysicalDeviceCooperativeMatrixPropertiesKHR>;
    static void each(auto& c, auto& v) {
        c(v.properties);
    }
};
template <> struct Listed<VkFormatProperties2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_2;
    using Chain = Types<VkFormatProperties3, VkSubpassResolvePerformanceQueryEXT>;
    static void each(auto& c, auto& v) {
        c(v.formatProperties);
    }
};
template <> struct Listed<VkImageFormatProperties2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_FORMAT_PROPERTIES_2;
    using Chain = Types<VkExternalImageFormatProperties, VkSamplerYcbcrConversionImageFormatProperties,
        VkHostImageCopyDevicePerformanceQuery>;
    static void each(auto& c, auto& v) {
        c(v.imageFormatProperties);
    }
};
template <> struct Listed<VkPhysicalDeviceImageFormatInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_FORMAT_INFO_2;
    using Chain = Types<VkPhysicalDeviceExternalImageFormatInfo, VkImageFormatListCreateInfo, VkImageStencilUsageCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.format, v.type, v.tiling, v.usage, v.flags);
    }
};
template <> struct Listed<VkQueueFamilyProperties2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
    using Chain = Types<VkQueueFamilyGlobalPriorityProperties, VkQueueFamilyOwnershipTransferPropertiesKHR>;
    static void each(auto& c, auto& v) {
        c(v.queueFamilyProperties);
    }
};
template <> struct Listed<VkPhysicalDeviceMemoryProperties2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2;
    using Chain = Types<VkPhysicalDeviceMemoryBudgetPropertiesEXT>;
    static void each(auto& c, auto& v) {
        c(v.memoryProperties);
    }
};
template <> struct Listed<VkSparseImageFormatProperties2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SPARSE_IMAGE_FORMAT_PROPERTIES_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.properties);
    }
};
template <> struct Listed<VkPhysicalDeviceSparseImageFormatInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SPARSE_IMAGE_FORMAT_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.format, v.type, v.samples, v.usage, v.tiling);
    }
};
template <> struct Listed<VkPhysicalDevicePushDescriptorProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_DESCRIPTOR_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxPushDescriptors);
    }
};
template <> struct Listed<VkConformanceVersion> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.major, v.minor, v.subminor, v.patch);
    }
};
template <> struct Listed<VkPhysicalDeviceDriverProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.driverID);
        c.fixed(v.driverName);
        c.fixed(v.driverInfo);
        c(v.conformanceVersion);
    }
};
template <> struct Listed<VkPhysicalDeviceVariablePointersFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VARIABLE_POINTERS_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.variablePointersStorageBuffer, v.variablePointers);
    }
};
template <> struct Listed<VkExternalMemoryProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.externalMemoryFeatures, v.exportFromImportedHandleTypes, v.compatibleHandleTypes);
    }
};
template <> struct Listed<VkPhysicalDeviceExternalImageFormatInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_IMAGE_FORMAT_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.handleType);
    }
};
template <> struct Listed<VkExternalImageFormatProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXTERNAL_IMAGE_FORMAT_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.externalMemoryProperties);
    }
};
template <> struct Listed<VkPhysicalDeviceExternalBufferInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_BUFFER_INFO;
    using Chain = Types<VkBufferUsageFlags2CreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.usage, v.handleType);
    }
};
template <> struct Listed<VkExternalBufferProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXTERNAL_BUFFER_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.externalMemoryProperties);
    }
};
template <> struct Listed<VkPhysicalDeviceIDProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.fixed(v.deviceUUID);
        c.fixed(v.driverUUID);
        c.fixed(v.deviceLUID);
        c(v.deviceNodeMask, v.deviceLUIDValid);
    }
};
template <> struct Listed<VkExternalMemoryImageCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.handleTypes);
    }
};
template <> struct Listed<VkExternalMemoryBufferCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_BUFFER_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.handleTypes);
    }
};
template <> struct Listed<VkExportMemoryAllocateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXPORT_MEMORY_ALLOCATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.handleTypes);
    }
};
template <> struct Listed<VkPhysicalDeviceExternalSemaphoreInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_SEMAPHORE_INFO;
    using Chain = Types<VkSemaphoreTypeCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.handleType);
    }
};
template <> struct Listed<VkExternalSemaphoreProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXTERNAL_SEMAPHORE_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.exportFromImportedHandleTypes, v.compatibleHandleTypes, v.externalSemaphoreFeatures);
    }
};
template <> struct Listed<VkExportSemaphoreCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXPORT_SEMAPHORE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.handleTypes);
    }
};
template <> struct Listed<VkPhysicalDeviceExternalFenceInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_FENCE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.handleType);
    }
};
template <> struct Listed<VkExternalFenceProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXTERNAL_FENCE_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.exportFromImportedHandleTypes, v.compatibleHandleTypes, v.externalFenceFeatures);
    }
};
template <> struct Listed<VkExportFenceCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXPORT_FENCE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.handleTypes);
    }
};
template <> struct Listed<VkPhysicalDeviceMultiviewFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.multiview, v.multiviewGeometryShader, v.multiviewTessellationShader);
    }
};
template <> struct Listed<VkPhysicalDeviceMultiviewProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxMultiviewViewCount, v.maxMultiviewInstanceIndex);
    }
};
template <> struct Listed<VkRenderPassMultiviewCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDER_PASS_MULTIVIEW_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.subpassCount);
        c.many(v.pViewMasks, v.subpassCount);
        c.length(v.dependencyCount);
        c.many(v.pViewOffsets, v.dependencyCount);
        c.length(v.correlationMaskCount);
        c.many(v.pCorrelationMasks, v.correlationMaskCount);
    }
};
template <> struct Listed<VkPhysicalDeviceGroupProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GROUP_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.physicalDeviceCount);
        c.fixed(v.physicalDevices);
        c(v.subsetAllocation);
    }
};
template <> struct Listed<VkMemoryAllocateFlagsInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.deviceMask);
    }
};
template <> struct Listed<VkBindBufferMemoryInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_INFO;
    using Chain = Types<VkBindBufferMemoryDeviceGroupInfo, VkBindMemoryStatus>;
    static void each(auto& c, auto& v) {
        c(v.buffer, v.memory, v.memoryOffset);
    }
};
template <> struct Listed<VkBindBufferMemoryDeviceGroupInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_DEVICE_GROUP_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.deviceIndexCount);
        c.many(v.pDeviceIndices, v.deviceIndexCount);
    }
};
template <> struct Listed<VkBindImageMemoryInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO;
    using Chain = Types<VkBindImageMemoryDeviceGroupInfo, VkBindImagePlaneMemoryInfo, VkBindMemoryStatus>;
    static void each(auto& c, auto& v) {
        c(v.image, v.memory, v.memoryOffset);
    }
};
template <> struct Listed<VkBindImageMemoryDeviceGroupInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_DEVICE_GROUP_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.deviceIndexCount);
        c.many(v.pDeviceIndices, v.deviceIndexCount);
        c.length(v.splitInstanceBindRegionCount);
        c.many(v.pSplitInstanceBindRegions, v.splitInstanceBindRegionCount);
    }
};
template <> struct Listed<VkDeviceGroupRenderPassBeginInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_GROUP_RENDER_PASS_BEGIN_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.deviceMask);
        c.length(v.deviceRenderAreaCount);
        c.many(v.pDeviceRenderAreas, v.deviceRenderAreaCount);
    }
};
template <> struct Listed<VkDeviceGroupCommandBufferBeginInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_GROUP_COMMAND_BUFFER_BEGIN_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.deviceMask);
    }
};
template <> struct Listed<VkDeviceGroupSubmitInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_GROUP_SUBMIT_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.waitSemaphoreCount);
        c.many(v.pWaitSemaphoreDeviceIndices, v.waitSemaphoreCount);
        c.length(v.commandBufferCount);
        c.many(v.pCommandBufferDeviceMasks, v.commandBufferCount);
        c.length(v.signalSemaphoreCount);
        c.many(v.pSignalSemaphoreDeviceIndices, v.signalSemaphoreCount);
    }
};
template <> struct Listed<VkDeviceGroupBindSparseInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_GROUP_BIND_SPARSE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.resourceDeviceIndex, v.memoryDeviceIndex);
    }
};
template <> struct Listed<VkDeviceGroupDeviceCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_GROUP_DEVICE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.physicalDeviceCount);
        c.many(v.pPhysicalDevices, v.physicalDeviceCount);
    }
};
template <> struct Listed<VkDescriptorUpdateTemplateEntry> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.dstBinding, v.dstArrayElement, v.descriptorCount, v.descriptorType, v.offset, v.stride);
    }
};
template <> struct Listed<VkDescriptorUpdateTemplateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.descriptorUpdateEntryCount);
        c.many(v.pDescriptorUpdateEntries, v.descriptorUpdateEntryCount);
        c(v.templateType, v.descriptorSetLayout, v.pipelineBindPoint, v.pipelineLayout, v.set);
    }
};
template <> struct Listed<VkInputAttachmentAspectReference> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.subpass, v.inputAttachmentIndex, v.aspectMask);
    }
};
template <> struct Listed<VkRenderPassInputAttachmentAspectCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDER_PASS_INPUT_ATTACHMENT_ASPECT_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.aspectReferenceCount);
        c.many(v.pAspectReferences, v.aspectReferenceCount);
    }
};
template <> struct Listed<VkPhysicalDevice16BitStorageFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_16BIT_STORAGE_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.storageBuffer16BitAccess, v.uniformAndStorageBuffer16BitAccess, v.storagePushConstant16);
        c(v.storageInputOutput16);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_EXTENDED_TYPES_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderSubgroupExtendedTypes);
    }
};
template <> struct Listed<VkBufferMemoryRequirementsInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_MEMORY_REQUIREMENTS_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.buffer);
    }
};
template <> struct Listed<VkDeviceBufferMemoryRequirements> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_BUFFER_MEMORY_REQUIREMENTS;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.one(v.pCreateInfo);
    }
};
template <> struct Listed<VkImageMemoryRequirementsInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2;
    using Chain = Types<VkImagePlaneMemoryRequirementsInfo>;
    static void each(auto& c, auto& v) {
        c(v.image);
    }
};
template <> struct Listed<VkImageSparseMemoryRequirementsInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_SPARSE_MEMORY_REQUIREMENTS_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.image);
    }
};
template <> struct Listed<VkDeviceImageMemoryRequirements> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_IMAGE_MEMORY_REQUIREMENTS;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.one(v.pCreateInfo);
        c(v.planeAspect);
    }
};
template <> struct Listed<VkMemoryRequirements2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2;
    using Chain = Types<VkMemoryDedicatedRequirements>;
    static void each(auto& c, auto& v) {
        c(v.memoryRequirements);
    }
};
template <> struct Listed<VkSparseImageMemoryRequirements2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SPARSE_IMAGE_MEMORY_REQUIREMENTS_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.memoryRequirements);
    }
};
template <> struct Listed<VkPhysicalDevicePointClippingProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_POINT_CLIPPING_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.pointClippingBehavior);
    }
};
template <> struct Listed<VkMemoryDedicatedRequirements> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_REQUIREMENTS;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.prefersDedicatedAllocation, v.requiresDedicatedAllocation);
    }
};
template <> struct Listed<VkMemoryDedicatedAllocateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.image, v.buffer);
    }
};
template <> struct Listed<VkImageViewUsageCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.usage);
    }
};
template <> struct Listed<VkPipelineTessellationDomainOriginStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_DOMAIN_ORIGIN_STATE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.domainOrigin);
    }
};
template <> struct Listed<VkSamplerYcbcrConversionInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.conversion);
    }
};
template <> struct Listed<VkSamplerYcbcrConversionCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.format, v.ycbcrModel, v.ycbcrRange, v.components, v.xChromaOffset, v.yChromaOffset, v.chromaFilter);
        c(v.forceExplicitReconstruction);
    }
};
template <> struct Listed<VkBindImagePlaneMemoryInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BIND_IMAGE_PLANE_MEMORY_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.planeAspect);
    }
};
template <> struct Listed<VkImagePlaneMemoryRequirementsInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_PLANE_MEMORY_REQUIREMENTS_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.planeAspect);
    }
};
template <> struct Listed<VkPhysicalDeviceSamplerYcbcrConversionFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLER_YCBCR_CONVERSION_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.samplerYcbcrConversion);
    }
};
template <> struct Listed<VkSamplerYcbcrConversionImageFormatProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_IMAGE_FORMAT_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.combinedImageSamplerDescriptorCount);
    }
};
template <> struct Listed<VkPhysicalDeviceSamplerFilterMinmaxProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLER_FILTER_MINMAX_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.filterMinmaxSingleComponentFormats, v.filterMinmaxImageComponentMapping);
    }
};
template <> struct Listed<VkSamplerReductionModeCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SAMPLER_REDUCTION_MODE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.reductionMode);
    }
};
template <> struct Listed<VkPhysicalDeviceInlineUniformBlockFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INLINE_UNIFORM_BLOCK_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.inlineUniformBlock, v.descriptorBindingInlineUniformBlockUpdateAfterBind);
    }
};
template <> struct Listed<VkPhysicalDeviceInlineUniformBlockProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INLINE_UNIFORM_BLOCK_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxInlineUniformBlockSize, v.maxPerStageDescriptorInlineUniformBlocks);
        c(v.maxPerStageDescriptorUpdateAfterBindInlineUniformBlocks, v.maxDescriptorSetInlineUniformBlocks);
        c(v.maxDescriptorSetUpdateAfterBindInlineUniformBlocks);
    }
};
template <> struct Listed<VkWriteDescriptorSetInlineUniformBlock> {
    static constexpr auto type = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_INLINE_UNIFORM_BLOCK;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.dataSize);
        c.bytes(v.pData, v.dataSize);
    }
};
template <> struct Listed<VkDescriptorPoolInlineUniformBlockCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_INLINE_UNIFORM_BLOCK_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxInlineUniformBlockBindings);
    }
};
template <> struct Listed<VkImageFormatListCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.viewFormatCount);
        c.many(v.pViewFormats, v.viewFormatCount);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance3Properties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_3_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxPerSetDescriptors, v.maxMemoryAllocationSize);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance4Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maintenance4);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance4Properties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxBufferSize);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance5Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maintenance5);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance5Properties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.earlyFragmentMultisampleCoverageAfterSampleCounting, v.earlyFragmentSampleMaskTestBeforeSampleCounting);
        c(v.depthStencilSwizzleOneSupport, v.polygonModePointSize, v.nonStrictSinglePixelWideLinesUseParallelogram);
        c(v.nonStrictWideLinesUseParallelogram);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance6Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_6_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maintenance6);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance6Properties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_6_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.blockTexelViewCompatibleMultipleLayers, v.maxCombinedImageSamplerDescriptorCount);
        c(v.fragmentShadingRateClampCombinerInputs);
    }
};
template <> struct Listed<VkRenderingAreaInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDERING_AREA_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.viewMask);
        c.length(v.colorAttachmentCount);
        c.maybe_many(v.pColorAttachmentFormats, v.colorAttachmentCount);
        c(v.depthAttachmentFormat, v.stencilAttachmentFormat);
    }
};
template <> struct Listed<VkDescriptorSetLayoutSupport> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_SUPPORT;
    using Chain = Types<VkDescriptorSetVariableDescriptorCountLayoutSupport>;
    static void each(auto& c, auto& v) {
        c(v.supported);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderDrawParametersFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DRAW_PARAMETERS_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderDrawParameters);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderFloat16Int8Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT16_INT8_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderFloat16, v.shaderInt8);
    }
};
template <> struct Listed<VkPhysicalDeviceFloatControlsProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FLOAT_CONTROLS_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.denormBehaviorIndependence, v.roundingModeIndependence, v.shaderSignedZeroInfNanPreserveFloat16);
        c(v.shaderSignedZeroInfNanPreserveFloat32, v.shaderSignedZeroInfNanPreserveFloat64);
        c(v.shaderDenormPreserveFloat16, v.shaderDenormPreserveFloat32, v.shaderDenormPreserveFloat64);
        c(v.shaderDenormFlushToZeroFloat16, v.shaderDenormFlushToZeroFloat32, v.shaderDenormFlushToZeroFloat64);
        c(v.shaderRoundingModeRTEFloat16, v.shaderRoundingModeRTEFloat32, v.shaderRoundingModeRTEFloat64);
        c(v.shaderRoundingModeRTZFloat16, v.shaderRoundingModeRTZFloat32, v.shaderRoundingModeRTZFloat64);
    }
};
template <> struct Listed<VkPhysicalDeviceHostQueryResetFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_QUERY_RESET_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.hostQueryReset);
    }
};
template <> struct Listed<VkDeviceQueueGlobalPriorityCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_QUEUE_GLOBAL_PRIORITY_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.globalPriority);
    }
};
template <> struct Listed<VkPhysicalDeviceGlobalPriorityQueryFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GLOBAL_PRIORITY_QUERY_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.globalPriorityQuery);
    }
};
template <> struct Listed<VkQueueFamilyGlobalPriorityProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_QUEUE_FAMILY_GLOBAL_PRIORITY_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.priorityCount);
        c.fixed(v.priorities);
    }
};
template <> struct Listed<VkCalibratedTimestampInfoKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_CALIBRATED_TIMESTAMP_INFO_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.timeDomain);
    }
};
template <> struct Listed<VkPhysicalDeviceDescriptorIndexingFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderInputAttachmentArrayDynamicIndexing, v.shaderUniformTexelBufferArrayDynamicIndexing);
        c(v.shaderStorageTexelBufferArrayDynamicIndexing, v.shaderUniformBufferArrayNonUniformIndexing);
        c(v.shaderSampledImageArrayNonUniformIndexing, v.shaderStorageBufferArrayNonUniformIndexing);
        c(v.shaderStorageImageArrayNonUniformIndexing, v.shaderInputAttachmentArrayNonUniformIndexing);
        c(v.shaderUniformTexelBufferArrayNonUniformIndexing, v.shaderStorageTexelBufferArrayNonUniformIndexing);
        c(v.descriptorBindingUniformBufferUpdateAfterBind, v.descriptorBindingSampledImageUpdateAfterBind);
        c(v.descriptorBindingStorageImageUpdateAfterBind, v.descriptorBindingStorageBufferUpdateAfterBind);
        c(v.descriptorBindingUniformTexelBufferUpdateAfterBind, v.descriptorBindingStorageTexelBufferUpdateAfterBind);
        c(v.descriptorBindingUpdateUnusedWhilePending, v.descriptorBindingPartiallyBound);
        c(v.descriptorBindingVariableDescriptorCount, v.runtimeDescriptorArray);
    }
};
template <> struct Listed<VkPhysicalDeviceDescriptorIndexingProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxUpdateAfterBindDescriptorsInAllPools, v.shaderUniformBufferArrayNonUniformIndexingNative);
        c(v.shaderSampledImageArrayNonUniformIndexingNative, v.shaderStorageBufferArrayNonUniformIndexingNative);
        c(v.shaderStorageImageArrayNonUniformIndexingNative, v.shaderInputAttachmentArrayNonUniformIndexingNative);
        c(v.robustBufferAccessUpdateAfterBind, v.quadDivergentImplicitLod);
        c(v.maxPerStageDescriptorUpdateAfterBindSamplers, v.maxPerStageDescriptorUpdateAfterBindUniformBuffers);
        c(v.maxPerStageDescriptorUpdateAfterBindStorageBuffers, v.maxPerStageDescriptorUpdateAfterBindSampledImages);
        c(v.maxPerStageDescriptorUpdateAfterBindStorageImages, v.maxPerStageDescriptorUpdateAfterBindInputAttachments);
        c(v.maxPerStageUpdateAfterBindResources, v.maxDescriptorSetUpdateAfterBindSamplers);
        c(v.maxDescriptorSetUpdateAfterBindUniformBuffers, v.maxDescriptorSetUpdateAfterBindUniformBuffersDynamic);
        c(v.maxDescriptorSetUpdateAfterBindStorageBuffers, v.maxDescriptorSetUpdateAfterBindStorageBuffersDynamic);
        c(v.maxDescriptorSetUpdateAfterBindSampledImages, v.maxDescriptorSetUpdateAfterBindStorageImages);
        c(v.maxDescriptorSetUpdateAfterBindInputAttachments);
    }
};
template <> struct Listed<VkDescriptorSetLayoutBindingFlagsCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.bindingCount);
        c.many(v.pBindingFlags, v.bindingCount);
    }
};
template <> struct Listed<VkDescriptorSetVariableDescriptorCountAllocateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.descriptorSetCount);
        c.many(v.pDescriptorCounts, v.descriptorSetCount);
    }
};
template <> struct Listed<VkDescriptorSetVariableDescriptorCountLayoutSupport> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_LAYOUT_SUPPORT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxVariableDescriptorCount);
    }
};
template <> struct Listed<VkAttachmentDescription2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2;
    using Chain = Types<VkAttachmentDescriptionStencilLayout>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.format, v.samples, v.loadOp, v.storeOp, v.stencilLoadOp, v.stencilStoreOp, v.initialLayout);
        c(v.finalLayout);
    }
};
template <> struct Listed<VkAttachmentReference2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2;
    using Chain = Types<VkAttachmentReferenceStencilLayout>;
    static void each(auto& c, auto& v) {
        c(v.attachment, v.layout, v.aspectMask);
    }
};
template <> struct Listed<VkSubpassDescription2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2;
    using Chain = Types<VkSubpassDescriptionDepthStencilResolve, VkFragmentShadingRateAttachmentInfoKHR,
        VkMultisampledRenderToSingleSampledInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.pipelineBindPoint, v.viewMask);
        c.length(v.inputAttachmentCount);
        c.many(v.pInputAttachments, v.inputAttachmentCount);
        c.length(v.colorAttachmentCount);
        c.many(v.pColorAttachments, v.colorAttachmentCount);
        c.maybe_many(v.pResolveAttachments, v.colorAttachmentCount);
        c.maybe_one(v.pDepthStencilAttachment);
        c.length(v.preserveAttachmentCount);
        c.many(v.pPreserveAttachments, v.preserveAttachmentCount);
    }
};
template <> struct Listed<VkSubpassDependency2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2;
    using Chain = Types<VkMemoryBarrier2, VkMemoryBarrierAccessFlags3KHR>;
    static void each(auto& c, auto& v) {
        c(v.srcSubpass, v.dstSubpass, v.srcStageMask, v.dstStageMask, v.srcAccessMask, v.dstAccessMask);
        c(v.dependencyFlags, v.viewOffset);
    }
};
template <> struct Listed<VkRenderPassCreateInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.attachmentCount);
        c.many(v.pAttachments, v.attachmentCount);
        c.length(v.subpassCount);
        c.many(v.pSubpasses, v.subpassCount);
        c.length(v.dependencyCount);
        c.many(v.pDependencies, v.dependencyCount);
        c.length(v.correlatedViewMaskCount);
        c.many(v.pCorrelatedViewMasks, v.correlatedViewMaskCount);
    }
};
template <> struct Listed<VkSubpassBeginInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBPASS_BEGIN_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.contents);
    }
};
template <> struct Listed<VkSubpassEndInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBPASS_END_INFO;
    using Chain = Types<>;
    static void each(auto&, auto&) {
    }
};
template <> struct Listed<VkPhysicalDeviceTimelineSemaphoreFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.timelineSemaphore);
    }
};
template <> struct Listed<VkPhysicalDeviceTimelineSemaphoreProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxTimelineSemaphoreValueDifference);
    }
};
template <> struct Listed<VkSemaphoreTypeCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.semaphoreType, v.initialValue);
    }
};
template <> struct Listed<VkTimelineSemaphoreSubmitInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.waitSemaphoreValueCount);
        c.maybe_many(v.pWaitSemaphoreValues, v.waitSemaphoreValueCount);
        c.length(v.signalSemaphoreValueCount);
        c.maybe_many(v.pSignalSemaphoreValues, v.signalSemaphoreValueCount);
    }
};
template <> struct Listed<VkSemaphoreWaitInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.semaphoreCount);
        c.many(v.pSemaphores, v.semaphoreCount);
        c.many(v.pValues, v.semaphoreCount);
    }
};
template <> struct Listed<VkSemaphoreSignalInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SEMAPHORE_SIGNAL_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.semaphore, v.value);
    }
};
template <> struct Listed<VkVertexInputBindingDivisorDescription> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.binding, v.divisor);
    }
};
template <> struct Listed<VkPipelineVertexInputDivisorStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_DIVISOR_STATE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.vertexBindingDivisorCount);
        c.many(v.pVertexBindingDivisors, v.vertexBindingDivisorCount);
    }
};
template <> struct Listed<VkPhysicalDeviceVertexAttributeDivisorProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxVertexAttribDivisor, v.supportsNonZeroFirstInstance);
    }
};
template <> struct Listed<VkPhysicalDevice8BitStorageFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_8BIT_STORAGE_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.storageBuffer8BitAccess, v.uniformAndStorageBuffer8BitAccess, v.storagePushConstant8);
    }
};
template <> struct Listed<VkPhysicalDeviceVulkanMemoryModelFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_MEMORY_MODEL_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.vulkanMemoryModel, v.vulkanMemoryModelDeviceScope, v.vulkanMemoryModelAvailabilityVisibilityChains);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderAtomicInt64Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_INT64_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderBufferInt64Atomics, v.shaderSharedInt64Atomics);
    }
};
template <> struct Listed<VkPhysicalDeviceVertexAttributeDivisorFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.vertexAttributeInstanceRateDivisor, v.vertexAttributeInstanceRateZeroDivisor);
    }
};
template <> struct Listed<VkPhysicalDeviceDepthStencilResolveProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_STENCIL_RESOLVE_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.supportedDepthResolveModes, v.supportedStencilResolveModes, v.independentResolveNone, v.independentResolve);
    }
};
template <> struct Listed<VkSubpassDescriptionDepthStencilResolve> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_DEPTH_STENCIL_RESOLVE;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.depthResolveMode, v.stencilResolveMode);
        c.maybe_one(v.pDepthStencilResolveAttachment);
    }
};
template <> struct Listed<VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.computeDerivativeGroupQuads, v.computeDerivativeGroupLinear);
    }
};
template <> struct Listed<VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_BARYCENTRIC_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.fragmentShaderBarycentric);
    }
};
template <> struct Listed<VkImageStencilUsageCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_STENCIL_USAGE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.stencilUsage);
    }
};
template <> struct Listed<VkPhysicalDeviceScalarBlockLayoutFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCALAR_BLOCK_LAYOUT_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.scalarBlockLayout);
    }
};
template <> struct Listed<VkPhysicalDeviceUniformBufferStandardLayoutFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_UNIFORM_BUFFER_STANDARD_LAYOUT_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.uniformBufferStandardLayout);
    }
};
template <> struct Listed<VkPhysicalDeviceBufferDeviceAddressFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.bufferDeviceAddress, v.bufferDeviceAddressCaptureReplay, v.bufferDeviceAddressMultiDevice);
    }
};
template <> struct Listed<VkBufferDeviceAddressInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.buffer);
    }
};
template <> struct Listed<VkBufferOpaqueCaptureAddressCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_OPAQUE_CAPTURE_ADDRESS_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.opaqueCaptureAddress);
    }
};
template <> struct Listed<VkPhysicalDeviceImagelessFramebufferFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGELESS_FRAMEBUFFER_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.imagelessFramebuffer);
    }
};
template <> struct Listed<VkFramebufferAttachmentsCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_FRAMEBUFFER_ATTACHMENTS_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.attachmentImageInfoCount);
        c.many(v.pAttachmentImageInfos, v.attachmentImageInfoCount);
    }
};
template <> struct Listed<VkFramebufferAttachmentImageInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_FRAMEBUFFER_ATTACHMENT_IMAGE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.usage, v.width, v.height, v.layerCount);
        c.length(v.viewFormatCount);
        c.many(v.pViewFormats, v.viewFormatCount);
    }
};
template <> struct Listed<VkRenderPassAttachmentBeginInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDER_PASS_ATTACHMENT_BEGIN_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.attachmentCount);
        c.many(v.pAttachments, v.attachmentCount);
    }
};
template <> struct Listed<VkPhysicalDeviceTextureCompressionASTCHDRFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXTURE_COMPRESSION_ASTC_HDR_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.textureCompressionASTC_HDR);
    }
};
template <> struct Listed<VkPipelineCreationFeedback> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.duration);
    }
};
template <> struct Listed<VkPipelineCreationFeedbackCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_CREATION_FEEDBACK_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.one(v.pPipelineCreationFeedback);
        c.length(v.pipelineStageCreationFeedbackCount);
        c.many(v.pPipelineStageCreationFeedbacks, v.pipelineStageCreationFeedbackCount);
    }
};
template <> struct Listed<VkPhysicalDeviceIndexTypeUint8Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INDEX_TYPE_UINT8_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.indexTypeUint8);
    }
};
template <> struct Listed<VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SEPARATE_DEPTH_STENCIL_LAYOUTS_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.separateDepthStencilLayouts);
    }
};
template <> struct Listed<VkAttachmentReferenceStencilLayout> {
    static constexpr auto type = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_STENCIL_LAYOUT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.stencilLayout);
    }
};
template <> struct Listed<VkAttachmentDescriptionStencilLayout> {
    static constexpr auto type = VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_STENCIL_LAYOUT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.stencilInitialLayout, v.stencilFinalLayout);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DEMOTE_TO_HELPER_INVOCATION_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderDemoteToHelperInvocation);
    }
};
template <> struct Listed<VkPhysicalDeviceTexelBufferAlignmentProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXEL_BUFFER_ALIGNMENT_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.storageTexelBufferOffsetAlignmentBytes, v.storageTexelBufferOffsetSingleTexelAlignment);
        c(v.uniformTexelBufferOffsetAlignmentBytes, v.uniformTexelBufferOffsetSingleTexelAlignment);
    }
};
template <> struct Listed<VkPhysicalDeviceSubgroupSizeControlFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.subgroupSizeControl, v.computeFullSubgroups);
    }
};
template <> struct Listed<VkPhysicalDeviceSubgroupSizeControlProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.minSubgroupSize, v.maxSubgroupSize, v.maxComputeWorkgroupSubgroups, v.requiredSubgroupSizeStages);
    }
};
template <> struct Listed<VkPipelineShaderStageRequiredSubgroupSizeCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_REQUIRED_SUBGROUP_SIZE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.requiredSubgroupSize);
    }
};
template <> struct Listed<VkMemoryOpaqueCaptureAddressAllocateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_OPAQUE_CAPTURE_ADDRESS_ALLOCATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.opaqueCaptureAddress);
    }
};
template <> struct Listed<VkDeviceMemoryOpaqueCaptureAddressInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_MEMORY_OPAQUE_CAPTURE_ADDRESS_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.memory);
    }
};
template <> struct Listed<VkPhysicalDeviceLineRasterizationFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LINE_RASTERIZATION_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.rectangularLines, v.bresenhamLines, v.smoothLines, v.stippledRectangularLines, v.stippledBresenhamLines);
        c(v.stippledSmoothLines);
    }
};
template <> struct Listed<VkPhysicalDeviceLineRasterizationProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LINE_RASTERIZATION_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.lineSubPixelPrecisionBits);
    }
};
template <> struct Listed<VkPipelineRasterizationLineStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_LINE_STATE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.lineRasterizationMode, v.stippledLineEnable, v.lineStippleFactor, v.lineStipplePattern);
    }
};
template <> struct Listed<VkPhysicalDevicePipelineCreationCacheControlFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_CREATION_CACHE_CONTROL_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.pipelineCreationCacheControl);
    }
};
template <> struct Listed<VkPhysicalDeviceToolProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.fixed(v.name);
        c.fixed(v.version);
        c(v.purposes);
        c.fixed(v.description);
        c.fixed(v.layer);
    }
};
template <> struct Listed<VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ZERO_INITIALIZE_WORKGROUP_MEMORY_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderZeroInitializeWorkgroupMemory);
    }
};
template <> struct Listed<VkPhysicalDeviceRobustness2FeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.robustBufferAccess2, v.robustImageAccess2, v.nullDescriptor);
    }
};
template <> struct Listed<VkPhysicalDeviceRobustness2PropertiesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_PROPERTIES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.robustStorageBufferAccessSizeAlignment, v.robustUniformBufferAccessSizeAlignment);
    }
};
template <> struct Listed<VkPhysicalDeviceImageRobustnessFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ROBUSTNESS_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.robustImageAccess);
    }
};
template <> struct Listed<VkBufferCopy2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_COPY_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcOffset, v.dstOffset, v.size);
    }
};
template <> struct Listed<VkImageCopy2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_COPY_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcSubresource, v.srcOffset, v.dstSubresource, v.dstOffset, v.extent);
    }
};
template <> struct Listed<VkImageBlit2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_BLIT_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcSubresource);
        c.fixed(v.srcOffsets);
        c(v.dstSubresource);
        c.fixed(v.dstOffsets);
    }
};
template <> struct Listed<VkBufferImageCopy2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.bufferOffset, v.bufferRowLength, v.bufferImageHeight, v.imageSubresource, v.imageOffset, v.imageExtent);
    }
};
template <> struct Listed<VkImageResolve2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_RESOLVE_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcSubresource, v.srcOffset, v.dstSubresource, v.dstOffset, v.extent);
    }
};
template <> struct Listed<VkCopyBufferInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcBuffer, v.dstBuffer);
        c.length(v.regionCount);
        c.many(v.pRegions, v.regionCount);
    }
};
template <> struct Listed<VkCopyImageInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COPY_IMAGE_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcImage, v.srcImageLayout, v.dstImage, v.dstImageLayout);
        c.length(v.regionCount);
        c.many(v.pRegions, v.regionCount);
    }
};
template <> struct Listed<VkBlitImageInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BLIT_IMAGE_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcImage, v.srcImageLayout, v.dstImage, v.dstImageLayout);
        c.length(v.regionCount);
        c.many(v.pRegions, v.regionCount);
        c(v.filter);
    }
};
template <> struct Listed<VkCopyBufferToImageInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcBuffer, v.dstImage, v.dstImageLayout);
        c.length(v.regionCount);
        c.many(v.pRegions, v.regionCount);
    }
};
template <> struct Listed<VkCopyImageToBufferInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COPY_IMAGE_TO_BUFFER_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcImage, v.srcImageLayout, v.dstBuffer);
        c.length(v.regionCount);
        c.many(v.pRegions, v.regionCount);
    }
};
template <> struct Listed<VkResolveImageInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RESOLVE_IMAGE_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcImage, v.srcImageLayout, v.dstImage, v.dstImageLayout);
        c.length(v.regionCount);
        c.many(v.pRegions, v.regionCount);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderTerminateInvocationFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_TERMINATE_INVOCATION_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderTerminateInvocation);
    }
};
template <> struct Listed<VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MUTABLE_DESCRIPTOR_TYPE_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.mutableDescriptorType);
    }
};
template <> struct Listed<VkMutableDescriptorTypeListEXT> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.descriptorTypeCount);
        c.many(v.pDescriptorTypes, v.descriptorTypeCount);
    }
};
template <> struct Listed<VkMutableDescriptorTypeCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MUTABLE_DESCRIPTOR_TYPE_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.mutableDescriptorTypeListCount);
        c.many(v.pMutableDescriptorTypeLists, v.mutableDescriptorTypeListCount);
    }
};
template <> struct Listed<VkMemoryBarrier2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcStageMask, v.srcAccessMask, v.dstStageMask, v.dstAccessMask);
    }
};
template <> struct Listed<VkImageMemoryBarrier2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
    using Chain = Types<VkSampleLocationsInfoEXT, VkMemoryBarrierAccessFlags3KHR, VkExternalMemoryAcquireUnmodifiedEXT>;
    static void each(auto& c, auto& v) {
        c(v.srcStageMask, v.srcAccessMask, v.dstStageMask, v.dstAccessMask, v.oldLayout, v.newLayout);
        c(v.srcQueueFamilyIndex, v.dstQueueFamilyIndex, v.image, v.subresourceRange);
    }
};
template <> struct Listed<VkBufferMemoryBarrier2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2;
    using Chain = Types<VkMemoryBarrierAccessFlags3KHR, VkExternalMemoryAcquireUnmodifiedEXT>;
    static void each(auto& c, auto& v) {
        c(v.srcStageMask, v.srcAccessMask, v.dstStageMask, v.dstAccessMask, v.srcQueueFamilyIndex, v.dstQueueFamilyIndex);
        c(v.buffer, v.offset, v.size);
    }
};
template <> struct Listed<VkDependencyInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.dependencyFlags);
        c.length(v.memoryBarrierCount);
        c.many(v.pMemoryBarriers, v.memoryBarrierCount);
        c.length(v.bufferMemoryBarrierCount);
        c.many(v.pBufferMemoryBarriers, v.bufferMemoryBarrierCount);
        c.length(v.imageMemoryBarrierCount);
        c.many(v.pImageMemoryBarriers, v.imageMemoryBarrierCount);
    }
};
template <> struct Listed<VkSemaphoreSubmitInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.semaphore, v.value, v.stageMask, v.deviceIndex);
    }
};
template <> struct Listed<VkCommandBufferSubmitInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.commandBuffer, v.deviceMask);
    }
};
template <> struct Listed<VkSubmitInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBMIT_INFO_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.waitSemaphoreInfoCount);
        c.many(v.pWaitSemaphoreInfos, v.waitSemaphoreInfoCount);
        c.length(v.commandBufferInfoCount);
        c.many(v.pCommandBufferInfos, v.commandBufferInfoCount);
        c.length(v.signalSemaphoreInfoCount);
        c.many(v.pSignalSemaphoreInfos, v.signalSemaphoreInfoCount);
    }
};
template <> struct Listed<VkPhysicalDeviceSynchronization2Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.synchronization2);
    }
};
template <> struct Listed<VkPhysicalDeviceHostImageCopyFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_IMAGE_COPY_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.hostImageCopy);
    }
};
template <> struct Listed<VkPhysicalDeviceHostImageCopyProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_IMAGE_COPY_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.copySrcLayoutCount);
        c.maybe_many(v.pCopySrcLayouts, v.copySrcLayoutCount);
        c.length(v.copyDstLayoutCount);
        c.maybe_many(v.pCopyDstLayouts, v.copyDstLayoutCount);
        c.fixed(v.optimalTilingLayoutUUID);
        c(v.identicalMemoryTypeRequirements);
    }
};
template <> struct Listed<VkCopyImageToImageInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COPY_IMAGE_TO_IMAGE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.srcImage, v.srcImageLayout, v.dstImage, v.dstImageLayout);
        c.length(v.regionCount);
        c.many(v.pRegions, v.regionCount);
    }
};
template <> struct Listed<VkHostImageLayoutTransitionInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_HOST_IMAGE_LAYOUT_TRANSITION_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.image, v.oldLayout, v.newLayout, v.subresourceRange);
    }
};
template <> struct Listed<VkSubresourceHostMemcpySize> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBRESOURCE_HOST_MEMCPY_SIZE;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.size);
    }
};
template <> struct Listed<VkHostImageCopyDevicePerformanceQuery> {
    static constexpr auto type = VK_STRUCTURE_TYPE_HOST_IMAGE_COPY_DEVICE_PERFORMANCE_QUERY;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.optimalDeviceAccess, v.identicalMemoryLayout);
    }
};
template <> struct Listed<VkPhysicalDevicePipelineProtectedAccessFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_PROTECTED_ACCESS_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.pipelineProtectedAccess);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderIntegerDotProductFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INTEGER_DOT_PRODUCT_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderIntegerDotProduct);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderIntegerDotProductProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_INTEGER_DOT_PRODUCT_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.integerDotProduct8BitUnsignedAccelerated, v.integerDotProduct8BitSignedAccelerated);
        c(v.integerDotProduct8BitMixedSignednessAccelerated, v.integerDotProduct4x8BitPackedUnsignedAccelerated);
        c(v.integerDotProduct4x8BitPackedSignedAccelerated, v.integerDotProduct4x8BitPackedMixedSignednessAccelerated);
        c(v.integerDotProduct16BitUnsignedAccelerated, v.integerDotProduct16BitSignedAccelerated);
        c(v.integerDotProduct16BitMixedSignednessAccelerated, v.integerDotProduct32BitUnsignedAccelerated);
        c(v.integerDotProduct32BitSignedAccelerated, v.integerDotProduct32BitMixedSignednessAccelerated);
        c(v.integerDotProduct64BitUnsignedAccelerated, v.integerDotProduct64BitSignedAccelerated);
        c(v.integerDotProduct64BitMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating8BitUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating8BitSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating8BitMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating4x8BitPackedUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating4x8BitPackedSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating4x8BitPackedMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating16BitUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating16BitSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating16BitMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating32BitUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating32BitSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating32BitMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating64BitUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating64BitSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating64BitMixedSignednessAccelerated);
    }
};
template <> struct Listed<VkFormatProperties3> {
    static constexpr auto type = VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_3;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.linearTilingFeatures, v.optimalTilingFeatures, v.bufferFeatures);
    }
};
template <> struct Listed<VkPipelineRenderingCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.viewMask);
        c.length(v.colorAttachmentCount);
        c.maybe_many(v.pColorAttachmentFormats, v.colorAttachmentCount);
        c(v.depthAttachmentFormat, v.stencilAttachmentFormat);
    }
};
template <> struct Listed<VkRenderingInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDERING_INFO;
    using Chain = Types<VkDeviceGroupRenderPassBeginInfo, VkMultisampledRenderToSingleSampledInfoEXT,
        VkRenderingFragmentShadingRateAttachmentInfoKHR>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.renderArea, v.layerCount, v.viewMask);
        c.length(v.colorAttachmentCount);
        c.many(v.pColorAttachments, v.colorAttachmentCount);
        c.maybe_one(v.pDepthAttachment);
        c.maybe_one(v.pStencilAttachment);
    }
};
template <> struct Listed<VkRenderingAttachmentInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
    using Chain = Types<VkAttachmentFeedbackLoopInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.imageView, v.imageLayout, v.resolveMode, v.resolveImageView, v.resolveImageLayout, v.loadOp, v.storeOp);
        c(v.clearValue);
    }
};
template <> struct Listed<VkPhysicalDeviceDynamicRenderingFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.dynamicRendering);
    }
};
template <> struct Listed<VkCommandBufferInheritanceRenderingInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_RENDERING_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.viewMask);
        c.length(v.colorAttachmentCount);
        c.many(v.pColorAttachmentFormats, v.colorAttachmentCount);
        c(v.depthAttachmentFormat, v.stencilAttachmentFormat, v.rasterizationSamples);
    }
};
template <> struct Listed<VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.rasterizationOrderColorAttachmentAccess, v.rasterizationOrderDepthAttachmentAccess);
        c(v.rasterizationOrderStencilAttachmentAccess);
    }
};
template <> struct Listed<VkImageSubresource2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_SUBRESOURCE_2;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.imageSubresource);
    }
};
template <> struct Listed<VkSubresourceLayout2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBRESOURCE_LAYOUT_2;
    using Chain = Types<VkSubresourceHostMemcpySize>;
    static void each(auto& c, auto& v) {
        c(v.subresourceLayout);
    }
};
template <> struct Listed<VkPhysicalDevicePipelineRobustnessFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_ROBUSTNESS_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.pipelineRobustness);
    }
};
template <> struct Listed<VkPipelineRobustnessCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_ROBUSTNESS_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.storageBuffers, v.uniformBuffers, v.vertexInputs, v.images);
    }
};
template <> struct Listed<VkPhysicalDevicePipelineRobustnessProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_ROBUSTNESS_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.defaultRobustnessStorageBuffers, v.defaultRobustnessUniformBuffers, v.defaultRobustnessVertexInputs);
        c(v.defaultRobustnessImages);
    }
};
template <> struct Listed<VkPhysicalDeviceDepthClampZeroOneFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLAMP_ZERO_ONE_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.depthClampZeroOne);
    }
};
template <> struct Listed<VkDeviceImageSubresourceInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_IMAGE_SUBRESOURCE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.one(v.pCreateInfo);
        c.one(v.pSubresource);
    }
};
template <> struct Listed<VkMemoryMapInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_MAP_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.memory, v.offset, v.size);
    }
};
template <> struct Listed<VkMemoryUnmapInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_UNMAP_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.memory);
    }
};
template <> struct Listed<VkBindMemoryStatus> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BIND_MEMORY_STATUS;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.one(v.pResult);
    }
};
template <> struct Listed<VkBindDescriptorSetsInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BIND_DESCRIPTOR_SETS_INFO;
    using Chain = Types<VkPipelineLayoutCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.stageFlags, v.layout, v.firstSet);
        c.length(v.descriptorSetCount);
        c.many(v.pDescriptorSets, v.descriptorSetCount);
        c.length(v.dynamicOffsetCount);
        c.maybe_many(v.pDynamicOffsets, v.dynamicOffsetCount);
    }
};
template <> struct Listed<VkPushConstantsInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PUSH_CONSTANTS_INFO;
    using Chain = Types<VkPipelineLayoutCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.layout, v.stageFlags, v.offset);
        c.length(v.size);
        c.bytes(v.pValues, v.size);
    }
};
template <> struct Listed<VkPushDescriptorSetInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PUSH_DESCRIPTOR_SET_INFO;
    using Chain = Types<VkPipelineLayoutCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.stageFlags, v.layout, v.set);
        c.length(v.descriptorWriteCount);
        c.many(v.pDescriptorWrites, v.descriptorWriteCount);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderSubgroupRotateFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_ROTATE_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderSubgroupRotate, v.shaderSubgroupRotateClustered);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderExpectAssumeFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_EXPECT_ASSUME_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderExpectAssume);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderFloatControls2Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT_CONTROLS_2_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderFloatControls2);
    }
};
template <> struct Listed<VkPhysicalDeviceDynamicRenderingLocalReadFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_LOCAL_READ_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.dynamicRenderingLocalRead);
    }
};
template <> struct Listed<VkRenderingAttachmentLocationInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_LOCATION_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.colorAttachmentCount);
        c.maybe_many(v.pColorAttachmentLocations, v.colorAttachmentCount);
    }
};
template <> struct Listed<VkRenderingInputAttachmentIndexInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDERING_INPUT_ATTACHMENT_INDEX_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.colorAttachmentCount);
        c.maybe_many(v.pColorAttachmentInputIndices, v.colorAttachmentCount);
        c.maybe_one(v.pDepthInputAttachmentIndex);
        c.maybe_one(v.pStencilInputAttachmentIndex);
    }
};
template <> struct Listed<VkDeviceAddressRangeKHR> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.address, v.size);
    }
};
template <> struct Listed<VkOffset2D> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.x, v.y);
    }
};
template <> struct Listed<VkOffset3D> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.x, v.y, v.z);
    }
};
template <> struct Listed<VkExtent2D> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.width, v.height);
    }
};
template <> struct Listed<VkExtent3D> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.width, v.height, v.depth);
    }
};
template <> struct Listed<VkViewport> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.x, v.y, v.width, v.height, v.minDepth, v.maxDepth);
    }
};
template <> struct Listed<VkRect2D> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.offset, v.extent);
    }
};
template <> struct Listed<VkClearRect> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.rect, v.baseArrayLayer, v.layerCount);
    }
};
template <> struct Listed<VkComponentMapping> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.r, v.g, v.b, v.a);
    }
};
template <> struct Listed<VkPhysicalDeviceProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.apiVersion, v.driverVersion, v.vendorID, v.deviceID, v.deviceType);
        c.fixed(v.deviceName);
        c.fixed(v.pipelineCacheUUID);
        c(v.limits, v.sparseProperties);
    }
};
template <> struct Listed<VkPhysicalDeviceLimits> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxImageDimension1D, v.maxImageDimension2D, v.maxImageDimension3D, v.maxImageDimensionCube);
        c(v.maxImageArrayLayers, v.maxTexelBufferElements, v.maxUniformBufferRange, v.maxStorageBufferRange);
        c(v.maxPushConstantsSize, v.maxMemoryAllocationCount, v.maxSamplerAllocationCount, v.bufferImageGranularity);
        c(v.sparseAddressSpaceSize, v.maxBoundDescriptorSets, v.maxPerStageDescriptorSamplers);
        c(v.maxPerStageDescriptorUniformBuffers, v.maxPerStageDescriptorStorageBuffers);
        c(v.maxPerStageDescriptorSampledImages, v.maxPerStageDescriptorStorageImages);
        c(v.maxPerStageDescriptorInputAttachments, v.maxPerStageResources, v.maxDescriptorSetSamplers);
        c(v.maxDescriptorSetUniformBuffers, v.maxDescriptorSetUniformBuffersDynamic, v.maxDescriptorSetStorageBuffers);
        c(v.maxDescriptorSetStorageBuffersDynamic, v.maxDescriptorSetSampledImages, v.maxDescriptorSetStorageImages);
        c(v.maxDescriptorSetInputAttachments, v.maxVertexInputAttributes, v.maxVertexInputBindings);
        c(v.maxVertexInputAttributeOffset, v.maxVertexInputBindingStride, v.maxVertexOutputComponents);
        c(v.maxTessellationGenerationLevel, v.maxTessellationPatchSize, v.maxTessellationControlPerVertexInputComponents);
        c(v.maxTessellationControlPerVertexOutputComponents, v.maxTessellationControlPerPatchOutputComponents);
        c(v.maxTessellationControlTotalOutputComponents, v.maxTessellationEvaluationInputComponents);
        c(v.maxTessellationEvaluationOutputComponents, v.maxGeometryShaderInvocations, v.maxGeometryInputComponents);
        c(v.maxGeometryOutputComponents, v.maxGeometryOutputVertices, v.maxGeometryTotalOutputComponents);
        c(v.maxFragmentInputComponents, v.maxFragmentOutputAttachments, v.maxFragmentDualSrcAttachments);
        c(v.maxFragmentCombinedOutputResources, v.maxComputeSharedMemorySize);
        c.fixed(v.maxComputeWorkGroupCount);
        c(v.maxComputeWorkGroupInvocations);
        c.fixed(v.maxComputeWorkGroupSize);
        c(v.subPixelPrecisionBits, v.subTexelPrecisionBits, v.mipmapPrecisionBits, v.maxDrawIndexedIndexValue);
        c(v.maxDrawIndirectCount, v.maxSamplerLodBias, v.maxSamplerAnisotropy, v.maxViewports);
        c.fixed(v.maxViewportDimensions);
        c.fixed(v.viewportBoundsRange);
        c(v.viewportSubPixelBits, v.minMemoryMapAlignment, v.minTexelBufferOffsetAlignment);
        c(v.minUniformBufferOffsetAlignment, v.minStorageBufferOffsetAlignment, v.minTexelOffset, v.maxTexelOffset);
        c(v.minTexelGatherOffset, v.maxTexelGatherOffset, v.minInterpolationOffset, v.maxInterpolationOffset);
        c(v.subPixelInterpolationOffsetBits, v.maxFramebufferWidth, v.maxFramebufferHeight, v.maxFramebufferLayers);
        c(v.framebufferColorSampleCounts, v.framebufferDepthSampleCounts, v.framebufferStencilSampleCounts);
        c(v.framebufferNoAttachmentsSampleCounts, v.maxColorAttachments, v.sampledImageColorSampleCounts);
        c(v.sampledImageIntegerSampleCounts, v.sampledImageDepthSampleCounts, v.sampledImageStencilSampleCounts);
        c(v.storageImageSampleCounts, v.maxSampleMaskWords, v.timestampComputeAndGraphics, v.timestampPeriod);
        c(v.maxClipDistances, v.maxCullDistances, v.maxCombinedClipAndCullDistances, v.discreteQueuePriorities);
        c.fixed(v.pointSizeRange);
        c.fixed(v.lineWidthRange);
        c(v.pointSizeGranularity, v.lineWidthGranularity, v.strictLines, v.standardSampleLocations);
        c(v.optimalBufferCopyOffsetAlignment, v.optimalBufferCopyRowPitchAlignment, v.nonCoherentAtomSize);
    }
};
template <> struct Listed<VkPhysicalDeviceSparseProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.residencyStandard2DBlockShape, v.residencyStandard2DMultisampleBlockShape, v.residencyStandard3DBlockShape);
        c(v.residencyAlignedMipSize, v.residencyNonResidentStrict);
    }
};
template <> struct Listed<VkExtensionProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.fixed(v.extensionName);
        c(v.specVersion);
    }
};
template <> struct Listed<VkLayerProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.fixed(v.layerName);
        c(v.specVersion, v.implementationVersion);
        c.fixed(v.description);
    }
};
template <> struct Listed<VkApplicationInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.maybe_text(v.pApplicationName);
        c(v.applicationVersion);
        c.maybe_text(v.pEngineName);
        c(v.engineVersion, v.apiVersion);
    }
};
template <> struct Listed<VkDeviceQueueCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    using Chain = Types<VkDeviceQueueGlobalPriorityCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.queueFamilyIndex);
        c.length(v.queueCount);
        c.many(v.pQueuePriorities, v.queueCount);
    }
};
template <> struct Listed<VkDeviceCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    using Chain = Types<VkDevicePrivateDataCreateInfo, VkPhysicalDevicePrivateDataFeatures, VkPhysicalDeviceFeatures2,
        VkPhysicalDeviceVariablePointersFeatures, VkPhysicalDeviceMultiviewFeatures, VkDeviceGroupDeviceCreateInfo,
        VkPhysicalDevice16BitStorageFeatures, VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures,
        VkPhysicalDeviceSamplerYcbcrConversionFeatures, VkPhysicalDeviceInlineUniformBlockFeatures,
        VkPhysicalDeviceMaintenance4Features, VkPhysicalDeviceMaintenance5Features, VkPhysicalDeviceMaintenance6Features,
        VkPhysicalDeviceShaderDrawParametersFeatures, VkPhysicalDeviceShaderFloat16Int8Features,
        VkPhysicalDeviceHostQueryResetFeatures, VkPhysicalDeviceGlobalPriorityQueryFeatures,
        VkPhysicalDeviceDescriptorIndexingFeatures, VkPhysicalDeviceTimelineSemaphoreFeatures,
        VkPhysicalDevice8BitStorageFeatures, VkPhysicalDeviceVulkanMemoryModelFeatures,
        VkPhysicalDeviceShaderAtomicInt64Features, VkPhysicalDeviceVertexAttributeDivisorFeatures,
        VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR, VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR,
        VkPhysicalDeviceScalarBlockLayoutFeatures, VkPhysicalDeviceUniformBufferStandardLayoutFeatures,
        VkPhysicalDeviceBufferDeviceAddressFeatures, VkPhysicalDeviceImagelessFramebufferFeatures,
        VkPhysicalDeviceTextureCompressionASTCHDRFeatures, VkPhysicalDeviceIndexTypeUint8Features,
        VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures, VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures,
        VkPhysicalDeviceSubgroupSizeControlFeatures, VkPhysicalDeviceLineRasterizationFeatures,
        VkPhysicalDevicePipelineCreationCacheControlFeatures, VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures,
        VkPhysicalDeviceRobustness2FeaturesKHR, VkPhysicalDeviceImageRobustnessFeatures,
        VkPhysicalDeviceShaderTerminateInvocationFeatures, VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT,
        VkPhysicalDeviceSynchronization2Features, VkPhysicalDeviceHostImageCopyFeatures,
        VkPhysicalDevicePipelineProtectedAccessFeatures, VkPhysicalDeviceShaderIntegerDotProductFeatures,
        VkPhysicalDeviceDynamicRenderingFeatures, VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT,
        VkPhysicalDevicePipelineRobustnessFeatures, VkPhysicalDeviceDepthClampZeroOneFeaturesKHR,
        VkPhysicalDeviceShaderSubgroupRotateFeatures, VkPhysicalDeviceShaderExpectAssumeFeatures,
        VkPhysicalDeviceShaderFloatControls2Features, VkPhysicalDeviceDynamicRenderingLocalReadFeatures,
        VkPhysicalDeviceProtectedMemoryFeatures, VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT,
        VkPhysicalDeviceMaintenance7FeaturesKHR, VkPhysicalDeviceMaintenance8FeaturesKHR,
        VkPhysicalDeviceMaintenance9FeaturesKHR, VkPhysicalDeviceConditionalRenderingFeaturesEXT,
        VkPhysicalDeviceShaderAtomicFloatFeaturesEXT, VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT,
        VkPhysicalDeviceTransformFeedbackFeaturesEXT, VkPhysicalDeviceMeshShaderFeaturesEXT,
        VkPhysicalDeviceDepthClipEnableFeaturesEXT, VkPhysicalDeviceYcbcrImageArraysFeaturesEXT,
        VkPhysicalDeviceShaderClockFeaturesKHR, VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT,
        VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT, VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT,
        VkPhysicalDeviceVulkan11Features, VkPhysicalDeviceVulkan12Features, VkPhysicalDeviceVulkan13Features,
        VkPhysicalDeviceVulkan14Features, VkPhysicalDeviceCustomBorderColorFeaturesEXT,
        VkPhysicalDeviceBorderColorSwizzleFeaturesEXT, VkPhysicalDeviceExtendedDynamicStateFeaturesEXT,
        VkPhysicalDeviceExtendedDynamicState2FeaturesEXT, VkPhysicalDeviceExtendedDynamicState3FeaturesEXT,
        VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR,
        VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR, VkPhysicalDevice4444FormatsFeaturesEXT,
        VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT, VkPhysicalDeviceFragmentShadingRateFeaturesKHR,
        VkPhysicalDeviceImage2DViewOf3DFeaturesEXT, VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT,
        VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT, VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT,
        VkPhysicalDeviceDepthClipControlFeaturesEXT, VkPhysicalDeviceDepthClampControlFeaturesEXT,
        VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT, VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR,
        VkPhysicalDeviceColorWriteEnableFeaturesEXT, VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR,
        VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT, VkPhysicalDeviceLegacyDitheringFeaturesEXT,
        VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT, VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT,
        VkPhysicalDeviceProvokingVertexFeaturesEXT, VkPhysicalDeviceImageViewMinLodFeaturesEXT,
        VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT, VkPhysicalDeviceNestedCommandBufferFeaturesEXT,
        VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT, VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT,
        VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT, VkPhysicalDeviceDepthBiasControlFeaturesEXT,
        VkPhysicalDeviceCooperativeMatrixFeaturesKHR, VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR,
        VkPhysicalDeviceShaderQuadControlFeaturesKHR, VkPhysicalDeviceShaderBfloat16FeaturesKHR,
        VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT, VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.queueCreateInfoCount);
        c.many(v.pQueueCreateInfos, v.queueCreateInfoCount);
        c.length(v.enabledLayerCount);
        c.texts(v.ppEnabledLayerNames, v.enabledLayerCount);
        c.length(v.enabledExtensionCount);
        c.texts(v.ppEnabledExtensionNames, v.enabledExtensionCount);
        c.maybe_one(v.pEnabledFeatures);
    }
};
template <> struct Listed<VkPhysicalDeviceFeatures> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.robustBufferAccess, v.fullDrawIndexUint32, v.imageCubeArray, v.independentBlend, v.geometryShader);
        c(v.tessellationShader, v.sampleRateShading, v.dualSrcBlend, v.logicOp, v.multiDrawIndirect);
        c(v.drawIndirectFirstInstance, v.depthClamp, v.depthBiasClamp, v.fillModeNonSolid, v.depthBounds, v.wideLines);
        c(v.largePoints, v.alphaToOne, v.multiViewport, v.samplerAnisotropy, v.textureCompressionETC2);
        c(v.textureCompressionASTC_LDR, v.textureCompressionBC, v.occlusionQueryPrecise, v.pipelineStatisticsQuery);
        c(v.vertexPipelineStoresAndAtomics, v.fragmentStoresAndAtomics, v.shaderTessellationAndGeometryPointSize);
        c(v.shaderImageGatherExtended, v.shaderStorageImageExtendedFormats, v.shaderStorageImageMultisample);
        c(v.shaderStorageImageReadWithoutFormat, v.shaderStorageImageWriteWithoutFormat);
        c(v.shaderUniformBufferArrayDynamicIndexing, v.shaderSampledImageArrayDynamicIndexing);
        c(v.shaderStorageBufferArrayDynamicIndexing, v.shaderStorageImageArrayDynamicIndexing, v.shaderClipDistance);
        c(v.shaderCullDistance, v.shaderFloat64, v.shaderInt64, v.shaderInt16, v.shaderResourceResidency);
        c(v.shaderResourceMinLod, v.sparseBinding, v.sparseResidencyBuffer, v.sparseResidencyImage2D);
        c(v.sparseResidencyImage3D, v.sparseResidency2Samples, v.sparseResidency4Samples, v.sparseResidency8Samples);
        c(v.sparseResidency16Samples, v.sparseResidencyAliased, v.variableMultisampleRate, v.inheritedQueries);
    }
};
template <> struct Listed<VkInstanceCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.maybe_one(v.pApplicationInfo);
        c.length(v.enabledLayerCount);
        c.texts(v.ppEnabledLayerNames, v.enabledLayerCount);
        c.length(v.enabledExtensionCount);
        c.texts(v.ppEnabledExtensionNames, v.enabledExtensionCount);
    }
};
template <> struct Listed<VkQueueFamilyProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.queueFlags, v.queueCount, v.timestampValidBits, v.minImageTransferGranularity);
    }
};
template <> struct Listed<VkPhysicalDeviceMemoryProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.memoryTypeCount);
        c.fixed(v.memoryTypes);
        c(v.memoryHeapCount);
        c.fixed(v.memoryHeaps);
    }
};
template <> struct Listed<VkMemoryType> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.propertyFlags, v.heapIndex);
    }
};
template <> struct Listed<VkMemoryHeap> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.size, v.flags);
    }
};
template <> struct Listed<VkMemoryAllocateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    using Chain = Types<VkExportMemoryAllocateInfo, VkMemoryAllocateFlagsInfo, VkMemoryDedicatedAllocateInfo,
        VkMemoryOpaqueCaptureAddressAllocateInfo, VkImportMemoryResourceInfoMESA>;
    static void each(auto& c, auto& v) {
        c(v.allocationSize, v.memoryTypeIndex);
    }
};
template <> struct Listed<VkMemoryRequirements> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.size, v.alignment, v.memoryTypeBits);
    }
};
template <> struct Listed<VkSparseImageFormatProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.aspectMask, v.imageGranularity, v.flags);
    }
};
template <> struct Listed<VkSparseImageMemoryRequirements> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.formatProperties, v.imageMipTailFirstLod, v.imageMipTailSize, v.imageMipTailOffset, v.imageMipTailStride);
    }
};
template <> struct Listed<VkMappedMemoryRange> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.memory, v.offset, v.size);
    }
};
template <> struct Listed<VkFormatProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.linearTilingFeatures, v.optimalTilingFeatures, v.bufferFeatures);
    }
};
template <> struct Listed<VkImageFormatProperties> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxExtent, v.maxMipLevels, v.maxArrayLayers, v.sampleCounts, v.maxResourceSize);
    }
};
template <> struct Listed<VkDescriptorBufferInfo> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.buffer, v.offset, v.range);
    }
};
template <> struct Listed<VkDescriptorImageInfo> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.sampler, v.imageView, v.imageLayout);
    }
};
template <> struct Listed<VkWriteDescriptorSet> {
    static constexpr auto type = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    using Chain = Types<VkWriteDescriptorSetInlineUniformBlock>;
    static void each(auto& c, auto& v) {
        c(v.dstSet, v.dstBinding, v.dstArrayElement);
        c.length(v.descriptorCount);
        c(v.descriptorType);
        c.maybe_many(v.pImageInfo, v.descriptorCount);
        c.maybe_many(v.pBufferInfo, v.descriptorCount);
        c.maybe_many(v.pTexelBufferView, v.descriptorCount);
    }
};
template <> struct Listed<VkCopyDescriptorSet> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COPY_DESCRIPTOR_SET;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcSet, v.srcBinding, v.srcArrayElement, v.dstSet, v.dstBinding, v.dstArrayElement, v.descriptorCount);
    }
};
template <> struct Listed<VkBufferCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    using Chain = Types<VkBufferUsageFlags2CreateInfo, VkExternalMemoryBufferCreateInfo,
        VkBufferOpaqueCaptureAddressCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.size, v.usage, v.sharingMode);
        c.length(v.queueFamilyIndexCount);
        c.maybe_many(v.pQueueFamilyIndices, v.queueFamilyIndexCount, v.sharingMode == VK_SHARING_MODE_CONCURRENT);
    }
};
template <> struct Listed<VkBufferViewCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO;
    using Chain = Types<VkBufferUsageFlags2CreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.buffer, v.format, v.offset, v.range);
    }
};
template <> struct Listed<VkImageSubresource> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.aspectMask, v.mipLevel, v.arrayLayer);
    }
};
template <> struct Listed<VkImageSubresourceLayers> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.aspectMask, v.mipLevel, v.baseArrayLayer, v.layerCount);
    }
};
template <> struct Listed<VkImageSubresourceRange> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.aspectMask, v.baseMipLevel, v.levelCount, v.baseArrayLayer, v.layerCount);
    }
};
template <> struct Listed<VkMemoryBarrier> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcAccessMask, v.dstAccessMask);
    }
};
template <> struct Listed<VkBufferMemoryBarrier> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
    using Chain = Types<VkExternalMemoryAcquireUnmodifiedEXT>;
    static void each(auto& c, auto& v) {
        c(v.srcAccessMask, v.dstAccessMask, v.srcQueueFamilyIndex, v.dstQueueFamilyIndex, v.buffer, v.offset, v.size);
    }
};
template <> struct Listed<VkImageMemoryBarrier> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    using Chain = Types<VkSampleLocationsInfoEXT, VkExternalMemoryAcquireUnmodifiedEXT>;
    static void each(auto& c, auto& v) {
        c(v.srcAccessMask, v.dstAccessMask, v.oldLayout, v.newLayout, v.srcQueueFamilyIndex, v.dstQueueFamilyIndex);
        c(v.image, v.subresourceRange);
    }
};
template <> struct Listed<VkImageCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    using Chain = Types<VkExternalMemoryImageCreateInfo, VkImageFormatListCreateInfo, VkImageStencilUsageCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.imageType, v.format, v.extent, v.mipLevels, v.arrayLayers, v.samples, v.tiling, v.usage);
        c(v.sharingMode);
        c.length(v.queueFamilyIndexCount);
        c.maybe_many(v.pQueueFamilyIndices, v.queueFamilyIndexCount, v.sharingMode == VK_SHARING_MODE_CONCURRENT);
        c(v.initialLayout);
    }
};
template <> struct Listed<VkSubresourceLayout> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.offset, v.size, v.rowPitch, v.arrayPitch, v.depthPitch);
    }
};
template <> struct Listed<VkImageViewCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    using Chain = Types<VkImageViewUsageCreateInfo, VkSamplerYcbcrConversionInfo, VkImageViewSlicedCreateInfoEXT,
        VkImageViewMinLodCreateInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.image, v.viewType, v.format, v.components, v.subresourceRange);
    }
};
template <> struct Listed<VkBufferCopy> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcOffset, v.dstOffset, v.size);
    }
};
template <> struct Listed<VkSparseMemoryBind> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.resourceOffset, v.size, v.memory, v.memoryOffset, v.flags);
    }
};
template <> struct Listed<VkSparseImageMemoryBind> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.subresource, v.offset, v.extent, v.memory, v.memoryOffset, v.flags);
    }
};
template <> struct Listed<VkSparseBufferMemoryBindInfo> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.buffer);
        c.length(v.bindCount);
        c.many(v.pBinds, v.bindCount);
    }
};
template <> struct Listed<VkSparseImageOpaqueMemoryBindInfo> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.image);
        c.length(v.bindCount);
        c.many(v.pBinds, v.bindCount);
    }
};
template <> struct Listed<VkSparseImageMemoryBindInfo> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.image);
        c.length(v.bindCount);
        c.many(v.pBinds, v.bindCount);
    }
};
template <> struct Listed<VkBindSparseInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_BIND_SPARSE_INFO;
    using Chain = Types<VkDeviceGroupBindSparseInfo, VkTimelineSemaphoreSubmitInfo>;
    static void each(auto& c, auto& v) {
        c.length(v.waitSemaphoreCount);
        c.many(v.pWaitSemaphores, v.waitSemaphoreCount);
        c.length(v.bufferBindCount);
        c.many(v.pBufferBinds, v.bufferBindCount);
        c.length(v.imageOpaqueBindCount);
        c.many(v.pImageOpaqueBinds, v.imageOpaqueBindCount);
        c.length(v.imageBindCount);
        c.many(v.pImageBinds, v.imageBindCount);
        c.length(v.signalSemaphoreCount);
        c.many(v.pSignalSemaphores, v.signalSemaphoreCount);
    }
};
template <> struct Listed<VkImageCopy> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcSubresource, v.srcOffset, v.dstSubresource, v.dstOffset, v.extent);
    }
};
template <> struct Listed<VkImageBlit> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcSubresource);
        c.fixed(v.srcOffsets);
        c(v.dstSubresource);
        c.fixed(v.dstOffsets);
    }
};
template <> struct Listed<VkBufferImageCopy> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.bufferOffset, v.bufferRowLength, v.bufferImageHeight, v.imageSubresource, v.imageOffset, v.imageExtent);
    }
};
template <> struct Listed<VkImageResolve> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcSubresource, v.srcOffset, v.dstSubresource, v.dstOffset, v.extent);
    }
};
template <> struct Listed<VkShaderModuleCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.codeSize);
        c.many(v.pCode, v.codeSize / 4);
    }
};
template <> struct Listed<VkDescriptorSetLayoutBinding> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.binding, v.descriptorType);
        c.length(v.descriptorCount);
        c(v.stageFlags);
        c.maybe_many(v.pImmutableSamplers, v.descriptorCount);
    }
};
template <> struct Listed<VkDescriptorSetLayoutCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    using Chain = Types<VkDescriptorSetLayoutBindingFlagsCreateInfo, VkMutableDescriptorTypeCreateInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.bindingCount);
        c.many(v.pBindings, v.bindingCount);
    }
};
template <> struct Listed<VkDescriptorPoolSize> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.type, v.descriptorCount);
    }
};
template <> struct Listed<VkDescriptorPoolCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    using Chain = Types<VkDescriptorPoolInlineUniformBlockCreateInfo, VkMutableDescriptorTypeCreateInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.maxSets);
        c.length(v.poolSizeCount);
        c.many(v.pPoolSizes, v.poolSizeCount);
    }
};
template <> struct Listed<VkDescriptorSetAllocateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    using Chain = Types<VkDescriptorSetVariableDescriptorCountAllocateInfo>;
    static void each(auto& c, auto& v) {
        c(v.descriptorPool);
        c.length(v.descriptorSetCount);
        c.many(v.pSetLayouts, v.descriptorSetCount);
    }
};
template <> struct Listed<VkSpecializationMapEntry> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.constantID, v.offset, v.size);
    }
};
template <> struct Listed<VkSpecializationInfo> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.mapEntryCount);
        c.many(v.pMapEntries, v.mapEntryCount);
        c.length(v.dataSize);
        c.bytes(v.pData, v.dataSize);
    }
};
template <> struct Listed<VkPipelineShaderStageCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    using Chain = Types<VkPipelineShaderStageRequiredSubgroupSizeCreateInfo, VkPipelineRobustnessCreateInfo,
        VkShaderModuleCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.stage, v.module);
        c.text(v.pName);
        c.maybe_one(v.pSpecializationInfo);
    }
};
template <> struct Listed<VkComputePipelineCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    using Chain = Types<VkPipelineCreateFlags2CreateInfo, VkPipelineCreationFeedbackCreateInfo,
        VkPipelineRobustnessCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.stage, v.layout, v.basePipelineHandle, v.basePipelineIndex);
    }
};
template <> struct Listed<VkVertexInputBindingDescription> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.binding, v.stride, v.inputRate);
    }
};
template <> struct Listed<VkVertexInputAttributeDescription> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.location, v.binding, v.format, v.offset);
    }
};
template <> struct Listed<VkPipelineVertexInputStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    using Chain = Types<VkPipelineVertexInputDivisorStateCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.vertexBindingDescriptionCount);
        c.many(v.pVertexBindingDescriptions, v.vertexBindingDescriptionCount);
        c.length(v.vertexAttributeDescriptionCount);
        c.many(v.pVertexAttributeDescriptions, v.vertexAttributeDescriptionCount);
    }
};
template <> struct Listed<VkPipelineInputAssemblyStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.topology, v.primitiveRestartEnable);
    }
};
template <> struct Listed<VkPipelineTessellationStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO;
    using Chain = Types<VkPipelineTessellationDomainOriginStateCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.patchControlPoints);
    }
};
template <> struct Listed<VkPipelineViewportStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    using Chain = Types<VkPipelineViewportDepthClipControlCreateInfoEXT, VkPipelineViewportDepthClampControlCreateInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.viewportCount);
        c.maybe_many(v.pViewports, v.viewportCount);
        c.length(v.scissorCount);
        c.maybe_many(v.pScissors, v.scissorCount);
    }
};
template <> struct Listed<VkPipelineRasterizationStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    using Chain = Types<VkPipelineRasterizationLineStateCreateInfo, VkPipelineRasterizationConservativeStateCreateInfoEXT,
        VkPipelineRasterizationStateStreamCreateInfoEXT, VkPipelineRasterizationDepthClipStateCreateInfoEXT,
        VkPipelineRasterizationProvokingVertexStateCreateInfoEXT, VkDepthBiasRepresentationInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.depthClampEnable, v.rasterizerDiscardEnable, v.polygonMode, v.cullMode, v.frontFace);
        c(v.depthBiasEnable, v.depthBiasConstantFactor, v.depthBiasClamp, v.depthBiasSlopeFactor, v.lineWidth);
    }
};
template <> struct Listed<VkPipelineMultisampleStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    using Chain = Types<VkPipelineSampleLocationsStateCreateInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.rasterizationSamples);
        c(v.sampleShadingEnable, v.minSampleShading);
        c.maybe_many(v.pSampleMask, (v.rasterizationSamples + 31) / 32);
        c(v.alphaToCoverageEnable, v.alphaToOneEnable);
    }
};
template <> struct Listed<VkPipelineColorBlendAttachmentState> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.blendEnable, v.srcColorBlendFactor, v.dstColorBlendFactor, v.colorBlendOp, v.srcAlphaBlendFactor);
        c(v.dstAlphaBlendFactor, v.alphaBlendOp, v.colorWriteMask);
    }
};
template <> struct Listed<VkPipelineColorBlendStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    using Chain = Types<VkPipelineColorBlendAdvancedStateCreateInfoEXT, VkPipelineColorWriteCreateInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.logicOpEnable, v.logicOp);
        c.length(v.attachmentCount);
        c.maybe_many(v.pAttachments, v.attachmentCount);
        c.fixed(v.blendConstants);
    }
};
template <> struct Listed<VkPipelineDynamicStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.dynamicStateCount);
        c.many(v.pDynamicStates, v.dynamicStateCount);
    }
};
template <> struct Listed<VkStencilOpState> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.failOp, v.passOp, v.depthFailOp, v.compareOp, v.compareMask, v.writeMask, v.reference);
    }
};
template <> struct Listed<VkPipelineDepthStencilStateCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.depthTestEnable, v.depthWriteEnable, v.depthCompareOp, v.depthBoundsTestEnable, v.stencilTestEnable);
        c(v.front, v.back, v.minDepthBounds, v.maxDepthBounds);
    }
};
template <> struct Listed<VkGraphicsPipelineCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    using Chain = Types<VkPipelineCreateFlags2CreateInfo, VkPipelineCreationFeedbackCreateInfo,
        VkPipelineRenderingCreateInfo, VkPipelineRobustnessCreateInfo, VkRenderingAttachmentLocationInfo,
        VkRenderingInputAttachmentIndexInfo, VkPipelineLibraryCreateInfoKHR,
        VkPipelineFragmentShadingRateStateCreateInfoKHR, VkGraphicsPipelineLibraryCreateInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.stageCount);
        c.maybe_many(v.pStages, v.stageCount);
        c.maybe_one(v.pVertexInputState);
        c.maybe_one(v.pInputAssemblyState);
        c.maybe_one(v.pTessellationState);
        c.maybe_one(v.pViewportState);
        c.maybe_one(v.pRasterizationState);
        c.maybe_one(v.pMultisampleState);
        c.maybe_one(v.pDepthStencilState);
        c.maybe_one(v.pColorBlendState);
        c.maybe_one(v.pDynamicState);
        c(v.layout, v.renderPass, v.subpass, v.basePipelineHandle, v.basePipelineIndex);
    }
};
template <> struct Listed<VkPipelineCacheCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.initialDataSize);
        c.bytes(v.pInitialData, v.initialDataSize);
    }
};
template <> struct Listed<VkPipelineCacheHeaderVersionOne> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.headerSize, v.headerVersion, v.vendorID, v.deviceID);
        c.fixed(v.pipelineCacheUUID);
    }
};
template <> struct Listed<VkPushConstantRange> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.stageFlags, v.offset, v.size);
    }
};
template <> struct Listed<VkPipelineLayoutCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.setLayoutCount);
        c.many(v.pSetLayouts, v.setLayoutCount);
        c.length(v.pushConstantRangeCount);
        c.many(v.pPushConstantRanges, v.pushConstantRangeCount);
    }
};
template <> struct Listed<VkSamplerCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    using Chain = Types<VkSamplerYcbcrConversionInfo, VkSamplerReductionModeCreateInfo,
        VkSamplerCustomBorderColorCreateInfoEXT, VkSamplerBorderColorComponentMappingCreateInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.magFilter, v.minFilter, v.mipmapMode, v.addressModeU, v.addressModeV, v.addressModeW, v.mipLodBias);
        c(v.anisotropyEnable, v.maxAnisotropy, v.compareEnable, v.compareOp, v.minLod, v.maxLod, v.borderColor);
        c(v.unnormalizedCoordinates);
    }
};
template <> struct Listed<VkCommandPoolCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.queueFamilyIndex);
    }
};
template <> struct Listed<VkCommandBufferAllocateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.commandPool, v.level);
        c.length(v.commandBufferCount);
    }
};
template <> struct Listed<VkCommandBufferInheritanceInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;
    using Chain = Types<VkCommandBufferInheritanceRenderingInfo, VkRenderingAttachmentLocationInfo,
        VkRenderingInputAttachmentIndexInfo, VkCommandBufferInheritanceConditionalRenderingInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.renderPass, v.subpass, v.framebuffer, v.occlusionQueryEnable, v.queryFlags, v.pipelineStatistics);
    }
};
template <> struct Listed<VkCommandBufferBeginInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    using Chain = Types<VkDeviceGroupCommandBufferBeginInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.maybe_one(v.pInheritanceInfo);
    }
};
template <> struct Listed<VkRenderPassBeginInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    using Chain = Types<VkDeviceGroupRenderPassBeginInfo, VkRenderPassAttachmentBeginInfo,
        VkRenderPassSampleLocationsBeginInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.renderPass, v.framebuffer, v.renderArea);
        c.length(v.clearValueCount);
        c.maybe_many(v.pClearValues, v.clearValueCount);
    }
};
template <> struct Listed<VkClearDepthStencilValue> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.depth, v.stencil);
    }
};
template <> struct Listed<VkClearAttachment> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.aspectMask, v.colorAttachment, v.clearValue);
    }
};
template <> struct Listed<VkAttachmentDescription> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.format, v.samples, v.loadOp, v.storeOp, v.stencilLoadOp, v.stencilStoreOp, v.initialLayout);
        c(v.finalLayout);
    }
};
template <> struct Listed<VkAttachmentReference> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.attachment, v.layout);
    }
};
template <> struct Listed<VkSubpassDescription> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.pipelineBindPoint);
        c.length(v.inputAttachmentCount);
        c.many(v.pInputAttachments, v.inputAttachmentCount);
        c.length(v.colorAttachmentCount);
        c.many(v.pColorAttachments, v.colorAttachmentCount);
        c.maybe_many(v.pResolveAttachments, v.colorAttachmentCount);
        c.maybe_one(v.pDepthStencilAttachment);
        c.length(v.preserveAttachmentCount);
        c.many(v.pPreserveAttachments, v.preserveAttachmentCount);
    }
};
template <> struct Listed<VkSubpassDependency> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcSubpass, v.dstSubpass, v.srcStageMask, v.dstStageMask, v.srcAccessMask, v.dstAccessMask);
        c(v.dependencyFlags);
    }
};
template <> struct Listed<VkRenderPassCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    using Chain = Types<VkRenderPassMultiviewCreateInfo, VkRenderPassInputAttachmentAspectCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags);
        c.length(v.attachmentCount);
        c.many(v.pAttachments, v.attachmentCount);
        c.length(v.subpassCount);
        c.many(v.pSubpasses, v.subpassCount);
        c.length(v.dependencyCount);
        c.many(v.pDependencies, v.dependencyCount);
    }
};
template <> struct Listed<VkEventCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EVENT_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
    }
};
template <> struct Listed<VkFenceCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    using Chain = Types<VkExportFenceCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags);
    }
};
template <> struct Listed<VkSemaphoreCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    using Chain = Types<VkExportSemaphoreCreateInfo, VkSemaphoreTypeCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags);
    }
};
template <> struct Listed<VkQueryPoolCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.queryType, v.queryCount, v.pipelineStatistics);
    }
};
template <> struct Listed<VkFramebufferCreateInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    using Chain = Types<VkFramebufferAttachmentsCreateInfo>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.renderPass);
        c.length(v.attachmentCount);
        c.maybe_many(v.pAttachments, v.attachmentCount, (v.flags & VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT) == 0);
        c(v.width, v.height, v.layers);
    }
};
template <> struct Listed<VkDrawIndirectCommand> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.vertexCount, v.instanceCount, v.firstVertex, v.firstInstance);
    }
};
template <> struct Listed<VkDrawIndexedIndirectCommand> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.indexCount, v.instanceCount, v.firstIndex, v.vertexOffset, v.firstInstance);
    }
};
template <> struct Listed<VkDispatchIndirectCommand> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.x, v.y, v.z);
    }
};
template <> struct Listed<VkSubmitInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    using Chain = Types<VkDeviceGroupSubmitInfo, VkTimelineSemaphoreSubmitInfo, VkProtectedSubmitInfo>;
    static void each(auto& c, auto& v) {
        c.length(v.waitSemaphoreCount);
        c.many(v.pWaitSemaphores, v.waitSemaphoreCount);
        c.many(v.pWaitDstStageMask, v.waitSemaphoreCount);
        c.length(v.commandBufferCount);
        c.many(v.pCommandBuffers, v.commandBufferCount);
        c.length(v.signalSemaphoreCount);
        c.many(v.pSignalSemaphores, v.signalSemaphoreCount);
    }
};
template <> struct Listed<VkPhysicalDeviceSubgroupProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.subgroupSize, v.supportedStages, v.supportedOperations, v.quadOperationsInAllStages);
    }
};
template <> struct Listed<VkImageViewSlicedCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_VIEW_SLICED_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.sliceOffset, v.sliceCount);
    }
};
template <> struct Listed<VkConditionalRenderingBeginInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_CONDITIONAL_RENDERING_BEGIN_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.buffer, v.offset, v.flags);
    }
};
template <> struct Listed<VkProtectedSubmitInfo> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PROTECTED_SUBMIT_INFO;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.protectedSubmit);
    }
};
template <> struct Listed<VkPhysicalDeviceProtectedMemoryFeatures> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROTECTED_MEMORY_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.protectedMemory);
    }
};
template <> struct Listed<VkPhysicalDeviceProtectedMemoryProperties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROTECTED_MEMORY_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.protectedNoFault);
    }
};
template <> struct Listed<VkDeviceQueueInfo2> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEVICE_QUEUE_INFO_2;
    using Chain = Types<VkDeviceQueueTimelineInfoMESA>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.queueFamilyIndex, v.queueIndex);
    }
};
template <> struct Listed<VkSampleLocationEXT> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.x, v.y);
    }
};
template <> struct Listed<VkSampleLocationsInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SAMPLE_LOCATIONS_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.sampleLocationsPerPixel, v.sampleLocationGridSize);
        c.length(v.sampleLocationsCount);
        c.many(v.pSampleLocations, v.sampleLocationsCount);
    }
};
template <> struct Listed<VkAttachmentSampleLocationsEXT> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.attachmentIndex, v.sampleLocationsInfo);
    }
};
template <> struct Listed<VkSubpassSampleLocationsEXT> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.subpassIndex, v.sampleLocationsInfo);
    }
};
template <> struct Listed<VkRenderPassSampleLocationsBeginInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDER_PASS_SAMPLE_LOCATIONS_BEGIN_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.attachmentInitialSampleLocationsCount);
        c.many(v.pAttachmentInitialSampleLocations, v.attachmentInitialSampleLocationsCount);
        c.length(v.postSubpassSampleLocationsCount);
        c.many(v.pPostSubpassSampleLocations, v.postSubpassSampleLocationsCount);
    }
};
template <> struct Listed<VkPipelineSampleLocationsStateCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_SAMPLE_LOCATIONS_STATE_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.sampleLocationsEnable, v.sampleLocationsInfo);
    }
};
template <> struct Listed<VkPhysicalDeviceSampleLocationsPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLE_LOCATIONS_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.sampleLocationSampleCounts, v.maxSampleLocationGridSize);
        c.fixed(v.sampleLocationCoordinateRange);
        c(v.sampleLocationSubPixelBits, v.variableSampleLocations);
    }
};
template <> struct Listed<VkMultisamplePropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MULTISAMPLE_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxSampleLocationGridSize);
    }
};
template <> struct Listed<VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BLEND_OPERATION_ADVANCED_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.advancedBlendCoherentOperations);
    }
};
template <> struct Listed<VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BLEND_OPERATION_ADVANCED_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.advancedBlendMaxColorAttachments, v.advancedBlendIndependentBlend, v.advancedBlendNonPremultipliedSrcColor);
        c(v.advancedBlendNonPremultipliedDstColor, v.advancedBlendCorrelatedOverlap, v.advancedBlendAllOperations);
    }
};
template <> struct Listed<VkPipelineColorBlendAdvancedStateCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_ADVANCED_STATE_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcPremultiplied, v.dstPremultiplied, v.blendOverlap);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance7FeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_7_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maintenance7);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance7PropertiesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_7_PROPERTIES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.robustFragmentShadingRateAttachmentAccess, v.separateDepthStencilAttachmentAccess);
        c(v.maxDescriptorSetTotalUniformBuffersDynamic, v.maxDescriptorSetTotalStorageBuffersDynamic);
        c(v.maxDescriptorSetTotalBuffersDynamic, v.maxDescriptorSetUpdateAfterBindTotalUniformBuffersDynamic);
        c(v.maxDescriptorSetUpdateAfterBindTotalStorageBuffersDynamic);
        c(v.maxDescriptorSetUpdateAfterBindTotalBuffersDynamic);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance8FeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_8_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maintenance8);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance9FeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_9_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maintenance9);
    }
};
template <> struct Listed<VkPhysicalDeviceMaintenance9PropertiesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_9_PROPERTIES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.image2DViewOf3DSparse, v.defaultVertexAttributeValue);
    }
};
template <> struct Listed<VkQueueFamilyOwnershipTransferPropertiesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_QUEUE_FAMILY_OWNERSHIP_TRANSFER_PROPERTIES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.optimalImageTransferToQueueFamilies);
    }
};
template <> struct Listed<VkPhysicalDeviceConservativeRasterizationPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CONSERVATIVE_RASTERIZATION_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.primitiveOverestimationSize, v.maxExtraPrimitiveOverestimationSize);
        c(v.extraPrimitiveOverestimationSizeGranularity, v.primitiveUnderestimation);
        c(v.conservativePointAndLineRasterization, v.degenerateTrianglesRasterized, v.degenerateLinesRasterized);
        c(v.fullyCoveredFragmentShaderInputVariable, v.conservativeRasterizationPostDepthCoverage);
    }
};
template <> struct Listed<VkPipelineRasterizationConservativeStateCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_CONSERVATIVE_STATE_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.conservativeRasterizationMode, v.extraPrimitiveOverestimationSize);
    }
};
template <> struct Listed<VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxVertexAttribDivisor);
    }
};
template <> struct Listed<VkCommandBufferInheritanceConditionalRenderingInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_CONDITIONAL_RENDERING_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.conditionalRenderingEnable);
    }
};
template <> struct Listed<VkPhysicalDeviceConditionalRenderingFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CONDITIONAL_RENDERING_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.conditionalRendering, v.inheritedConditionalRendering);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderAtomicFloatFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_FLOAT_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderBufferFloat32Atomics, v.shaderBufferFloat32AtomicAdd, v.shaderBufferFloat64Atomics);
        c(v.shaderBufferFloat64AtomicAdd, v.shaderSharedFloat32Atomics, v.shaderSharedFloat32AtomicAdd);
        c(v.shaderSharedFloat64Atomics, v.shaderSharedFloat64AtomicAdd, v.shaderImageFloat32Atomics);
        c(v.shaderImageFloat32AtomicAdd, v.sparseImageFloat32Atomics, v.sparseImageFloat32AtomicAdd);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_ATOMIC_FLOAT_2_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderBufferFloat16Atomics, v.shaderBufferFloat16AtomicAdd, v.shaderBufferFloat16AtomicMinMax);
        c(v.shaderBufferFloat32AtomicMinMax, v.shaderBufferFloat64AtomicMinMax, v.shaderSharedFloat16Atomics);
        c(v.shaderSharedFloat16AtomicAdd, v.shaderSharedFloat16AtomicMinMax, v.shaderSharedFloat32AtomicMinMax);
        c(v.shaderSharedFloat64AtomicMinMax, v.shaderImageFloat32AtomicMinMax, v.sparseImageFloat32AtomicMinMax);
    }
};
template <> struct Listed<VkPhysicalDeviceTransformFeedbackFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.transformFeedback, v.geometryStreams);
    }
};
template <> struct Listed<VkPhysicalDeviceTransformFeedbackPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxTransformFeedbackStreams, v.maxTransformFeedbackBuffers, v.maxTransformFeedbackBufferSize);
        c(v.maxTransformFeedbackStreamDataSize, v.maxTransformFeedbackBufferDataSize);
        c(v.maxTransformFeedbackBufferDataStride, v.transformFeedbackQueries, v.transformFeedbackStreamsLinesTriangles);
        c(v.transformFeedbackRasterizationStreamSelect, v.transformFeedbackDraw);
    }
};
template <> struct Listed<VkPipelineRasterizationStateStreamCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_STREAM_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.rasterizationStream);
    }
};
template <> struct Listed<VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_PROPERTIES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.meshAndTaskShaderDerivatives);
    }
};
template <> struct Listed<VkPhysicalDeviceMeshShaderFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.taskShader, v.meshShader, v.multiviewMeshShader, v.primitiveFragmentShadingRateMeshShader);
        c(v.meshShaderQueries);
    }
};
template <> struct Listed<VkPhysicalDeviceMeshShaderPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxTaskWorkGroupTotalCount);
        c.fixed(v.maxTaskWorkGroupCount);
        c(v.maxTaskWorkGroupInvocations);
        c.fixed(v.maxTaskWorkGroupSize);
        c(v.maxTaskPayloadSize, v.maxTaskSharedMemorySize, v.maxTaskPayloadAndSharedMemorySize);
        c(v.maxMeshWorkGroupTotalCount);
        c.fixed(v.maxMeshWorkGroupCount);
        c(v.maxMeshWorkGroupInvocations);
        c.fixed(v.maxMeshWorkGroupSize);
        c(v.maxMeshSharedMemorySize, v.maxMeshPayloadAndSharedMemorySize, v.maxMeshOutputMemorySize);
        c(v.maxMeshPayloadAndOutputMemorySize, v.maxMeshOutputComponents, v.maxMeshOutputVertices);
        c(v.maxMeshOutputPrimitives, v.maxMeshOutputLayers, v.maxMeshMultiviewViewCount);
        c(v.meshOutputPerVertexGranularity, v.meshOutputPerPrimitiveGranularity, v.maxPreferredTaskWorkGroupInvocations);
        c(v.maxPreferredMeshWorkGroupInvocations, v.prefersLocalInvocationVertexOutput);
        c(v.prefersLocalInvocationPrimitiveOutput, v.prefersCompactVertexOutput, v.prefersCompactPrimitiveOutput);
    }
};
template <> struct Listed<VkDrawMeshTasksIndirectCommandEXT> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.groupCountX, v.groupCountY, v.groupCountZ);
    }
};
template <> struct Listed<VkPipelineLibraryCreateInfoKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_LIBRARY_CREATE_INFO_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.libraryCount);
        c.many(v.pLibraries, v.libraryCount);
    }
};
template <> struct Listed<VkPhysicalDeviceDepthClipEnableFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_ENABLE_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.depthClipEnable);
    }
};
template <> struct Listed<VkPipelineRasterizationDepthClipStateCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_DEPTH_CLIP_STATE_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.depthClipEnable);
    }
};
template <> struct Listed<VkPhysicalDeviceMemoryBudgetPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_BUDGET_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.fixed(v.heapBudget);
        c.fixed(v.heapUsage);
    }
};
template <> struct Listed<VkPhysicalDeviceYcbcrImageArraysFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_IMAGE_ARRAYS_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.ycbcrImageArrays);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderClockFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CLOCK_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderSubgroupClock, v.shaderDeviceClock);
    }
};
template <> struct Listed<VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_INTERLOCK_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.fragmentShaderSampleInterlock, v.fragmentShaderPixelInterlock, v.fragmentShaderShadingRateInterlock);
    }
};
template <> struct Listed<VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIMITIVE_TOPOLOGY_LIST_RESTART_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.primitiveTopologyListRestart, v.primitiveTopologyPatchListRestart);
    }
};
template <> struct Listed<VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXEL_BUFFER_ALIGNMENT_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.texelBufferAlignment);
    }
};
template <> struct Listed<VkPhysicalDeviceVulkan11Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.storageBuffer16BitAccess, v.uniformAndStorageBuffer16BitAccess, v.storagePushConstant16);
        c(v.storageInputOutput16, v.multiview, v.multiviewGeometryShader, v.multiviewTessellationShader);
        c(v.variablePointersStorageBuffer, v.variablePointers, v.protectedMemory, v.samplerYcbcrConversion);
        c(v.shaderDrawParameters);
    }
};
template <> struct Listed<VkPhysicalDeviceVulkan11Properties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.fixed(v.deviceUUID);
        c.fixed(v.driverUUID);
        c.fixed(v.deviceLUID);
        c(v.deviceNodeMask, v.deviceLUIDValid, v.subgroupSize, v.subgroupSupportedStages, v.subgroupSupportedOperations);
        c(v.subgroupQuadOperationsInAllStages, v.pointClippingBehavior, v.maxMultiviewViewCount);
        c(v.maxMultiviewInstanceIndex, v.protectedNoFault, v.maxPerSetDescriptors, v.maxMemoryAllocationSize);
    }
};
template <> struct Listed<VkPhysicalDeviceVulkan12Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.samplerMirrorClampToEdge, v.drawIndirectCount, v.storageBuffer8BitAccess);
        c(v.uniformAndStorageBuffer8BitAccess, v.storagePushConstant8, v.shaderBufferInt64Atomics);
        c(v.shaderSharedInt64Atomics, v.shaderFloat16, v.shaderInt8, v.descriptorIndexing);
        c(v.shaderInputAttachmentArrayDynamicIndexing, v.shaderUniformTexelBufferArrayDynamicIndexing);
        c(v.shaderStorageTexelBufferArrayDynamicIndexing, v.shaderUniformBufferArrayNonUniformIndexing);
        c(v.shaderSampledImageArrayNonUniformIndexing, v.shaderStorageBufferArrayNonUniformIndexing);
        c(v.shaderStorageImageArrayNonUniformIndexing, v.shaderInputAttachmentArrayNonUniformIndexing);
        c(v.shaderUniformTexelBufferArrayNonUniformIndexing, v.shaderStorageTexelBufferArrayNonUniformIndexing);
        c(v.descriptorBindingUniformBufferUpdateAfterBind, v.descriptorBindingSampledImageUpdateAfterBind);
        c(v.descriptorBindingStorageImageUpdateAfterBind, v.descriptorBindingStorageBufferUpdateAfterBind);
        c(v.descriptorBindingUniformTexelBufferUpdateAfterBind, v.descriptorBindingStorageTexelBufferUpdateAfterBind);
        c(v.descriptorBindingUpdateUnusedWhilePending, v.descriptorBindingPartiallyBound);
        c(v.descriptorBindingVariableDescriptorCount, v.runtimeDescriptorArray, v.samplerFilterMinmax);
        c(v.scalarBlockLayout, v.imagelessFramebuffer, v.uniformBufferStandardLayout, v.shaderSubgroupExtendedTypes);
        c(v.separateDepthStencilLayouts, v.hostQueryReset, v.timelineSemaphore, v.bufferDeviceAddress);
        c(v.bufferDeviceAddressCaptureReplay, v.bufferDeviceAddressMultiDevice, v.vulkanMemoryModel);
        c(v.vulkanMemoryModelDeviceScope, v.vulkanMemoryModelAvailabilityVisibilityChains, v.shaderOutputViewportIndex);
        c(v.shaderOutputLayer, v.subgroupBroadcastDynamicId);
    }
};
template <> struct Listed<VkPhysicalDeviceVulkan12Properties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.driverID);
        c.fixed(v.driverName);
        c.fixed(v.driverInfo);
        c(v.conformanceVersion, v.denormBehaviorIndependence, v.roundingModeIndependence);
        c(v.shaderSignedZeroInfNanPreserveFloat16, v.shaderSignedZeroInfNanPreserveFloat32);
        c(v.shaderSignedZeroInfNanPreserveFloat64, v.shaderDenormPreserveFloat16, v.shaderDenormPreserveFloat32);
        c(v.shaderDenormPreserveFloat64, v.shaderDenormFlushToZeroFloat16, v.shaderDenormFlushToZeroFloat32);
        c(v.shaderDenormFlushToZeroFloat64, v.shaderRoundingModeRTEFloat16, v.shaderRoundingModeRTEFloat32);
        c(v.shaderRoundingModeRTEFloat64, v.shaderRoundingModeRTZFloat16, v.shaderRoundingModeRTZFloat32);
        c(v.shaderRoundingModeRTZFloat64, v.maxUpdateAfterBindDescriptorsInAllPools);
        c(v.shaderUniformBufferArrayNonUniformIndexingNative, v.shaderSampledImageArrayNonUniformIndexingNative);
        c(v.shaderStorageBufferArrayNonUniformIndexingNative, v.shaderStorageImageArrayNonUniformIndexingNative);
        c(v.shaderInputAttachmentArrayNonUniformIndexingNative, v.robustBufferAccessUpdateAfterBind);
        c(v.quadDivergentImplicitLod, v.maxPerStageDescriptorUpdateAfterBindSamplers);
        c(v.maxPerStageDescriptorUpdateAfterBindUniformBuffers, v.maxPerStageDescriptorUpdateAfterBindStorageBuffers);
        c(v.maxPerStageDescriptorUpdateAfterBindSampledImages, v.maxPerStageDescriptorUpdateAfterBindStorageImages);
        c(v.maxPerStageDescriptorUpdateAfterBindInputAttachments, v.maxPerStageUpdateAfterBindResources);
        c(v.maxDescriptorSetUpdateAfterBindSamplers, v.maxDescriptorSetUpdateAfterBindUniformBuffers);
        c(v.maxDescriptorSetUpdateAfterBindUniformBuffersDynamic, v.maxDescriptorSetUpdateAfterBindStorageBuffers);
        c(v.maxDescriptorSetUpdateAfterBindStorageBuffersDynamic, v.maxDescriptorSetUpdateAfterBindSampledImages);
        c(v.maxDescriptorSetUpdateAfterBindStorageImages, v.maxDescriptorSetUpdateAfterBindInputAttachments);
        c(v.supportedDepthResolveModes, v.supportedStencilResolveModes, v.independentResolveNone, v.independentResolve);
        c(v.filterMinmaxSingleComponentFormats, v.filterMinmaxImageComponentMapping);
        c(v.maxTimelineSemaphoreValueDifference, v.framebufferIntegerColorSampleCounts);
    }
};
template <> struct Listed<VkPhysicalDeviceVulkan13Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.robustImageAccess, v.inlineUniformBlock, v.descriptorBindingInlineUniformBlockUpdateAfterBind);
        c(v.pipelineCreationCacheControl, v.privateData, v.shaderDemoteToHelperInvocation, v.shaderTerminateInvocation);
        c(v.subgroupSizeControl, v.computeFullSubgroups, v.synchronization2, v.textureCompressionASTC_HDR);
        c(v.shaderZeroInitializeWorkgroupMemory, v.dynamicRendering, v.shaderIntegerDotProduct, v.maintenance4);
    }
};
template <> struct Listed<VkPhysicalDeviceVulkan13Properties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.minSubgroupSize, v.maxSubgroupSize, v.maxComputeWorkgroupSubgroups, v.requiredSubgroupSizeStages);
        c(v.maxInlineUniformBlockSize, v.maxPerStageDescriptorInlineUniformBlocks);
        c(v.maxPerStageDescriptorUpdateAfterBindInlineUniformBlocks, v.maxDescriptorSetInlineUniformBlocks);
        c(v.maxDescriptorSetUpdateAfterBindInlineUniformBlocks, v.maxInlineUniformTotalSize);
        c(v.integerDotProduct8BitUnsignedAccelerated, v.integerDotProduct8BitSignedAccelerated);
        c(v.integerDotProduct8BitMixedSignednessAccelerated, v.integerDotProduct4x8BitPackedUnsignedAccelerated);
        c(v.integerDotProduct4x8BitPackedSignedAccelerated, v.integerDotProduct4x8BitPackedMixedSignednessAccelerated);
        c(v.integerDotProduct16BitUnsignedAccelerated, v.integerDotProduct16BitSignedAccelerated);
        c(v.integerDotProduct16BitMixedSignednessAccelerated, v.integerDotProduct32BitUnsignedAccelerated);
        c(v.integerDotProduct32BitSignedAccelerated, v.integerDotProduct32BitMixedSignednessAccelerated);
        c(v.integerDotProduct64BitUnsignedAccelerated, v.integerDotProduct64BitSignedAccelerated);
        c(v.integerDotProduct64BitMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating8BitUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating8BitSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating8BitMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating4x8BitPackedUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating4x8BitPackedSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating4x8BitPackedMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating16BitUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating16BitSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating16BitMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating32BitUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating32BitSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating32BitMixedSignednessAccelerated);
        c(v.integerDotProductAccumulatingSaturating64BitUnsignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating64BitSignedAccelerated);
        c(v.integerDotProductAccumulatingSaturating64BitMixedSignednessAccelerated);
        c(v.storageTexelBufferOffsetAlignmentBytes, v.storageTexelBufferOffsetSingleTexelAlignment);
        c(v.uniformTexelBufferOffsetAlignmentBytes, v.uniformTexelBufferOffsetSingleTexelAlignment, v.maxBufferSize);
    }
};
template <> struct Listed<VkPhysicalDeviceVulkan14Features> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.globalPriorityQuery, v.shaderSubgroupRotate, v.shaderSubgroupRotateClustered, v.shaderFloatControls2);
        c(v.shaderExpectAssume, v.rectangularLines, v.bresenhamLines, v.smoothLines, v.stippledRectangularLines);
        c(v.stippledBresenhamLines, v.stippledSmoothLines, v.vertexAttributeInstanceRateDivisor);
        c(v.vertexAttributeInstanceRateZeroDivisor, v.indexTypeUint8, v.dynamicRenderingLocalRead, v.maintenance5);
        c(v.maintenance6, v.pipelineProtectedAccess, v.pipelineRobustness, v.hostImageCopy, v.pushDescriptor);
    }
};
template <> struct Listed<VkPhysicalDeviceVulkan14Properties> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_PROPERTIES;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.lineSubPixelPrecisionBits, v.maxVertexAttribDivisor, v.supportsNonZeroFirstInstance, v.maxPushDescriptors);
        c(v.dynamicRenderingLocalReadDepthStencilAttachments, v.dynamicRenderingLocalReadMultisampledAttachments);
        c(v.earlyFragmentMultisampleCoverageAfterSampleCounting, v.earlyFragmentSampleMaskTestBeforeSampleCounting);
        c(v.depthStencilSwizzleOneSupport, v.polygonModePointSize, v.nonStrictSinglePixelWideLinesUseParallelogram);
        c(v.nonStrictWideLinesUseParallelogram, v.blockTexelViewCompatibleMultipleLayers);
        c(v.maxCombinedImageSamplerDescriptorCount, v.fragmentShadingRateClampCombinerInputs);
        c(v.defaultRobustnessStorageBuffers, v.defaultRobustnessUniformBuffers, v.defaultRobustnessVertexInputs);
        c(v.defaultRobustnessImages);
        c.length(v.copySrcLayoutCount);
        c.maybe_many(v.pCopySrcLayouts, v.copySrcLayoutCount);
        c.length(v.copyDstLayoutCount);
        c.maybe_many(v.pCopyDstLayouts, v.copyDstLayoutCount);
        c.fixed(v.optimalTilingLayoutUUID);
        c(v.identicalMemoryTypeRequirements);
    }
};
template <> struct Listed<VkSamplerCustomBorderColorCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.customBorderColor, v.format);
    }
};
template <> struct Listed<VkPhysicalDeviceCustomBorderColorPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxCustomBorderColorSamplers);
    }
};
template <> struct Listed<VkPhysicalDeviceCustomBorderColorFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.customBorderColors, v.customBorderColorWithoutFormat);
    }
};
template <> struct Listed<VkSamplerBorderColorComponentMappingCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SAMPLER_BORDER_COLOR_COMPONENT_MAPPING_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.components, v.srgb);
    }
};
template <> struct Listed<VkPhysicalDeviceBorderColorSwizzleFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BORDER_COLOR_SWIZZLE_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.borderColorSwizzle, v.borderColorSwizzleFromImage);
    }
};
template <> struct Listed<VkPhysicalDeviceExtendedDynamicStateFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.extendedDynamicState);
    }
};
template <> struct Listed<VkPhysicalDeviceExtendedDynamicState2FeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.extendedDynamicState2, v.extendedDynamicState2LogicOp, v.extendedDynamicState2PatchControlPoints);
    }
};
template <> struct Listed<VkPhysicalDeviceExtendedDynamicState3FeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.extendedDynamicState3TessellationDomainOrigin, v.extendedDynamicState3DepthClampEnable);
        c(v.extendedDynamicState3PolygonMode, v.extendedDynamicState3RasterizationSamples);
        c(v.extendedDynamicState3SampleMask, v.extendedDynamicState3AlphaToCoverageEnable);
        c(v.extendedDynamicState3AlphaToOneEnable, v.extendedDynamicState3LogicOpEnable);
        c(v.extendedDynamicState3ColorBlendEnable, v.extendedDynamicState3ColorBlendEquation);
        c(v.extendedDynamicState3ColorWriteMask, v.extendedDynamicState3RasterizationStream);
        c(v.extendedDynamicState3ConservativeRasterizationMode, v.extendedDynamicState3ExtraPrimitiveOverestimationSize);
        c(v.extendedDynamicState3DepthClipEnable, v.extendedDynamicState3SampleLocationsEnable);
        c(v.extendedDynamicState3ColorBlendAdvanced, v.extendedDynamicState3ProvokingVertexMode);
        c(v.extendedDynamicState3LineRasterizationMode, v.extendedDynamicState3LineStippleEnable);
        c(v.extendedDynamicState3DepthClipNegativeOneToOne, v.extendedDynamicState3ViewportWScalingEnable);
        c(v.extendedDynamicState3ViewportSwizzle, v.extendedDynamicState3CoverageToColorEnable);
        c(v.extendedDynamicState3CoverageToColorLocation, v.extendedDynamicState3CoverageModulationMode);
        c(v.extendedDynamicState3CoverageModulationTableEnable, v.extendedDynamicState3CoverageModulationTable);
        c(v.extendedDynamicState3CoverageReductionMode, v.extendedDynamicState3RepresentativeFragmentTestEnable);
        c(v.extendedDynamicState3ShadingRateImageEnable);
    }
};
template <> struct Listed<VkPhysicalDeviceExtendedDynamicState3PropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.dynamicPrimitiveTopologyUnrestricted);
    }
};
template <> struct Listed<VkColorBlendEquationEXT> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcColorBlendFactor, v.dstColorBlendFactor, v.colorBlendOp, v.srcAlphaBlendFactor, v.dstAlphaBlendFactor);
        c(v.alphaBlendOp);
    }
};
template <> struct Listed<VkColorBlendAdvancedEXT> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.advancedBlendOp, v.srcPremultiplied, v.dstPremultiplied, v.blendOverlap, v.clampResults);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SUBGROUP_UNIFORM_CONTROL_FLOW_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderSubgroupUniformControlFlow);
    }
};
template <> struct Listed<VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_WORKGROUP_MEMORY_EXPLICIT_LAYOUT_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.workgroupMemoryExplicitLayout, v.workgroupMemoryExplicitLayoutScalarBlockLayout);
        c(v.workgroupMemoryExplicitLayout8BitAccess, v.workgroupMemoryExplicitLayout16BitAccess);
    }
};
template <> struct Listed<VkPhysicalDevice4444FormatsFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_4444_FORMATS_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.formatA4R4G4B4, v.formatA4B4G4R4);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_IMAGE_ATOMIC_INT64_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderImageInt64Atomics, v.sparseImageInt64Atomics);
    }
};
template <> struct Listed<VkFragmentShadingRateAttachmentInfoKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.maybe_one(v.pFragmentShadingRateAttachment);
        c(v.shadingRateAttachmentTexelSize);
    }
};
template <> struct Listed<VkPipelineFragmentShadingRateStateCreateInfoKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_FRAGMENT_SHADING_RATE_STATE_CREATE_INFO_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.fragmentSize);
        c.fixed(v.combinerOps);
    }
};
template <> struct Listed<VkPhysicalDeviceFragmentShadingRateFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.pipelineFragmentShadingRate, v.primitiveFragmentShadingRate, v.attachmentFragmentShadingRate);
    }
};
template <> struct Listed<VkPhysicalDeviceFragmentShadingRatePropertiesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_PROPERTIES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.minFragmentShadingRateAttachmentTexelSize, v.maxFragmentShadingRateAttachmentTexelSize);
        c(v.maxFragmentShadingRateAttachmentTexelSizeAspectRatio, v.primitiveFragmentShadingRateWithMultipleViewports);
        c(v.layeredShadingRateAttachments, v.fragmentShadingRateNonTrivialCombinerOps, v.maxFragmentSize);
        c(v.maxFragmentSizeAspectRatio, v.maxFragmentShadingRateCoverageSamples);
        c(v.maxFragmentShadingRateRasterizationSamples, v.fragmentShadingRateWithShaderDepthStencilWrites);
        c(v.fragmentShadingRateWithSampleMask, v.fragmentShadingRateWithShaderSampleMask);
        c(v.fragmentShadingRateWithConservativeRasterization, v.fragmentShadingRateWithFragmentShaderInterlock);
        c(v.fragmentShadingRateWithCustomSampleLocations, v.fragmentShadingRateStrictMultiplyCombiner);
    }
};
template <> struct Listed<VkPhysicalDeviceFragmentShadingRateKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.sampleCounts, v.fragmentSize);
    }
};
template <> struct Listed<VkPhysicalDeviceImage2DViewOf3DFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_2D_VIEW_OF_3D_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.image2DViewOf3D, v.sampler2DViewOf3D);
    }
};
template <> struct Listed<VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_SLICED_VIEW_OF_3D_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.imageSlicedViewOf3D);
    }
};
template <> struct Listed<VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ATTACHMENT_FEEDBACK_LOOP_DYNAMIC_STATE_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.attachmentFeedbackLoopDynamicState);
    }
};
template <> struct Listed<VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_VERTEX_ATTRIBUTES_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.legacyVertexAttributes);
    }
};
template <> struct Listed<VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_VERTEX_ATTRIBUTES_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.nativeUnalignedPerformance);
    }
};
template <> struct Listed<VkPhysicalDeviceDepthClipControlFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_CONTROL_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.depthClipControl);
    }
};
template <> struct Listed<VkPipelineViewportDepthClipControlCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_DEPTH_CLIP_CONTROL_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.negativeOneToOne);
    }
};
template <> struct Listed<VkPhysicalDeviceDepthClampControlFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLAMP_CONTROL_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.depthClampControl);
    }
};
template <> struct Listed<VkPipelineViewportDepthClampControlCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_DEPTH_CLAMP_CONTROL_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.depthClampMode);
        c.maybe_one(v.pDepthClampRange);
    }
};
template <> struct Listed<VkDepthClampRangeEXT> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.minDepthClamp, v.maxDepthClamp);
    }
};
template <> struct Listed<VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_INPUT_DYNAMIC_STATE_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.vertexInputDynamicState);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_RELAXED_EXTENDED_INSTRUCTION_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderRelaxedExtendedInstruction);
    }
};
template <> struct Listed<VkVertexInputBindingDescription2EXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_VERTEX_INPUT_BINDING_DESCRIPTION_2_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.binding, v.stride, v.inputRate, v.divisor);
    }
};
template <> struct Listed<VkVertexInputAttributeDescription2EXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_VERTEX_INPUT_ATTRIBUTE_DESCRIPTION_2_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.location, v.binding, v.format, v.offset);
    }
};
template <> struct Listed<VkPhysicalDeviceColorWriteEnableFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COLOR_WRITE_ENABLE_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.colorWriteEnable);
    }
};
template <> struct Listed<VkPipelineColorWriteCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_COLOR_WRITE_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.attachmentCount);
        c.many(v.pColorWriteEnables, v.attachmentCount);
    }
};
template <> struct Listed<VkMemoryBarrierAccessFlags3KHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MEMORY_BARRIER_ACCESS_FLAGS_3_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcAccessMask3, v.dstAccessMask3);
    }
};
template <> struct Listed<VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_UNIFIED_IMAGE_LAYOUTS_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.unifiedImageLayouts, v.unifiedImageLayoutsVideo);
    }
};
template <> struct Listed<VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRIMITIVES_GENERATED_QUERY_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.primitivesGeneratedQuery, v.primitivesGeneratedQueryWithRasterizerDiscard);
        c(v.primitivesGeneratedQueryWithNonZeroStreams);
    }
};
template <> struct Listed<VkPhysicalDeviceLegacyDitheringFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_DITHERING_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.legacyDithering);
    }
};
template <> struct Listed<VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.multisampledRenderToSingleSampled);
    }
};
template <> struct Listed<VkSubpassResolvePerformanceQueryEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_SUBPASS_RESOLVE_PERFORMANCE_QUERY_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.optimal);
    }
};
template <> struct Listed<VkMultisampledRenderToSingleSampledInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.multisampledRenderToSingleSampledEnable, v.rasterizationSamples);
    }
};
template <> struct Listed<VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_YCBCR_2_PLANE_444_FORMATS_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.ycbcr2plane444Formats);
    }
};
template <> struct Listed<VkPhysicalDeviceProvokingVertexFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROVOKING_VERTEX_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.provokingVertexLast, v.transformFeedbackPreservesProvokingVertex);
    }
};
template <> struct Listed<VkPhysicalDeviceProvokingVertexPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROVOKING_VERTEX_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.provokingVertexModePerPipeline, v.transformFeedbackPreservesTriangleFanProvokingVertex);
    }
};
template <> struct Listed<VkPipelineRasterizationProvokingVertexStateCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_PROVOKING_VERTEX_STATE_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.provokingVertexMode);
    }
};
template <> struct Listed<VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_BARYCENTRIC_PROPERTIES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.triStripVertexOrderIndependentOfProvokingVertex);
    }
};
template <> struct Listed<VkRenderingFragmentShadingRateAttachmentInfoKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.imageView, v.imageLayout, v.shadingRateAttachmentTexelSize);
    }
};
template <> struct Listed<VkPhysicalDeviceImageViewMinLodFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_VIEW_MIN_LOD_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.minLod);
    }
};
template <> struct Listed<VkImageViewMinLodCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_VIEW_MIN_LOD_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.minLod);
    }
};
template <> struct Listed<VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.graphicsPipelineLibrary);
    }
};
template <> struct Listed<VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.graphicsPipelineLibraryFastLinking, v.graphicsPipelineLibraryIndependentInterpolationDecoration);
    }
};
template <> struct Listed<VkGraphicsPipelineLibraryCreateInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_LIBRARY_CREATE_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags);
    }
};
template <> struct Listed<VkPhysicalDeviceNestedCommandBufferFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NESTED_COMMAND_BUFFER_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.nestedCommandBuffer, v.nestedCommandBufferRendering, v.nestedCommandBufferSimultaneousUse);
    }
};
template <> struct Listed<VkPhysicalDeviceNestedCommandBufferPropertiesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NESTED_COMMAND_BUFFER_PROPERTIES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxCommandBufferNestingLevel);
    }
};
template <> struct Listed<VkExternalMemoryAcquireUnmodifiedEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_ACQUIRE_UNMODIFIED_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.acquireUnmodifiedMemory);
    }
};
template <> struct Listed<VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NON_SEAMLESS_CUBE_MAP_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.nonSeamlessCubeMap);
    }
};
template <> struct Listed<VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ATTACHMENT_FEEDBACK_LOOP_LAYOUT_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.attachmentFeedbackLoopLayout);
    }
};
template <> struct Listed<VkAttachmentFeedbackLoopInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_ATTACHMENT_FEEDBACK_LOOP_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.feedbackLoopEnable);
    }
};
template <> struct Listed<VkDepthBiasInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEPTH_BIAS_INFO_EXT;
    using Chain = Types<VkDepthBiasRepresentationInfoEXT>;
    static void each(auto& c, auto& v) {
        c(v.depthBiasConstantFactor, v.depthBiasClamp, v.depthBiasSlopeFactor);
    }
};
template <> struct Listed<VkDepthBiasRepresentationInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_DEPTH_BIAS_REPRESENTATION_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.depthBiasRepresentation, v.depthBiasExact);
    }
};
template <> struct Listed<VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_UNUSED_ATTACHMENTS_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.dynamicRenderingUnusedAttachments);
    }
};
template <> struct Listed<VkPhysicalDeviceDepthBiasControlFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_BIAS_CONTROL_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.depthBiasControl, v.leastRepresentableValueForceUnormRepresentation, v.floatRepresentation, v.depthBiasExact);
    }
};
template <> struct Listed<VkPhysicalDeviceCooperativeMatrixFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.cooperativeMatrix, v.cooperativeMatrixRobustBufferAccess);
    }
};
template <> struct Listed<VkCooperativeMatrixPropertiesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_COOPERATIVE_MATRIX_PROPERTIES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.MSize, v.NSize, v.KSize, v.AType, v.BType, v.CType, v.ResultType, v.saturatingAccumulation, v.scope);
    }
};
template <> struct Listed<VkPhysicalDeviceCooperativeMatrixPropertiesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_PROPERTIES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.cooperativeMatrixSupportedStages);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_MAXIMAL_RECONVERGENCE_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderMaximalReconvergence);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderQuadControlFeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_QUAD_CONTROL_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderQuadControl);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderBfloat16FeaturesKHR> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_BFLOAT16_FEATURES_KHR;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderBFloat16Type, v.shaderBFloat16DotProduct, v.shaderBFloat16CooperativeMatrix);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_REPLICATED_COMPOSITES_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderReplicatedComposites);
    }
};
template <> struct Listed<VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_UNIFORM_BUFFER_UNSIZED_ARRAY_FEATURES_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.shaderUniformBufferUnsizedArray);
    }
};
template <> struct Listed<VkTensorViewCreateInfoARM> {
    static constexpr auto type = VK_STRUCTURE_TYPE_TENSOR_VIEW_CREATE_INFO_ARM;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.tensor, v.format);
    }
};
template <> struct Listed<VkTexelBufferDescriptorInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_TEXEL_BUFFER_DESCRIPTOR_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.format, v.addressRange);
    }
};
template <> struct Listed<VkImageDescriptorInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_IMAGE_DESCRIPTOR_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.one(v.pView);
        c(v.layout);
    }
};
template <> struct Listed<VkResourceDescriptorInfoEXT> {
    static constexpr auto type = VK_STRUCTURE_TYPE_RESOURCE_DESCRIPTOR_INFO_EXT;
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.type);
        c.chosen(v.data, v.type);
    }
};
template <> struct Listed<VkCommandStreamDescriptionMESA> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.resourceId, v.offset, v.size);
    }
};
template <> struct Listed<VkCommandStreamDependencyMESA> {
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.srcCommandStream, v.dstCommandStream);
    }
};
template <> struct Listed<VkRingCreateInfoMESA> {
    static constexpr auto type = VkStructureType(1000384000);
    using Chain = Types<VkRingMonitorInfoMESA, VkRingPriorityInfoMESA>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.resourceId, v.offset, v.size, v.idleTimeout, v.headOffset, v.tailOffset, v.statusOffset);
        c(v.bufferOffset, v.bufferSize, v.extraOffset, v.extraSize);
    }
};
template <> struct Listed<VkRingMonitorInfoMESA> {
    static constexpr auto type = VkStructureType(1000384006);
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.maxReportingPeriodMicroseconds);
    }
};
template <> struct Listed<VkRingPriorityInfoMESA> {
    static constexpr auto type = VkStructureType(1000384007);
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.priority);
    }
};
template <> struct Listed<VkMemoryResourcePropertiesMESA> {
    static constexpr auto type = VkStructureType(1000384001);
    using Chain = Types<VkMemoryResourceAllocationSizePropertiesMESA>;
    static void each(auto& c, auto& v) {
        c(v.memoryTypeBits);
    }
};
template <> struct Listed<VkImportMemoryResourceInfoMESA> {
    static constexpr auto type = VkStructureType(1000384002);
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.resourceId);
    }
};
template <> struct Listed<VkMemoryResourceAllocationSizePropertiesMESA> {
    static constexpr auto type = VkStructureType(1000384003);
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.allocationSize);
    }
};
template <> struct Listed<VkImportSemaphoreResourceInfoMESA> {
    static constexpr auto type = VkStructureType(1000384004);
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.semaphore, v.resourceId);
    }
};
template <> struct Listed<VkDeviceQueueTimelineInfoMESA> {
    static constexpr auto type = VkStructureType(1000384005);
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.ringIdx);
    }
};
template <> struct Listed<VkCopyImageToMemoryInfoMESA> {
    static constexpr auto type = VkStructureType(1000384008);
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.srcImage, v.srcImageLayout, v.memoryRowLength, v.memoryImageHeight, v.imageSubresource);
        c(v.imageOffset, v.imageExtent);
    }
};
template <> struct Listed<VkMemoryToImageCopyMESA> {
    static constexpr auto type = VkStructureType(1000384009);
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c.length(v.dataSize);
        c.bytes(v.pData, v.dataSize);
        c(v.memoryRowLength, v.memoryImageHeight, v.imageSubresource, v.imageOffset, v.imageExtent);
    }
};
template <> struct Listed<VkCopyMemoryToImageInfoMESA> {
    static constexpr auto type = VkStructureType(1000384010);
    using Chain = Types<>;
    static void each(auto& c, auto& v) {
        c(v.flags, v.dstImage, v.dstImageLayout);
        c.length(v.regionCount);
        c.many(v.pRegions, v.regionCount);
    }
};
template <> struct Cases<VkClearValue> {
    static constexpr std::uint32_t usual = 0;
    static void at(auto& c, auto& v, std::uint32_t which) {
        switch (which) {
            case 0:
                c(v.color);
                break;
            case 1:
                c(v.depthStencil);
                break;
            default: if constexpr (requires { c.bad(); }) c.bad();
        }
    }
};
template <> struct Cases<VkClearColorValue> {
    static constexpr std::uint32_t usual = 2;
    static void at(auto& c, auto& v, std::uint32_t which) {
        switch (which) {
            case 0:
                c.fixed(v.float32);
                break;
            case 1:
                c.fixed(v.int32);
                break;
            case 2:
                c.fixed(v.uint32);
                break;
            default: if constexpr (requires { c.bad(); }) c.bad();
        }
    }
};
template <> struct Cases<VkResourceDescriptorDataEXT> {
    static constexpr std::uint32_t usual = 0;
    static void at(auto& c, auto& v, std::uint32_t which) {
        switch (which) {
            case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
                c.maybe_one(v.pImage);
                break;
            case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
                c.maybe_one(v.pImage);
                break;
            case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
                c.maybe_one(v.pImage);
                break;
            case VK_DESCRIPTOR_TYPE_BLOCK_MATCH_IMAGE_QCOM:
                c.maybe_one(v.pImage);
                break;
            case VK_DESCRIPTOR_TYPE_SAMPLE_WEIGHT_IMAGE_QCOM:
                c.maybe_one(v.pImage);
                break;
            case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
                c.maybe_one(v.pTexelBuffer);
                break;
            case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
                c.maybe_one(v.pTexelBuffer);
                break;
            case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
                c.maybe_one(v.pAddressRange);
                break;
            case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
                c.maybe_one(v.pAddressRange);
                break;
            case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
                c.maybe_one(v.pAddressRange);
                break;
            case VK_DESCRIPTOR_TYPE_TENSOR_ARM:
                c.maybe_one(v.pTensorARM);
                break;
            default: if constexpr (requires { c.bad(); }) c.bad();
        }
    }
};

}  // namespace luban::venus
