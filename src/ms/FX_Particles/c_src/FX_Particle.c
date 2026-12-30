#include "CParticleManager.h"
#include "FX_Particle.h"
#include "SDMem2.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\FX_Particles\\c_src\\FX_Particle.c"

class cUnk887150* g_unk0x05d2d15c;

// FUNCTION: ISLAND2 0x00433530
int FUN_00433530(char* a, const char* b)
{
	g_unk0x05d2d15c = new (FILE_NAME, 30) cUnk887150(a, b, 0);
	return 1;
}
