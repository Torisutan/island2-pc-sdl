#include <stdlib.h>
#ifdef _MSC_VER
#include <intrin.h>
#endif

#include "Platform.h"

// rand of the original's runtime library. The levels are laid out for its numbers, and other libraries have others, or a seed for each thread.
unsigned int g_randomState = 1;

#ifdef _MSC_VER
// The game calls them by a macro (compat/visualc.h).
#define __wrap_srand OriginalSrand
#define __wrap_rand OriginalRand
#else
extern "C" {
void __cdecl __wrap_srand(unsigned int seed);
int __cdecl __wrap_rand();
}
#endif

void __cdecl __wrap_srand(unsigned int seed)
{
	g_randomState = seed;
}

int __cdecl __wrap_rand()
{
#ifdef _MSC_VER
	// Without frame pointers only the nearest place is known.
	void* caller[2] = {caller, _ReturnAddress()};

	TestModeRandom(caller);
#else
	TestModeRandom((void* const*) __builtin_frame_address(0));
#endif
	g_randomState = g_randomState * 214013 + 2531011;
	return (g_randomState >> 16) & 0x7fff;
}
