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

void RendererFit(int width, int height, double shape, int windowWidth, int windowHeight, int* left, int* top, int* shownWidth, int* shownHeight)
{
	*shownWidth = width;
	*shownHeight = height;
	if (windowWidth != width || windowHeight != height) {
		*shownWidth = windowWidth;
		*shownHeight = (int) (windowWidth / shape + 0.5);
		if (*shownHeight > windowHeight) {
			*shownHeight = windowHeight;
			*shownWidth = (int) (windowHeight * shape + 0.5);
		}
	}
	*left = (windowWidth - *shownWidth) / 2;
	*top = (windowHeight - *shownHeight) / 2;
}
