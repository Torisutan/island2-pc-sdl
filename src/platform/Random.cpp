#include <stdlib.h>

#include "Platform.h"

// rand of the original's runtime library. The levels are laid out for its numbers, and other libraries have others, or a seed for each thread.
unsigned int g_randomState = 1;

extern "C" void __cdecl __wrap_srand(unsigned int seed)
{
	g_randomState = seed;
}

extern "C" int __cdecl __wrap_rand()
{
	TestModeRandom((void* const*) __builtin_frame_address(0));
	g_randomState = g_randomState * 214013 + 2531011;
	return (g_randomState >> 16) & 0x7fff;
}
