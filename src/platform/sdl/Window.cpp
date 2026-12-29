// The window of the game and its events.
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdlib.h>

#include "Platform.h"
#include "sdl/Sdl.h"

static SDL_Window* window;
static int quit;

static void Fail(const char* what)
{
	char text[512];

	snprintf(text, sizeof(text), "%s: %s", what, SDL_GetError());
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "LEGO Island 2", text, window);
	exit(1);
}

void PlatformOpenWindow(const char* title, int width, int height)
{
	SDL_PropertiesID properties;

	SDL_SetMainReady();
	if (!SDL_Init(SDL_INIT_VIDEO))
		Fail("SDL does not start");
	properties = SDL_CreateProperties();
	SDL_SetStringProperty(properties, SDL_PROP_WINDOW_CREATE_TITLE_STRING, title);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, width);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, height);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_X_NUMBER, SDL_WINDOWPOS_CENTERED);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_Y_NUMBER, SDL_WINDOWPOS_CENTERED);
	SDL_SetBooleanProperty(properties, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN, true);
	// DirectX draws into it.
	SDL_SetBooleanProperty(properties, SDL_PROP_WINDOW_CREATE_EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN, true);
	window = SDL_CreateWindowWithProperties(properties);
	SDL_DestroyProperties(properties);
	if (!window)
		Fail("No window");
	SDL_RaiseWindow(window);
#ifdef _WIN32
	StartWindowsMessages();
#endif
}

void* PlatformNativeWindow()
{
#ifdef _WIN32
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
		unsigned char c = *title;

		if (c < 0x80)
			text[n++] = c;
		else {
			text[n++] = 0xc0 | c >> 6;
			text[n++] = 0x80 | (c & 0x3f);
		}
	}
	text[n] = 0;
	SDL_SetWindowTitle(window, text);
}

void PlatformShowInWindow(int width, int height)
{
	SDL_SetWindowBordered(window, true);
	SDL_SetWindowSize(window, width, height);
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
