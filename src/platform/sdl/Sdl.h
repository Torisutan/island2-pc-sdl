#ifndef SDL_SDL_H
#define SDL_SDL_H

// Between the files of this folder.
union SDL_Event;

// Looks for joysticks that come and go.
void InputEvent(const union SDL_Event* event);
#ifdef ISLAND2_DIRECTX
// In src/platform/windows/Messages.cpp.
void StartWindowsMessages();
#endif

#endif
