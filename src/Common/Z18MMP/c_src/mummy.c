#include <math.h>
#include <string.h>

#include "Common/Z18MMP/c_hdrs/mummy.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk00881810.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z18MMP\\c_src\\mummy.c"

struct sUnk0041af55 g_unk0x008f6598 = {FUN_0065a5a0, FUN_0065a972, FUN_0065ab4d, FUN_0065a98c, FUN_0065a9ed, FUN_0065a9c8};

// Evidence: the extra jmp of an empty branch, for a mummy that already looks where it walks.
// FUNCTION: ISLAND2 0x0065a5a0
int FUN_0065a5a0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0065a5a0* pThis = (struct sUnk0065a5a0*) b;
	struct Vector3 peppPos;
	struct Vector3 here;
	struct Vector3 diff;
	struct Vector3 vel;

	COPY_POSITION(here, a);
	COPY_VECTOR(peppPos, g_unk0x00975e44[121].unk0x0c);
	if (!(FUN_00411495(254) & 0x4000)) {
		struct Vector3 side;
		struct Vector3 heading;
		struct Vector3 forward;

		diff.x = peppPos.x - pThis->unk0x18.x;
		diff.y = peppPos.y - pThis->unk0x18.y;
		diff.z = peppPos.z - pThis->unk0x18.z;
		diff.y = 0.0f;
		if ((float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) < 8.0f) {
			diff.x = peppPos.x - here.x;
			diff.y = peppPos.y - here.y;
			diff.z = peppPos.z - here.z;
			diff.y = 0.0f;
			vel = diff;
			FUN_00881810(&vel);
			vel.x *= 0.072f;
			vel.z *= 0.072f;
		}
		else {
			diff.x = pThis->unk0x24.x - here.x;
			diff.y = pThis->unk0x24.y - here.y;
			diff.z = pThis->unk0x24.z - here.z;
			diff.y = 0.0f;
			vel = diff;
			FUN_00881810(&vel);
			vel.x *= 0.072f;
			vel.z *= 0.072f;
			if ((float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) < 2.88f) {
				pThis->unk0x24.x = FUN_004209ae(8.0f) + pThis->unk0x18.x - 4.0f;
				pThis->unk0x24.z = FUN_004209ae(8.0f) + pThis->unk0x18.z - 4.0f;
			}
		}
		COPY_ROW(forward, a->unk0x0c, 2);
		forward.y = 0.0f;
		FUN_00881810(&forward);
		COPY_ROW(side, a->unk0x0c, 0);
		side.y = 0.0f;
		FUN_00881810(&side);
		heading = vel;
		if (heading.x != 0.0f || heading.z != 0.0f) {
			FUN_00881810(&heading);
			if (forward.x * heading.x + forward.y * heading.y + forward.z * heading.z > 0.9f) {
			}
			else if (side.x * heading.x + side.y * heading.y + side.z * heading.z > 0.0f)
				a->unk0x50 += PER_FRAME(DEGREES(10.0f));
			else
				a->unk0x50 -= PER_FRAME(DEGREES(10.0f));
		}
		here.x += PER_FRAME(vel.x);
		here.z += PER_FRAME(vel.z);
		FUN_0042336a(a->unk0x08, (float) sqrt(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z) * 0.125f * 50.0f);
	}
	else {
		here.y = 800.0f;
		here.z = -8000.0f;
	}
	FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, here.x, here.y, here.z);
	return 1;
}

// FUNCTION: ISLAND2 0x0065a972
int FUN_0065a972(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0065a5a0* pThis = (struct sUnk0065a5a0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0065a98c
int FUN_0065a98c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0065a5a0* pThis = (struct sUnk0065a5a0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0065a9c8
int FUN_0065a9c8(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0065a5a0* pThis = (struct sUnk0065a5a0*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x38, 0x18);
}

// FUNCTION: ISLAND2 0x0065a9ed
int FUN_0065a9ed(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0065a5a0* pThis = (struct sUnk0065a5a0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x38, 0x18));
	return 1;
}

// Unused space: 24 bytes, here outVec and contact.
// FUNCTION: ISLAND2 0x0065aa26
struct sUnk0041abfe* FUN_0065aa26(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct Vector3* pData = (struct Vector3*) b;
	struct sUnk0065a5a0* pThis;

	if (!c) {
		pThis = (struct sUnk0065a5a0*) FUN_0041c028(sizeof(struct sUnk0065a5a0), 1, FILE_NAME, 359);
		pThis->unk0x00.unk0x04 = &g_unk0x008f6598;
	}
	else
		pThis = (struct sUnk0065a5a0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = *pData;
	pThis->unk0x24 = *pData;
	{
		struct Vector3 ray;
		struct Vector3 outVec;
		struct Vector3 from;
		struct Vector3 contact;

		ray.x = ray.z = 0.0f;
		ray.y = -80.0f;
		from = pThis->unk0x18;
		from.y += 2.0f;
		pThis->unk0x18.y = 4.56f;
	}
	COPY_VECTOR(a->unk0x0c, pThis->unk0x18);
	FUN_004232a3(a->unk0x08, 90, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0065ab4d
int FUN_0065ab4d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0065a5a0* pThis = (struct sUnk0065a5a0*) b;

	FUN_0041c050(b);
	return 1;
}
