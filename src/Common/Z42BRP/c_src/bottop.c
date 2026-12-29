#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z42BRP/c_hdrs/bottop.h"
#include "Common/Z42BRP/c_hdrs/peptop.h"
#include "Common/Z42BRP/c_hdrs/unk007ce6a0.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z42BRP\\c_src\\bottop.c"

struct sUnk0041af55 g_unk0x0093dfd0 = {FUN_007d1f15, FUN_007d247e, FUN_007d277e, FUN_007d2498, FUN_007d24f9, FUN_007d24d4};
struct Vector3 g_unk0x05d50d68;

// FUNCTION: ISLAND2 0x007d1e00
void FUN_007d1e00(struct sUnk007d1f15* a, struct sUnk00401b8e* b)
{
	struct Vector3 pos;
	float step;
	struct Vector3 move;
	struct Vector3 newPos;
	float random;

	step = 0.05f;
	random = (int) FUN_004209ae(FUN_0041df61()) % 20;
	random = step * random;
	COPY_VECTOR(pos, g_unk0x00975e44[76].unk0x0c);
	move.x = random * a->unk0x34.x;
	move.y = random * a->unk0x34.y;
	move.z = random * a->unk0x34.z;
	newPos.x = pos.x + move.x;
	newPos.y = pos.y + move.y;
	newPos.z = pos.z + move.z;
	FUN_004221e4(&b->unk0x0c, 0.0f, a->unk0x40, 0.0f, newPos.x, newPos.y, newPos.z);
	a->unk0x48.x = newPos.x;
	a->unk0x48.y = newPos.y;
	a->unk0x48.z = newPos.z;
}

// Unused space: 8 bytes, here actor and i.
// FUNCTION: ISLAND2 0x007d1f15
int FUN_007d1f15(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007d1f15* pThis = (struct sUnk007d1f15*) b;
	struct sUnk00401b8e* object;
	int actor;
	struct Vector3 step;
	struct Vector3 dir;
	int frame;
	struct Vector3 normVec;
	int i;
	struct Vector3 place;
	struct Vector3 here;
	struct Vector3 hitPos;
	int second = UNSET_INT;
	struct Vector3 front;
	int sound1 = UNSET_INT;

	if (g_unk0x05d50d48 > 0)
		return 1;
	if (FUN_00441102())
		return 1;
	if (pThis->unk0x44 > 0.0f) {
		pThis->unk0x44 -= PER_FRAME(1.0f);
		if (pThis->unk0x44 < 0.0f)
			pThis->unk0x44 = 0.0f;
		a->unk0x60 = 0;
		a->unk0x60 |= 0x40;
	}
	else if (pThis->unk0x44 == 0.0f) {
		FUN_007d1e00(pThis, a);
		pThis->unk0x44 = -1.0f;
	}
	else {
		COPY_ROW(front, a->unk0x0c, 2);
		COPY_POSITION(pThis->unk0x48, a);
		step.x = front.x * 0.48f;
		step.y = front.y * 0.48f;
		step.z = front.z * 0.48f;
		place.x = step.x + pThis->unk0x48.x;
		place.y = step.y + pThis->unk0x48.y;
		place.z = step.z + pThis->unk0x48.z;
		pThis->unk0x18.unk0x0c = &hitPos;
		pThis->unk0x18.unk0x08 = &normVec;
		pThis->unk0x18.unk0x04 = &step;
		pThis->unk0x18.unk0x00 = &pThis->unk0x48;
		pThis->unk0x18.unk0x00->y += 1.6f;
		a->unk0x60 |= 1;
		a->unk0x60 |= 2;
		if (g_unk0x05d50d54 == 0.0f && FUN_00428ab0(&g_unk0x00975e44[90], &pThis->unk0x18, 0)) {
			g_unk0x05d50d2c = 1;
			COPY_ROW(g_unk0x05d50d68, a->unk0x0c, 2);
			g_unk0x05d50d54 = 20.0f;
			a->unk0x60 = 0;
			a->unk0x60 |= 0x40;
			pThis->unk0x44 = 90.0f;
		}
		COPY_VECTOR(a->unk0x0c, place);
		here.x = place.x;
		here.y = place.y;
		here.z = place.z;
		here.y += 2.4f;
		dir.x = 0.0f;
		dir.y = -40.0f;
		dir.z = 0.0f;
		object = FUN_00428210(a, &here, &dir, &normVec, &hitPos, 3, 0.16f, 0.4f);
		if (!object || object == &g_unk0x00975e44[92] || object == &g_unk0x00975e44[93] || object == &g_unk0x00975e44[94] || object == &g_unk0x00975e44[95] || pThis->unk0x14 - 5.0f > hitPos.y) {
			a->unk0x60 = 0;
			a->unk0x60 |= 0x40;
			pThis->unk0x44 = 90.0f;
		}
	}
	pThis->unk0x54 = FUN_0042336a(a->unk0x08, 1.0f);
	if (FUN_0042333f(a->unk0x08) >= 15.0f && FUN_0042333f(a->unk0x08) <= 16.0f)
		FUN_00429ff0(g_unk0x05d50ca8[0], &a->unk0x0c.x);
	if (FUN_0042333f(a->unk0x08) >= 5.0f && FUN_0042333f(a->unk0x08) <= 6.0f)
		FUN_00429ff0(g_unk0x05d50ca8[1], &a->unk0x0c.x);
	if (pThis->unk0x54) {
		FUN_004232a3(a->unk0x08, 118, 0.0f);
		pThis->unk0x54 = 0;
	}
	frame = (int) FUN_0042333f(a->unk0x08);
	if (!strncmp((char*) a, "BOT0", 4)) {
		sound1 = 0;
		second = 1;
	}
	else if (!strncmp((char*) a, "BOT1", 4)) {
		sound1 = 2;
		second = 3;
	}
	else if (!strncmp((char*) a, "BOT2", 4)) {
		sound1 = 4;
		second = 5;
	}
	else if (!strncmp((char*) a, "BOT3", 4)) {
		sound1 = 6;
		second = 7;
	}
	switch (pThis->unk0x58) {
	case 0:
		if (frame >= 5) {
			FUN_00429ff0(g_unk0x05d50ca8[sound1], &a->unk0x0c.x);
			pThis->unk0x58 = 1;
		}
		break;
	case 1:
		if (frame >= 15) {
			FUN_00429ff0(g_unk0x05d50ca8[second], &a->unk0x0c.x);
			pThis->unk0x58 = 2;
		}
		break;
	case 2:
		if (pThis->unk0x54)
			pThis->unk0x58 = 0;
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007d247e
int FUN_007d247e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007d1f15* pThis = (struct sUnk007d1f15*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007d2498
int FUN_007d2498(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007d1f15* pThis = (struct sUnk007d1f15*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007d24d4
int FUN_007d24d4(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007d1f15* pThis = (struct sUnk007d1f15*) a;

	*b = &pThis->unk0x44;
	return SAVED_SIZE(struct sUnk007d1f15, unk0x44);
}

// FUNCTION: ISLAND2 0x007d24f9
int FUN_007d24f9(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007d1f15* pThis = (struct sUnk007d1f15*) a;

	memcpy(&pThis->unk0x44, b, SAVED_SIZE(struct sUnk007d1f15, unk0x44));
	return 1;
}

// FUNCTION: ISLAND2 0x007d2532
struct sUnk0041abfe* FUN_007d2532(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007d1f15* pThis;
	struct Vector3 dir;
	struct Vector3 from;
	struct Vector3 to;

	if (!c) {
		pThis = (struct sUnk007d1f15*) FUN_0041c028(sizeof(struct sUnk007d1f15), 1, FILE_NAME, 447);
		pThis->unk0x00.unk0x04 = &g_unk0x0093dfd0;
		COPY_VECTOR(to, g_unk0x00975e44[57].unk0x0c);
		COPY_VECTOR(from, g_unk0x00975e44[61].unk0x0c);
		dir.x = from.x - to.x;
		dir.y = from.y - to.y;
		dir.z = from.z - to.z;
		pThis->unk0x40 = atan2(dir.x, dir.z);
		COPY_VECTOR(to, g_unk0x00975e44[75].unk0x0c);
		COPY_VECTOR(from, g_unk0x00975e44[76].unk0x0c);
		pThis->unk0x34.x = to.x - from.x;
		pThis->unk0x34.y = to.y - from.y;
		pThis->unk0x34.z = to.z - from.z;
		pThis->unk0x14 = from.y;
	}
	else
		pThis = (struct sUnk007d1f15*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x44 = (int) FUN_004209ae(FUN_0041df61()) % 90;
	a->unk0x60 = 0;
	if (pThis->unk0x44 == 0.0f)
		FUN_007d1e00(pThis, a);
	pThis->unk0x18.unk0x10 = 3;
	pThis->unk0x18.unk0x18 = 0.16f;
	pThis->unk0x18.unk0x14 = 0.4f;
	a->unk0x60 |= 0x40;
	FUN_004232a3(a->unk0x08, 118, 0.0f);
	pThis->unk0x54 = 0;
	pThis->unk0x58 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007d277e
int FUN_007d277e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007d1f15* pThis = (struct sUnk007d1f15*) b;

	FUN_0041c050(b);
	return 1;
}
