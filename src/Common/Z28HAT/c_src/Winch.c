#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z28HAT/c_hdrs/unk0055a600.h"
#include "Common/Z28HAT/c_hdrs/unk0055b6b0.h"
#include "Common/Z28HAT/c_hdrs/Winch.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z28HAT\\c_src\\Winch.c"

float g_unk0x008ce484 = 18.4f;
float g_unk0x008ce488 = 1.6f;
float g_unk0x008ce48c = 1.6f;
int g_unk0x05d4d2e0;
struct sUnk0041af55 g_unk0x008ce928 = {FUN_0055e4d0, FUN_0055e936, FUN_0055ebe4, FUN_0055e9fe, FUN_0055eac7, FUN_0055eaa2};

// Unused space: 128 bytes, here rot, pos, mTemp, ratio, distSq, bHit, offset, vec and unused.
// FUNCTION: ISLAND2 0x0055e4d0
int FUN_0055e4d0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0055e4d0* pThis = (struct sUnk0055e4d0*) b;
	struct Matrix4 rot;
	struct Vector3 step;
	struct Vector3 there;
	struct Vector3 pos;
	struct Matrix4* mTemp;
	struct Vector3 ropeTop;
	struct Vector3 vDelta;
	float ratio;
	float distSq;
	float spin;
	int bHit;
	int joint;
	struct Vector3 offset;
	struct Vector3 where = UNSET_VECTOR;
	struct Vector3 vec;
	struct Vector3 hitPos;
	struct Vector3 unused;
	struct Vector3 vNormal;

	step.x = 0.0f;
	step.y = 0.0f;
	step.z = 0.0f;
	spin = g_unk0x008a0850 * 0.03;
	joint = 14;
	COPY_VECTOR(ropeTop, g_unk0x00975e44[153].unk0x0c);
	where.x = ropeTop.x;
	where.z = ropeTop.z;
	step.x = g_unk0x05d4d208.x;
	step.y = g_unk0x05d4d208.y;
	step.z = g_unk0x05d4d208.z;
	switch (g_unk0x05d4d2e0) {
	case 0:
		FUN_0042a1b0(g_unk0x05d4d2a0);
		where.y = ropeTop.y - pThis->unk0x18;
		break;
	case 1:
		FUN_0042a1a0(g_unk0x05d4d2a0);
		where.y = ropeTop.y - (pThis->unk0x18 += PER_FRAME(g_unk0x008ce488));
		step.y = PER_FRAME(g_unk0x008ce488);
		g_unk0x009d0cf4 = 1;
		if (FUN_00428a30(a, &where, &step, &vNormal, &hitPos, 1))
			FUN_004114b7(250, 2);
		else if (where.y <= 0.0f) {
			where.y = 0.0f;
			FUN_004114b7(250, 2);
		}
		break;
	case 2:
		if (pThis->unk0x18 > g_unk0x008ce484) {
			where.y = ropeTop.y - (pThis->unk0x18 -= PER_FRAME(g_unk0x008ce48c));
			FUN_0042a1a0(g_unk0x05d4d2a0);
		}
		else {
			where.y = ropeTop.y - pThis->unk0x18;
			FUN_004114b7(250, 0);
		}
		step.y = PER_FRAME(g_unk0x008ce48c);
		break;
	case 3:
		FUN_0042a1b0(g_unk0x05d4d2a0);
		g_unk0x009d0cf4 = 1;
		where.y = ropeTop.y - pThis->unk0x18;
		if (FUN_00428a30(a, &ropeTop, &step, &vNormal, &hitPos, 1))
			FUN_004114b7(250, 2);
		break;
	}
	g_unk0x05d4d2e0 = FUN_00411495(250);
	if (g_unk0x00975e80 & 0x40 && !g_unk0x05d4d224) {
		switch (g_unk0x05d4d2e0) {
		case 0:
			FUN_004114b7(250, 1);
			break;
		case 1:
			FUN_004114b7(250, 2);
			break;
		case 3:
			FUN_004114b7(250, 2);
			break;
		case 2:
			FUN_004114b7(250, 1);
			break;
		}
	}
	if (g_unk0x05d4d224) {
		COPY_VECTOR(there, g_unk0x00975e44[6].unk0x0c);
		vDelta.x = there.x - ropeTop.x;
		vDelta.y = there.y - ropeTop.y;
		vDelta.z = there.z - ropeTop.z;
		pThis->unk0x28 = atan2(vDelta.x, vDelta.z);
		a->unk0x50 = SCALED(pThis->unk0x28, spin);
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	}
	if (pThis->unk0x18 < g_unk0x008ce484) {
		where.y = ropeTop.y - g_unk0x008ce484;
		pThis->unk0x18 = g_unk0x008ce484;
	}
	COPY_VECTOR(a->unk0x0c, where);
	return 1;
}

// FUNCTION: ISLAND2 0x0055e936
int FUN_0055e936(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055e4d0* pThis = (struct sUnk0055e4d0*) b;
	struct Vector3 top;
	struct Vector3 balloon;
	struct Vector3 curPos;

	COPY_VECTOR(balloon, g_unk0x00975e44[153].unk0x0c);
	COPY_POSITION(curPos, a);
	top.x = balloon.x;
	top.z = balloon.z;
	top.y = balloon.y - 14.4f;
	FUN_0042b1e0(&top, &curPos, -1, -1);
	if (balloon.y - g_unk0x008ce484 < curPos.y)
		curPos.y = (float) (balloon.y - g_unk0x008ce484) - 0.1;
	return 1;
}

// FUNCTION: ISLAND2 0x0055e9fe
int FUN_0055e9fe(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0055e4d0* pThis = (struct sUnk0055e4d0*) b;
	struct Vector3 pos;
	struct Vector3 top;

	COPY_VECTOR(top, g_unk0x00975e44[153].unk0x0c);
	top.y -= 14.4f;
	COPY_POSITION(pos, a);
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0055eaa2
int FUN_0055eaa2(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0055e4d0* pThis = (struct sUnk0055e4d0*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk0055e4d0, unk0x18);
}

// FUNCTION: ISLAND2 0x0055eac7
int FUN_0055eac7(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0055e4d0* pThis = (struct sUnk0055e4d0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk0055e4d0, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0055eb00
struct sUnk0041abfe* FUN_0055eb00(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0055e4d0* pThis;
	struct Vector3 pos;

	if (!c) {
		pThis = (struct sUnk0055e4d0*) FUN_0041c028(sizeof(struct sUnk0055e4d0), 1, FILE_NAME, 432);
		pThis->unk0x00.unk0x04 = &g_unk0x008ce928;
	}
	else
		pThis = (struct sUnk0055e4d0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = 0;
	pThis->unk0x1c = 0;
	pThis->unk0x18 = g_unk0x008ce484;
	COPY_VECTOR(pos, g_unk0x00975e44[153].unk0x0c);
	pos.y -= pThis->unk0x18;
	COPY_VECTOR(a->unk0x0c, pos);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0055ebe4
int FUN_0055ebe4(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055e4d0* pThis = (struct sUnk0055e4d0*) b;

	FUN_0041c050(b);
	return 1;
}
