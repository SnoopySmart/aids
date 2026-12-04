#include <stdbool.h>
#include <vulkan/vulkan_core.h>
#define AIDS_IMPLEMENTATION
#include "aids.h"

#include <stdio.h>

int main(void)
{
#define TRY(x)                                     \
	do {                                           \
		if (!(x)) {                                \
			fprintf(stderr, "'%s' failure\n", #x); \
			goto end;                              \
		}                                          \
	} while (0)

	AidsInstance instance;
	AidsDevice device;
	AidsRenderPass renderpass;
	AidsImage image;

	TRY(aidsInstanceInit(&instance, NULL));
	TRY(aidsDeviceInit(&device, &instance));
	TRY(aidsRenderPassInit(&renderpass, 2560, 1440, VK_SAMPLE_COUNT_1_BIT, &instance, &device));
	TRY(aidsImageInit(&image,
	                  2560,
	                  1440,
	                  1,
	                  1,
	                  VK_SAMPLE_COUNT_1_BIT,
	                  VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
	                  true,
	                  device.vk_color_format,
	                  VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
	                  false,
	                  &instance,
	                  &device));

end:
	aidsImageDeinit(&image, &instance, &device);
	aidsRenderPassDeinit(&renderpass, &instance, &device);
	aidsDeviceDeinit(&device, &instance);
	aidsInstanceDeinit(&instance);
}
