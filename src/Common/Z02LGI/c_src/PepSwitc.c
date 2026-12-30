#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/Music.h"
#include "Common/Z02LGI/c_hdrs/PepSwitc.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z02LGI/c_hdrs/unk004b6e90.h"
#include "compiler.h"
#include "hOLO.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "seabed.h"
#include "SGBoat.h"
#include "SGCar.h"
#include "SGVehic.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008809f0.h"
#include "unk008819f0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\PepSwitc.c"

struct sUnk0041af55 g_unk0x008a8dc0 = {FUN_00452a90, FUN_00452add, FUN_00453412, FUN_004532b9, FUN_0045331a, FUN_004532f5};
struct sUnk0041af55 g_unk0x008a8dd8 = {FUN_0045344e, FUN_00453468, FUN_004535b7, FUN_00453482, FUN_00453504, FUN_004534df};

// Unproven: the empty test. It leaves no code, but the registers after it need one that compares two values.
// FUNCTION: ISLAND2 0x00452a90
int FUN_00452a90(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00452a90* pThis = (struct sUnk00452a90*) b;

	if (b->unk0x08 == g_unk0x009ccafc) {
	}
	if ((d & 0x401) == 0x401) {
		COPY_VECTOR(a->unk0x0c, pThis->unk0x18);
	}
	return 2;
}

// FUNCTION: ISLAND2 0x00452add
int FUN_00452add(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00452a90* pThis = (struct sUnk00452a90*) b;
	struct Vector3 nearest;
	int maxDist;
	unsigned char play;
	struct Vector3 pos;
	int oldState;
	float floor;
	int newState;
	struct Vector3 vNormal;

	play = 0;
	newState = 0;
	if (g_unk0x00975e80 & 0x10000)
		FUN_004b81ec(a);
	FUN_004b8267(a);
	oldState = FUN_00411495(pThis->unk0x00.unk0x00);
	switch (oldState & 0xfff) {
	case 0x401:
		newState = 1;
		FALLTHROUGH;
	case 1:
		if (!(pThis->unk0x24 & 1) && FUN_00411495(88) == 30) {
			pThis->unk0x24 |= 1;
			FUN_0087dccc();
		}
		FUN_004114b7(187, 0);
		if (g_unk0x00975e80 & 0x10 && g_unk0x009749b8 != 1 && g_unk0x009749b8 != 2 && g_unk0x009749b8 != 87 && g_unk0x009749b8 != 31 && g_unk0x009749b8 != 56 && FUN_0042332b(a->unk0x08) != 99 && FUN_0042332b(a->unk0x08) != 98 && !g_unk0x05de1e80) {
			newState = 4;
			play = 22;
			FUN_004232a3(g_unk0x00975e44[9].unk0x08, 1, 0.0f);
			FUN_0042a1a0(g_unk0x05de1d64);
			g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 |= 2;
		}
		else if (g_unk0x05de1e80)
			play = 76;
		floor = ACTOR_HEIGHT(a);
		if (floor < g_unk0x05de1ca0) {
			newState = 2;
			play = 98;
		}
		break;
	case 2:
		floor = ACTOR_HEIGHT(a);
		COPY_ROW(vNormal, a->unk0x0c, 2);
		vNormal.x += a->unk0x0c.x;
		vNormal.y += a->unk0x0c.y;
		vNormal.z += a->unk0x0c.z;
		vNormal.y += 4.0f;
		floor = FUN_00881a12(&vNormal, 4.0f);
		if (floor >= g_unk0x05de1ca0) {
			newState = 1;
			play = 37;
			FUN_0042a1a0(g_unk0x05de1d28);
			COPY_VECTOR(a->unk0x0c, vNormal);
		}
		break;
	case 4: {
		struct Vector3 dir;
		struct Vector3 target;

		if ((g_unk0x00975e80 & 0x10 || oldState & 0x1000) && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 50) {
			newState = 1;
			play = 28;
			FUN_004232a3(g_unk0x00975e44[9].unk0x08, 2, 0.0f);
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
		COPY_ROW(dir, a->unk0x0c, 2);
		dir.x *= 4.0f;
		dir.y *= 4.0f;
		dir.z *= 4.0f;
		COPY_POSITION(target, a);
		target.x += dir.x;
		target.y += dir.y;
		target.z += dir.z;
		if (FUN_00881a12(&target, 4.0f) <= g_unk0x05de1ca0 && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 33 && FUN_0042332b(a->unk0x08) != 22) {
			newState = 1;
			play = 28;
			FUN_004232a3(g_unk0x00975e44[9].unk0x08, 2, 0.0f);
		}
		break;
	}
	case 8:
		if ((g_unk0x00975e80 & 0x10 || oldState & 0x1000) && g_unk0x05de1eca == -1 && FUN_0087ee00(a, &pThis->unk0x18, 4.0f, -1)) {
			g_unk0x05de1e80 = 0;
			newState = 0x401;
			play = 27;
		}
		break;
	}
	if (play) {
		g_unk0x009749b8 = play;
		FUN_004232a3(g_unk0x00975e44[16].unk0x08, play, 0.0f);
	}
	if (newState)
		FUN_004114b7(pThis->unk0x00.unk0x00, newState | (oldState & 0x1000));
	maxDist = 400;
	COPY_VECTOR(pos, g_unk0x00975e44[16].unk0x0c);
	if (g_unk0x05de1ca0 + 8.0f > pos.y)
		FUN_00453987(1);
	else if (pos.y > 16.0f)
		FUN_00453987(0);
	nearest.y = g_unk0x05de1ca0;
	if (pos.x >= 0.0f && pos.z >= 0.0f) {
		if (pos.x <= pos.z) {
			nearest.x = pos.x;
			if (maxDist > pos.z)
				nearest.z = maxDist;
			else
				nearest.z = pos.z;
		}
		else {
			if (maxDist > pos.x)
				nearest.x = maxDist;
			else
				nearest.x = pos.x;
			nearest.z = pos.z;
		}
	}
	else if (pos.x >= 0.0f && pos.z < 0.0f) {
		if (-pos.z >= pos.x) {
			nearest.x = pos.x;
			if (-maxDist < pos.z)
				nearest.z = -maxDist;
			else
				nearest.z = pos.z;
		}
		else {
			if (maxDist > pos.x)
				nearest.x = maxDist;
			else
				nearest.x = pos.x;
			nearest.z = pos.z;
		}
	}
	else if (pos.x < 0.0f && pos.z >= 0.0f) {
		if (-pos.x <= pos.z) {
			nearest.x = pos.x;
			if (maxDist > pos.z)
				nearest.z = maxDist;
			else
				nearest.z = pos.z;
		}
		else {
			if (-maxDist < pos.x)
				nearest.x = -maxDist;
			else
				nearest.x = pos.x;
			nearest.z = pos.z;
		}
	}
	else if (-pos.x <= -pos.z) {
		nearest.x = pos.x;
		if (-maxDist < pos.z)
			nearest.z = -maxDist;
		else
			nearest.z = pos.z;
	}
	else {
		if (-maxDist < pos.x)
			nearest.x = -maxDist;
		else
			nearest.x = pos.x;
		nearest.z = pos.z;
	}
	FUN_00429ff0(g_unk0x05d49df8, &nearest.x);
	return 1;
}

// FUNCTION: ISLAND2 0x004532b9
int FUN_004532b9(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00452a90* pThis = (struct sUnk00452a90*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004532f5
int FUN_004532f5(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00452a90* pThis = (struct sUnk00452a90*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x28, 0x18);
}

// FUNCTION: ISLAND2 0x0045331a
int FUN_0045331a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00452a90* pThis = (struct sUnk00452a90*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x28, 0x18));
	FUN_004b6e90();
	return 1;
}

// FUNCTION: ISLAND2 0x00453358
struct sUnk0041abfe* FUN_00453358(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00453358* pData = (struct sUnk00453358*) b;
	struct sUnk00452a90* pThis;
	int value;

	if (!c) {
		pThis = (struct sUnk00452a90*) FUN_0041c028(sizeof(struct sUnk00452a90), 1, FILE_NAME, 568);
		pThis->unk0x00.unk0x04 = &g_unk0x008a8dc0;
	}
	else
		pThis = (struct sUnk00452a90*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	value = FUN_00411495(88);
	FUN_00880ab1(&a->unk0x0c, &a->unk0x4c);
	pThis->unk0x24 = 0;
	FUN_004b6eb3(a);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00453412
int FUN_00453412(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00452a90* pThis = (struct sUnk00452a90*) b;

	FUN_004b828e(a);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0045344e
int FUN_0045344e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0045344e* pThis = (struct sUnk0045344e*) b;

	return 2;
}

// FUNCTION: ISLAND2 0x00453468
int FUN_00453468(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0045344e* pThis = (struct sUnk0045344e*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00453482
int FUN_00453482(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0045344e* pThis = (struct sUnk0045344e*) b;

	FUN_0042b080(&g_unk0x00975e44[16], b, c, d);
	FUN_0042b080(a, b, c, d);
	return 2;
}

// FUNCTION: ISLAND2 0x004534df
int FUN_004534df(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0045344e* pThis = (struct sUnk0045344e*) a;

	*b = &pThis->unk0x15;
	return 1;
}

// FUNCTION: ISLAND2 0x00453504
int FUN_00453504(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0045344e* pThis = (struct sUnk0045344e*) a;

	memcpy(&pThis->unk0x15, b, 1);
	return 1;
}

// FUNCTION: ISLAND2 0x0045353d
struct sUnk0041abfe* FUN_0045353d(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0045353d* pData = (struct sUnk0045353d*) b;
	struct sUnk0045344e* pThis;

	if (!c) {
		pThis = (struct sUnk0045344e*) FUN_0041c028(sizeof(struct sUnk0045344e), 1, FILE_NAME, 849);
		pThis->unk0x00.unk0x04 = &g_unk0x008a8dd8;
	}
	else
		pThis = (struct sUnk0045344e*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004535b7
int FUN_004535b7(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0045344e* pThis = (struct sUnk0045344e*) b;

	FUN_0041c050(b);
	return 1;
}
