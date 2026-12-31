// Draws with Vulkan 1.1.
//
// Everything goes into one list of commands, in the order in which the game asks for it, also new pixels for textures. The list is sent when a picture
// is shown or read, or when much has come together. Three lists take turns; what a list needs is only used again when the graphics card is done with it.
#define VK_NO_PROTOTYPES
#include <stdint.h>
#include <vulkan/vulkan_core.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Platform.h"
#include "Renderer.h"
#include "vulkan/Shaders.h"

#define COUNT(array) (sizeof(array) / sizeof((array)[0]))
#define NUM_LISTS 3
#define NUM_SAMPLERS 16
#define NUM_WAYS 256
#define MAX_SHOWN 8
#define MAX_CARDS 16
#define SETS_IN_POOL 256
#define BUFFER_SIZE (4 << 20)
#define MEMORY_SIZE (32 << 20)
// A list is sent when it has taken this much memory.
#define MUCH (48 << 20)
#define CHECKING_LAYER "VK_LAYER_KHRONOS_validation"
#define PICTURE_FORMAT VK_FORMAT_R8G8B8A8_UNORM
#define DEPTH_FORMAT VK_FORMAT_D32_SFLOAT

static struct {
	PFN_vkGetInstanceProcAddr GetInstanceProcAddr;
#define VULKAN_GLOBAL(name) PFN_vk##name name;
#define VULKAN_INSTANCE(name) PFN_vk##name name;
#define VULKAN_DEVICE(name) PFN_vk##name name;
#include "vulkan/Functions.h"
} vk;

// Memory of the graphics card for many images.
struct Range {
	VkDeviceSize start;
	VkDeviceSize end;
	struct Range* next;
};
struct Memory {
	VkDeviceMemory memory;
	VkDeviceSize size;
	uint32_t type;
	// What is taken, in the order of the places.
	struct Range* taken;
	struct Memory* next;
};
struct Place {
	struct Memory* memory;
	struct Range* range;
};

struct RendererImage {
	int width;
	int height;
	VkImage image;
	VkImageView view;
	struct Place place;
	VkImageLayout layout;
	VkDescriptorPool pool;
	VkDescriptorSet set;
	// Only of a picture to draw into.
	VkImage depth;
	VkImageView depthView;
	struct Place depthPlace;
	VkFramebuffer framebuffer;
	struct RendererImage* next;
};

// Memory that the program writes: vertices, indices, constants and pixels on their way to a texture.
struct Buffer {
	VkBuffer buffer;
	VkDeviceMemory memory;
	char* data;
	int size;
	int used;
	// For the constants.
	VkDescriptorSet set;
	struct Buffer* next;
};

struct List {
	VkCommandPool pool;
	VkCommandBuffer commands;
	VkFence done;
	// The window has given the image to draw into.
	VkSemaphore received;
	// The first one is being filled.
	struct Buffer* buffers;
	int used;
	// Images that nobody needs when this list is done.
	struct RendererImage* deleted;
};

// Like the uniform block in state.glsl.
struct Constants {
	float matrix[16];
	float coordsMatrix[16];
	float normalMatrix[3][4];
	float distanceFactors[4];
	float factor[4];
	float fogColor[4];
	int colorOperation[4];
	int alphaOperation[4];
	float size[2];
	float depthSteps;
	float alphaReference;
	float fogStart;
	float fogEnd;
	int onScreen;
	int isFlat;
	int coordsFromNormal;
	int textured;
	int addSpecular;
	int fog;
	int alphaFunction;
};

// What Vulkan wants to know beforehand of a way to draw.
struct Way {
	int onScreen;
	int kind;
	int size;
	int normal;
	int diffuse;
	int specular;
	int coords;
	int blend;
	int sourceBlend;
	int targetBlend;
	int depthTest;
	int depthWrite;
	int depthFunction;
	int cull;
};
struct Pipeline {
	struct Way way;
	VkPipeline pipeline;
	struct Pipeline* next;
};

static VkInstance instance;
static VkSurfaceKHR surface;
static VkPhysicalDevice card;
static VkPhysicalDeviceProperties cardProperties;
static VkPhysicalDeviceMemoryProperties cardMemory;
static VkDevice device;
static uint32_t family;
static VkQueue queue;

static VkRenderPass renderPass;
static VkDescriptorSetLayout constantsLayout;
static VkDescriptorSetLayout imageLayout;
static VkDescriptorSetLayout samplerLayout;
static VkPipelineLayout pipelineLayout;
static VkShaderModule vertexModule;
static VkShaderModule pixelModule;
static VkDescriptorSet samplerSets[NUM_SAMPLERS];
static struct Pipeline* pipelines[NUM_WAYS];
static struct Memory* memories;
static struct Buffer* freeBuffers;
static VkDescriptorPool lastPool;
// For what is drawn without a texture.
static struct RendererImage* white;
// What a vertex does not have: 16 bytes of 0, then white.
static struct Buffer* missing;

static struct List lists[NUM_LISTS];
static struct List* list;
// The picture that the commands draw into at the moment.
static struct RendererImage* drawing;
// What the list is set to; valid if knownState.
static struct RendererState current;
static struct RendererImage* currentTarget;
static VkPipeline currentPipeline;
static int knownState;

static struct {
	VkSwapchainKHR swapchain;
	uint32_t count;
	VkImage images[MAX_SHOWN];
	// The image can be shown.
	VkSemaphore finished[MAX_SHOWN];
	int width;
	int height;
	// The size of the window for which it was made.
	int windowWidth;
	int windowHeight;
} screen;

static char problem[256];

[[noreturn]] static void Fail(const char* what, int result)
{
	fprintf(stderr, "Vulkan: %s (%d)\n", what, result);
	exit(1);
}

static void Check(VkResult result, const char* what)
{
	if (result < 0)
		Fail(what, result);
}

static VKAPI_ATTR VkBool32 VKAPI_CALL PrintMessage(VkDebugUtilsMessageSeverityFlagBitsEXT, VkDebugUtilsMessageTypeFlagsEXT,
	const VkDebugUtilsMessengerCallbackDataEXT* data, void*)
{
	fprintf(stderr, "Vulkan: %s\n", data->pMessage);
	return VK_FALSE;
}

static const char* StartInstance()
{
	const char* extensions[16];
	const char* const* needed;
	const char* layer = CHECKING_LAYER;
	unsigned int count;
	uint32_t version = 0;
	VkResult result;
	VkApplicationInfo program;
	VkInstanceCreateInfo info;
	VkDebugUtilsMessengerCreateInfoEXT messages;

	vk.GetInstanceProcAddr = (PFN_vkGetInstanceProcAddr) PlatformVulkanFunctions();
	if (!vk.GetInstanceProcAddr)
		return "there is no Vulkan";
#define VULKAN_GLOBAL(name) \
	if (!(vk.name = (PFN_vk##name) vk.GetInstanceProcAddr(NULL, "vk" #name))) \
		return "there is no Vulkan 1.1";
#include "vulkan/Functions.h"
	if (vk.EnumerateInstanceVersion(&version) != VK_SUCCESS || version < VK_API_VERSION_1_1)
		return "there is no Vulkan 1.1";
	needed = PlatformVulkanExtensions(&count);
	if (!needed || count > COUNT(extensions) - 1)
		return "Vulkan cannot draw in a window";
	memcpy(extensions, needed, count * sizeof(*needed));

	memset(&program, 0, sizeof(program));
	program.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	program.pApplicationName = "island2";
	program.apiVersion = VK_API_VERSION_1_1;
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	info.pApplicationInfo = &program;
	memset(&messages, 0, sizeof(messages));
	messages.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
	messages.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
	messages.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
	messages.pfnUserCallback = PrintMessage;
	if (PlatformCheckVulkan()) {
		extensions[count++] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
		info.enabledLayerCount = 1;
		info.ppEnabledLayerNames = &layer;
		info.pNext = &messages;
	}
	info.enabledExtensionCount = count;
	info.ppEnabledExtensionNames = extensions;
	result = vk.CreateInstance(&info, NULL, &instance);
	if (result == VK_ERROR_LAYER_NOT_PRESENT)
		return "/checkvulkan needs " CHECKING_LAYER ", which is not installed";
	if (result != VK_SUCCESS)
		return "Vulkan does not start";
#define VULKAN_INSTANCE(name) \
	if (!(vk.name = (PFN_vk##name) vk.GetInstanceProcAddr(instance, "vk" #name))) \
		return "the function vk" #name " is missing";
#include "vulkan/Functions.h"
	if (PlatformCheckVulkan()) {
		PFN_vkCreateDebugUtilsMessengerEXT create =
			(PFN_vkCreateDebugUtilsMessengerEXT) vk.GetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
		VkDebugUtilsMessengerEXT messenger;

		// A check that checks nothing must not look like a good one.
		if (!create || create(instance, &messages, NULL, &messenger) != VK_SUCCESS)
			return "/checkvulkan gets no messages";
	}
	if (!PlatformVulkanSurface(instance, &surface))
		return "Vulkan cannot draw in the window";
	return NULL;
}

static int HasSwapchain(VkPhysicalDevice which)
{
	uint32_t count = 0;
	VkExtensionProperties* extensions;
	int found = 0;

	if (vk.EnumerateDeviceExtensionProperties(which, NULL, &count, NULL) != VK_SUCCESS || !count)
		return 0;
	extensions = (VkExtensionProperties*) malloc(count * sizeof(*extensions));
	if (vk.EnumerateDeviceExtensionProperties(which, NULL, &count, extensions) >= 0) {
		while (count--)
			found |= !strcmp(extensions[count].extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME);
	}
	free(extensions);
	return found;
}

// A queue that both draws and shows pictures in the window.
static int FindFamily(VkPhysicalDevice which, uint32_t* found)
{
	VkQueueFamilyProperties families[32];
	uint32_t count = COUNT(families);
	uint32_t i;

	vk.GetPhysicalDeviceQueueFamilyProperties(which, &count, families);
	for (i = 0; i < count; i++) {
		VkBool32 shows = VK_FALSE;

		if (families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT && vk.GetPhysicalDeviceSurfaceSupportKHR(which, i, surface, &shows) == VK_SUCCESS && shows) {
			*found = i;
			return 1;
		}
	}
	return 0;
}

// The fastest kind first. A processor that draws is the last resort.
static int RateCard(VkPhysicalDeviceType type)
{
	switch (type) {
	case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
		return 4;
	case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
		return 3;
	case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
		return 2;
	default:
		return 1;
	}
}

static const char* StartDevice()
{
	static const char* const extension = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
	static const float priority = 1.0f;
	VkPhysicalDevice cards[MAX_CARDS];
	uint32_t count = MAX_CARDS;
	uint32_t i;
	int best = 0;
	VkDeviceQueueCreateInfo queueInfo;
	VkDeviceCreateInfo info;

	if (vk.EnumeratePhysicalDevices(instance, &count, cards) < 0)
		count = 0;
	for (i = 0; i < count; i++) {
		VkPhysicalDeviceProperties properties;
		uint32_t itsFamily;

		vk.GetPhysicalDeviceProperties(cards[i], &properties);
		if (RateCard(properties.deviceType) <= best || properties.apiVersion < VK_API_VERSION_1_1 || !HasSwapchain(cards[i]) ||
			!FindFamily(cards[i], &itsFamily))
			continue;
		best = RateCard(properties.deviceType);
		card = cards[i];
		cardProperties = properties;
		family = itsFamily;
	}
	if (!best)
		return "there is no graphics card with Vulkan 1.1";
	vk.GetPhysicalDeviceMemoryProperties(card, &cardMemory);
	if (PlatformCheckVulkan())
		fprintf(stderr, "Checking Vulkan with %s\n", cardProperties.deviceName);

	memset(&queueInfo, 0, sizeof(queueInfo));
	queueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
	queueInfo.queueFamilyIndex = family;
	queueInfo.queueCount = 1;
	queueInfo.pQueuePriorities = &priority;
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	info.queueCreateInfoCount = 1;
	info.pQueueCreateInfos = &queueInfo;
	info.enabledExtensionCount = 1;
	info.ppEnabledExtensionNames = &extension;
	if (vk.CreateDevice(card, &info, NULL, &device) != VK_SUCCESS) {
		snprintf(problem, sizeof(problem), "the graphics card %.200s does not start with Vulkan", cardProperties.deviceName);
		return problem;
	}
#define VULKAN_DEVICE(name) \
	if (!(vk.name = (PFN_vk##name) vk.GetDeviceProcAddr(device, "vk" #name))) \
		return "the function vk" #name " is missing";
#include "vulkan/Functions.h"
	vk.GetDeviceQueue(device, family, 0, &queue);
	return NULL;
}

// The wishes count only if there is such memory. Returns 0 if there is none.
static int Allocate(const VkMemoryRequirements* needs, VkDeviceSize size, VkMemoryPropertyFlags wanted, VkMemoryPropertyFlags wished, VkDeviceMemory* memory,
	uint32_t* type)
{
	VkMemoryAllocateInfo info;
	int pass;
	uint32_t i;

	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	info.allocationSize = size;
	for (pass = 0; pass < 2; pass++) {
		VkMemoryPropertyFlags flags = pass ? wanted : wanted | wished;

		for (i = 0; i < cardMemory.memoryTypeCount; i++) {
			if (!(needs->memoryTypeBits >> i & 1) || (cardMemory.memoryTypes[i].propertyFlags & flags) != flags)
				continue;
			info.memoryTypeIndex = i;
			if (vk.AllocateMemory(device, &info, NULL, memory) == VK_SUCCESS) {
				*type = i;
				return 1;
			}
		}
	}
	return 0;
}

static int TakeRange(struct Memory* memory, const VkMemoryRequirements* needs, struct Place* place)
{
	struct Range** link = &memory->taken;
	VkDeviceSize start = 0;

	for (;;) {
		VkDeviceSize end = *link ? (*link)->start : memory->size;

		start = (start + needs->alignment - 1) / needs->alignment * needs->alignment;
		if (start + needs->size <= end) {
			struct Range* range = (struct Range*) malloc(sizeof(*range));

			range->start = start;
			range->end = start + needs->size;
			range->next = *link;
			*link = range;
			place->memory = memory;
			place->range = range;
			return 1;
		}
		if (!*link)
			return 0;
		start = (*link)->end;
		link = &(*link)->next;
	}
}

static void GiveMemory(VkImage image, struct Place* place)
{
	VkMemoryRequirements needs;
	struct Memory* memory;

	vk.GetImageMemoryRequirements(device, image, &needs);
	for (memory = memories; memory; memory = memory->next) {
		if (needs.memoryTypeBits >> memory->type & 1 && TakeRange(memory, &needs, place))
			break;
	}
	if (!memory) {
		memory = (struct Memory*) calloc(1, sizeof(*memory));
		memory->size = needs.size > MEMORY_SIZE ? needs.size : MEMORY_SIZE;
		if (!Allocate(&needs, memory->size, 0, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, &memory->memory, &memory->type))
			Fail("no memory for pictures", 0);
		memory->next = memories;
		memories = memory;
		TakeRange(memory, &needs, place);
	}
	Check(vk.BindImageMemory(device, image, place->memory->memory, place->range->start), "vkBindImageMemory");
}

static void FreePlace(struct Place* place)
{
	struct Range** link = &place->memory->taken;

	while (*link != place->range)
		link = &(*link)->next;
	*link = place->range->next;
	free(place->range);
}

static VkDescriptorSet MakeSet(VkDescriptorSetLayout layout, VkDescriptorPool* from)
{
	VkDescriptorSetAllocateInfo info;
	VkDescriptorSet set;
	int again;

	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	info.descriptorSetCount = 1;
	info.pSetLayouts = &layout;
	for (again = 0; again < 2; again++) {
		VkDescriptorPoolSize sizes[3];
		VkDescriptorPoolCreateInfo pool;

		info.descriptorPool = lastPool;
		if (lastPool && vk.AllocateDescriptorSets(device, &info, &set) == VK_SUCCESS) {
			*from = lastPool;
			return set;
		}
		// Full. The sets that are freed in it are lost, but the images of a zone come and go together.
		sizes[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
		sizes[1].type = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
		sizes[2].type = VK_DESCRIPTOR_TYPE_SAMPLER;
		sizes[0].descriptorCount = sizes[1].descriptorCount = sizes[2].descriptorCount = SETS_IN_POOL;
		memset(&pool, 0, sizeof(pool));
		pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
		pool.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
		pool.maxSets = SETS_IN_POOL;
		pool.poolSizeCount = COUNT(sizes);
		pool.pPoolSizes = sizes;
		Check(vk.CreateDescriptorPool(device, &pool, NULL, &lastPool), "vkCreateDescriptorPool");
	}
	Fail("no descriptor sets", 0);
}

static void WriteSet(VkDescriptorSet set, VkDescriptorType type, VkBuffer buffer, VkSampler sampler, VkImageView view)
{
	VkDescriptorBufferInfo bufferInfo;
	VkDescriptorImageInfo imageInfo;
	VkWriteDescriptorSet write;

	memset(&bufferInfo, 0, sizeof(bufferInfo));
	bufferInfo.buffer = buffer;
	bufferInfo.range = sizeof(struct Constants);
	memset(&imageInfo, 0, sizeof(imageInfo));
	imageInfo.sampler = sampler;
	imageInfo.imageView = view;
	imageInfo.imageLayout = view ? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL : VK_IMAGE_LAYOUT_UNDEFINED;
	memset(&write, 0, sizeof(write));
	write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	write.dstSet = set;
	write.descriptorCount = 1;
	write.descriptorType = type;
	if (buffer)
		write.pBufferInfo = &bufferInfo;
	else
		write.pImageInfo = &imageInfo;
	vk.UpdateDescriptorSets(device, 1, &write, 0, NULL);
}

static struct Buffer* MakeBuffer(int size, VkBufferUsageFlags usage, VkMemoryPropertyFlags wished)
{
	struct Buffer* buffer = (struct Buffer*) calloc(1, sizeof(*buffer));
	VkBufferCreateInfo info;
	VkMemoryRequirements needs;
	uint32_t type;

	buffer->size = size;
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	info.size = (VkDeviceSize) size;
	info.usage = usage;
	Check(vk.CreateBuffer(device, &info, NULL, &buffer->buffer), "vkCreateBuffer");
	vk.GetBufferMemoryRequirements(device, buffer->buffer, &needs);
	if (!Allocate(&needs, needs.size, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, wished, &buffer->memory, &type))
		Fail("no memory for vertices", 0);
	Check(vk.BindBufferMemory(device, buffer->buffer, buffer->memory, 0), "vkBindBufferMemory");
	Check(vk.MapMemory(device, buffer->memory, 0, VK_WHOLE_SIZE, 0, (void**) &buffer->data), "vkMapMemory");
	return buffer;
}

// Memory that lasts until the list is done. The buffer it is in becomes the first one of the list.
static char* Take(int size, int alignment, int* place)
{
	struct Buffer* buffer = list->buffers;
	int start = buffer ? (buffer->used + alignment - 1) / alignment * alignment : 0;

	if (!buffer || start + size > buffer->size) {
		struct Buffer** link = &freeBuffers;

		while (*link && (*link)->size < size)
			link = &(*link)->next;
		buffer = *link;
		if (buffer)
			*link = buffer->next;
		else {
			VkDescriptorPool pool;

			buffer = MakeBuffer(size > BUFFER_SIZE ? size : BUFFER_SIZE, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
				VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT, 0);
			buffer->set = MakeSet(constantsLayout, &pool);
			WriteSet(buffer->set, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, buffer->buffer, 0, 0);
		}
		buffer->next = list->buffers;
		list->buffers = buffer;
		list->used += buffer->size;
		start = 0;
	}
	buffer->used = start + size;
	*place = start;
	return buffer->data + start;
}

static void Destroy(struct RendererImage* image)
{
	if (image->framebuffer) {
		vk.DestroyFramebuffer(device, image->framebuffer, NULL);
		vk.DestroyImageView(device, image->depthView, NULL);
		vk.DestroyImage(device, image->depth, NULL);
		FreePlace(&image->depthPlace);
	}
	vk.FreeDescriptorSets(device, image->pool, 1, &image->set);
	vk.DestroyImageView(device, image->view, NULL);
	vk.DestroyImage(device, image->image, NULL);
	FreePlace(&image->place);
	free(image);
}

// Waits until the graphics card is done with what the list had before.
static void BeginList()
{
	VkCommandBufferBeginInfo info;

	Check(vk.WaitForFences(device, 1, &list->done, VK_TRUE, UINT64_MAX), "vkWaitForFences");
	while (list->buffers) {
		struct Buffer* buffer = list->buffers;

		list->buffers = buffer->next;
		buffer->used = 0;
		buffer->next = freeBuffers;
		freeBuffers = buffer;
	}
	list->used = 0;
	while (list->deleted) {
		struct RendererImage* image = list->deleted;

		list->deleted = image->next;
		Destroy(image);
	}
	Check(vk.ResetCommandPool(device, list->pool, 0), "vkResetCommandPool");
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
	Check(vk.BeginCommandBuffer(list->commands, &info), "vkBeginCommandBuffer");
	knownState = 0;
	currentPipeline = 0;
}

static void StopDrawing()
{
	if (drawing)
		vk.CmdEndRenderPass(list->commands);
	drawing = NULL;
}

// Sends the list and begins the next one. The semaphores are for the window.
static void Send(VkSemaphore before, VkSemaphore after)
{
	VkPipelineStageFlags stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
	VkSubmitInfo info;

	StopDrawing();
	Check(vk.EndCommandBuffer(list->commands), "vkEndCommandBuffer");
	Check(vk.ResetFences(device, 1, &list->done), "vkResetFences");
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	info.waitSemaphoreCount = before != 0;
	info.pWaitSemaphores = &before;
	info.pWaitDstStageMask = &stage;
	info.commandBufferCount = 1;
	info.pCommandBuffers = &list->commands;
	info.signalSemaphoreCount = after != 0;
	info.pSignalSemaphores = &after;
	Check(vk.QueueSubmit(queue, 1, &info, list->done), "vkQueueSubmit");
	list = list == &lists[NUM_LISTS - 1] ? lists : list + 1;
}

static void Barrier(VkImage image, VkImageAspectFlags aspect, VkImageLayout from, VkImageLayout to, VkPipelineStageFlags fromStage, VkPipelineStageFlags toStage)
{
	VkImageMemoryBarrier barrier;

	memset(&barrier, 0, sizeof(barrier));
	barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
	barrier.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
	barrier.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
	barrier.oldLayout = from;
	barrier.newLayout = to;
	barrier.srcQueueFamilyIndex = barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.image = image;
	barrier.subresourceRange.aspectMask = aspect;
	barrier.subresourceRange.levelCount = barrier.subresourceRange.layerCount = 1;
	vk.CmdPipelineBarrier(list->commands, fromStage, toStage, 0, 0, NULL, 0, NULL, 1, &barrier);
}

// Makes an image ready for something else, after all that was done with it before.
static void Move(struct RendererImage* image, VkImageLayout layout)
{
	StopDrawing();
	Barrier(image->image, VK_IMAGE_ASPECT_COLOR_BIT, image->layout, layout, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT);
	image->layout = layout;
}

static void DrawInto(struct RendererImage* target)
{
	VkRenderPassBeginInfo info;

	if (drawing == target)
		return;
	StopDrawing();
	if (target->layout != VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL)
		Move(target, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	info.renderPass = renderPass;
	info.framebuffer = target->framebuffer;
	info.renderArea.extent.width = (uint32_t) target->width;
	info.renderArea.extent.height = (uint32_t) target->height;
	vk.CmdBeginRenderPass(list->commands, &info, VK_SUBPASS_CONTENTS_INLINE);
	drawing = target;
}

static void MakeRenderPass()
{
	VkAttachmentDescription attachments[2];
	VkAttachmentReference color = {0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
	VkAttachmentReference depth = {1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
	VkSubpassDescription subpass;
	VkSubpassDependency dependency;
	VkRenderPassCreateInfo info;
	int i;

	memset(attachments, 0, sizeof(attachments));
	for (i = 0; i < 2; i++) {
		attachments[i].format = i ? DEPTH_FORMAT : PICTURE_FORMAT;
		attachments[i].samples = VK_SAMPLE_COUNT_1_BIT;
		attachments[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
		attachments[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
		attachments[i].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		attachments[i].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		attachments[i].initialLayout = attachments[i].finalLayout = i ? depth.layout : color.layout;
	}
	memset(&subpass, 0, sizeof(subpass));
	subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	subpass.colorAttachmentCount = 1;
	subpass.pColorAttachments = &color;
	subpass.pDepthStencilAttachment = &depth;
	// The same picture can be drawn into again after a pause.
	memset(&dependency, 0, sizeof(dependency));
	dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
	dependency.srcStageMask = dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
		VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
	dependency.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	dependency.dstAccessMask = dependency.srcAccessMask | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	info.attachmentCount = 2;
	info.pAttachments = attachments;
	info.subpassCount = 1;
	info.pSubpasses = &subpass;
	info.dependencyCount = 1;
	info.pDependencies = &dependency;
	Check(vk.CreateRenderPass(device, &info, NULL, &renderPass), "vkCreateRenderPass");
}

static VkDescriptorSetLayout MakeSetLayout(VkDescriptorType type, VkShaderStageFlags stages)
{
	VkDescriptorSetLayoutBinding binding;
	VkDescriptorSetLayoutCreateInfo info;
	VkDescriptorSetLayout layout;

	memset(&binding, 0, sizeof(binding));
	binding.descriptorType = type;
	binding.descriptorCount = 1;
	binding.stageFlags = stages;
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
	info.bindingCount = 1;
	info.pBindings = &binding;
	Check(vk.CreateDescriptorSetLayout(device, &info, NULL, &layout), "vkCreateDescriptorSetLayout");
	return layout;
}

static VkShaderModule MakeShader(const unsigned int* code, size_t size)
{
	VkShaderModuleCreateInfo info;
	VkShaderModule module;

	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	info.codeSize = size;
	info.pCode = code;
	Check(vk.CreateShaderModule(device, &info, NULL, &module), "vkCreateShaderModule");
	return module;
}

static void MakeLayouts()
{
	VkDescriptorSetLayout layouts[3];
	VkPipelineLayoutCreateInfo info;

	constantsLayout = MakeSetLayout(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT);
	imageLayout = MakeSetLayout(VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, VK_SHADER_STAGE_FRAGMENT_BIT);
	samplerLayout = MakeSetLayout(VK_DESCRIPTOR_TYPE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT);
	layouts[0] = constantsLayout;
	layouts[1] = imageLayout;
	layouts[2] = samplerLayout;
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	info.setLayoutCount = COUNT(layouts);
	info.pSetLayouts = layouts;
	Check(vk.CreatePipelineLayout(device, &info, NULL, &pipelineLayout), "vkCreatePipelineLayout");
}

static int SamplerNumber(int linearMin, int linearMag, int wrapU, int wrapV)
{
	return (linearMin != 0) << 3 | (linearMag != 0) << 2 | (wrapU != 0) << 1 | (wrapV != 0);
}

static void MakeSamplers()
{
	int i;

	for (i = 0; i < NUM_SAMPLERS; i++) {
		VkSamplerCreateInfo info;
		VkSampler sampler;
		VkDescriptorPool pool;

		memset(&info, 0, sizeof(info));
		info.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
		info.minFilter = i & 8 ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
		info.magFilter = i & 4 ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
		info.addressModeU = i & 2 ? VK_SAMPLER_ADDRESS_MODE_REPEAT : VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
		info.addressModeV = i & 1 ? VK_SAMPLER_ADDRESS_MODE_REPEAT : VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
		info.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
		// Images have one level, but with a largest one of 0 the filter for larger pictures would always be used.
		info.maxLod = 0.25f;
		Check(vk.CreateSampler(device, &info, NULL, &sampler), "vkCreateSampler");
		samplerSets[i] = MakeSet(samplerLayout, &pool);
		WriteSet(samplerSets[i], VK_DESCRIPTOR_TYPE_SAMPLER, 0, sampler, 0);
	}
}

static void MakeLists()
{
	int i;

	for (i = 0; i < NUM_LISTS; i++) {
		VkCommandPoolCreateInfo pool;
		VkCommandBufferAllocateInfo buffer;
		VkFenceCreateInfo fence;
		VkSemaphoreCreateInfo semaphore;

		memset(&pool, 0, sizeof(pool));
		pool.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
		pool.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
		pool.queueFamilyIndex = family;
		Check(vk.CreateCommandPool(device, &pool, NULL, &lists[i].pool), "vkCreateCommandPool");
		memset(&buffer, 0, sizeof(buffer));
		buffer.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		buffer.commandPool = lists[i].pool;
		buffer.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		buffer.commandBufferCount = 1;
		Check(vk.AllocateCommandBuffers(device, &buffer, &lists[i].commands), "vkAllocateCommandBuffers");
		memset(&fence, 0, sizeof(fence));
		fence.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
		// Nothing to wait for the first time.
		fence.flags = VK_FENCE_CREATE_SIGNALED_BIT;
		Check(vk.CreateFence(device, &fence, NULL, &lists[i].done), "vkCreateFence");
		memset(&semaphore, 0, sizeof(semaphore));
		semaphore.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
		Check(vk.CreateSemaphore(device, &semaphore, NULL, &lists[i].received), "vkCreateSemaphore");
	}
	list = lists;
	BeginList();
}

static struct RendererImage* CreateImage(int width, int height, int isTarget);
static void WriteImage(struct RendererImage* image, const unsigned char* pixels);

static const char* Start()
{
	static const unsigned char whitePixel[4] = {0xff, 0xff, 0xff, 0xff};
	const char* what;

	if (list)
		return NULL;
	if ((what = StartInstance()) || (what = StartDevice()))
		return what;
	MakeRenderPass();
	MakeLayouts();
	vertexModule = MakeShader(vertexShader, sizeof(vertexShader));
	pixelModule = MakeShader(pixelShader, sizeof(pixelShader));
	MakeSamplers();
	MakeLists();
	missing = MakeBuffer(32, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 0);
	memset(missing->data, 0, 16);
	memset(missing->data + 16, 0xff, 16);
	white = CreateImage(1, 1, 0);
	WriteImage(white, whitePixel);
	return NULL;
}

static VkImage MakeImage(int width, int height, VkFormat format, VkImageUsageFlags usage, VkImageAspectFlags aspect, struct Place* place, VkImageView* view)
{
	VkImageCreateInfo info;
	VkImageViewCreateInfo viewInfo;
	VkImage image;

	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	info.imageType = VK_IMAGE_TYPE_2D;
	info.format = format;
	info.extent.width = (uint32_t) width;
	info.extent.height = (uint32_t) height;
	info.extent.depth = 1;
	info.mipLevels = info.arrayLayers = 1;
	info.samples = VK_SAMPLE_COUNT_1_BIT;
	info.tiling = VK_IMAGE_TILING_OPTIMAL;
	info.usage = usage;
	Check(vk.CreateImage(device, &info, NULL, &image), "vkCreateImage");
	GiveMemory(image, place);
	memset(&viewInfo, 0, sizeof(viewInfo));
	viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	viewInfo.image = image;
	viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	viewInfo.format = format;
	viewInfo.subresourceRange.aspectMask = aspect;
	viewInfo.subresourceRange.levelCount = viewInfo.subresourceRange.layerCount = 1;
	Check(vk.CreateImageView(device, &viewInfo, NULL, view), "vkCreateImageView");
	return image;
}

static struct RendererImage* CreateImage(int width, int height, int isTarget)
{
	struct RendererImage* image = (struct RendererImage*) calloc(1, sizeof(*image));
	VkImageUsageFlags usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
	VkImageSubresourceRange range = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
	VkClearColorValue black;

	image->width = width;
	image->height = height;
	if (isTarget)
		usage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
	image->image = MakeImage(width, height, PICTURE_FORMAT, usage, VK_IMAGE_ASPECT_COLOR_BIT, &image->place, &image->view);
	image->set = MakeSet(imageLayout, &image->pool);
	WriteSet(image->set, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 0, 0, image->view);
	image->layout = VK_IMAGE_LAYOUT_UNDEFINED;
	Move(image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
	memset(&black, 0, sizeof(black));
	vk.CmdClearColorImage(list->commands, image->image, image->layout, &black, 1, &range);
	if (isTarget) {
		VkImageView views[2];
		VkFramebufferCreateInfo info;
		VkClearDepthStencilValue far = {1.0f, 0};

		image->depth = MakeImage(width, height, DEPTH_FORMAT, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
			VK_IMAGE_ASPECT_DEPTH_BIT, &image->depthPlace, &image->depthView);
		range.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
		Barrier(image->depth, range.aspectMask, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
			VK_PIPELINE_STAGE_TRANSFER_BIT);
		vk.CmdClearDepthStencilImage(list->commands, image->depth, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &far, 1, &range);
		Barrier(image->depth, range.aspectMask, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
			VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT);
		views[0] = image->view;
		views[1] = image->depthView;
		memset(&info, 0, sizeof(info));
		info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		info.renderPass = renderPass;
		info.attachmentCount = 2;
		info.pAttachments = views;
		info.width = (uint32_t) width;
		info.height = (uint32_t) height;
		info.layers = 1;
		Check(vk.CreateFramebuffer(device, &info, NULL, &image->framebuffer), "vkCreateFramebuffer");
	}
	return image;
}

static void DeleteImage(struct RendererImage* image)
{
	if (!image)
		return;
	if (drawing == image)
		StopDrawing();
	// Another image can get the same address.
	knownState = 0;
	image->next = list->deleted;
	list->deleted = image;
}

// Not in the middle of something: what the list has taken is gone then.
static void SendIfMuch()
{
	if (list->used > MUCH) {
		Send(0, 0);
		BeginList();
	}
}

static void DescribeCopy(const struct RendererImage* image, int place, VkBufferImageCopy* copy)
{
	memset(copy, 0, sizeof(*copy));
	copy->bufferOffset = (VkDeviceSize) place;
	copy->imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	copy->imageSubresource.layerCount = 1;
	copy->imageExtent.width = (uint32_t) image->width;
	copy->imageExtent.height = (uint32_t) image->height;
	copy->imageExtent.depth = 1;
}

static void WriteImage(struct RendererImage* image, const unsigned char* pixels)
{
	int size = image->width * image->height * 4;
	VkBufferImageCopy copy;
	int place;

	SendIfMuch();
	memcpy(Take(size, 16, &place), pixels, (size_t) size);
	DescribeCopy(image, place, &copy);
	Move(image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
	vk.CmdCopyBufferToImage(list->commands, list->buffers->buffer, image->image, image->layout, 1, &copy);
	Move(image, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
}

static void ReadImage(struct RendererImage* image, unsigned char* pixels)
{
	int size = image->width * image->height * 4;
	struct Buffer* buffer = MakeBuffer(size, VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_HOST_CACHED_BIT);
	VkBufferImageCopy copy;
	VkMemoryBarrier barrier;
	VkFence done = list->done;

	DescribeCopy(image, 0, &copy);
	Move(image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
	vk.CmdCopyImageToBuffer(list->commands, image->image, image->layout, buffer->buffer, 1, &copy);
	memset(&barrier, 0, sizeof(barrier));
	barrier.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
	barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
	barrier.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
	vk.CmdPipelineBarrier(list->commands, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_HOST_BIT, 0, 1, &barrier, 0, NULL, 0, NULL);
	Send(0, 0);
	Check(vk.WaitForFences(device, 1, &done, VK_TRUE, UINT64_MAX), "vkWaitForFences");
	memcpy(pixels, buffer->data, (size_t) size);
	vk.DestroyBuffer(device, buffer->buffer, NULL);
	vk.FreeMemory(device, buffer->memory, NULL);
	free(buffer);
	BeginList();
}

static void SplitColor(float* parts, unsigned int color)
{
	parts[0] = (float) (color >> 16 & 0xff) / 255.0f;
	parts[1] = (float) (color >> 8 & 0xff) / 255.0f;
	parts[2] = (float) (color & 0xff) / 255.0f;
	parts[3] = (float) (color >> 24) / 255.0f;
}

static void Clear(struct RendererImage* target, int clearColor, unsigned int color, int clearDepth, float depth)
{
	VkClearAttachment clears[2];
	VkClearRect rect;
	int count = 0;

	memset(clears, 0, sizeof(clears));
	if (clearColor) {
		clears[count].aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		SplitColor(clears[count++].clearValue.color.float32, color);
	}
	if (clearDepth) {
		clears[count].aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
		clears[count++].clearValue.depthStencil.depth = depth;
	}
	if (!count)
		return;
	memset(&rect, 0, sizeof(rect));
	rect.rect.extent.width = (uint32_t) target->width;
	rect.rect.extent.height = (uint32_t) target->height;
	rect.layerCount = 1;
	DrawInto(target);
	vk.CmdClearAttachments(list->commands, (uint32_t) count, clears, 1, &rect);
}

static VkBlendFactor BlendFactor(int factor)
{
	static const VkBlendFactor factors[] = {VK_BLEND_FACTOR_ONE, VK_BLEND_FACTOR_ZERO, VK_BLEND_FACTOR_ONE, VK_BLEND_FACTOR_SRC_COLOR,
		VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR, VK_BLEND_FACTOR_SRC_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA, VK_BLEND_FACTOR_DST_ALPHA,
		VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA, VK_BLEND_FACTOR_DST_COLOR, VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR, VK_BLEND_FACTOR_SRC_ALPHA_SATURATE};

	return factor >= 0 && factor < (int) COUNT(factors) ? factors[factor] : VK_BLEND_FACTOR_ONE;
}

// What a vertex does not have comes from the second buffer, which has the same for all.
static void DescribePart(VkVertexInputAttributeDescription* part, int location, VkFormat format, int place, int otherwise)
{
	part->location = (uint32_t) location;
	part->binding = place < 0;
	part->format = format;
	part->offset = place < 0 ? (uint32_t) otherwise : (uint32_t) place;
}

static VkPipeline MakePipeline(const struct Way* way)
{
	static const VkPrimitiveTopology kinds[] = {VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST, VK_PRIMITIVE_TOPOLOGY_POINT_LIST, VK_PRIMITIVE_TOPOLOGY_LINE_LIST,
		VK_PRIMITIVE_TOPOLOGY_LINE_STRIP, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN};
	static const VkDynamicState changing[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
	VkPipelineShaderStageCreateInfo stages[2];
	VkVertexInputBindingDescription bindings[2];
	VkVertexInputAttributeDescription parts[5];
	VkPipelineVertexInputStateCreateInfo input;
	VkPipelineInputAssemblyStateCreateInfo assembly;
	VkPipelineViewportStateCreateInfo viewport;
	VkPipelineRasterizationStateCreateInfo raster;
	VkPipelineMultisampleStateCreateInfo samples;
	VkPipelineDepthStencilStateCreateInfo depth;
	VkPipelineColorBlendAttachmentState blend;
	VkPipelineColorBlendStateCreateInfo blends;
	VkPipelineDynamicStateCreateInfo dynamic;
	VkGraphicsPipelineCreateInfo info;
	VkPipeline pipeline;

	memset(stages, 0, sizeof(stages));
	stages[0].sType = stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
	stages[0].module = vertexModule;
	stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
	stages[1].module = pixelModule;
	stages[0].pName = stages[1].pName = "main";
	memset(bindings, 0, sizeof(bindings));
	bindings[0].stride = (uint32_t) way->size;
	bindings[1].binding = 1;
	DescribePart(&parts[0], 0, way->onScreen ? VK_FORMAT_R32G32B32A32_SFLOAT : VK_FORMAT_R32G32B32_SFLOAT, 0, 0);
	DescribePart(&parts[1], 1, VK_FORMAT_R32G32B32_SFLOAT, way->normal, 0);
	DescribePart(&parts[2], 2, VK_FORMAT_R8G8B8A8_UNORM, way->diffuse, 16);
	DescribePart(&parts[3], 3, VK_FORMAT_R8G8B8A8_UNORM, way->specular, 0);
	DescribePart(&parts[4], 4, VK_FORMAT_R32G32_SFLOAT, way->coords, 0);
	memset(&input, 0, sizeof(input));
	input.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	input.vertexBindingDescriptionCount = COUNT(bindings);
	input.pVertexBindingDescriptions = bindings;
	input.vertexAttributeDescriptionCount = COUNT(parts);
	input.pVertexAttributeDescriptions = parts;
	memset(&assembly, 0, sizeof(assembly));
	assembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	assembly.topology = kinds[way->kind];
	memset(&viewport, 0, sizeof(viewport));
	viewport.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	viewport.viewportCount = viewport.scissorCount = 1;
	memset(&raster, 0, sizeof(raster));
	raster.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	raster.polygonMode = VK_POLYGON_MODE_FILL;
	// 1 none, 2 clockwise, 3 counterclockwise, as they are seen on the screen. Vulkan sees them so as well.
	raster.cullMode = way->cull == 1 ? VK_CULL_MODE_NONE : way->cull == 2 ? VK_CULL_MODE_FRONT_BIT : VK_CULL_MODE_BACK_BIT;
	raster.frontFace = VK_FRONT_FACE_CLOCKWISE;
	raster.lineWidth = 1.0f;
	memset(&samples, 0, sizeof(samples));
	samples.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	samples.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
	memset(&depth, 0, sizeof(depth));
	depth.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
	depth.depthTestEnable = way->depthTest != 0;
	depth.depthWriteEnable = way->depthWrite != 0;
	// Both count the comparisons in the same order, Direct3D from 1.
	depth.depthCompareOp = (VkCompareOp) (way->depthFunction - 1);
	memset(&blend, 0, sizeof(blend));
	blend.blendEnable = way->blend != 0;
	blend.srcColorBlendFactor = blend.srcAlphaBlendFactor = BlendFactor(way->sourceBlend);
	blend.dstColorBlendFactor = blend.dstAlphaBlendFactor = BlendFactor(way->targetBlend);
	blend.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
	memset(&blends, 0, sizeof(blends));
	blends.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	blends.attachmentCount = 1;
	blends.pAttachments = &blend;
	memset(&dynamic, 0, sizeof(dynamic));
	dynamic.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
	dynamic.dynamicStateCount = COUNT(changing);
	dynamic.pDynamicStates = changing;
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	info.stageCount = 2;
	info.pStages = stages;
	info.pVertexInputState = &input;
	info.pInputAssemblyState = &assembly;
	info.pViewportState = &viewport;
	info.pRasterizationState = &raster;
	info.pMultisampleState = &samples;
	info.pDepthStencilState = &depth;
	info.pColorBlendState = &blends;
	info.pDynamicState = &dynamic;
	info.layout = pipelineLayout;
	info.renderPass = renderPass;
	Check(vk.CreateGraphicsPipelines(device, 0, 1, &info, NULL, &pipeline), "vkCreateGraphicsPipelines");
	return pipeline;
}

static VkPipeline FindPipeline(const struct RendererState* state, int kind, const struct RendererVertices* vertices)
{
	struct Way way;
	struct Pipeline* found;
	unsigned int sum = 0;
	size_t i;

	way.onScreen = state->onScreen != 0;
	way.kind = kind;
	way.size = vertices->size;
	way.normal = vertices->normal;
	way.diffuse = vertices->diffuse;
	way.specular = vertices->specular;
	way.coords = vertices->coords;
	way.blend = state->blend != 0;
	way.sourceBlend = way.blend ? state->sourceBlend : 0;
	way.targetBlend = way.blend ? state->targetBlend : 0;
	way.depthTest = state->depthTest != 0;
	way.depthWrite = state->depthWrite != 0;
	way.depthFunction = state->depthFunction;
	way.cull = state->cull;
	for (i = 0; i < sizeof(way) / sizeof(int); i++)
		sum = sum * 31 + (unsigned int) (((const int*) &way)[i]);
	sum = (sum ^ sum >> 8 ^ sum >> 16) % NUM_WAYS;
	for (found = pipelines[sum]; found; found = found->next) {
		if (!memcmp(&found->way, &way, sizeof(way)))
			return found->pipeline;
	}
	found = (struct Pipeline*) malloc(sizeof(*found));
	found->way = way;
	found->pipeline = MakePipeline(&way);
	found->next = pipelines[sum];
	pipelines[sum] = found;
	return found->pipeline;
}

static void Apply(struct RendererImage* target, const struct RendererState* state, struct RendererImage* texture)
{
	struct Constants constants;
	VkDescriptorSet sets[3];
	VkViewport viewport;
	VkRect2D scissor;
	uint32_t offset;
	int place;
	int i;

	if (knownState && target == currentTarget && !memcmp(state, &current, sizeof(current)))
		return;
	memset(&constants, 0, sizeof(constants));
	memcpy(constants.matrix, state->matrix, sizeof(constants.matrix));
	memcpy(constants.coordsMatrix, state->coordsMatrix, sizeof(constants.coordsMatrix));
	for (i = 0; i < 9; i++)
		constants.normalMatrix[i / 3][i % 3] = state->normalMatrix[i];
	memcpy(constants.distanceFactors, state->distance, sizeof(constants.distanceFactors));
	SplitColor(constants.factor, state->factor);
	SplitColor(constants.fogColor, state->fogColor);
	memcpy(constants.colorOperation, state->colorOperation, sizeof(state->colorOperation));
	memcpy(constants.alphaOperation, state->alphaOperation, sizeof(state->alphaOperation));
	constants.size[0] = (float) target->width;
	constants.size[1] = (float) target->height;
	constants.depthSteps = (state->maxZ - state->minZ) * 16777216.0f;
	constants.alphaReference = (float) state->alphaReference / 255.0f;
	constants.fogStart = state->fogStart;
	constants.fogEnd = state->fogEnd;
	constants.onScreen = state->onScreen;
	constants.isFlat = state->flat;
	constants.coordsFromNormal = state->coordsFromNormal;
	constants.textured = state->texture != NULL;
	constants.addSpecular = state->specular;
	constants.fog = state->fog;
	constants.alphaFunction = state->alphaTest ? state->alphaFunction : 8;
	memcpy(Take(sizeof(constants), (int) cardProperties.limits.minUniformBufferOffsetAlignment, &place), &constants, sizeof(constants));
	offset = (uint32_t) place;
	sets[0] = list->buffers->set;
	sets[1] = texture->set;
	sets[2] = samplerSets[SamplerNumber(state->linearMin, state->linearMag, state->wrapU, state->wrapV)];
	vk.CmdBindDescriptorSets(list->commands, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout, 0, COUNT(sets), sets, 1, &offset);
	memset(&viewport, 0, sizeof(viewport));
	viewport.width = (float) target->width;
	viewport.height = (float) target->height;
	viewport.minDepth = state->minZ;
	viewport.maxDepth = state->maxZ;
	vk.CmdSetViewport(list->commands, 0, 1, &viewport);
	memset(&scissor, 0, sizeof(scissor));
	scissor.extent.width = (uint32_t) target->width;
	scissor.extent.height = (uint32_t) target->height;
	vk.CmdSetScissor(list->commands, 0, 1, &scissor);
	memcpy(&current, state, sizeof(current));
	currentTarget = target;
	knownState = 1;
}

static void Draw(struct RendererImage* target, const struct RendererState* state, int kind, const struct RendererVertices* vertices,
	const unsigned short* indices, int numIndices)
{
	struct RendererImage* texture = state->texture ? state->texture : white;
	VkBuffer buffers[2];
	VkDeviceSize offsets[2];
	VkPipeline pipeline;
	int place;

	if (vertices->count <= 0 || (indices && numIndices <= 0) || kind < 1 || kind > 6)
		return;
	// A picture cannot be read while it is drawn into.
	if (texture == target)
		texture = white;
	SendIfMuch();
	if (texture->layout != VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
		Move(texture, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
	DrawInto(target);
	Apply(target, state, texture);
	pipeline = FindPipeline(state, kind, vertices);
	if (pipeline != currentPipeline)
		vk.CmdBindPipeline(list->commands, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
	currentPipeline = pipeline;
	memcpy(Take(vertices->count * vertices->size, 4, &place), vertices->data, (size_t) (vertices->count * vertices->size));
	buffers[0] = list->buffers->buffer;
	buffers[1] = missing->buffer;
	offsets[0] = (VkDeviceSize) place;
	offsets[1] = 0;
	vk.CmdBindVertexBuffers(list->commands, 0, 2, buffers, offsets);
	if (indices) {
		memcpy(Take((int) ((size_t) numIndices * sizeof(*indices)), 4, &place), indices, (size_t) numIndices * sizeof(*indices));
		vk.CmdBindIndexBuffer(list->commands, list->buffers->buffer, (VkDeviceSize) place, VK_INDEX_TYPE_UINT16);
		vk.CmdDrawIndexed(list->commands, (uint32_t) numIndices, 1, 0, 0, 0);
	}
	else
		vk.CmdDraw(list->commands, (uint32_t) vertices->count, 1, 0, 0);
}

static VkPresentModeKHR ChoosePresentMode()
{
	VkPresentModeKHR modes[16];
	uint32_t count = COUNT(modes);
	uint32_t i;

	// Tests do not wait for the screen.
	if (IsTestMode() && vk.GetPhysicalDeviceSurfacePresentModesKHR(card, surface, &count, modes) >= 0) {
		for (i = 0; i < count; i++) {
			if (modes[i] == VK_PRESENT_MODE_IMMEDIATE_KHR)
				return modes[i];
		}
	}
	return VK_PRESENT_MODE_FIFO_KHR;
}

// Makes the images for the window. Returns 0 if it has none at the moment, for example because it is minimized.
static int MakeScreen(int windowWidth, int windowHeight)
{
	VkSurfaceCapabilitiesKHR can;
	VkSurfaceFormatKHR formats[64];
	uint32_t count = COUNT(formats);
	uint32_t chosen = 0;
	uint32_t i;
	VkSwapchainKHR old = screen.swapchain;
	VkSwapchainCreateInfoKHR info;
	VkSemaphoreCreateInfo semaphore;
	VkResult result;

	Check(vk.DeviceWaitIdle(device), "vkDeviceWaitIdle");
	Check(vk.GetPhysicalDeviceSurfaceCapabilitiesKHR(card, surface, &can), "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
	Check(vk.GetPhysicalDeviceSurfaceFormatsKHR(card, surface, &count, formats), "vkGetPhysicalDeviceSurfaceFormatsKHR");
	for (i = count; i--;) {
		if (formats[i].format == VK_FORMAT_B8G8R8A8_UNORM || formats[i].format == VK_FORMAT_R8G8B8A8_UNORM)
			chosen = i;
	}
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
	info.surface = surface;
	info.minImageCount = can.minImageCount < 3 ? 3 : can.minImageCount;
	if (can.maxImageCount && info.minImageCount > can.maxImageCount)
		info.minImageCount = can.maxImageCount;
	info.imageFormat = formats[chosen].format;
	info.imageColorSpace = formats[chosen].colorSpace;
	info.imageExtent = can.currentExtent;
	if (can.currentExtent.width == 0xffffffff) {
		// The window gets the size of the images.
		info.imageExtent.width = (uint32_t) windowWidth;
		info.imageExtent.height = (uint32_t) windowHeight;
	}
	if (!info.imageExtent.width || !info.imageExtent.height)
		return 0;
	if (!(can.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT))
		Fail("the window takes no pictures", 0);
	info.imageArrayLayers = 1;
	info.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
	info.preTransform = can.currentTransform;
	info.compositeAlpha = can.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR ? VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR :
		VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR;
	info.presentMode = ChoosePresentMode();
	info.clipped = VK_TRUE;
	info.oldSwapchain = old;
	result = vk.CreateSwapchainKHR(device, &info, NULL, &screen.swapchain);
	if (old)
		vk.DestroySwapchainKHR(device, old, NULL);
	for (i = 0; i < screen.count; i++)
		vk.DestroySemaphore(device, screen.finished[i], NULL);
	screen.count = 0;
	Check(result, "vkCreateSwapchainKHR");
	Check(vk.GetSwapchainImagesKHR(device, screen.swapchain, &count, NULL), "vkGetSwapchainImagesKHR");
	if (count > MAX_SHOWN)
		Fail("too many images for the window", (int) count);
	Check(vk.GetSwapchainImagesKHR(device, screen.swapchain, &count, screen.images), "vkGetSwapchainImagesKHR");
	memset(&semaphore, 0, sizeof(semaphore));
	semaphore.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
	for (i = 0; i < count; i++)
		Check(vk.CreateSemaphore(device, &semaphore, NULL, &screen.finished[i]), "vkCreateSemaphore");
	screen.count = count;
	screen.width = (int) info.imageExtent.width;
	screen.height = (int) info.imageExtent.height;
	screen.windowWidth = windowWidth;
	screen.windowHeight = windowHeight;
	return 1;
}

// Returns the number of the image to fill, or -1.
static int GetScreenImage()
{
	int width;
	int height;
	int again;

	PlatformWindowPixels(&width, &height);
	for (again = 0; again < 3; again++) {
		uint32_t index;
		VkResult result;

		if (!screen.count || width != screen.windowWidth || height != screen.windowHeight) {
			if (!MakeScreen(width, height))
				return -1;
		}
		result = vk.AcquireNextImageKHR(device, screen.swapchain, UINT64_MAX, list->received, 0, &index);
		if (result == VK_SUCCESS || result == VK_SUBOPTIMAL_KHR)
			return (int) index;
		if (result != VK_ERROR_OUT_OF_DATE_KHR)
			Check(result, "vkAcquireNextImageKHR");
		screen.windowWidth = 0;
	}
	return -1;
}

static void Show(struct RendererImage* image, double shape)
{
	static const VkImageSubresourceRange range = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
	int index = GetScreenImage();
	VkClearColorValue black = {{0.0f, 0.0f, 0.0f, 1.0f}};
	VkImageBlit blit;
	VkPresentInfoKHR info;
	VkSemaphore finished;
	VkResult result;
	uint32_t number = (uint32_t) index;
	int left;
	int top;
	int width;
	int height;

	if (index < 0) {
		Send(0, 0);
		BeginList();
		return;
	}
	Move(image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
	Barrier(screen.images[index], range.aspectMask, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_TRANSFER_BIT,
		VK_PIPELINE_STAGE_TRANSFER_BIT);
	vk.CmdClearColorImage(list->commands, screen.images[index], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &black, 1, &range);
	Barrier(screen.images[index], range.aspectMask, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
		VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT);
	RendererFit(image->width, image->height, shape, screen.width, screen.height, &left, &top, &width, &height);
	memset(&blit, 0, sizeof(blit));
	blit.srcSubresource.aspectMask = blit.dstSubresource.aspectMask = range.aspectMask;
	blit.srcSubresource.layerCount = blit.dstSubresource.layerCount = 1;
	blit.srcOffsets[1].x = image->width;
	blit.srcOffsets[1].y = image->height;
	blit.srcOffsets[1].z = 1;
	blit.dstOffsets[0].x = left;
	blit.dstOffsets[0].y = top;
	blit.dstOffsets[1].x = left + width;
	blit.dstOffsets[1].y = top + height;
	blit.dstOffsets[1].z = 1;
	vk.CmdBlitImage(list->commands, image->image, image->layout, screen.images[index], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit,
		width == image->width && height == image->height ? VK_FILTER_NEAREST : VK_FILTER_LINEAR);
	Barrier(screen.images[index], range.aspectMask, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_PIPELINE_STAGE_TRANSFER_BIT,
		VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT);
	finished = screen.finished[index];
	Send(list->received, finished);
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
	info.waitSemaphoreCount = 1;
	info.pWaitSemaphores = &finished;
	info.swapchainCount = 1;
	info.pSwapchains = &screen.swapchain;
	info.pImageIndices = &number;
	result = vk.QueuePresentKHR(queue, &info);
	// New images for the next picture.
	if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
		screen.windowWidth = 0;
	else
		Check(result, "vkQueuePresentKHR");
	BeginList();
}

const struct Renderer vulkanRenderer = {Start, CreateImage, DeleteImage, WriteImage, ReadImage, Clear, Draw, Show};
