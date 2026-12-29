// DirectShow, which still plays the movies, sends messages to the window. SDL gives them to this function.
#define SDL_MAIN_HANDLED
#include <windows.h>
#include <SDL3/SDL.h>

#include "MSFMV.h"
#include "sdl/Sdl.h"

static bool SDLCALL Message(void* data, MSG* message)
{
	FUN_0081ceb2(message->hwnd, message->message, message->wParam, message->lParam);
	return true;
}

void StartWindowsMessages()
{
	SDL_SetWindowsMessageHook(Message, NULL);
}
