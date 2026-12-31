#ifndef VULKAN_OHOS_H_
#define VULKAN_OHOS_H_

#include "vulkan_core.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NativeWindow OHNativeWindow;
typedef struct OHBufferHandle OHBufferHandle;
typedef struct OH_NativeBuffer OH_NativeBuffer;

typedef VkFlags VkSurfaceCreateFlagsOHOS;
typedef VkFlags VkSwapchainImageUsageFlagsOHOS;

typedef enum VkSwapchainImageUsageFlagBitsOHOS {
   VK_SWAPCHAIN_IMAGE_USAGE_SHARED_BIT_OHOS = 0x00000001,
} VkSwapchainImageUsageFlagBitsOHOS;

#ifndef VK_STRUCTURE_TYPE_NATIVE_BUFFER_OHOS
#define VK_STRUCTURE_TYPE_NATIVE_BUFFER_OHOS ((VkStructureType)1000453001)
#endif
#ifndef VK_STRUCTURE_TYPE_SWAPCHAIN_IMAGE_CREATE_INFO_OHOS
#define VK_STRUCTURE_TYPE_SWAPCHAIN_IMAGE_CREATE_INFO_OHOS ((VkStructureType)1000453002)
#endif
#ifndef VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENTATION_PROPERTIES_OHOS
#define VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENTATION_PROPERTIES_OHOS ((VkStructureType)1000453003)
#endif

typedef struct VkSurfaceCreateInfoOHOS {
    VkStructureType sType;
    const void *pNext;
    VkSurfaceCreateFlagsOHOS flags;
    OHNativeWindow *window;
} VkSurfaceCreateInfoOHOS;

typedef struct VkNativeBufferOHOS {
    VkStructureType sType;
    const void *pNext;
    OHBufferHandle *handle;
} VkNativeBufferOHOS;

typedef struct VkSwapchainImageCreateInfoOHOS {
    VkStructureType sType;
    const void *pNext;
    VkSwapchainImageUsageFlagsOHOS usage;
} VkSwapchainImageCreateInfoOHOS;

typedef struct VkPhysicalDevicePresentationPropertiesOHOS {
    VkStructureType sType;
    void *pNext;
    VkBool32 sharedImage;
} VkPhysicalDevicePresentationPropertiesOHOS;

typedef struct VkNativeBufferUsageOHOS {
    VkStructureType sType;
    void *pNext;
    uint64_t OHOSNativeBufferUsage;
} VkNativeBufferUsageOHOS;

typedef struct VkNativeBufferPropertiesOHOS {
    VkStructureType sType;
    void *pNext;
    VkDeviceSize allocationSize;
    uint32_t memoryTypeBits;
} VkNativeBufferPropertiesOHOS;

typedef struct VkNativeBufferFormatPropertiesOHOS {
    VkStructureType sType;
    void *pNext;
    VkFormat format;
    uint64_t externalFormat;
    VkFormatFeatureFlags formatFeatures;
    VkComponentMapping samplerYcbcrConversionComponents;
    VkSamplerYcbcrModelConversion suggestedYcbcrModel;
    VkSamplerYcbcrRange suggestedYcbcrRange;
    VkChromaLocation suggestedXChromaOffset;
    VkChromaLocation suggestedYChromaOffset;
} VkNativeBufferFormatPropertiesOHOS;

typedef struct VkImportNativeBufferInfoOHOS {
    VkStructureType sType;
    const void *pNext;
    OH_NativeBuffer *buffer;
} VkImportNativeBufferInfoOHOS;

typedef struct VkMemoryGetNativeBufferInfoOHOS {
    VkStructureType sType;
    const void *pNext;
    VkDeviceMemory memory;
} VkMemoryGetNativeBufferInfoOHOS;

typedef struct VkExternalFormatOHOS {
    VkStructureType sType;
    void *pNext;
    uint64_t externalFormat;
} VkExternalFormatOHOS;

VKAPI_ATTR VkResult VKAPI_CALL vkCreateSurfaceOHOS(
    VkInstance instance,
    const VkSurfaceCreateInfoOHOS *pCreateInfo,
    const VkAllocationCallbacks *pAllocator,
    VkSurfaceKHR *pSurface);

VKAPI_ATTR VkResult VKAPI_CALL vkGetNativeBufferPropertiesOHOS(
    VkDevice device,
    const OH_NativeBuffer *buffer,
    VkNativeBufferPropertiesOHOS *pProperties);

VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryNativeBufferOHOS(
    VkDevice device,
    const VkMemoryGetNativeBufferInfoOHOS *pInfo,
    OH_NativeBuffer **pBuffer);

VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainGrallocUsageOHOS(
    VkDevice device,
    VkFormat format,
    VkImageUsageFlags imageUsage,
    uint64_t *grallocUsage);

VKAPI_ATTR VkResult VKAPI_CALL vkAcquireImageOHOS(
    VkDevice device,
    VkImage image,
    int32_t nativeFenceFd,
    VkSemaphore semaphore,
    VkFence fence);

VKAPI_ATTR VkResult VKAPI_CALL vkQueueSignalReleaseImageOHOS(
    VkQueue queue,
    uint32_t waitSemaphoreCount,
    const VkSemaphore *pWaitSemaphores,
    VkImage image,
    int32_t *pNativeFenceFd);

typedef VkResult (VKAPI_PTR *PFN_vkCreateSurfaceOHOS)(
    VkInstance instance,
    const VkSurfaceCreateInfoOHOS *pCreateInfo,
    const VkAllocationCallbacks *pAllocator,
    VkSurfaceKHR *pSurface);

typedef VkResult (VKAPI_PTR *PFN_vkGetNativeBufferPropertiesOHOS)(
    VkDevice device,
    const OH_NativeBuffer *buffer,
    VkNativeBufferPropertiesOHOS *pProperties);

typedef VkResult (VKAPI_PTR *PFN_vkGetMemoryNativeBufferOHOS)(
    VkDevice device,
    const VkMemoryGetNativeBufferInfoOHOS *pInfo,
    OH_NativeBuffer **pBuffer);

typedef VkResult (VKAPI_PTR *PFN_vkGetSwapchainGrallocUsageOHOS)(
    VkDevice device,
    VkFormat format,
    VkImageUsageFlags imageUsage,
    uint64_t *grallocUsage);

typedef VkResult (VKAPI_PTR *PFN_vkAcquireImageOHOS)(
    VkDevice device,
    VkImage image,
    int32_t nativeFenceFd,
    VkSemaphore semaphore,
    VkFence fence);

typedef VkResult (VKAPI_PTR *PFN_vkQueueSignalReleaseImageOHOS)(
    VkQueue queue,
    uint32_t waitSemaphoreCount,
    const VkSemaphore *pWaitSemaphores,
    VkImage image,
    int32_t *pNativeFenceFd);

#ifdef __cplusplus
}
#endif

#endif
