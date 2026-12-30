#include <string.h>

#include "Common/Z18MMP/c_hdrs/key.h"
#include "Common/Z18MMP/c_hdrs/unk00654a00.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "Common/Z18MMP/c_hdrs/GameLoop.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z18MMP\\c_src\\key.c"

struct sUnk0041af55 g_unk0x008f6540 = {FUN_0065a010, FUN_0065a387, FUN_0065a564, FUN_0065a3a1, FUN_0065a418, FUN_0065a3f3};

// Unused space: 4 bytes, here loop.
// FUNCTION: ISLAND2 0x0065a010
int FUN_0065a010(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0065a010* pThis = (struct sUnk0065a010*) b;
	struct Vector3 pos;
	int loop;

	COPY_POSITION(pos, a);
	if (!(FUN_00411495(255) & 0x1000)) {
		if (!(FUN_00411495(254) & 0x1000)) {
			if ((FUN_00411495(253) & 0xfff) == 4095 && !(FUN_00411495(254) & 0xfff)) {
				FUN_0041153b(254, 0x1000);
				FUN_0042a1a0(g_unk0x05d4dc28);
			}
		}
		else {
			FUN_00429ff0(g_unk0x05d4dc60, &a->unk0x0c.x);
			if (pos.y > pThis->unk0x18.y)
				pos.y -= PER_FRAME(0.24f);
			else
				FUN_0041153b(255, 0x1000);
		}
	}
	else if (!(FUN_00411495(253) & 0x1000)) {
		FUN_00429ff0(g_unk0x05d4dc60, &a->unk0x0c.x);
		if (FUN_0086d38e(a) <= 1.6f) {
			g_unk0x00975e44[11].unk0x60 &= ~2;
			FUN_0041153b(253, 0x1000);
			FUN_0041158c(254, 0x1000);
			FUN_0042a1a0(g_unk0x05d4dc54);
			FUN_0042a0b0(g_unk0x05d4dc60);
			FUN_00429ee0(g_unk0x05d4db50);
		}
	}
	else {
		struct Vector3 dir;

		COPY_VECTOR(dir, g_unk0x00975e44[111].unk0x0c);
		if (!pThis->unk0x28) {
			dir.y += PER_FRAME(0.08f);
			COPY_VECTOR(g_unk0x00975e44[111].unk0x0c, dir);
			FUN_00429ff0(g_unk0x05d4dba4, &dir.x);
			if (dir.y >= 14.0f) {
				dir.y = 14.0f;
				pThis->unk0x28 = 1;
				FUN_0042a0b0(g_unk0x05d4dba4);
				FUN_00429ff0(g_unk0x05d4dbac, &dir.x);
			}
		}
	}
	a->unk0x50 += PER_FRAME(DEGREES(5.0f));
	if ((FUN_00411495(255) & 0x1000 || FUN_00411495(254) & 0x1000) && g_unk0x00975e44[11].unk0x60 & 2) {
		FUN_00433730(pThis->unk0x24, 2, 1, 1);
		FUN_004299a0(pThis->unk0x24, &a->unk0x0c);
	}
	else
		FUN_00433730(pThis->unk0x24, 1, 1, 1);
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, pos.x, pos.y, pos.z);
	return 1;
}

// FUNCTION: ISLAND2 0x0065a387
int FUN_0065a387(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0065a010* pThis = (struct sUnk0065a010*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0065a3a1
int FUN_0065a3a1(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0065a010* pThis = (struct sUnk0065a010*) b;

	if (FUN_00411495(254) & 0x1000)
		FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0065a3f3
int FUN_0065a3f3(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0065a010* pThis = (struct sUnk0065a010*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x2c, 0x18);
}

// FUNCTION: ISLAND2 0x0065a418
int FUN_0065a418(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0065a010* pThis = (struct sUnk0065a010*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x2c, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0065a451
struct sUnk0041abfe* FUN_0065a451(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct Vector3 target;
	void* pData = b;
	struct sUnk0065a010* pThis;

	if (!c) {
		pThis = (struct sUnk0065a010*) FUN_0041c028(sizeof(struct sUnk0065a010), 1, FILE_NAME, 325);
		pThis->unk0x00.unk0x04 = &g_unk0x008f6540;
		COPY_POSITION(pThis->unk0x18, a);
		pThis->unk0x24 = FUN_00429900("symtwin.par", &a->unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	}
	else
		pThis = (struct sUnk0065a010*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	target.x = pThis->unk0x18.x;
	target.y = pThis->unk0x18.y + 5.76f;
	target.z = pThis->unk0x18.z;
	COPY_VECTOR(a->unk0x0c, target);
	pThis->unk0x28 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0065a564
int FUN_0065a564(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0065a010* pThis = (struct sUnk0065a010*) b;

	FUN_0041c050(b);
	return 1;
}
