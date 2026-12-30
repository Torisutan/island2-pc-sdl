#include <math.h>
#include <string.h>

#include "Common/z08BKD/c_hdrs/BKDCmon.h"
#include "Common/z08BKD/c_hdrs/CannBeh.h"
#include "Common/z08BKD/c_hdrs/CBallBeh.h"
#include "Common/z08BKD/c_hdrs/unk00533070.h"
#include "FileLayout.h"
#include "Manager.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk00881810.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z08BKD\\c_src\\CannBeh.c"

struct sUnk0041af55 g_unk0x008c5ca0 = {FUN_00522eaf, FUN_005231c1, 0, 0, FUN_0052321a, FUN_005231f5};

// FUNCTION: ISLAND2 0x00522e40
void FUN_00522e40(struct sUnk00401b8e* a, struct sUnk00401b8e* b)
{
	struct sUnk00522eaf* pThis;
	int i;

	pThis = (struct sUnk00522eaf*) a->unk0x5c->unk0x00;
	b->unk0x60 &= ~2;
	for (i = 0; i < pThis->unk0x44; i++) {
		if (!pThis->unk0x1c[i]) {
			pThis->unk0x1c[i] = b;
			return;
		}
	}
}

// Unused space: 16 bytes, here move and temp.
// FUNCTION: ISLAND2 0x00522eaf
int FUN_00522eaf(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00522eaf* pThis = (struct sUnk00522eaf*) b;
	struct Vector3 dir;
	float yaw;
	struct Vector3 throwVel;
	struct Vector3 move;
	int temp;
	struct Vector3 toTarget;
	struct Vector3 here;
	int nSlot;
	struct Vector3* pHero;
	struct Vector3 direction;
	struct Vector3* pPosition;
	struct Vector3 tip;
	struct Vector3 origin;
	struct Vector3 vUp;
	float distance;

	pPosition = &a->unk0x0c.position;
	pHero = &g_unk0x00975e44[5].unk0x0c.position;
	COPY_POSITION(here, a);
	COPY_ROW(direction, a->unk0x0c, 2);
	COPY_ROW(vUp, a->unk0x0c, 1);
	toTarget.x = pHero->x - pPosition->x;
	toTarget.y = pHero->y - pPosition->y;
	toTarget.z = pHero->z - pPosition->z;
	distance = toTarget.x * toTarget.x + toTarget.y * toTarget.y + toTarget.z * toTarget.z;
	// The German program does not fire at a target on the left, and turns angles above 0 round.
	if (distance < 1600.0f && (IsEnglishEdition() || !(pHero->x < here.x))) {
		FUN_00881810(&toTarget);
		yaw = (float) (-atan2(toTarget.x, toTarget.y) + DEGREES(5));
		if (!IsEnglishEdition() && yaw > 0.0f)
			yaw = -yaw;
		yaw = FUN_00521134(yaw);
		if (yaw > DEGREES(315))
			yaw = DEGREES(315);
		if (yaw < DEGREES(230))
			yaw = DEGREES(230);
		FUN_004221e4(&a->unk0x0c, 0.0f, 0.0f, yaw + PI / 2, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
		dir.x = cos(yaw + PI / 2);
		dir.y = sin(yaw + PI / 2);
		dir.z = 0.0f;
		throwVel.x = dir.x * 10.0f;
		throwVel.y = dir.y * 10.0f;
		throwVel.z = dir.z * 10.0f;
		tip.x = dir.x * 5.0f;
		tip.y = dir.y * 5.0f;
		tip.z = dir.z * 5.0f;
		origin.x = tip.x + pPosition->x;
		origin.y = tip.y + pPosition->y;
		origin.z = 10.0f;
		pThis->unk0x18 -= FUN_00520fc2();
		if (pThis->unk0x18 <= 0.0f) {
			for (nSlot = 0; nSlot < pThis->unk0x44; nSlot++) {
				if (pThis->unk0x1c[nSlot])
					break;
			}
			if (nSlot != pThis->unk0x44) {
				FUN_005226cb(pThis->unk0x1c[nSlot], &origin, &throwVel);
				FUN_00429ff0(g_unk0x05d4c844, &here.x);
				pThis->unk0x1c[nSlot] = 0;
				pThis->unk0x18 = 8.0f;
			}
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x005231c1
int FUN_005231c1(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00522eaf* pThis = (struct sUnk00522eaf*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005231db
int FUN_005231db(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00522eaf* pThis = (struct sUnk00522eaf*) b;

	return 1;
}

static const struct FilePart saved00522eaf[] = {
	FILE_PART(0x18, struct sUnk00522eaf, unk0x18),
	FILE_POINTER(0x1c, struct sUnk00522eaf, unk0x1c[0]),
	FILE_POINTER(0x20, struct sUnk00522eaf, unk0x1c[1]),
	FILE_POINTER(0x24, struct sUnk00522eaf, unk0x1c[2]),
	FILE_POINTER(0x28, struct sUnk00522eaf, unk0x1c[3]),
	FILE_POINTER(0x2c, struct sUnk00522eaf, unk0x1c[4]),
	FILE_POINTER(0x30, struct sUnk00522eaf, unk0x1c[5]),
	FILE_POINTER(0x34, struct sUnk00522eaf, unk0x1c[6]),
	FILE_POINTER(0x38, struct sUnk00522eaf, unk0x1c[7]),
	FILE_POINTER(0x3c, struct sUnk00522eaf, unk0x1c[8]),
	FILE_POINTER(0x40, struct sUnk00522eaf, unk0x1c[9])
};

// FUNCTION: ISLAND2 0x005231f5
int FUN_005231f5(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00522eaf* pThis = (struct sUnk00522eaf*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x4c, saved00522eaf, PART_COUNT(saved00522eaf));
}

// FUNCTION: ISLAND2 0x0052321a
int FUN_0052321a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00522eaf* pThis = (struct sUnk00522eaf*) a;

	LoadLayout(pThis, b, 0x4c, saved00522eaf, PART_COUNT(saved00522eaf));
	return 1;
}

// FUNCTION: ISLAND2 0x00523253
struct sUnk0041abfe* FUN_00523253(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00522eaf* pThis;

	if (!c) {
		pThis = (struct sUnk00522eaf*) FUN_0041c028(sizeof(struct sUnk00522eaf), 1, FILE_NAME, 327);
		pThis->unk0x00.unk0x04 = &g_unk0x008c5ca0;
	}
	else
		pThis = (struct sUnk00522eaf*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 1.0f;
	pThis->unk0x44 = 10;
	pThis->unk0x1c[0] = &g_unk0x00975e44[67];
	pThis->unk0x1c[1] = &g_unk0x00975e44[56];
	pThis->unk0x1c[2] = &g_unk0x00975e44[59];
	pThis->unk0x1c[3] = &g_unk0x00975e44[60];
	pThis->unk0x1c[4] = &g_unk0x00975e44[61];
	pThis->unk0x1c[5] = &g_unk0x00975e44[62];
	pThis->unk0x1c[6] = &g_unk0x00975e44[63];
	pThis->unk0x1c[7] = &g_unk0x00975e44[64];
	pThis->unk0x1c[8] = &g_unk0x00975e44[65];
	pThis->unk0x1c[9] = &g_unk0x00975e44[66];
	pThis->unk0x48 = 0;
	return &pThis->unk0x00;
}
