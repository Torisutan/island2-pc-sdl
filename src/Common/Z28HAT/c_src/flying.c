#include <math.h>
#include <string.h>

#include "Common/Z28HAT/c_hdrs/flying.h"
#include "Common/Z28HAT/c_hdrs/unk0055b6b0.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z28HAT\\c_src\\flying.c"

struct sUnk0041af55 g_unk0x008ce690 = {FUN_0055b840, FUN_0055b9e4, FUN_0055bb90, FUN_0055b9fe, FUN_0055ba5f, FUN_0055ba3a};

// FUNCTION: ISLAND2 0x0055b840
int FUN_0055b840(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0055b840* pThis = (struct sUnk0055b840*) b;
	struct Vector3 dir;
	struct Vector3 newPos;
	struct Vector3 oldPos;

	COPY_VECTOR(newPos, g_unk0x00975e44[16].unk0x0c);
	COPY_VECTOR(oldPos, g_unk0x00975e44[16].unk0x0c);
	newPos.x = (float) (sin(pThis->unk0x1c * 2.0f) * 60.0) + 35.784;
	newPos.z = (float) (cos(pThis->unk0x1c) * 60.0) + 29.474f;
	pThis->unk0x1c += PER_FRAME(0.016f);
	dir.x = newPos.x - oldPos.x;
	dir.y = newPos.y - oldPos.y;
	dir.z = newPos.z - oldPos.z;
	pThis->unk0x18 = (float) (atan2(dir.x, dir.z) - 0.15707964f);
	FUN_00421f40(&g_unk0x00975e44[16].unk0x0c, 0.0f, 2 * PI - pThis->unk0x18, 0.0f);
	COPY_VECTOR(g_unk0x00975e44[16].unk0x0c, newPos);
	FUN_00429ff0(g_unk0x05d4d294, &newPos.x);
	FUN_0042336a(a->unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x0055b9e4
int FUN_0055b9e4(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055b840* pThis = (struct sUnk0055b840*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0055b9fe
int FUN_0055b9fe(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0055b840* pThis = (struct sUnk0055b840*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0055ba3a
int FUN_0055ba3a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0055b840* pThis = (struct sUnk0055b840*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk0055b840, unk0x18);
}

// FUNCTION: ISLAND2 0x0055ba5f
int FUN_0055ba5f(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0055b840* pThis = (struct sUnk0055b840*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk0055b840, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0055ba98
struct sUnk0041abfe* FUN_0055ba98(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0055b840* pThis;
	struct Vector3 curPos;

	if (!c) {
		pThis = (struct sUnk0055b840*) FUN_0041c028(sizeof(struct sUnk0055b840), 1, FILE_NAME, 241);
		pThis->unk0x00.unk0x04 = &g_unk0x008ce690;
	}
	else
		pThis = (struct sUnk0055b840*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	COPY_VECTOR(curPos, g_unk0x00975e44[153].unk0x0c);
	curPos.y -= 16.0f;
	curPos.z = -curPos.z;
	COPY_VECTOR(a->unk0x0c, curPos);
	pThis->unk0x1c = 0.0f;
	FUN_004232a3(a->unk0x08, 1, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0055bb90
int FUN_0055bb90(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055b840* pThis = (struct sUnk0055b840*) b;

	FUN_0041c050(b);
	return 1;
}
