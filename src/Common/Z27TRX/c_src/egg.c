#include <math.h>
#include <string.h>

#include "Common/Z27TRX/c_hdrs/egg.h"
#include "Common/Z27TRX/c_hdrs/unk006a4140.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk004296d0.h"
#include "unk00881b60.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z27TRX\\c_src\\egg.c"

struct sUnk0041af55 g_unk0x008fdf30 = {FUN_006a51c0, FUN_006a5341, 0, 0, FUN_006a542d, FUN_006a5408};

// FUNCTION: ISLAND2 0x006a51c0
int FUN_006a51c0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006a51c0* pThis = (struct sUnk006a51c0*) b;
	struct Vector3 delta;
	float dist;

	switch (pThis->unk0x34) {
	case 0:
		delta.x = a->unk0x0c.x - pThis->unk0x24->x;
		delta.y = a->unk0x0c.y - pThis->unk0x24->y;
		delta.z = a->unk0x0c.z - pThis->unk0x24->z;
		dist = delta.x * delta.x + delta.z * delta.z;
		if (dist < 5184.0f) {
			pThis->unk0x34 = 1;
			a->unk0x60 |= 2;
		}
		pThis->unk0x3c = 0.0f;
		break;
	case 1:
		pThis->unk0x38 += PER_FRAME(pThis->unk0x3c);
		pThis->unk0x3c -= PER_FRAME(0.12f);
		if (pThis->unk0x38 < pThis->unk0x14) {
			a->unk0x04 = pThis->unk0x2c;
			pThis->unk0x38 = pThis->unk0x14;
			pThis->unk0x34 = 2;
			FUN_0042a0b0(g_unk0x05d4e14c);
			FUN_00429ff0(g_unk0x05d4e198, &a->unk0x0c.x);
		}
		else
			FUN_00429ff0(g_unk0x05d4e14c, &a->unk0x0c.x);
		break;
	}
	a->unk0x0c.y = pThis->unk0x38;
	return 1;
}

// FUNCTION: ISLAND2 0x006a5341
int FUN_006a5341(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006a51c0* pThis = (struct sUnk006a51c0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006a535b
int FUN_006a535b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006a51c0* pThis = (struct sUnk006a51c0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006a5375
void FUN_006a5375(struct sUnk00401b8e* a)
{
	struct sUnk006a51c0* pEgg;

	if (a->unk0x5c) {
		pEgg = (struct sUnk006a51c0*) FUN_0086d629(a->unk0x5c);
		if (pEgg && pEgg->unk0x34 == 2) {
			pEgg->unk0x34 = 3;
			a->unk0x04 = pEgg->unk0x30;
			FUN_004299a0(g_unk0x008fde80, &a->unk0x0c);
			FUN_004299a0(g_unk0x008fde80, &a->unk0x0c);
			FUN_004114b7(253, 1);
		}
	}
}

// FUNCTION: ISLAND2 0x006a5408
int FUN_006a5408(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006a51c0* pThis = (struct sUnk006a51c0*) a;

	*b = &pThis->unk0x34;
	return SAVED_TO(0x40, 0x34);
}

// FUNCTION: ISLAND2 0x006a542d
int FUN_006a542d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006a51c0* pThis = (struct sUnk006a51c0*) a;

	memcpy(&pThis->unk0x34, b, SAVED_TO(0x40, 0x34));
	return 1;
}

// FUNCTION: ISLAND2 0x006a5466
struct sUnk0041abfe* FUN_006a5466(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk006a5466* pData = (struct sUnk006a5466*) b;
	struct sUnk006a51c0* pThis;

	if (!c) {
		pThis = (struct sUnk006a51c0*) FUN_0041c028(sizeof(struct sUnk006a51c0), 1, FILE_NAME, 261);
		pThis->unk0x00.unk0x04 = &g_unk0x008fdf30;
		COPY_POSITION(pThis->unk0x18, a);
		pThis->unk0x14 = FUN_00881b65(&a->unk0x0c.position, 4.0f, &a->unk0x64);
		pThis->unk0x2c = pData->unk0x00;
		pThis->unk0x28 = pData->unk0x04;
		pThis->unk0x30 = pData->unk0x08;
		pThis->unk0x24 = pData->unk0x0c;
	}
	else
		pThis = (struct sUnk006a51c0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x34 = 0;
	pThis->unk0x3c = 0.0f;
	pThis->unk0x38 = pThis->unk0x14 + 48.0f;
	a->unk0x60 &= ~2;
	a->unk0x04 = pData->unk0x04;
	return &pThis->unk0x00;
}
