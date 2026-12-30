// Lies next to ms\GSMS\c_src\F_CurveMgr.cpp or ms\GSMS\c_src\Track.c. Can hold parts of that, or files without a name.
#include <stdio.h>

#include "F_CurveMgr.h"
#include "Lights.h"
#include "Track.h"
#include "unk00867900.h"
#include "unk00882470.h"

// FUNCTION: ISLAND2 0x00882470
void FUN_00882470(const char* a, const char* b)
{
	char name[128];

	sprintf(name, "%s%s", a, b);
	FUN_008676f0(name);
}

// FUNCTION: ISLAND2 0x008824a0
void FUN_008824a0(int a)
{
	FUN_00867900(a);
}

// FUNCTION: ISLAND2 0x008824b0
void FUN_008824b0()
{
	FUN_00867930();
}

// FUNCTION: ISLAND2 0x008824c0
int FUN_008824c0(int a, struct Vector3* b)
{
	g_unk0x05de2138 = FUN_00881e20(b, a, 0, 1);
	FUN_00882390(g_unk0x05de2138);
	return g_unk0x05de2138;
}
