#include <math.h>
#include <string.h>

#include "Common/Z01BPK/c_hdrs/Walk.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGVehic.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z01BPK\\c_src\\Walk.c"

struct sUnk0041af55 g_unk0x00942b98 = {FUN_007ed740, FUN_007ed9ef, FUN_007edb36, FUN_007eda09, FUN_007eda6a, FUN_007eda45};

// FUNCTION: ISLAND2 0x007ed740
int FUN_007ed740(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007ed740* pThis;
	struct Vector3 pos;
	struct Vector3 delta;
	struct Vector3 side;
	struct Vector3 dest;
	float distance;
	struct Vector3 forward;

	dest.x = 33.9f;
	dest.y = 16.3f;
	dest.z = -29.0f;
	side.x = -1.0f;
	side.y = 0.0f;
	side.z = 0.0f;
	pThis = (struct sUnk007ed740*) b;
	COPY_POSITION(pos, a);
	delta.x = dest.x - pos.x;
	delta.y = dest.y - pos.y;
	delta.z = dest.z - pos.z;
	distance = sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
	COPY_ROW(forward, a->unk0x0c, 2);
	if (distance > 0.8f) {
		if (forward.x * delta.x + forward.y * delta.y + forward.z * delta.z < 6.8f && !pThis->unk0x17) {
			a->unk0x50 += 0.7853982f;
			if (forward.x * delta.x + forward.y * delta.y + forward.z * delta.z > 6.0f)
				pThis->unk0x17 = 1;
		}
		else {
			a->unk0x50 = atan2(delta.x, delta.z);
			a->unk0x0c.x += forward.x * 0.2f;
			a->unk0x0c.z += forward.z * 0.2f;
		}
		FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
		pThis->unk0x16 = FUN_0042336a(a->unk0x08, 1.0f);
		if (pThis->unk0x16 && pThis->unk0x15 == 27) {
			FUN_004232a3(a->unk0x08, 13, 0.0f);
			pThis->unk0x15 = 13;
		}
	}
	else {
		FUN_004232a3(a->unk0x08, 22, 0.0f);
		FUN_004232a3(g_unk0x00975e44[36].unk0x08, 1, 0.0f);
		FUN_004114b7(pThis->unk0x00.unk0x00, 4);
		pThis->unk0x15 = 22;
		g_unk0x009749b8 = pThis->unk0x15;
		g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 |= 2;
	}
	FUN_0041b60e(&g_unk0x009ccb18, g_unk0x009ccb08, g_unk0x009ccb10, 0);
	return 1;
}

// FUNCTION: ISLAND2 0x007ed9ef
int FUN_007ed9ef(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007ed740* pThis = (struct sUnk007ed740*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007eda09
int FUN_007eda09(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007ed740* pThis = (struct sUnk007ed740*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007eda45
int FUN_007eda45(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007ed740* pThis = (struct sUnk007ed740*) a;

	*b = &pThis->unk0x15;
	return SAVED_TO(0x18, 0x15);
}

// FUNCTION: ISLAND2 0x007eda6a
int FUN_007eda6a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007ed740* pThis = (struct sUnk007ed740*) a;

	memcpy(&pThis->unk0x15, b, SAVED_TO(0x18, 0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x007edaa3
struct sUnk0041abfe* FUN_007edaa3(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007ed740* pThis;

	if (!c) {
		pThis = (struct sUnk007ed740*) FUN_0041c028(sizeof(struct sUnk007ed740), 1, FILE_NAME, 369);
		pThis->unk0x00.unk0x04 = &g_unk0x00942b98;
	}
	else
		pThis = (struct sUnk007ed740*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x15 = 27;
	pThis->unk0x17 = 0;
	g_unk0x009749b8 = pThis->unk0x15;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007edb36
int FUN_007edb36(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007ed740* pThis = (struct sUnk007ed740*) b;

	FUN_0041c050(b);
	return 1;
}
