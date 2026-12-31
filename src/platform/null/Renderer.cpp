#include <stdlib.h>
#include <string.h>

#include "Renderer.h"

struct RendererImage {
	int size;
};

static const char* Start()
{
	return NULL;
}

static struct RendererImage* CreateImage(int width, int height, int)
{
	struct RendererImage* image = (struct RendererImage*) malloc(sizeof(*image));

	image->size = width * height * 4;
	return image;
}

static void DeleteImage(struct RendererImage* image)
{
	free(image);
}

static void WriteImage(struct RendererImage*, const unsigned char*) {}

static void ReadImage(struct RendererImage* image, unsigned char* pixels)
{
	memset(pixels, 0, (size_t) image->size);
}

static void Clear(struct RendererImage*, int, unsigned int, int, float) {}
static void Draw(struct RendererImage*, const struct RendererState*, int, const struct RendererVertices*, const unsigned short*, int) {}
static void Show(struct RendererImage*, double) {}

const struct Renderer noRenderer = {Start, CreateImage, DeleteImage, WriteImage, ReadImage, Clear, Draw, Show};
