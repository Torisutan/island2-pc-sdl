#include <math.h>
#include <string.h>

#include "Common/Z20DSP/c_hdrs/Spin.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00421f40.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z20DSP\\c_src\\Spin.c"

struct sUnk0041af55 g_unk0x008f9cb8 = {FUN_00670cf0, FUN_00670e8f, 0, 0, FUN_00670ee8, FUN_00670ec3};

// Unused space: four words that are not used, between radius and pThis.
// FUNCTION: ISLAND2 0x00670cf0
int FUN_00670cf0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00670cf0* pThis = (struct sUnk00670cf0*) b;
	struct Vector3* pVector;
	float s1;
	float c1;
	float angle;
	struct sUnk00401b8e* pActor = pThis->unk0x14;
	float radius;
	struct Vector3 pos;
	float dx;

	a->unk0x64 = pActor->unk0x64;
	radius = pThis->unk0x20 * 0.25f;
	c1 = (float) cos(pThis->unk0x1c);
	s1 = (float) sin(pThis->unk0x1c);
	pThis->unk0x30.x = c1 * radius + pActor->unk0x0c.x;
	pThis->unk0x30.y = pActor->unk0x0c.y + pThis->unk0x20;
	pThis->unk0x30.z = s1 * radius + pActor->unk0x0c.z;
	pThis->unk0x20 = (float) (cos(pThis->unk0x1c * 0.25f) * 8.0f) + 24.0f;
	angle = pThis->unk0x20 * 0.125f * DEGREES(4);
	if (pThis->unk0x20 > 40.0f)
		pThis->unk0x20 = 40.0f;
	else
		pThis->unk0x1c += PER_FRAME(angle);
	pVector = &pThis->unk0x24;
	pVector->x += PER_FRAME(DEGREES(4));
	pVector->z += PER_FRAME(DEGREES(3));
	FUN_004221e4(&a->unk0x0c, pVector->x, pVector->y, pVector->z, pThis->unk0x30.x, pThis->unk0x30.y, pThis->unk0x30.z);
	return 1;
}

// FUNCTION: ISLAND2 0x00670e8f
int FUN_00670e8f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00670cf0* pThis = (struct sUnk00670cf0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00670ea9
int FUN_00670ea9(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00670cf0* pThis = (struct sUnk00670cf0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00670ec3
int FUN_00670ec3(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00670cf0* pThis = (struct sUnk00670cf0*) a;

	*b = &pThis->unk0x1c;
	return SAVED_SIZE(struct sUnk00670cf0, unk0x1c);
}

// FUNCTION: ISLAND2 0x00670ee8
int FUN_00670ee8(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00670cf0* pThis = (struct sUnk00670cf0*) a;

	memcpy(&pThis->unk0x1c, b, SAVED_SIZE(struct sUnk00670cf0, unk0x1c));
	return 1;
}

// Unused space: one word that is not used, between pData and pThis.
// FUNCTION: ISLAND2 0x00670f21
struct sUnk0041abfe* FUN_00670f21(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00670f21* pData = (struct sUnk00670f21*) b;
	float angle;
	struct sUnk00670cf0* pThis;

	if (!c) {
		pThis = (struct sUnk00670cf0*) FUN_0041c028(sizeof(struct sUnk00670cf0), 1, FILE_NAME, 205);
		pThis->unk0x00.unk0x04 = &g_unk0x008f9cb8;
		pThis->unk0x00.unk0x00 = d;
		pThis->unk0x00.unk0x0c = e;
		pThis->unk0x00.unk0x0e = f;
		pThis->unk0x14 = pData->unk0x00;
		pThis->unk0x18 = pData->unk0x04;
	}
	else
		pThis = (struct sUnk00670cf0*) c;
	a->unk0x64 = pThis->unk0x14->unk0x64;
	pThis->unk0x20 = 0.0f;
	pThis->unk0x1c = pThis->unk0x18;
	pThis->unk0x24.x = 0.0f;
	pThis->unk0x24.y = 0.0f;
	pThis->unk0x24.z = 0.0f;
	return &pThis->unk0x00;
}
