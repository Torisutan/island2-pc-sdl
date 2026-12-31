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

static int isLoading;

void PlatformSetLoading(int loading)
{
	isLoading = loading;
}

int PlatformIsLoading()
{
	return isLoading;
}

int PlatformKeepsRate()
{
#ifdef ISLAND2_DIRECTX
	return 0;
#else
	return !IsTestMode();
#endif
}

long long PlatformFrameLength(long long measured, long long wanted)
{
	return PlatformKeepsRate() && measured > wanted / 2 && measured < wanted * 3 / 2 ? wanted : measured;
}
