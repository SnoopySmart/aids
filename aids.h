#ifndef AIDS_INCLUDED
#define AIDS_INCLUDED

#include <stdint.h>
#include <stdbool.h>

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

// TODO: make BDA not mandatory
#define AIDS_BDA

#if !defined(AIDS_MEMSET) || !defined(AIDS_MEMCPY)
#include <string.h>
#endif

#ifndef AIDS_MAX_CTX
#define AIDS_MAX_CTX 1
#endif

#if !defined(AIDS_MEMSET) || !defined(AIDS_MEMCPY)
#include <string.h>
#endif

#ifndef AIDS_MEMSET
#define AIDS_MEMSET memset
#endif

#ifndef AIDS_MEMCPY
#define AIDS_MEMCPY memcpy
#endif

#if !defined(AIDS_MALLOC) || !defined(AIDS_FREE)
#include <stdlib.h>
#endif

#ifndef AIDS_MALLOC
#define AIDS_MALLOC malloc
#endif

#ifndef AIDS_FREE
#define AIDS_FREE free
#endif

#if !defined(AIDS_LOG) || !defined(AIDS_ERR)
#include <stdio.h>
#endif

#ifndef AIDS_LOG
#define AIDS_LOG(fmt, ...) printf(fmt, ##__VA_ARGS__)
#endif

#ifndef AIDS_ERR
#define AIDS_ERR(fmt, ...) fprintf(stderr, fmt, ##__VA_ARGS__)
#endif

// clang-format off
#ifndef AIDS_ASSERT_FALLBACK
#define AIDS_ASSERT_FALLBACK(condition, fallback)\
	do {\
		if (!(condition)) {\
			AIDS_ERR("%s(): assertion failure (%s)\n", __FUNCTION__, #condition);\
			do {\
				fallback\
			} while (0);\
			return false;\
		}\
	} while (0)
#endif
// clang-format on

#define AIDS_ASSERT(condition) AIDS_ASSERT_FALLBACK(condition, {})

typedef struct AidsInstance {
	VkInstance vk_instance;
	VkAllocationCallbacks* vk_allocator;
	VkAllocationCallbacks vk_allocator_struct;
} AidsInstance;
inline bool aidsInstanceInit(AidsInstance* instance, VkAllocationCallbacks* allocator);
inline void aidsInstanceDeinit(AidsInstance* instance);

typedef struct AidsDevice {
	VkDevice vk_device;
	VkPhysicalDevice vk_physical_device;
	VkPhysicalDeviceProperties vk_properties;
	VkPhysicalDeviceFeatures vk_features;
	VkPhysicalDeviceMemoryProperties vk_memory_properties;
	VkFormat vk_color_format;
	VkFormat vk_depth_format;
	VkQueue graphics_queue;
	VkQueue present_queue;
	VkQueue transfer_queue;
	VkQueue compute_queue;
	uint32_t graphics_family_index;
	uint32_t present_family_index;
	uint32_t transfer_family_index;
	uint32_t compute_family_index;
} AidsDevice;
inline bool aidsDeviceInit(AidsDevice* device, AidsInstance* instance);
inline void aidsDeviceDeinit(AidsDevice* device, AidsInstance* instance);

typedef enum aids_command_buffer_state {
	AIDS_COMMAND_BUFFER_IDLE,
	AIDS_COMMAND_BUFFER_RECORDING,
	AIDS_COMMAND_BUFFER_EXECUTING,
} aids_command_buffer_state;

typedef struct AidsCommandBuffer {
	VkFence vk_fence;
	VkCommandBuffer vk_cmd;
	aids_command_buffer_state state;
} AidsCommandBuffer;
inline bool aidsCommandBufferInit(AidsCommandBuffer* cmd,
                                  const uint32_t count,
                                  const bool secondary,
                                  const VkCommandPool vk_pool,
                                  AidsInstance* instance,
                                  AidsDevice* device);
inline void aidsCommandBufferDeinit(AidsCommandBuffer* cmd, const uint32_t count, VkCommandPool vk_pool, AidsInstance* instance, AidsDevice* device);
inline bool aidsCommandBufferBegin(AidsCommandBuffer* cmd, AidsInstance* instance);
inline bool aidsCommandBufferEnd(AidsCommandBuffer* cmd);
inline bool aidsCommandBufferReset(AidsCommandBuffer* cmd);
inline bool aidsCommandBufferWait(AidsCommandBuffer* cmd, AidsDevice* device);
inline bool aidsCommandBufferStatus(AidsCommandBuffer* cmd, AidsDevice* device);

typedef struct {
	VkDeviceSize size;
	uint32_t vk_flags;
	uint32_t vk_usage;
	VkDeviceMemory vk_memory;
	VkBuffer vk_buffer;
	void* map;
#ifdef AIDS_BDA
	VkDeviceSize address;
#endif
} AidsBuffer;
inline bool aidsBufferInit(AidsBuffer* buffer, size_t size, uint32_t vk_usage, uint32_t vk_flags, AidsInstance* instance, AidsDevice* device);
inline void aidsBufferDeinit(AidsBuffer* buffer, AidsInstance* instance, AidsDevice* device);
inline bool aidsBufferMap(AidsBuffer* buffer, void** map, AidsDevice* device);
inline void aidsBufferUnmap(AidsBuffer* buffer, AidsDevice* device);
inline bool aidsBufferCopy(AidsBuffer* dest,
                           AidsBuffer* src,
                           const size_t n,
                           const size_t dest_offset,
                           const size_t src_offset,
                           AidsCommandBuffer* cmd,
                           AidsInstance* instance,
                           AidsDevice* device);
inline bool aidsBufferDupe(AidsBuffer* dest,
                           AidsBuffer* src,
                           const size_t n,
                           const size_t offset,
                           AidsCommandBuffer* cmd,
                           AidsInstance* instance,
                           AidsDevice* device);

typedef struct AidsImage {
	uint32_t w, h;
	VkImage vk_image;
	VkImageView vk_view;
	VkFormat vk_format;
	VkImageLayout vk_layout;
	AidsBuffer buffer;
} AidsImage;
inline bool aidsImageInit(AidsImage* image,
                          const uint32_t w,
                          const uint32_t h,
                          const uint32_t d,
                          const uint32_t mip,
                          const VkSampleCountFlagBits vk_samples,
                          const VkImageUsageFlagBits vk_usage,
                          const bool view,
                          const VkFormat vk_format,
                          const VkImageLayout vk_layout,
                          const bool host_local,
                          AidsInstance* instance,
                          AidsDevice* device);
inline void aidsImageDeinit(AidsImage* image, AidsInstance* instance, AidsDevice* device);
inline bool aidsImageConvert(AidsImage* image, const VkImageLayout vk_new_layout, AidsDevice* device, AidsCommandBuffer* cmd);
inline bool aidsImageMap(AidsImage* image, void** map);
// inline bool aidsImageBlit(AidsImage* image, AidsSwapchain* swapchain, uint16_t x, uint16_t y, uint16_t w, uint16_t h); // scrapped for now
inline bool aidsImageDupe(AidsImage* dest, AidsImage* src);
inline bool aidsImageCopy(AidsImage* dest, AidsImage* src);

typedef struct AidsRenderPass { // TODO
	VkRenderPass vk_render_pass;
} AidsRenderPass;
inline bool aidsRenderPassInit(AidsRenderPass* renderpass,
                               const uint32_t w,
                               const uint32_t h,
                               VkSampleCountFlagBits vk_samples,
                               AidsInstance* instance,
                               AidsDevice* device);

inline void aidsRenderPassDeinit(AidsRenderPass* renderpass, AidsInstance* instance, AidsDevice* device);
inline bool aidsRenderPassBegin(AidsRenderPass* renderpass);
inline bool aidsRenderPassEnd(AidsRenderPass* renderpass);

typedef enum aids_shader_type {
	AIDS_SHADER_TYPE_VERTEX,
	AIDS_SHADER_TYPE_FRAGMENT,
	AIDS_SHADER_TYPE_COMPUTE,
} aids_shader_type;

typedef struct AidsShader {
	const char* path;
	const char* entry;
	const uint32_t* data;
	size_t size;
	aids_shader_type type;
	bool should_free;
} AidsShader;
inline bool aidsShaderInit(AidsShader* shader, const char* path, const char* data);
inline bool aidsShaderInitPath(AidsShader* shader, const char* path);
inline bool aidsShaderDeinit(AidsShader* shader);

typedef struct AidsFramebuffer {
	uint32_t w, h;
	VkFramebuffer vk_framebuffer;
} AidsFramebuffer;
inline bool aidsFramebufferInit(AidsFramebuffer* framebuffer, AidsImage image, AidsRenderPass* renderpass);
inline void aidsFramebufferDeinit(AidsFramebuffer* framebuffer);

typedef void (*AidsSurfaceResizePFN)(void* surface, const uint32_t w, const uint32_t h);
typedef struct AidsSurface {
	uint32_t w, h;
	VkSurfaceKHR vk_surface;
	AidsSurfaceResizePFN resize;
} AidsSurface;
inline bool aidsSurfaceInit(AidsSurface* surface, VkSurfaceKHR vk_surface, const uint32_t w, const uint32_t h);
inline void aidsSurfaceDeinit(AidsSurface* surface);

typedef struct AidsSwapchain AidsSwapchain;
typedef struct AidsSwapchain {
	uint16_t w, h;
	AidsSurface surface;
	VkSwapchainKHR vk_swapchain;
	AidsImage images[4];
	AidsImage depth_image;
	VkSemaphore vk_image_available[4];
	VkSemaphore vk_render_complete[4];
	VkSurfaceCapabilitiesKHR vk_capabilities;
	uint32_t image_count;
	uint32_t index;
} AidsSwapchain;
inline bool aidsSwapchainInit(AidsSwapchain* swapchain,
                              AidsSwapchain* old_swapchain,
                              AidsSurface surface,
                              VkPresentModeKHR vk_present_mode,
                              AidsInstance* instance,
                              AidsDevice* device);
inline void aidsSwapchainDeinit(AidsSwapchain* swapchain, AidsInstance* instance, AidsDevice* device);
inline bool aidsSwapchainNextImage(AidsSwapchain* swapchain, AidsDevice* device);
inline bool aidsSwapchainPresent(AidsSwapchain* swapchain, AidsDevice* device);

typedef struct AidsCommandPool {
	AidsCommandBuffer cmd[32];
	VkQueue vk_queue;
	VkCommandPool vk_pool;
	size_t index;
	uint8_t cmd_count;
	bool secondary;
} AidsCommandPool;
inline bool aidsCommandPoolInit(AidsCommandPool* pool,
                                const bool secondary,
                                const uint8_t count,
                                const uint32_t vk_queue_fmaily_index,
                                const VkCommandPool vk_pool,
                                AidsInstance* instance,
                                AidsDevice* device);
inline void
aidsCommandPoolDeinit(AidsCommandPool* pool, const uint8_t count, const VkCommandPool vk_pool, AidsInstance* instance, AidsDevice* device);
inline size_t aidsCommandPoolAcquireBuffer(AidsCommandPool* pool, AidsCommandBuffer** cmd, AidsDevice* device);
inline bool aidsCommandPoolReleaseBuffer(AidsCommandPool* pool, size_t index);

#define AIDS_IMPLEMENTATION
#ifdef AIDS_IMPLEMENTATION

static inline bool AIDS_VK_CHECK_INTERNAL(const VkResult result)
{
	switch (result) {
	case VK_SUCCESS:
	case VK_NOT_READY:
	case VK_TIMEOUT:
	case VK_EVENT_SET:
	case VK_EVENT_RESET:
	case VK_SUBOPTIMAL_KHR:
	case VK_THREAD_IDLE_KHR:
	case VK_THREAD_DONE_KHR:
	case VK_OPERATION_DEFERRED_KHR:
	case VK_OPERATION_NOT_DEFERRED_KHR:
	case VK_PIPELINE_COMPILE_REQUIRED_EXT:
		return true;

	case VK_ERROR_OUT_OF_HOST_MEMORY:
		fputs("VK_ERROR_OUT_OF_MEMORY\n", stderr);
		return false;
	case VK_ERROR_OUT_OF_DEVICE_MEMORY:
		fputs("VK_ERROR_OUT_OF_DEVICE_MEMORY\n", stderr);
		return false;
	case VK_ERROR_INITIALIZATION_FAILED:
		fputs("VK_ERROR_INITIALIZATION_FAILED\n", stderr);
		return false;
	case VK_ERROR_DEVICE_LOST:
		fputs("VK_ERROR_DEVICE_LOST\n", stderr);
		return false;
	case VK_ERROR_MEMORY_MAP_FAILED:
		fputs("VK_ERROR_MEMORY_MAP_FAILED\n", stderr);
		return false;
	case VK_ERROR_LAYER_NOT_PRESENT:
		fputs("VK_ERROR_LAYER_NOT_PRESENT\n", stderr);
		return false;
	case VK_ERROR_EXTENSION_NOT_PRESENT:
		fputs("VK_ERROR_EXTENSION_NOT_PRESENT\n", stderr);
		return false;
	case VK_ERROR_FEATURE_NOT_PRESENT:
		fputs("VK_ERROR_FEATURE_NOT_PRESENT\n", stderr);
		return false;
	case VK_ERROR_INCOMPATIBLE_DRIVER:
		fputs("VK_ERROR_INCOMPATIBLE_DRIVER\n", stderr);
		return false;
	case VK_ERROR_TOO_MANY_OBJECTS:
		fputs("VK_ERROR_TOO_MANY_OBJECTS\n", stderr);
		return false;
	case VK_ERROR_FORMAT_NOT_SUPPORTED:
		fputs("VK_ERROR_FORMAT_NOT_SUPPORTED\n", stderr);
		return false;
	case VK_ERROR_FRAGMENTED_POOL:
		fputs("VK_ERROR_FRAGMENTED_POOL\n", stderr);
		return false;
	case VK_ERROR_SURFACE_LOST_KHR:
		fputs("VK_ERROR_SURFACE_LOST_KHR\n", stderr);
		return false;
	case VK_ERROR_NATIVE_WINDOW_IN_USE_KHR:
		fputs("VK_ERROR_NATIVE_WINDOW_IN_USE_KHR\n", stderr);
		return false;
	case VK_ERROR_OUT_OF_DATE_KHR:
		fputs("VK_ERROR_OUT_OF_DATE_KHR\n", stderr);
		return false;
	case VK_ERROR_INCOMPATIBLE_DISPLAY_KHR:
		fputs("VK_ERROR_INCOMPATIBLE_DISPLAY_KHR\n", stderr);
		return false;
	case VK_ERROR_INVALID_SHADER_NV:
		fputs("VK_ERROR_INVALID_SHADER_NV\n", stderr);
		return false;
	case VK_ERROR_OUT_OF_POOL_MEMORY:
		fputs("VK_ERROR_OUT_OF_POOL_MEMORY\n", stderr);
		return false;
	case VK_ERROR_INVALID_EXTERNAL_HANDLE:
		fputs("VK_ERROR_INVALID_EXTERNAL_HANDLE\n", stderr);
		return false;
	case VK_ERROR_FRAGMENTATION:
		fputs("VK_ERROR_FRAGMENTATION\n", stderr);
		return false;
	case VK_ERROR_INVALID_DEVICE_ADDRESS_EXT:
		fputs("VK_ERROR_INVALID_DEVICE_ADDRESS_EXT\n", stderr);
		return false;
	case VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT:
		fputs("VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT\n", stderr);
		return false;
	case VK_INCOMPLETE:
		fputs("VK_INCOMPLETE\n", stderr);
		return false;
	case VK_ERROR_UNKNOWN:
		fputs("VK_ERROR_UNKNOWN\n", stderr);
		return false;
	default:
		return false;

		break;
	}
}

#define AIDS_CHECK(f, fallback) AIDS_ASSERT_FALLBACK(AIDS_VK_CHECK_INTERNAL(f), fallback)

bool aidsInstanceInit(AidsInstance* instance, VkAllocationCallbacks* allocator)
{
	AIDS_MEMSET(instance, 0, sizeof(AidsInstance));

	const char* extensions[] = {
		VK_KHR_SURFACE_EXTENSION_NAME,
	};

	const char* layers[] = {
		"VK_LAYER_KHRONOS_validation",
	};
	const uint32_t layer_count = 0;
#ifdef AIDS_DEBUG
	layer_count = 1;
#endif

	VkApplicationInfo application_info = {
		.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
		.applicationVersion = 1,
		.pEngineName = "aids",
		.engineVersion = 1,
		.apiVersion = VK_API_VERSION_1_3,
	};

	VkInstanceCreateInfo instance_info = {
		.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
		.pApplicationInfo = &application_info,
		.enabledLayerCount = sizeof(layers) / sizeof(layers[0]),
		.ppEnabledLayerNames = layers,
		.enabledExtensionCount = sizeof(extensions) / sizeof(extensions[0]),
		.ppEnabledExtensionNames = extensions,
	};

	// TODO: check if required extensions and layers are available

	AIDS_CHECK(vkCreateInstance(&instance_info, allocator, &instance->vk_instance), {});
	if (allocator != NULL) {
		instance->vk_allocator_struct = *allocator;
		instance->vk_allocator = &instance->vk_allocator_struct;
	}

	return true;
}
void aidsInstanceDeinit(AidsInstance* instance)
{
	if (instance->vk_instance != VK_NULL_HANDLE)
		vkDestroyInstance(instance->vk_instance, instance->vk_allocator);
	AIDS_MEMSET(instance, 0, sizeof(AidsInstance));
}

bool aidsDeviceInit(AidsDevice* device, AidsInstance* instance)
{
	AIDS_MEMSET(device, 0, sizeof(AidsDevice));

	VkPhysicalDevice physical_devices[4];
	uint32_t device_count = 0;
	AIDS_CHECK(vkEnumeratePhysicalDevices(instance->vk_instance, &device_count, NULL), {});
	AIDS_ASSERT(device_count <= 4);
	AIDS_CHECK(vkEnumeratePhysicalDevices(instance->vk_instance, &device_count, physical_devices), {});

	VkPhysicalDevice* selected_device = NULL;
	for (int i = 0; i < device_count; i++) {
		vkGetPhysicalDeviceProperties(physical_devices[i], &device->vk_properties);
		if (device->vk_properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
			selected_device = &physical_devices[i];
			break;
		}
	}
	AIDS_ASSERT(selected_device != NULL);
	device->vk_physical_device = *selected_device;

	uint32_t queue_family_count = 0;
	VkQueueFamilyProperties vk_queue_families[32];
	vkGetPhysicalDeviceQueueFamilyProperties(*selected_device, &queue_family_count, NULL);
	AIDS_ASSERT(queue_family_count <= 32);
	vkGetPhysicalDeviceQueueFamilyProperties(*selected_device, &queue_family_count, vk_queue_families);

	VkDeviceQueueCreateInfo vk_queue_info[4];
	AIDS_MEMSET(vk_queue_info, 0, sizeof(vk_queue_info));
	for (int i = 0; i < queue_family_count; i++) {
		vk_queue_info[i].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
		vk_queue_info[i].queueCount = 0;
	}

	float priorities[3] = { 0.25f, 0.5f, 1.0f };

	uint32_t transfer_family_index = UINT32_MAX;
	uint32_t transfer_queue_index = UINT32_MAX;

	uint32_t compute_family_index = UINT32_MAX;
	uint32_t compute_queue_index = UINT32_MAX;

	uint32_t queue_info_count = 0;
	VkDeviceQueueCreateInfo* used[32];
	memset(used, 0, sizeof(used));

	vk_queue_info[queue_info_count].queueCount++;
	vk_queue_info[queue_info_count].pQueuePriorities = &priorities[2];
	vk_queue_info[queue_info_count].queueFamilyIndex = 0;
	used[0] = &vk_queue_info[queue_info_count];
	queue_info_count++;

	for (int i = 0; i < queue_family_count; i++) {
		if (vk_queue_families[i].queueFlags == VK_QUEUE_TRANSFER_BIT) {
			vk_queue_info[queue_info_count].queueCount++;
			vk_queue_info[queue_info_count].pQueuePriorities = &priorities[1];
			vk_queue_info[queue_info_count].queueFamilyIndex = i;
			transfer_queue_index = 0;
			transfer_family_index = i;
			used[i] = &vk_queue_info[queue_info_count];
			queue_info_count++;
		}
	}

	for (int i = 0; i < queue_family_count; i++) {
		if (vk_queue_families[i].queueFlags == VK_QUEUE_COMPUTE_BIT) {
			vk_queue_info[queue_info_count].queueCount++;
			vk_queue_info[queue_info_count].pQueuePriorities = &priorities[1];
			vk_queue_info[queue_info_count].queueFamilyIndex = i;
			compute_queue_index = 0;
			compute_family_index = i;
			used[i] = &vk_queue_info[queue_info_count];
			queue_info_count++;
		}
	}

	if (transfer_family_index == UINT32_MAX) {
		for (int i = 0; i < queue_family_count; i++) {
			if (vk_queue_families[i].queueFlags & VK_QUEUE_TRANSFER_BIT) {
				if (used[i] != NULL) {
					if (used[i]->queueCount >= vk_queue_families[i].queueCount)
						continue;
					transfer_queue_index = used[i]->queueCount;
					used[i]->queueCount++;
				} else {
					vk_queue_info[queue_info_count].queueCount++;
					vk_queue_info[queue_info_count].pQueuePriorities = &priorities[1];
					vk_queue_info[queue_info_count].queueFamilyIndex = i;
					transfer_queue_index = 0;
					used[i] = &vk_queue_info[queue_info_count];
					queue_info_count++;
				}

				transfer_family_index = i;
			}
		}
	}

	if (compute_family_index == UINT32_MAX) {
		for (int i = 0; i < queue_family_count; i++) {
			if (vk_queue_families[i].queueFlags & VK_QUEUE_COMPUTE_BIT) {
				if (used[i] != NULL) {
					if (used[i]->queueCount >= vk_queue_families[i].queueCount)
						continue;
					compute_queue_index = used[i]->queueCount;
					used[i]->queueCount++;
				} else {
					vk_queue_info[queue_info_count].queueCount++;
					vk_queue_info[queue_info_count].pQueuePriorities = &priorities[0];
					vk_queue_info[queue_info_count].queueFamilyIndex = i;
					compute_queue_index = 0;
					used[i] = &vk_queue_info[queue_info_count];
					queue_info_count++;
				}

				compute_family_index = i;
			}
		}
	}

	const char* extensions[] = {
		VK_KHR_SWAPCHAIN_EXTENSION_NAME,
#ifdef AIDS_BDA
		VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME,
#endif
#ifdef AIDS_DEBUG
		"VK_EXT_debug_utils",
#endif
	};

#ifdef AIDS_BDA
	VkPhysicalDeviceBufferDeviceAddressFeatures bda_features = {
		.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_ADDRESS_FEATURES_EXT,
		.bufferDeviceAddress = true,
	};
#endif

	VkDeviceCreateInfo device_info = {
		.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
#ifdef AIDS_BDA
		.pNext = &bda_features,
#endif
		.queueCreateInfoCount = queue_info_count,
		.pQueueCreateInfos = vk_queue_info,
		.enabledLayerCount = 0,
		.ppEnabledLayerNames = NULL,
		.enabledExtensionCount = sizeof(extensions) / sizeof(extensions[0]),
		.ppEnabledExtensionNames = extensions,
	};

	AIDS_CHECK(vkCreateDevice(device->vk_physical_device, &device_info, instance->vk_allocator, &device->vk_device), {});

	uint8_t queue_indices[32];
	AIDS_MEMSET(queue_indices, 0, sizeof(queue_indices));

	vkGetDeviceQueue(device->vk_device, 0, 0, &device->graphics_queue);
	vkGetDeviceQueue(device->vk_device, 0, 0, &device->present_queue);
	vkGetDeviceQueue(device->vk_device, transfer_family_index, transfer_queue_index, &device->present_queue);
	vkGetDeviceQueue(device->vk_device, compute_family_index, compute_queue_index, &device->present_queue);
	device->graphics_family_index = 0;
	device->present_family_index = 0;
	device->transfer_family_index = transfer_family_index;
	device->compute_family_index = compute_family_index;

	VkFormat color_candidates[] = {
		VK_FORMAT_B8G8R8A8_UNORM, VK_FORMAT_B8G8R8A8_UINT, VK_FORMAT_B8G8R8A8_USCALED, VK_FORMAT_B8G8R8A8_SRGB,
		VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8G8B8A8_UINT, VK_FORMAT_R8G8B8A8_USCALED, VK_FORMAT_R8G8B8A8_SRGB,
		VK_FORMAT_B8G8R8_UNORM,   VK_FORMAT_B8G8R8_UINT,   VK_FORMAT_B8G8R8_USCALED,   VK_FORMAT_B8G8R8_SRGB,
	};

	for (int i = 0; i < sizeof(color_candidates) / sizeof(color_candidates[0]); i++) {
		VkFormatProperties format_properties;
		vkGetPhysicalDeviceFormatProperties(device->vk_physical_device, color_candidates[i], &format_properties);
		if (format_properties.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT) {
			device->vk_color_format = color_candidates[i];
			break;
		}
	}

	VkFormat depth_candidates[] = {
		VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT,   VK_FORMAT_D16_UNORM_S8_UINT,
		VK_FORMAT_D32_SFLOAT,         VK_FORMAT_X8_D24_UNORM_PACK32, VK_FORMAT_D16_UNORM,
	};

	for (int i = 0; i < sizeof(color_candidates) / sizeof(color_candidates[0]); i++) {
		VkFormatProperties format_properties;
		vkGetPhysicalDeviceFormatProperties(device->vk_physical_device, color_candidates[i], &format_properties);
		if (format_properties.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT) {
			device->vk_depth_format = depth_candidates[i];
			break;
		}
	}

	vkGetPhysicalDeviceMemoryProperties(*selected_device, &device->vk_memory_properties);
	vkGetPhysicalDeviceFeatures(*selected_device, &device->vk_features);

	return true;
}
void aidsDeviceDeinit(AidsDevice* device, AidsInstance* instance)
{
	if (device->vk_device == VK_NULL_HANDLE || instance->vk_instance == VK_NULL_HANDLE)
		return;
	if (device->vk_device != VK_NULL_HANDLE)
		vkDestroyDevice(device->vk_device, instance->vk_allocator);
	AIDS_MEMSET(device, 0, sizeof(AidsDevice));
}

bool aidsCommandBufferInit(AidsCommandBuffer* cmd,
                           const uint32_t count,
                           const bool secondary,
                           const VkCommandPool vk_pool,
                           AidsInstance* instance,
                           AidsDevice* device)
{
	AIDS_ASSERT(count <= 32);
	VkCommandBufferAllocateInfo allocate_info = {
		.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
		.commandPool = vk_pool,
		.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
		.commandBufferCount = count,
	};
	VkCommandBuffer staging[32];
	AIDS_CHECK(vkAllocateCommandBuffers(device->vk_device, &allocate_info, staging), {});
	for (int i = 0; i < count; i++) {
		cmd[i].vk_cmd = staging[i];
		VkFenceCreateInfo fence_info = {
			.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
		};
		AIDS_CHECK(vkCreateFence(device->vk_device, &fence_info, instance->vk_allocator, &cmd[i].vk_fence), {
			while (i > 0) {
				i--;
				vkDestroyFence(device->vk_device, cmd[i].vk_fence, instance->vk_allocator);
				AIDS_MEMSET(&cmd[i], 0, sizeof(AidsCommandBuffer));
			}
		});
		cmd->state = AIDS_COMMAND_BUFFER_IDLE;
	}
	return true;
}
void aidsCommandBufferDeinit(AidsCommandBuffer* cmd, const uint32_t count, VkCommandPool vk_pool, AidsInstance* instance, AidsDevice* device)
{
	if (count > 32)
		return;
	if (device->vk_device == VK_NULL_HANDLE || instance->vk_instance == VK_NULL_HANDLE)
		return;
	VkCommandBuffer staging[32];
	for (int i = 0; i < count; i++) {
		staging[i] = cmd[i].vk_cmd;
		vkDestroyFence(device->vk_device, cmd[i].vk_fence, instance->vk_allocator);
	}
	vkFreeCommandBuffers(device->vk_device, vk_pool, count, staging);
	AIDS_MEMSET(cmd, 0, sizeof(AidsCommandBuffer));
}
bool aidsCommandBufferBegin(AidsCommandBuffer* cmd, AidsInstance* instance)
{
	VkCommandBufferBeginInfo begin_info = {
		.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
		.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
	};
	AIDS_CHECK(vkBeginCommandBuffer(cmd->vk_cmd, &begin_info), {});
	cmd->state = AIDS_COMMAND_BUFFER_RECORDING;
	return true;
}
bool aidsCommandBufferEnd(AidsCommandBuffer* cmd)
{
	AIDS_CHECK(vkEndCommandBuffer(cmd->vk_cmd), cmd->state = AIDS_COMMAND_BUFFER_IDLE;);
	cmd->state = AIDS_COMMAND_BUFFER_IDLE;
	return true;
}
bool aidsCommandBufferReset(AidsCommandBuffer* cmd)
{
	AIDS_CHECK(vkResetCommandBuffer(cmd->vk_cmd, 0), cmd->state = AIDS_COMMAND_BUFFER_IDLE;);
	cmd->state = AIDS_COMMAND_BUFFER_IDLE;
	return true;
}
bool aidsCommandBufferWait(AidsCommandBuffer* cmd, AidsDevice* device)
{
	return (vkWaitForFences(device->vk_device, 1, &cmd->vk_fence, VK_TRUE, 1000 * 1000 * 1000) == VK_SUCCESS) && aidsCommandBufferReset(cmd);
}
bool aidsCommandBufferStatus(AidsCommandBuffer* cmd, AidsDevice* device)
{
	return vkGetFenceStatus(device->vk_device, cmd->vk_fence);
}

bool aidsCommandPoolInit(AidsCommandPool* pool,
                         const bool secondary,
                         const uint8_t count,
                         const uint32_t vk_queue_family_index,
                         const VkCommandPool vk_pool,
                         AidsInstance* instance,
                         AidsDevice* device)
{
	AIDS_ASSERT(count <= 32);

	VkCommandPoolCreateInfo graphics_pool_info = {
		.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
		.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
		.queueFamilyIndex = vk_queue_family_index,
	};

	AIDS_CHECK(vkCreateCommandPool(device->vk_device, &graphics_pool_info, instance->vk_allocator, &pool->vk_pool), {});
	pool->cmd_count = count;
	pool->vk_queue = (vk_queue_family_index == device->graphics_family_index)   ? device->graphics_queue
	                 : (vk_queue_family_index == device->compute_family_index)  ? device->compute_queue
	                 : (vk_queue_family_index == device->transfer_family_index) ? device->transfer_queue
	                                                                            : VK_NULL_HANDLE;
	AIDS_ASSERT_FALLBACK(pool->vk_queue != VK_NULL_HANDLE, vkDestroyCommandPool(device->vk_device, pool->vk_pool, instance->vk_allocator););
	pool->secondary = secondary;
	AIDS_ASSERT_FALLBACK(aidsCommandBufferInit(pool->cmd, count, pool->secondary, pool->vk_pool, instance, device),
	                     vkDestroyCommandPool(device->vk_device, pool->vk_pool, instance->vk_allocator););
	return true;
}
void aidsCommandPoolDeinit(AidsCommandPool* pool, const uint8_t count, const VkCommandPool vk_pool, AidsInstance* instance, AidsDevice* device)
{
	if (device->vk_device == VK_NULL_HANDLE || instance->vk_instance == VK_NULL_HANDLE)
		return;
	for (int i = 0; i < pool->cmd_count; i++)
		aidsCommandBufferWait(&pool->cmd[i], device);
	aidsCommandBufferDeinit(pool->cmd, pool->cmd_count, pool->vk_pool, instance, device);
}
size_t aidsCommandPoolAcquireBuffer(AidsCommandPool* pool, AidsCommandBuffer** cmd, AidsDevice* device)
{
	while (pool->index != pool->index - 1) {
		size_t index = (pool->index + 1) % 32;
		if (!aidsCommandBufferStatus(&pool->cmd[pool->index], device)) {
			*cmd = &pool->cmd[pool->index];
			return pool->index;
		}
	}
	aidsCommandBufferWait(&pool->cmd[pool->index], device);
	*cmd = &pool->cmd[pool->index];
	size_t ret = pool->index;
	pool->index = (pool->index + 1) % 32;
	return ret;
}
bool aidsCommandPoolReleaseBuffer(AidsCommandPool* pool, size_t index)
{
	switch (pool->cmd[index].state) {
	case AIDS_COMMAND_BUFFER_IDLE:
	case AIDS_COMMAND_BUFFER_EXECUTING:
		return true;
	case AIDS_COMMAND_BUFFER_RECORDING:
		AIDS_ASSERT(aidsCommandBufferEnd(&pool->cmd[index]));
		break;
	}

	VkSubmitInfo submit_info = {
		.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
		.commandBufferCount = 1,
		.pCommandBuffers = &pool->cmd[index].vk_cmd,
	};
	AIDS_CHECK(vkQueueSubmit(pool->vk_queue, 1, &submit_info, pool->cmd[index].vk_fence), aidsCommandBufferReset(&pool->cmd[index]););

	return true;
}

bool aidsBufferInit(AidsBuffer* buffer, size_t size, uint32_t vk_usage, uint32_t vk_flags, AidsInstance* instance, AidsDevice* device)
{
	int32_t index = -1;
	for (int i = 0; i < device->vk_memory_properties.memoryTypeCount; i++) {
		if ((vk_flags & (1 << i) && device->vk_memory_properties.memoryTypes[i].propertyFlags & vk_flags) == vk_flags) {
			index = i;
			break;
		}
	}
	AIDS_ASSERT(index != -1);

	VkBufferCreateInfo buffer_info = {
		.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
		.size = size,
		.usage = vk_usage,
		.sharingMode = VK_SHARING_MODE_EXCLUSIVE,
	};
	AIDS_CHECK(vkCreateBuffer(device->vk_device, &buffer_info, instance->vk_allocator, &buffer->vk_buffer), {});

	VkMemoryRequirements memory_requirements;
	vkGetBufferMemoryRequirements(device->vk_device, buffer->vk_buffer, &memory_requirements);

	VkMemoryAllocateFlagsInfo flag_info = {
		.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO,
#ifdef AIDS_BDA
		.flags = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT,
#endif
	};

	VkMemoryAllocateInfo allocate_info = {
		.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
		.pNext = &flag_info,
		.allocationSize = memory_requirements.size,
		.memoryTypeIndex = (uint32_t)index,
	};
	AIDS_CHECK(vkAllocateMemory(device->vk_device, &allocate_info, instance->vk_allocator, &buffer->vk_memory), {});
	AIDS_CHECK(vkBindBufferMemory(device->vk_device, buffer->vk_buffer, buffer->vk_memory, 0), {});

#ifdef AIDS_BDA
	VkBufferDeviceAddressInfo bda_info = { .sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO, .buffer = buffer->vk_buffer };
	buffer->address = vkGetBufferDeviceAddress(device->vk_device, &bda_info);
#endif

	buffer->vk_flags = vk_flags;
	buffer->vk_usage = vk_usage;

	return true;
}
void aidsBufferDeinit(AidsBuffer* buffer, AidsInstance* instance, AidsDevice* device)
{
	if (device->vk_device == VK_NULL_HANDLE || instance->vk_instance == VK_NULL_HANDLE)
		return;
	if (buffer->vk_buffer != VK_NULL_HANDLE)
		vkDestroyBuffer(device->vk_device, buffer->vk_buffer, instance->vk_allocator);
	if (buffer->vk_memory != VK_NULL_HANDLE)
		vkFreeMemory(device->vk_device, buffer->vk_memory, instance->vk_allocator);
	AIDS_MEMSET(buffer, 0, sizeof(AidsRenderPass));
}
bool aidsBufferMap(AidsBuffer* buffer, void** map, AidsDevice* device)
{
	AIDS_CHECK(vkMapMemory(device->vk_device, buffer->vk_memory, 0, buffer->size, 0, map), {});
	return true;
}
void aidsBufferUnmap(AidsBuffer* buffer, AidsDevice* device)
{
	vkUnmapMemory(device->vk_device, buffer->vk_memory);
}
bool aidsBufferCopy(AidsBuffer* dest,
                    AidsBuffer* src,
                    const size_t n,
                    const size_t dest_offset,
                    const size_t src_offset,
                    AidsCommandBuffer* cmd,
                    AidsInstance* instance,
                    AidsDevice* device)
{
	VkBufferCopy copy = {
		.srcOffset = src_offset,
		.dstOffset = dest_offset,
		.size = n,
	};
	vkCmdCopyBuffer(cmd->vk_cmd, src->vk_buffer, dest->vk_buffer, 1, &copy);
	return true;
}
bool aidsBufferDupe(AidsBuffer* dest,
                    AidsBuffer* src,
                    const size_t n,
                    const size_t offset,
                    AidsCommandBuffer* cmd,
                    AidsInstance* instance,
                    AidsDevice* device)
{
	AIDS_ASSERT(aidsBufferInit(dest, src->size, src->vk_usage, src->vk_flags, instance, device));
	AIDS_ASSERT_FALLBACK(aidsBufferCopy(dest, src, src->size, 0, 0, cmd, instance, device), aidsBufferDeinit(dest, instance, device););
	return true;
}

bool aidsImageInit(AidsImage* image,
                   const uint32_t w,
                   const uint32_t h,
                   const uint32_t d,
                   const uint32_t mip,
                   const VkSampleCountFlagBits vk_samples,
                   const VkImageUsageFlagBits vk_usage,
                   const bool view,
                   const VkFormat vk_format,
                   const VkImageLayout vk_layout,
                   const bool host_local,
                   AidsInstance* instance,
                   AidsDevice* device)
{
	AIDS_MEMSET(image, 0, sizeof(AidsImage));

	VkImageCreateInfo image_info = {
		.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
		.imageType = VK_IMAGE_TYPE_2D,
		.format = vk_format,
		.extent = {
			.width = w,
			.height = h,
			.depth = d,
		},
		.mipLevels = mip,
		.arrayLayers = 1,
		.samples = vk_samples,
		.tiling = VK_IMAGE_TILING_OPTIMAL,
		.usage = vk_usage,
		.sharingMode = VK_SHARING_MODE_EXCLUSIVE,
		.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
	};
	AIDS_CHECK(vkCreateImage(device->vk_device, &image_info, instance->vk_allocator, &image->vk_image), {});

	VkMemoryRequirements memory_requirements;
	vkGetImageMemoryRequirements(device->vk_device, image->vk_image, &memory_requirements);

	uint32_t buffer_usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
	if (vk_usage & VK_IMAGE_USAGE_TRANSFER_SRC_BIT)
		buffer_usage |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
	if (vk_usage & VK_IMAGE_USAGE_TRANSFER_DST_BIT)
		buffer_usage |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;

	uint32_t location = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
	if (host_local)
		location = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT;
	AIDS_ASSERT_FALLBACK(aidsBufferInit(&image->buffer, memory_requirements.size, buffer_usage, location, instance, device),
	                     vkDestroyImage(device->vk_device, image->vk_image, instance->vk_allocator););
	AIDS_CHECK(vkBindImageMemory(device->vk_device, image->vk_image, image->buffer.vk_memory, 0),
	           vkDestroyImage(device->vk_device, image->vk_image, instance->vk_allocator););

	uint32_t aspect = VK_IMAGE_ASPECT_NONE;

	if (vk_usage & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT || vk_usage & VK_IMAGE_USAGE_STORAGE_BIT)
		aspect |= VK_IMAGE_ASPECT_COLOR_BIT;

	if (vk_usage & VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT)
		aspect |= VK_IMAGE_ASPECT_DEPTH_BIT;

	VkImageViewCreateInfo view_info = {
		.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
		.image = image->vk_image,
		.viewType = VK_IMAGE_VIEW_TYPE_2D,
		.format = vk_format,
		.components = {
			.r = VK_COMPONENT_SWIZZLE_R,
			.g = VK_COMPONENT_SWIZZLE_G,
			.b = VK_COMPONENT_SWIZZLE_B,
			.a = VK_COMPONENT_SWIZZLE_A,
		},
		.subresourceRange = {
			.aspectMask = aspect,
			.baseMipLevel = 0,
			.levelCount = 1,
			.baseArrayLayer = 0,
			.layerCount = 1,
		},
	};
	AIDS_CHECK(vkCreateImageView(device->vk_device, &view_info, instance->vk_allocator, &image->vk_view),
	           vkDestroyImage(device->vk_device, image->vk_image, instance->vk_allocator););

	image->w = w;
	image->h = h;
	image->vk_format = vk_format;
	image->vk_layout = vk_layout;

	return true;
}
void aidsImageDeinit(AidsImage* image, AidsInstance* instance, AidsDevice* device)
{
	if (device->vk_device == VK_NULL_HANDLE || instance->vk_instance == VK_NULL_HANDLE)
		return;
	aidsBufferDeinit(&image->buffer, instance, device);
	if (image->vk_view != VK_NULL_HANDLE)
		vkDestroyImageView(device->vk_device, image->vk_view, instance->vk_allocator);
	if (image->vk_image != VK_NULL_HANDLE)
		vkDestroyImage(device->vk_device, image->vk_image, instance->vk_allocator);
}
bool aidsImageConvert(AidsImage* image, const VkImageLayout vk_new_layout, AidsDevice* device, AidsCommandBuffer* cmd)
{
	if (image->vk_layout == vk_new_layout)
		return true;

	VkImageMemoryBarrier barrier = {
		.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
		.oldLayout = image->vk_layout,
		.newLayout = vk_new_layout,
		.image = image->vk_image,
		.subresourceRange = {
			.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
			.levelCount = 1,
			.layerCount = 1,
		},
	};

	VkPipelineStageFlagBits src_stage;
	VkPipelineStageFlagBits dest_stage;

	switch (image->vk_layout) {
	case VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL:
		src_stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
		barrier.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
		break;

	case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL:
		src_stage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
		barrier.srcAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
		break;

	case VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL:
		src_stage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
		barrier.srcAccessMask = VK_ACCESS_SHADER_READ_BIT;
		break;

	case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL:
		src_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
		barrier.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
		break;

	case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL:
		src_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
		barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
		break;

	case VK_IMAGE_LAYOUT_PRESENT_SRC_KHR:
		src_stage = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
		break;

	default:
		src_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		barrier.srcAccessMask = 0;
		break;
	}

	switch (vk_new_layout) {
	case VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL:
		dest_stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
		barrier.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
		break;

	case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL:
		dest_stage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
		barrier.dstAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
		break;

	case VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL:
		dest_stage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
		barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
		break;

	case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL:
		dest_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
		barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
		break;

	case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL:
		dest_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
		barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
		break;

	case VK_IMAGE_LAYOUT_PRESENT_SRC_KHR:
		dest_stage = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
		break;

	default:
		dest_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		barrier.dstAccessMask = 0;
		break;
	}

	aidsCommandBufferWait(cmd, device);
	vkCmdPipelineBarrier(cmd->vk_cmd, src_stage, dest_stage, 0, 0, NULL, 0, NULL, 1, &barrier);

	image->vk_layout = vk_new_layout;

	return true;
}

bool aidsRenderPassInit(AidsRenderPass* renderpass,
                        const uint32_t w,
                        const uint32_t h,
                        VkSampleCountFlagBits vk_samples,
                        AidsInstance* instance,
                        AidsDevice* device)
{
	VkAttachmentDescription color_attachment = {
		.format = device->vk_color_format,
		.samples = vk_samples,
		.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
		.storeOp = VK_ATTACHMENT_STORE_OP_STORE,
		.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
		.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
		.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
		.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
	};

	VkAttachmentDescription depth_attachment = {
		.format = device->vk_depth_format,
		.samples = vk_samples,
		.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
		.storeOp = VK_ATTACHMENT_STORE_OP_STORE,
		.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
		.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE,
		.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
		.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
	};

	VkAttachmentReference color_reference = {
		.attachment = 0,
		.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
	};

	VkAttachmentReference depth_reference;
	depth_reference.attachment = 1;
	switch (device->vk_depth_format) {
	case VK_FORMAT_D32_SFLOAT:
	case VK_FORMAT_D16_UNORM:
		depth_reference.layout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
		break;
	default:
		depth_reference.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
		break;
	}

	VkSubpassDescription subpass_description = {
		.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
		.colorAttachmentCount = 1,
		.pColorAttachments = &color_reference,
		.pDepthStencilAttachment = &depth_reference,
	};

	VkSubpassDependency subpass_dependency = {
		.srcSubpass = VK_SUBPASS_EXTERNAL,
		.dstSubpass = 0,
		.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
		.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
		.srcAccessMask = 0,
		.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
	};

	VkAttachmentDescription attachments[] = { color_attachment, depth_attachment };

	VkRenderPassCreateInfo renderpass_info = {
		.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
		.attachmentCount = 2,
		.pAttachments = attachments,
		.subpassCount = 1,
		.pSubpasses = &subpass_description,
		.dependencyCount = 1,
		.pDependencies = &subpass_dependency,
	};
	AIDS_CHECK(vkCreateRenderPass(device->vk_device, &renderpass_info, instance->vk_allocator, &renderpass->vk_render_pass), {});

	return true;
}
void aidsRenderPassDeinit(AidsRenderPass* renderpass, AidsInstance* instance, AidsDevice* device)
{
	if (device->vk_device == VK_NULL_HANDLE || instance->vk_instance == VK_NULL_HANDLE)
		return;
	if (renderpass->vk_render_pass != VK_NULL_HANDLE)
		vkDestroyRenderPass(device->vk_device, renderpass->vk_render_pass, instance->vk_allocator);
	AIDS_MEMSET(renderpass, 0, sizeof(AidsRenderPass));
}

bool aidsSwapchainInit(AidsSwapchain* swapchain,
                       AidsSwapchain* old_swapchain,
                       AidsSurface surface,
                       VkPresentModeKHR vk_present_mode,
                       AidsInstance* instance,
                       AidsDevice* device)
{
	AIDS_MEMSET(swapchain, 0, sizeof(AidsSwapchain));
	vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device->vk_physical_device, surface.vk_surface, &swapchain->vk_capabilities);

	uint32_t count = swapchain->vk_capabilities.minImageCount;
	if (count > 4 || count == 0)
		count = 4;

	VkSwapchainKHR old = VK_NULL_HANDLE;
	if (old_swapchain) {
		old = old_swapchain->vk_swapchain;
	}

	VkSwapchainCreateInfoKHR swapchain_info = {
		.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
		.surface = surface.vk_surface,
		.minImageCount = count,
		.imageFormat = device->vk_color_format,
		.imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
		.imageExtent = {
			.width = surface.w,
			.height = surface.h,
		},
		.imageArrayLayers = 1,
		.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
		.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
		.preTransform = swapchain->vk_capabilities.currentTransform,
		.compositeAlpha = VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR,
		.presentMode = VK_PRESENT_MODE_MAILBOX_KHR,
		.oldSwapchain = old,
		.clipped = VK_TRUE,
	};
	vkCreateSwapchainKHR(device->vk_device, &swapchain_info, instance->vk_allocator, &swapchain->vk_swapchain);

	if (old_swapchain)
		aidsSwapchainDeinit(old_swapchain, instance, device);

	VkImage staging[4];
	vkGetSwapchainImagesKHR(device->vk_device, swapchain->vk_swapchain, &count, NULL);
	vkGetSwapchainImagesKHR(device->vk_device, swapchain->vk_swapchain, &count, staging);

	for (int i = 0; i < count; i++) {
		VkImageViewCreateInfo view_info = {
			.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
			.image = staging[i],
			.viewType = VK_IMAGE_VIEW_TYPE_2D,
			.format = device->vk_color_format,
			.components = {
				.r = VK_COMPONENT_SWIZZLE_R,
				.g = VK_COMPONENT_SWIZZLE_G,
				.b = VK_COMPONENT_SWIZZLE_B,
				.a = VK_COMPONENT_SWIZZLE_A,
			},
			.subresourceRange = {
				.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
				.baseMipLevel = 0,
				.levelCount = 1,
				.baseArrayLayer = 0,
			},
		};
		AIDS_CHECK(vkCreateImageView(device->vk_device, &view_info, instance->vk_allocator, &swapchain->images[i].vk_view), {
			while (i > 0) {
				i--;
				vkDestroyImageView(device->vk_device, swapchain->images[i].vk_view, instance->vk_allocator);
				AIDS_MEMSET(&swapchain->images[i], 0, sizeof(AidsImage));
			}
		});

		VkSemaphoreCreateInfo semaphore_info = {
			.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
		};
		AIDS_CHECK(vkCreateSemaphore(device->vk_device, &semaphore_info, instance->vk_allocator, &swapchain->vk_image_available[i]), {
			while (i > 0) {
				vkDestroyImageView(device->vk_device, swapchain->images[i].vk_view, instance->vk_allocator);
				i--;
				vkDestroySemaphore(device->vk_device, swapchain->vk_image_available[i], instance->vk_allocator);
				vkDestroySemaphore(device->vk_device, swapchain->vk_render_complete[i], instance->vk_allocator);
				swapchain->vk_image_available[i] = VK_NULL_HANDLE;
			}
		});
		AIDS_CHECK(vkCreateSemaphore(device->vk_device, &semaphore_info, instance->vk_allocator, &swapchain->vk_render_complete[i]), {
			while (i > 0) {
				vkDestroyImageView(device->vk_device, swapchain->images[i].vk_view, instance->vk_allocator);
				vkDestroySemaphore(device->vk_device, swapchain->vk_image_available[i], instance->vk_allocator);
				i--;
				vkDestroySemaphore(device->vk_device, swapchain->vk_render_complete[i], instance->vk_allocator);
				swapchain->vk_image_available[i] = VK_NULL_HANDLE;
			}
		});

		swapchain->images[i].vk_image = staging[i];
		swapchain->images[i].vk_image = staging[i];
		swapchain->images[i].vk_layout = VK_IMAGE_LAYOUT_UNDEFINED;
		swapchain->images[i].w = surface.w;
		swapchain->images[i].h = surface.h;
		swapchain->images[i].vk_format = device->vk_color_format;
	}

	return true;
}
void aidsSwapchainDeinit(AidsSwapchain* swapchain, AidsInstance* instance, AidsDevice* device)
{
	if (instance->vk_instance == VK_NULL_HANDLE || device->vk_device == VK_NULL_HANDLE)
		return;
	for (int i = 0; i < swapchain->image_count; i++) {
		if (swapchain->images[i].vk_image != VK_NULL_HANDLE)
			vkDestroyImageView(device->vk_device, swapchain->images[i].vk_view, instance->vk_allocator);
		if (swapchain->vk_image_available[i] != VK_NULL_HANDLE)
			vkDestroySemaphore(device->vk_device, swapchain->vk_image_available[i], instance->vk_allocator);
		if (swapchain->vk_render_complete[i] != VK_NULL_HANDLE)
			vkDestroySemaphore(device->vk_device, swapchain->vk_render_complete[i], instance->vk_allocator);
	}
	vkDestroySwapchainKHR(device->vk_device, swapchain->vk_swapchain, instance->vk_allocator);
	AIDS_MEMSET(swapchain, 0, sizeof(AidsSwapchain));
}
bool aidsSwapchainNextImage(AidsSwapchain* swapchain, AidsDevice* device)
{
	VkResult result = vkAcquireNextImageKHR(device->vk_device,
	                                        swapchain->vk_swapchain,
	                                        1000 * 1000 * 1000,
	                                        swapchain->vk_image_available[swapchain->index],
	                                        VK_NULL_HANDLE,
	                                        &swapchain->index);

	if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR) {
		// TODO: resize
		return false;
	}
	AIDS_CHECK(result, {});

	return true;
}
inline bool aidsSwapchainPresent(AidsSwapchain* swapchain, AidsDevice* device)
{
	VkPresentInfoKHR present_info = {
		.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
		.waitSemaphoreCount = 1,
		.pWaitSemaphores = &swapchain->vk_render_complete[swapchain->index],
		.swapchainCount = 1,
		.pSwapchains = &swapchain->vk_swapchain,
		.pImageIndices = &swapchain->index,
	};

	// VkResult result = vkQueuePresentKHR(device->present_queue ? device->present_queue : device->graphics_queue, &present_info);
	VkResult result = vkQueuePresentKHR(device->present_queue, &present_info);

	if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR) {
		// resize needed
		return false;
	}
	AIDS_CHECK(result, {});
	return true;
}

typedef enum aids_blend_mode {
	// glass
	// (new * new_alpha) + (old * (1 - new_alpha));
	AIDS_BLEND_MODE_ALPHA = 0,

	// muzzle flash
	// new + old
	AIDS_BLEND_MODE_ADDITIVE,

	// everything else
	// (new * constant) + (old * (1 - constant))
	AIDS_BLEND_MODE_CONSTANT,

	// for stuff that glows
	// new * (old * (1 - new_alpha))
	AIDS_BLEND_MODE_PREMUL_ALPHA,
} aids_blend_mode;

typedef struct AidsPipelineConfig {
	struct {
		AidsShader* shaders;
		size_t count;
	} shaders;

	struct {
		VkSampleCountFlagBits vk_samples;
		float shading;
	} multisampling;

	struct {
		// probably important
		bool enabled;

		struct {
			bool enabled;
			float width;
		} wireframe;

		struct {
			VkCullModeFlags vk_mode;
			VkFrontFace vk_front_face;
		} cull;

		struct {
			bool enabled;
			float constant;
			float slope;
			float clamp;
		} depth_bias;
	} rasterization;

	struct {
		bool enabled;
		bool write;
		bool stencil;
		VkCompareOp vk_compare;
		VkStencilOpState vk_front;
		VkStencilOpState vk_back;
	} depth;

	struct {
		bool enabled;
		aids_blend_mode mode;
		float default_constant[4];
	} blend;

	size_t push_constant_size;
} AidsPipelineConfig;

typedef struct AidsObject {
	VkDeviceSize v;
	VkDeviceSize n;
} AidsObject;

typedef struct AidsPipelineLayout {
	size_t max_textures;
	size_t max_models;
	AidsBuffer textures;
	AidsBuffer models;
	VkDescriptorPool vk_descriptor_pool;
	VkDescriptorSet vk_descriptor_sets[4];
	VkDescriptorSetLayout vk_descriptor_layout;
	VkPipelineLayout vk_pipeline_layout;
} AidsPipelineLayout;

bool aidsPipelineLayoutInit(AidsPipelineLayout* layout, const size_t max_textures, const size_t max_models, AidsInstance* instance, AidsDevice* device)
{
	VkDescriptorPoolSize size = {
		.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
		.descriptorCount = 4,
	};
	VkDescriptorPoolCreateInfo pool_info = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
		.maxSets = 1,
		.poolSizeCount = 1,
		.pPoolSizes = &size,
	};
	vkCreateDescriptorPool(device->vk_device, &pool_info, instance->vk_allocator, &layout->vk_descriptor_pool);

	VkDescriptorSetLayoutBinding binding = {
		.binding = 0,
		.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
		.descriptorCount = 4,
		.stageFlags = VK_SHADER_STAGE_ALL,
	};
	VkDescriptorSetLayoutCreateInfo layout_info = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
		.bindingCount = 1,
		.pBindings = &binding,
	};
	AIDS_CHECK(
		vkCreateDescriptorSetLayout(device->vk_device, &layout_info, instance->vk_allocator, &layout->vk_descriptor_layout),
		vkDestroyDescriptorPool(device->vk_device, layout->vk_descriptor_pool, instance->vk_allocator);
	);

	VkDescriptorSetAllocateInfo allocate_info = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
		.descriptorPool = layout->vk_descriptor_pool,
		.descriptorSetCount = 1,
		.pSetLayouts = &layout->vk_descriptor_layout,
	};
	AIDS_CHECK(
		vkAllocateDescriptorSets(device->vk_device, &allocate_info, layout->vk_descriptor_sets),
		vkDestroyDescriptorSetLayout(device->vk_device, layout->vk_descriptor_layout, instance->vk_allocator);
		vkDestroyDescriptorPool(device->vk_device, layout->vk_descriptor_pool, instance->vk_allocator);
	);
	
	return true;
}
void aidsPipelineDeinit(AidsPipelineLayout* layout, AidsInstance* instance, AidsDevice* device)
{
	vkFreeDescriptorSets(device->vk_device, layout->vk_descriptor_pool, 4, layout->vk_descriptor_sets);
}

bool aidsPipelineInit(const AidsPipelineConfig* config, AidsShader* shaders, const size_t shader_count, AidsInstance* instance, AidsDevice* device, AidsRenderPass* renderpass)
{
	VkPipelineShaderStageCreateInfo* stages = (VkPipelineShaderStageCreateInfo*)AIDS_MALLOC(sizeof(VkPipelineShaderStageCreateInfo) * shader_count);
	for (int i = 0; i < shader_count; i++) {
		VkShaderModuleCreateInfo module_info = {
			.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
			.codeSize = shaders[i].size,
			.pCode = shaders[i].data,
		};
		AIDS_CHECK(
			vkCreateShaderModule(device->vk_device, &module_info, instance->vk_allocator, &stages[i].module),
			while (i >= 0) {
				i--;
				vkDestroyShaderModule(device->vk_device, stages[i].module, instance->vk_allocator);
			}
			AIDS_FREE(stages);
		);

		stages[i].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
		switch (shaders[i].type) {
		case AIDS_SHADER_TYPE_VERTEX:
			stages[i].stage = VK_SHADER_STAGE_VERTEX_BIT;
			break;
		case AIDS_SHADER_TYPE_FRAGMENT:
			stages[i].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
			break;
		case AIDS_SHADER_TYPE_COMPUTE:
			stages[i].stage = VK_SHADER_STAGE_COMPUTE_BIT;
			break;
		}

		stages[i].pName = shaders[i].entry;
	}

	// TODO: make BDA not mandatory
	VkPipelineVertexInputStateCreateInfo vertex_input = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
	};

	VkPipelineInputAssemblyStateCreateInfo input_assembly = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
		.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
	};

	// TODO: tessellation
	VkPipelineTessellationStateCreateInfo tessellation = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO,
	};

	VkPipelineViewportStateCreateInfo viewport = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
		.viewportCount = 1,
		.scissorCount = 1,
	};

	VkPipelineRasterizationStateCreateInfo rasterization = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
		.depthClampEnable = device->vk_features.depthClamp,
		.rasterizerDiscardEnable = (config->rasterization.enabled) ? VK_FALSE : VK_TRUE,
		.polygonMode = (config->rasterization.wireframe.enabled) ? VK_POLYGON_MODE_LINE : VK_POLYGON_MODE_FILL,
		.cullMode = config->rasterization.cull.vk_mode,
		.frontFace = config->rasterization.cull.vk_front_face,
		.depthBiasEnable = (config->rasterization.depth_bias.enabled) ? VK_TRUE : VK_FALSE,
		.depthBiasConstantFactor = config->rasterization.depth_bias.constant,
		.depthBiasClamp = config->rasterization.depth_bias.clamp,
		.depthBiasSlopeFactor = config->rasterization.depth_bias.slope,
		.lineWidth = (device->vk_features.wideLines) ? config->rasterization.wireframe.width : 1.0f,
	};

	VkPipelineMultisampleStateCreateInfo multisample = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
		.rasterizationSamples = config->multisampling.vk_samples,
		.sampleShadingEnable = (config->multisampling.shading != 0.0) ? VK_TRUE : VK_FALSE,
		.minSampleShading = config->multisampling.shading,
		.alphaToCoverageEnable = VK_TRUE,
	};

	VkPipelineDepthStencilStateCreateInfo depth = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
		.depthTestEnable = (config->depth.enabled) ? VK_TRUE : VK_FALSE,
		.depthWriteEnable = (config->depth.write) ? VK_TRUE : VK_FALSE,
		.depthCompareOp = config->depth.vk_compare,
		.stencilTestEnable = (config->depth.stencil) ? VK_TRUE : VK_FALSE,
		.front = config->depth.vk_front,
		.back = config->depth.vk_back,
	};

	VkPipelineColorBlendAttachmentState blend_attachment = {
		.blendEnable = (config->blend.enabled) ? VK_TRUE : VK_FALSE,
		.colorBlendOp = VK_BLEND_OP_ADD,
		.alphaBlendOp = VK_BLEND_OP_ADD,
		.colorWriteMask = VK_COLOR_COMPONENT_R_BIT |
		                  VK_COLOR_COMPONENT_G_BIT |
		                  VK_COLOR_COMPONENT_B_BIT |
		                  VK_COLOR_COMPONENT_A_BIT,
	};

	switch (config->blend.mode) {
	case AIDS_BLEND_MODE_ALPHA:
		blend_attachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
		blend_attachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
		blend_attachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
		blend_attachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
		break;

	case AIDS_BLEND_MODE_ADDITIVE:
		blend_attachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
		blend_attachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE;
		blend_attachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
		blend_attachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
		break;

	case AIDS_BLEND_MODE_PREMUL_ALPHA:
		blend_attachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
		blend_attachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
		break;

	case AIDS_BLEND_MODE_CONSTANT:
		blend_attachment.srcColorBlendFactor = VK_BLEND_FACTOR_CONSTANT_COLOR;
		blend_attachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
		blend_attachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_CONSTANT_ALPHA;
		blend_attachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA;
		break;
	}

	VkPipelineColorBlendStateCreateInfo blend = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
		.attachmentCount = 1,
		.pAttachments = &blend_attachment,
		.blendConstants = {
			config->blend.default_constant[0],
			config->blend.default_constant[1],
			config->blend.default_constant[2],
			config->blend.default_constant[3],
		},
	};

	VkDynamicState dynamic_states[3] = {
		VK_DYNAMIC_STATE_BLEND_CONSTANTS,
		VK_DYNAMIC_STATE_VIEWPORT,
		VK_DYNAMIC_STATE_SCISSOR,
	};

	VkPipelineDynamicStateCreateInfo dynamic = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
		.dynamicStateCount = sizeof(dynamic_states) / sizeof(dynamic_states[0]),
		.pDynamicStates = dynamic_states,
	};

	VkPipelineLayoutCreateInfo layout = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
		.setLayoutCount = 
	}

	VkPipeline pipeline;
	VkGraphicsPipelineCreateInfo pipeline_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_CREATE_INFO_KHR,
		.stageCount = 2,
		.pStages = stages,
		.pVertexInputState = &vertex_input,
		.pInputAssemblyState = &input_assembly,
		.pTessellationState = &tessellation,
		.pViewportState = &viewport,
		.pRasterizationState = &rasterization,
		.pMultisampleState = &multisample,
		.pDepthStencilState = &depth,
		.pColorBlendState = &blend,
		.pDynamicState = &dynamic,
		.layout = 0,
		.renderPass = 1,
		.subpass = 1,
		.basePipelineHandle = 1,
		.basePipelineIndex = 1,
	};

	for (int i = 0; i < shader_count; i++)
		vkDestroyShaderModule(device->vk_device, stages[i].module, instance->vk_allocator);
	AIDS_FREE(stages);
}

#endif // AIDS_IMPLEMENTATION

#endif // AIDS_INCLUDED
