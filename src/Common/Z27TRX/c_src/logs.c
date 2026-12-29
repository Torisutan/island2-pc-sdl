#include <math.h>
#include <string.h>

#include "Common/Z27TRX/c_hdrs/logs.h"
#include "Common/Z27TRX/c_hdrs/unk006a4140.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk004296d0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z27TRX\\c_src\\logs.c"

struct sUnk0041af55 g_unk0x008fdf80 = {FUN_006a55a0, FUN_006a56b4, 0, 0, FUN_006a570d, FUN_006a56e8};

// FUNCTION: ISLAND2 0x006a55a0
int FUN_006a55a0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006a55a0* pThis = (struct sUnk006a55a0*) b;
	float swing;
	float distance;
	float time;

	distance = g_unk0x00975e44[335].unk0x0c.z - a->unk0x0c.z;
	if (distance > -160.0f && distance < 160.0f) {
		FUN_00429ff0(g_unk0x05d4e0e4, &a->unk0x0c.x);
		time = pThis->unk0x40;
		swing = (float) (cos(time) * DEGREES(20));
		time += PER_FRAME(DEGREES(6));
		if (time > PI)
			time -= 2 * PI;
		pThis->unk0x40 = time;
		FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, swing, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006a56b4
int FUN_006a56b4(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006a55a0* pThis = (struct sUnk006a55a0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006a56ce
int FUN_006a56ce(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006a55a0* pThis = (struct sUnk006a55a0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006a56e8
int FUN_006a56e8(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006a55a0* pThis = (struct sUnk006a55a0*) a;

	*b = &pThis->unk0x38;
	return SAVED_SIZE(struct sUnk006a55a0, unk0x38);
}

// FUNCTION: ISLAND2 0x006a570d
int FUN_006a570d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006a55a0* pThis = (struct sUnk006a55a0*) a;

	memcpy(&pThis->unk0x38, b, SAVED_SIZE(struct sUnk006a55a0, unk0x38));
	return 1;
}

// FUNCTION: ISLAND2 0x006a5746
struct sUnk0041abfe* FUN_006a5746(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006a55a0* pThis;

	if (!c) {
		pThis = (struct sUnk006a55a0*) FUN_0041c028(sizeof(struct sUnk006a55a0), 1, FILE_NAME, 221);
		pThis->unk0x00.unk0x04 = &g_unk0x008fdf80;
	}
	else
		pThis = (struct sUnk006a55a0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x40 = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006a57ca
int FUN_006a57ca(struct sUnk00401b8e* a)
{
	struct sUnk006a55a0* logs;
	int side;

	logs = (struct sUnk006a55a0*) FUN_0086d629(a->unk0x5c);
	side = logs->unk0x40 < 0.0f ? 1 : -1;
	return side;
}
