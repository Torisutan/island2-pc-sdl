// What all renderers calculate in the same way.
#include "Renderer.h"
#include "Platform.h"

const struct Renderer* StartRenderer(const char** problem)
{
	const struct Renderer* renderer;

	switch (PlatformRenderer()) {
	case PLATFORM_NO_RENDERER:
		renderer = &noRenderer;
		break;
	case PLATFORM_VULKAN:
		renderer = &vulkanRenderer;
		break;
	default:
		renderer = &openGLRenderer;
	}
	*problem = renderer->Start();
	return renderer;
}

void RendererFit(int width, int height, int windowWidth, int windowHeight, int* left, int* top, int* shownWidth, int* shownHeight)
{
	*shownWidth = width;
	*shownHeight = height;
	// The game draws for a screen of 4:3, also with 1280 x 1024 pixels.
	if (windowWidth != width || windowHeight != height) {
		*shownWidth = windowWidth;
		*shownHeight = windowWidth * 3 / 4;
		if (*shownHeight > windowHeight) {
			*shownHeight = windowHeight;
			*shownWidth = windowHeight * 4 / 3;
		}
	}
	*left = (windowWidth - *shownWidth) / 2;
	*top = (windowHeight - *shownHeight) / 2;
}
