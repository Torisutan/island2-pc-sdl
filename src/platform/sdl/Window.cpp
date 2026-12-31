// The window of the game and its events.
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_vulkan.h>
#include <stdio.h>
#include <stdlib.h>

#include "Platform.h"
#include "sdl/Sdl.h"

static SDL_Window* window;
static int quit;
static int keyPressed;
#ifndef ISLAND2_DIRECTX
static SDL_GLContext context;
static int isGLES;
#endif

[[noreturn]] void PlatformFailWith(const char* text, int result)
{
	fprintf(stderr, "%s\n", text);
	// Nobody could close it in a test.
	if (!IsTestMode() && !(result == PLATFORM_NO_GAME && SDL_getenv("RECOMPLAUNCHER")))
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "LEGO Island 2", text, window);
	exit(result);
}

[[noreturn]] void PlatformFail(const char* text)
{
	PlatformFailWith(text, 1);
}

[[noreturn]] static void Fail(const char* what)
{
	char text[512];

	snprintf(text, sizeof(text), "%s: %s", what, SDL_GetError());
	PlatformFail(text);
}

static SDL_Window* CreateWindow(const char* title, int width, int height, const char* graphics)
{
	SDL_PropertiesID properties = SDL_CreateProperties();
	SDL_Window* created;

	SDL_SetStringProperty(properties, SDL_PROP_WINDOW_CREATE_TITLE_STRING, title);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, width);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, height);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_X_NUMBER, SDL_WINDOWPOS_CENTERED);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_Y_NUMBER, SDL_WINDOWPOS_CENTERED);
	SDL_SetBooleanProperty(properties, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN, true);
	if (graphics)
		SDL_SetBooleanProperty(properties, graphics, true);
	created = SDL_CreateWindowWithProperties(properties);
	SDL_DestroyProperties(properties);
	return created;
}

#ifndef ISLAND2_DIRECTX
// The kind of OpenGL has to be known before the window is there.
static int CreateGLWindow(const char* title, int width, int height, int gles)
{
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, gles ? SDL_GL_CONTEXT_PROFILE_ES : SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, gles ? 0 : 3);
	// The picture has a depth buffer of its own.
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
	window = CreateWindow(title, width, height, SDL_PROP_WINDOW_CREATE_OPENGL_BOOLEAN);
	if (window && (context = SDL_GL_CreateContext(window))) {
		isGLES = gles;
		// Tests do not wait for the screen.
		SDL_GL_SetSwapInterval(IsTestMode() ? 0 : 1);
		return 1;
	}
	if (window)
		SDL_DestroyWindow(window);
	window = NULL;
	return 0;
}
#endif

void PlatformOpenWindow(const char* title, int width, int height)
{
	SDL_SetMainReady();
	if (!SDL_Init(SDL_INIT_VIDEO))
		Fail("SDL does not start");
#ifdef ISLAND2_DIRECTX
	// DirectX draws into it.
	window = CreateWindow(title, width, height, SDL_PROP_WINDOW_CREATE_EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN);
	if (!window)
		Fail("No window");
#else
	if (PlatformRenderer() == PLATFORM_NO_RENDERER)
		window = CreateWindow(title, width, height, NULL);
	else if (PlatformRenderer() == PLATFORM_VULKAN) {
		window = CreateWindow(title, width, height, SDL_PROP_WINDOW_CREATE_VULKAN_BOOLEAN);
		if (!window)
			Fail("No window with Vulkan");
	}
	else if (PlatformRenderer() == PLATFORM_OPENGLES || !CreateGLWindow(title, width, height, 0))
		CreateGLWindow(title, width, height, 1);
	if (!window)
		Fail("No window with OpenGL 3.3 or OpenGL ES 3.0");
#endif
	SDL_RaiseWindow(window);
#ifdef ISLAND2_DIRECTX
	StartWindowsMessages();
#endif
}

#ifndef ISLAND2_DIRECTX
void* PlatformGLFunction(const char* name)
{
	return (void*) SDL_GL_GetProcAddress(name);
}

int PlatformIsGLES()
{
	return isGLES;
}

void PlatformShowGL()
{
	SDL_GL_SwapWindow(window);
}

void* PlatformVulkanFunctions()
{
	return (void*) SDL_Vulkan_GetVkGetInstanceProcAddr();
}

const char* const* PlatformVulkanExtensions(unsigned int* count)
{
	return SDL_Vulkan_GetInstanceExtensions(count);
}

int PlatformVulkanSurface(void* instance, void* surface)
{
	return SDL_Vulkan_CreateSurface(window, (VkInstance) instance, NULL, (VkSurfaceKHR*) surface);
}

void PlatformWindowPixels(int* width, int* height)
{
	SDL_GetWindowSizeInPixels(window, width, height);
}

// That of the screen, if no option asks for another one. A test must not depend on the screen.
int PlatformRefreshRate()
{
	const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window));

	return mode && mode->refresh_rate >= 1.0f ? (int) (mode->refresh_rate + 0.5f) : 60;
}

double PlatformShape()
{
	static double shape;
	const SDL_DisplayMode* mode;

	if (shape != 0.0)
		return shape;
	shape = PlatformWantedShape();
	if (shape == 0.0 && !IsTestMode()) {
		mode = SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(window));
		if (mode && mode->h > 0)
			shape = (double) mode->w / mode->h;
	}
	// A narrower screen shows all of the game's, with black above and below. Beyond two screens of 16:9 side by side the edges are only smeared.
	if (shape < 4.0 / 3.0)
		shape = 4.0 / 3.0;
	if (shape > 32.0 / 9.0)
		shape = 32.0 / 9.0;
	return shape;
}

int PlatformSide(int width)
{
	return (int) (width * (PlatformShape() * 0.75 - 1.0) / 2.0 + 0.5);
}

void PlatformFillScreen()
{
	SDL_SetWindowFullscreen(window, true);
	SDL_SyncWindow(window);
}
#endif

#ifdef ISLAND2_DIRECTX
int PlatformSide(int)
{
	return 0;
}
#endif

float PlatformStretch(int width)
{
	return width > 0 ? (float) (width + 2 * PlatformSide(width)) / (float) width : 1.0f;
}

void* PlatformNativeWindow()
{
#ifdef ISLAND2_DIRECTX
	return SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
#else
	return NULL;
#endif
}

// The texts of the game are in Windows-1252, whose letters have the same numbers in Unicode.
void PlatformWindowTitle(const char* title)
{
	char text[1024];
	int n = 0;

	for (; *title && n < (int) sizeof(text) - 3; title++) {
		unsigned char c = (unsigned char) (*title);

		if (c < 0x80)
			text[n++] = (char) c;
		else {
			text[n++] = (char) (0xc0 | c >> 6);
			text[n++] = (char) (0x80 | (c & 0x3f));
		}
	}
	text[n] = 0;
	SDL_SetWindowTitle(window, text);
}

void PlatformShowInWindow(int width, int height)
{
	SDL_SetWindowBordered(window, true);
	SDL_SetWindowSize(window, width + 2 * PlatformSide(width), height);
	SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
	SDL_SyncWindow(window);
}

void PlatformMinimize()
{
	SDL_MinimizeWindow(window);
}

void PlatformRestore()
{
	SDL_RestoreWindow(window);
	SDL_RaiseWindow(window);
}

void PlatformCaptureMouse(int capture)
{
	if (window && !IsTestMode())
		SDL_SetWindowRelativeMouseMode(window, capture != 0);
}

void PlatformShowPointer(int show)
{
	if (show)
		SDL_ShowCursor();
	else
		SDL_HideCursor();
}

int PlatformKeyPressed()
{
	int pressed = keyPressed;

	keyPressed = 0;
	return pressed;
}

int PlatformNextEvent()
{
	SDL_Event event;

	if (quit)
		return PLATFORM_QUIT;
	while (SDL_PollEvent(&event)) {
		InputEvent(&event);
		switch (event.type) {
		case SDL_EVENT_QUIT:
			quit = 1;
			return PLATFORM_QUIT;
		case SDL_EVENT_KEY_DOWN:
			// As with WM_KEYDOWN: not those together with Alt, and not F10.
			if (!(event.key.mod & SDL_KMOD_ALT) && event.key.key != SDLK_F10)
				keyPressed = 1;
			break;
		// A test must not depend on what happens on the screen.
		case SDL_EVENT_WINDOW_FOCUS_GAINED:
			if (!IsTestMode())
				return PLATFORM_ACTIVE;
			break;
		case SDL_EVENT_WINDOW_FOCUS_LOST:
			if (!IsTestMode())
				return PLATFORM_INACTIVE;
			break;
		}
	}
	return PLATFORM_NOTHING;
}

void PlatformWaitEvent()
{
	SDL_WaitEventTimeout(NULL, 100);
}
