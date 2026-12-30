#include <string.h>

#include "Collision.h"
#include "Common/Z18MMP/c_hdrs/GameLoop.h"
#include "Common/Z18MMP/c_hdrs/rock.h"
#include "Common/Z18MMP/c_hdrs/unk00654a00.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z18MMP\\c_src\\rock.c"

struct sUnk0041af55 g_unk0x008f6490 = {FUN_006598d0, FUN_00659abe, FUN_00659c21, FUN_00659ad8, FUN_00659b39, FUN_00659b14};

// FUNCTION: ISLAND2 0x006598d0
int FUN_006598d0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006598d0* pThis = (struct sUnk006598d0*) b;
	struct Vector3 pos;

	COPY_POSITION(pos, a);
	if (pos.z > -22.0f) {
		pos.z -= PER_FRAME(0.85f);
		a->unk0x4c -= PER_FRAME(DEGREES(20.0f));
		FUN_00429ff0(g_unk0x05d4dc20, &a->unk0x0c.x);
		if (!pThis->unk0x28) {
			FUN_00429ee0(g_unk0x05d4db14);
			pThis->unk0x28 = 1;
		}
	}
	{
		struct Vector3 from;
		struct Vector3 ray;
		struct Vector3 outVec;
		struct Vector3 contact;

		from.x = pos.x;
		from.y = pos.y;
		from.z = pos.z;
		ray.x = 0.0f;
		ray.y = PER_FRAME(pThis->unk0x18);
		ray.z = 0.0f;
		if (pos.y < -12.5f) {
			pos.y = 187.5f;
			pos.x = 0.0f;
		}
		if (pThis->unk0x18 <= 0.0f && FUN_00428210(a, &from, &ray, &outVec, &contact, 3, 0.8f, 4.8f)) {
			pos.y = contact.y;
			pThis->unk0x18 = FUN_004209ae(0.24f);
		}
		else
			pThis->unk0x18 -= 0.08f;
	}
	pos.y += pThis->unk0x18;
	if (FUN_00411495(253) & 0x4000) {
		pos = pThis->unk0x1c;
		pThis->unk0x18 = 0.0f;
		FUN_0042a0b0(g_unk0x05d4dc20);
	}
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, 0.0f, 0.0f, pos.x, pos.y, pos.z);
	return 1;
}

// FUNCTION: ISLAND2 0x00659abe
int FUN_00659abe(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006598d0* pThis = (struct sUnk006598d0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00659ad8
int FUN_00659ad8(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006598d0* pThis = (struct sUnk006598d0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00659b14
int FUN_00659b14(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006598d0* pThis = (struct sUnk006598d0*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x2c, 0x18);
}

// FUNCTION: ISLAND2 0x00659b39
int FUN_00659b39(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006598d0* pThis = (struct sUnk006598d0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x2c, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00659b72
struct sUnk0041abfe* FUN_00659b72(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006598d0* pThis;

	if (!c) {
		pThis = (struct sUnk006598d0*) FUN_0041c028(sizeof(struct sUnk006598d0), 1, FILE_NAME, 294);
		pThis->unk0x00.unk0x04 = &g_unk0x008f6490;
	}
	else
		pThis = (struct sUnk006598d0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x28 = 0;
	pThis->unk0x18 = 0.0f;
	COPY_POSITION(pThis->unk0x1c, a);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00659c21
int FUN_00659c21(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006598d0* pThis = (struct sUnk006598d0*) b;

	FUN_0041c050(b);
	return 1;
}
