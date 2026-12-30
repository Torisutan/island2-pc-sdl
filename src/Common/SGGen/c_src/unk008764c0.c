// No assert names this file.
#include "SDAnim.h"
#include "SDPad.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "unk00401a20.h"
#include "unk00414d00.h"
#include "unk008764c0.h"
#include "unset.h"

int g_unk0x05de1e0c;
float g_unk0x05de1f30;

// Unused space: 12 bytes, here vec.
// FUNCTION: ISLAND2 0x008764c0
int FUN_008764c0(int* a)
{
	struct Vector3 vec;
	int retVal = UNSET_INT;

	g_unk0x00975e84 = g_unk0x00975e7c;
	g_unk0x00975e7c = FUN_0041f9c9(0, &g_unk0x00975e88);
	g_unk0x00975e80 = (g_unk0x00975e7c ^ g_unk0x00975e84) & g_unk0x00975e7c;
	if (g_unk0x00975e7c & 0x40) {
		if (g_unk0x00975e80 & 0x40)
			g_unk0x05de1f30 = 0.0f;
		else
			g_unk0x05de1f30 += PER_FRAME(1.0f);
	}
	if (*a == 6)
		*a = 3;
	if (g_unk0x00975e80 & 0x40000000 && *a != 3 && *a != 6) {
		FUN_0086ccff();
		g_unk0x05de1e0c = *a;
		*a = 3;
		retVal = 1;
	}
	if (g_unk0x05de1c8c && !(g_unk0x05de1c90 & 1)) {
		g_unk0x00975e80 |= 4;
		g_unk0x00975e7c |= 4;
	}
	return retVal;
}

// FUNCTION: ISLAND2 0x008765c2
int FUN_008765c2()
{
	return g_unk0x05de1e0c;
}

// FUNCTION: ISLAND2 0x008765cc
int FUN_008765cc(int* a)
{
	return 1;
}
