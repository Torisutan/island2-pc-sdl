#include <math.h>
#include <string.h>

#include "Common/Z20DSP/c_hdrs/Saucer.h"
#include "Common/Z20DSP/c_hdrs/unk0066e6a0.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk00881b60.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z20DSP\\c_src\\Saucer.c"

struct sUnk0041af55 g_unk0x008f9d58 = {FUN_006715d0, 0, 0, 0, FUN_006717bd, FUN_00671798};

// Unused space: one word that is not used, between rotY and pPlayer.
// FUNCTION: ISLAND2 0x006715d0
int FUN_006715d0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006715d0* pThis = (struct sUnk006715d0*) b;
	struct sUnk00401b8e* pPlayer = &g_unk0x00975e44[38];
	float height;
	float rotY = pThis->unk0x3c;
	float angle = pThis->unk0x40;
	float dx;
	float dz;
	float dist;
	float zz;

	a->unk0x0c.x = (float) (cos(angle + pThis->unk0x30) * pThis->unk0x20.x) + pThis->unk0x14.x;
	a->unk0x0c.z = (float) (sin(angle + pThis->unk0x30) * pThis->unk0x20.z) + pThis->unk0x14.z;
	FUN_00881b65(&a->unk0x0c.position, 4.0f, &a->unk0x64);
	a->unk0x0c.y = pThis->unk0x14.y;
	FUN_004221e4(&a->unk0x0c, pThis->unk0x38, pThis->unk0x3c, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	angle += PER_FRAME(pThis->unk0x2c);
	pThis->unk0x40 = angle;
	rotY += PER_FRAME(DEGREES(4));
	pThis->unk0x3c = rotY;
	dx = pPlayer->unk0x0c.x - a->unk0x0c.x;
	dz = pPlayer->unk0x0c.z - a->unk0x0c.z;
	dist = dx * dx;
	zz = dz * dz;
	dist = dist + zz;
	if (pThis->unk0x34)
		FUN_00429ff0(g_unk0x05d4dd64, &a->unk0x0c.x);
	return 1;
}

// FUNCTION: ISLAND2 0x00671764
int FUN_00671764(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006715d0* pThis = (struct sUnk006715d0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0067177e
int FUN_0067177e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006715d0* pThis = (struct sUnk006715d0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00671798
int FUN_00671798(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006715d0* pThis = (struct sUnk006715d0*) a;

	*b = &pThis->unk0x38;
	return SAVED_SIZE(struct sUnk006715d0, unk0x38);
}

// FUNCTION: ISLAND2 0x006717bd
int FUN_006717bd(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006715d0* pThis = (struct sUnk006715d0*) a;

	memcpy(&pThis->unk0x38, b, SAVED_SIZE(struct sUnk006715d0, unk0x38));
	return 1;
}

// FUNCTION: ISLAND2 0x006717f6
struct sUnk0041abfe* FUN_006717f6(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk006717f6* pData = (struct sUnk006717f6*) b;
	float angle;
	struct sUnk006715d0* pThis;

	if (!c) {
		pThis = (struct sUnk006715d0*) FUN_0041c028(sizeof(struct sUnk006715d0), 1, FILE_NAME, 207);
		pThis->unk0x00.unk0x04 = &g_unk0x008f9d58;
		pThis->unk0x00.unk0x00 = d;
		pThis->unk0x00.unk0x0c = e;
		pThis->unk0x00.unk0x0e = f;
		COPY_POSITION(pThis->unk0x14, a);
		angle = a->unk0x50;
		pThis->unk0x30 = angle;
		pThis->unk0x20.x = pData->unk0x04.x;
		pThis->unk0x20.y = pData->unk0x04.y;
		pThis->unk0x20.z = pData->unk0x04.z;
		pThis->unk0x20 = pData->unk0x04;
		pThis->unk0x2c = pData->unk0x10;
		pThis->unk0x34 = pData->unk0x00;
	}
	else
		pThis = (struct sUnk006715d0*) c;
	pThis->unk0x38 = DEGREES(10);
	pThis->unk0x3c = 0.0f;
	pThis->unk0x40 = 0.0f;
	return &pThis->unk0x00;
}
