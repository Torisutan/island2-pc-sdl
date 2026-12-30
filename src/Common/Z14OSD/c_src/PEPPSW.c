#include <string.h>

#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGVehic.h"
#include "seabed.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008819f0.h"

#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z14OSD/c_hdrs/PEPPSW.h"
#include "Common/Z14OSD/c_hdrs/unk006011e0.h"
#include "Common/Z14OSD/c_hdrs/unk0062e650.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z14OSD\\c_src\\PEPPSW.c"

class cUnk860c80* g_unk0x05d4dad0;
struct sUnk0041af55 g_unk0x008e7cc8 = {FUN_00603c40, FUN_00603d13, FUN_006043c2, FUN_0060422c, FUN_0060428d, FUN_00604268};

// Unused space: 8 bytes, here num and i.
// FUNCTION: ISLAND2 0x00603c40
int FUN_00603c40(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00603c40* pThis = (struct sUnk00603c40*) b;
	int num; // not used
	float ground;
	int i; // not used
	struct Vector3 vec;
	int max;
	int depth;

	FUN_00429ff0(g_unk0x05d4da9c, &g_unk0x00975e44[69].unk0x0c.x);
	FUN_00429ff0(g_unk0x05d4daa8, &g_unk0x00975e44[68].unk0x0c.x);
	FUN_00429ff0(g_unk0x05d4da8c, &g_unk0x00975e44[113].unk0x0c.x);
	COPY_POSITION(vec, &g_unk0x00975e44[4]);
	depth = -100;
	max = 200;
	ground = g_unk0x05de1ca0;
	return 2;
}

// Unused space: 4 bytes, here j.
// FUNCTION: ISLAND2 0x00603d13
int FUN_00603d13(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00603c40* pThis = (struct sUnk00603c40*) b;
	unsigned char n;
	int status;
	int index;
	int j; // not used
	float ground;
	int loop;
	struct Vector3 diff;

	n = 0;
	loop = 0;
	COPY_ROW(diff, a->unk0x0c, 2);
	diff.x *= 2.0f;
	diff.y *= 2.0f;
	diff.z *= 2.0f;
	status = FUN_00411495(pThis->unk0x00.unk0x00);
	switch (status & 0xfff) {
	case 1: {
		int anim;

		if (g_unk0x00975e80 & 0x10 && g_unk0x009749b8 != 1 && g_unk0x009749b8 != 2 && g_unk0x009749b8 != 87 && g_unk0x009749b8 != 31 && FUN_0042332b(a->unk0x08) != 99 && FUN_0042332b(a->unk0x08) != 98) {
			loop = 4;
			n = 22;
			FUN_004232a3(g_unk0x00975e44[64].unk0x08, 1, 0.0f);
			g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 |= 2;
			FUN_0042a1a0(g_unk0x05de1d64);
		}
		anim = FUN_0042332b(a->unk0x08);
		if (FUN_0042332b(a->unk0x08) == 36 || FUN_0042332b(a->unk0x08) == 63 || FUN_0042332b(a->unk0x08) == 64)
			pThis->unk0x18 = 2;
		else
			pThis->unk0x18 = 1;
		ground = ACTOR_HEIGHT(a);
		if (ground <= g_unk0x05de1ca0) {
			loop = 2;
			n = 21;
		}
		break;
	}
	case 2:
		ground = ACTOR_HEIGHT(a);
		COPY_ROW(diff, a->unk0x0c, 2);
		diff.x += a->unk0x0c.x;
		diff.y += a->unk0x0c.y;
		diff.z += a->unk0x0c.z;
		diff.y += 4.0f;
		ground = FUN_00881a12(&diff, 4.0f);
		if (ground > g_unk0x05de1ca0) {
			loop = 1;
			n = 37;
			FUN_0042a1a0(g_unk0x05de1d28);
		}
		break;
	case 4: {
		struct Vector3 pos;
		struct Vector3 dir;

		if ((g_unk0x00975e80 & 0x10 || status & 0x1000) && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 50) {
			loop = 1;
			n = 28;
			FUN_004232a3(g_unk0x00975e44[64].unk0x08, 2, 0.0f);
			FUN_0042a1b0(g_unk0x05d50e9c);
			FUN_0042a1b0(g_unk0x05d50e8c);
			FUN_0042a1b0(g_unk0x05d50ea4);
			FUN_0042a1b0(g_unk0x05d50e88);
			FUN_0042a1b0(g_unk0x05d50e98);
			FUN_0042a1b0(g_unk0x05d50e94);
			FUN_0042a1b0(g_unk0x05d50e84);
			FUN_0042a1b0(g_unk0x05d50e90);
			FUN_0042a1a0(g_unk0x05de1d2c);
		}
		else
			pThis->unk0x18 = 3;
		COPY_ROW(dir, a->unk0x0c, 2);
		dir.x *= 4.0f;
		dir.y *= 4.0f;
		dir.z *= 4.0f;
		COPY_POSITION(pos, a);
		pos.x += dir.x;
		pos.y += dir.y;
		pos.z += dir.z;
		if (FUN_00881a12(&pos, 4.0f) <= g_unk0x05de1ca0 && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 33) {
			loop = 1;
			n = 28;
			FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 2, 0.0f);
		}
		break;
	}
	}
	if (n) {
		g_unk0x009749b8 = n;
		FUN_004232a3(a->unk0x08, n, 0.0f);
	}
	if (loop)
		FUN_004114b7(pThis->unk0x00.unk0x00, loop | (status & 0x1000));
	if (pThis->unk0x18 != pThis->unk0x1c) {
		index = pThis->unk0x18 - 3;
		FUN_00429f30(index);
		pThis->unk0x1c = pThis->unk0x18;
	}
	if (g_unk0x00975e80 & 0x10000)
		FUN_0062ea79(a);
	FUN_0062eb0e(a);
	return 1;
}

// FUNCTION: ISLAND2 0x0060422c
int FUN_0060422c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00603c40* pThis = (struct sUnk00603c40*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00604268
int FUN_00604268(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00603c40* pThis = (struct sUnk00603c40*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x38, 0x18);
}

// FUNCTION: ISLAND2 0x0060428d
int FUN_0060428d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00603c40* pThis = (struct sUnk00603c40*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x38, 0x18));
	FUN_0062e650();
	return 1;
}

// FUNCTION: ISLAND2 0x006042cb
struct sUnk0041abfe* FUN_006042cb(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00603c40* pThis;

	if (!c) {
		pThis = (struct sUnk00603c40*) FUN_0041c028(sizeof(struct sUnk00603c40), 1, FILE_NAME, 573);
		pThis->unk0x00.unk0x04 = &g_unk0x008e7cc8;
	}
	else
		pThis = (struct sUnk00603c40*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_0062e673(a);
	g_unk0x05d4dad0 = FUN_00429eb0("ad1T");
	FUN_00429ee0(g_unk0x05d4dad0);
	pThis->unk0x18 = 1;
	pThis->unk0x1c = 1;
	pThis->unk0x20 = -1;
	pThis->unk0x24 = 0;
	pThis->unk0x28 = FUN_00429f90();
	pThis->unk0x30 = 0;
	pThis->unk0x34 = 0;
	pThis->unk0x2c = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006043c2
int FUN_006043c2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00603c40* pThis = (struct sUnk00603c40*) b;

	FUN_0062eb57(a);
	FUN_00429f20();
	FUN_0041c050(b);
	return 1;
}
