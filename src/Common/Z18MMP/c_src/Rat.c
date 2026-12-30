#include <math.h>
#include <string.h>

#include "Common/Z18MMP/c_hdrs/Rat.h"
#include "Common/Z18MMP/c_hdrs/unk00654a00.h"
#include "compiler.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008765e0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z18MMP\\c_src\\Rat.c"

float g_unk0x008f6240 = 10.24f;
float g_unk0x008f6244 = 0.2f;
float g_unk0x008f6248 = 0.12f;
float g_unk0x008f624c = DEGREES(5.0f);
struct sUnk0041af55 g_unk0x008f6228 = {FUN_006582f0, FUN_006587c7, FUN_006589b0, FUN_006587e1, FUN_00658842, FUN_0065881d};

// FUNCTION: ISLAND2 0x006582f0
int FUN_006582f0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006582f0* pThis = (struct sUnk006582f0*) b;
	struct Vector3 pos;
	int bEnded;
	struct Vector3 toCentre;
	float delta;
	float bearing;
	int done;
	struct Vector3 offset;
	float dist;

	bEnded = FUN_0042336a(a->unk0x08, 1.0f);
	if (bEnded) {
		pThis->unk0x2c++;
		done = 0;
		switch (pThis->unk0x24) {
		case 0:
			if (pThis->unk0x2c > 20)
				done = 1;
			FALLTHROUGH;
		case 2:
			if (pThis->unk0x2c > 40)
				done = 1;
			FALLTHROUGH;
		case 1:
			done = 1;
		}
		if (done) {
			do {
				pThis->unk0x24 = (int) FUN_004209ae(3.0f);
			} while (pThis->unk0x24 >= 3);
			switch (pThis->unk0x24) {
			case 0:
				pThis->unk0x2c = (int) FUN_004209ae(10.0f);
				FUN_004232a3(a->unk0x08, 3, 0.0f);
				break;
			case 2:
				pThis->unk0x2c = (int) FUN_004209ae(20.0f);
				FUN_004232a3(a->unk0x08, 4, 0.0f);
				break;
			case 1:
				pThis->unk0x2c = 0;
				FUN_004232a3(a->unk0x08, 1, 0.0f);
				COPY_POSITION(pos, a);
				FUN_00429ff0(g_unk0x05d4dc1c, &pos.x);
				break;
			}
		}
	}
	switch (pThis->unk0x24) {
	case 0:
	case 2:
		COPY_POSITION(pos, a);
		toCentre.x = pThis->unk0x14.x - pos.x;
		toCentre.y = pThis->unk0x14.y - pos.y;
		toCentre.z = pThis->unk0x14.z - pos.z;
		dist = toCentre.x * toCentre.x + toCentre.y * toCentre.y + toCentre.z * toCentre.z;
		if (dist > g_unk0x008f6240) {
			pThis->unk0x20 = -1.0f;
			pThis->unk0x28 = 0.0f;
			bearing = (float) atan2(toCentre.x, toCentre.z);
			delta = a->unk0x50 - bearing;
			if (delta < -PI)
				delta += 2 * PI;
			else if (delta > PI)
				delta -= 2 * PI;
			if (delta > g_unk0x008f624c)
				a->unk0x50 -= PER_FRAME(g_unk0x008f624c);
			else if (delta < g_unk0x008f624c)
				a->unk0x50 += PER_FRAME(g_unk0x008f624c);
			else
				a->unk0x50 = bearing;
		}
		else {
			if (pThis->unk0x20 < pThis->unk0x28) {
				pThis->unk0x30 = FUN_004209ae(g_unk0x008f624c) - g_unk0x008f624c * 0.5f;
				pThis->unk0x20 = FUN_004209ae(50.0f) + 20.0f;
				pThis->unk0x28 = FUN_004209ae(20.0f);
			}
			else if (pThis->unk0x28 < 20.0f)
				a->unk0x50 += pThis->unk0x30;
			pThis->unk0x28 += PER_FRAME(1.0f);
		}
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		COPY_ROW(offset, a->unk0x0c, 2);
		if (!pThis->unk0x24) {
			offset.x *= PER_FRAME(g_unk0x008f6248);
			offset.y *= PER_FRAME(g_unk0x008f6248);
			offset.z *= PER_FRAME(g_unk0x008f6248);
		}
		else {
			offset.x *= PER_FRAME(g_unk0x008f6244);
			offset.y *= PER_FRAME(g_unk0x008f6244);
			offset.z *= PER_FRAME(g_unk0x008f6244);
		}
		pos.x += offset.x;
		pos.y += offset.y;
		pos.z += offset.z;
		COPY_VECTOR(a->unk0x0c, pos);
		break;
	}
	if (!pThis->unk0x24 || pThis->unk0x24 == 2) {
		struct Vector3 dir;
		struct Vector3 here;

		here.x = here.z = dir.x = dir.z = 0.0f;
		dir.y = -16.0f;
		here.y = 8.0f;
		FUN_008765f4(c, &here, &dir, 3, 80);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006587c7
int FUN_006587c7(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006582f0* pThis = (struct sUnk006582f0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006587e1
int FUN_006587e1(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006582f0* pThis = (struct sUnk006582f0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0065881d
int FUN_0065881d(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006582f0* pThis = (struct sUnk006582f0*) a;

	*b = &pThis->unk0x20;
	return SAVED_SIZE(struct sUnk006582f0, unk0x20);
}

// FUNCTION: ISLAND2 0x00658842
int FUN_00658842(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006582f0* pThis = (struct sUnk006582f0*) a;

	memcpy(&pThis->unk0x20, b, SAVED_SIZE(struct sUnk006582f0, unk0x20));
	return 1;
}

// FUNCTION: ISLAND2 0x0065887b
struct sUnk0041abfe* FUN_0065887b(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006582f0* pThis;
	float length;

	if (!c) {
		pThis = (struct sUnk006582f0*) FUN_0041c028(sizeof(struct sUnk006582f0), 1, FILE_NAME, 361);
		pThis->unk0x00.unk0x04 = &g_unk0x008f6228;
	}
	else
		pThis = (struct sUnk006582f0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	COPY_POSITION(pThis->unk0x14, a);
	pThis->unk0x20 = 0.0f;
	pThis->unk0x28 = 0.0f;
	pThis->unk0x2c = 0;
	pThis->unk0x24 = 0;
	pThis->unk0x30 = 0.0f;
	FUN_004232a3(a->unk0x08, 4, 0.0f);
	length = FUN_00423353(a->unk0x08);
	FUN_0042324d(a->unk0x08, FUN_004209ae(length - 2.0f));
	pThis->unk0x2c = (int) FUN_004209ae(10.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006589b0
int FUN_006589b0(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006582f0* pThis = (struct sUnk006582f0*) b;

	FUN_0041c050(b);
	return 1;
}
