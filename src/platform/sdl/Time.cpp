// The clocks of the system. PlatformTicks and the others in TestMode.cpp call these if no test runs.
#include <SDL3/SDL.h>

#include "Platform.h"

unsigned long SystemTicks()
{
	return static_cast<unsigned long>(SDL_GetTicks());
}

long long SystemCounter()
{
	return (long long) SDL_GetPerformanceCounter();
}

long long SystemCounterFrequency()
{
	return (long long) SDL_GetPerformanceFrequency();
}

void SystemSleep(int milliseconds)
{
	SDL_Delay((Uint32) milliseconds);
}
