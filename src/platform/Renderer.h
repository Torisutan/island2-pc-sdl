#ifndef RENDERER_H
#define RENDERER_H

// What src/platform/direct3d needs to draw. src/platform/gl does it with OpenGL 3.3 or OpenGL ES 3.0, src/platform/vulkan with
// Vulkan 1.1. The numbers of states, operations, blend
// factors and comparisons are those of Direct3D 7 (d3d.h).

// Pixels on the graphics card: a texture, or a picture to draw into, which has a depth buffer. The first row is the upper one, a pixel has the bytes
// red, green, blue, alpha.
struct RendererImage;

struct RendererState {
	// The position is one on the screen, in pixels, with z and 1 / w; and not one in the world.
	int onScreen;
	// All of them have the same w, so it changes nothing. It has to be left out then: dividing by it would move the depths of sprites that lie at the
	// same depth apart by the last digit, and some would hide others.
	int flat;
	// From the world to the screen, for row vectors.
	float matrix[16];
	// The distance from the eye, for the fog: position * this.
	float distance[4];
	// The texture coordinates come from the normal: first to the space of the eye, then through the second matrix.
	int coordsFromNormal;
	float normalMatrix[9];
	float coordsMatrix[16];
	// Depths from 0 to 1 go here, those of vertices on the screen too. These are also rounded to the steps of a depth buffer with 24 bits: the panels of the
	// game have 0.000001 and its sprites 0, which has to be the same, so that the later one is in front.
	float minZ;
	float maxZ;

	struct RendererImage* texture;
	int linearMin;
	int linearMag;
	int wrapU;
	int wrapV;
	// Operation and two arguments, for colour and alpha.
	int colorOperation[3];
	int alphaOperation[3];
	unsigned int factor;
	int specular;

	int fog;
	unsigned int fogColor;
	float fogStart;
	float fogEnd;

	int alphaTest;
	int alphaFunction;
	int alphaReference;
	int blend;
	int sourceBlend;
	int targetBlend;
	int depthTest;
	int depthWrite;
	int depthFunction;
	int cull;
};

// Where the parts of a vertex are, in bytes from its beginning; -1 if it has none. Colours are 0xaarrggbb.
struct RendererVertices {
	const void* data;
	int count;
	int size;
	int normal;
	int diffuse;
	int specular;
	int coords;
};

// One way to draw.
struct Renderer {
	// The window has to be there. Returns NULL, or why it does not work.
	const char* (*Start)();
	struct RendererImage* (*CreateImage)(int width, int height, int isTarget);
	void (*DeleteImage)(struct RendererImage* image);
	void (*WriteImage)(struct RendererImage* image, const unsigned char* pixels);
	void (*ReadImage)(struct RendererImage* image, unsigned char* pixels);
	void (*Clear)(struct RendererImage* target, int clearColor, unsigned int color, int clearDepth, float depth);
	// The kind is a D3DPT_. Without indices the vertices are used in their order.
	void (*Draw)(struct RendererImage* target, const struct RendererState* state, int kind, const struct RendererVertices* vertices,
		const unsigned short* indices, int numIndices);
	// Shows a picture in the window, as large as it fits. The shape is width / height, as its pixels need not be square.
	void (*Show)(struct RendererImage* image, double shape);
};

extern const struct Renderer openGLRenderer;
extern const struct Renderer vulkanRenderer;
// Draws nothing, for /renderer none.
extern const struct Renderer noRenderer;

// The one that the options ask for, ready to use. The problem is NULL, or why it does not work.
const struct Renderer* StartRenderer(const char** problem);

// Where a picture goes in a window: in the middle, as large as possible.
void RendererFit(int width, int height, double shape, int windowWidth, int windowHeight, int* left, int* top, int* shownWidth, int* shownHeight);

#endif
