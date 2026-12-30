#include <string.h>

#include "Common/Z20DSP/c_hdrs/ScrCone.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00421f40.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z20DSP\\c_src\\ScrCone.c"

struct sUnk0041af55 g_unk0x008f9d08 = {FUN_00671000, FUN_00671432, 0, 0, FUN_0067148b, FUN_00671466};

// FUNCTION: ISLAND2 0x00671000
int FUN_00671000(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00671000* pThis = (struct sUnk00671000*) b;
	struct Vector3* pPos = &pThis->unk0x18->unk0x0c.position;
	float dx;
	float dz;
	float dist;
	float range;

	switch (pThis->unk0x2c) {
		case 0:
			pThis->unk0x34 += PER_FRAME(0.125f);
			if (pThis->unk0x34 >= 1.0f) {
				pThis->unk0x2c = 1;
				pThis->unk0x34 = 1.0f;
			}
			break;
		case 1:
			pThis->unk0x38 += PER_FRAME(0.0625f);
			if (pThis->unk0x38 >= 1.0f) {
				pThis->unk0x2c = 2;
				pThis->unk0x38 = 1.0f;
				pThis->unk0x30 = 0.0f;
			}
			break;
		case 2:
			pThis->unk0x30 += PER_FRAME(1.0f);
			if (pThis->unk0x30 >= 250.0f)
				pThis->unk0x2c = 3;
			else if (!FUN_00411495(258)) {
				dx = pPos->x - a->unk0x0c.x;
				dz = pPos->z - a->unk0x0c.z;
				range = pThis->unk0x24;
				pThis->unk0x30 += PER_FRAME(1.0f);
				if (dx < range && -range < dx && dz < range && -range < dz) {
					dist = dx * dx + dz * dz;
					if (dist < pThis->unk0x28) {
						pThis->unk0x2c = 6;
						FUN_004114b7(258, 1);
					}
				}
			}
			break;
		case 3:
			pThis->unk0x38 -= PER_FRAME(0.0625f);
			if (pThis->unk0x38 <= 0.0625f) {
				pThis->unk0x2c = 4;
				pThis->unk0x38 = 0.0625f;
				pThis->unk0x30 = 0.0f;
			}
			break;
		case 4:
			pThis->unk0x34 -= PER_FRAME(0.125f);
			if (pThis->unk0x34 <= 0.0f) {
				pThis->unk0x2c = 5;
				pThis->unk0x34 = 0.0f;
				pThis->unk0x30 = 0.0f;
			}
			break;
		case 5:
			pThis->unk0x30 += PER_FRAME(1.0f);
			if (pThis->unk0x30 >= 30.0f) {
				dx = pPos->x - a->unk0x0c.x;
				dz = pPos->z - a->unk0x0c.z;
				range = pThis->unk0x1c;
				if (dx < range && -range < dx && dz < range && -range < dz) {
					dist = dx * dx + dz * dz;
					if (dist < pThis->unk0x20)
						pThis->unk0x2c = 0;
				}
			}
			break;
		case 6:
			if (!FUN_00411495(258))
				pThis->unk0x2c = 2;
			break;
		case 7:
			pThis->unk0x30 += PER_FRAME(1.0f);
			if (pThis->unk0x30 > 30.0f) {
				pThis->unk0x2c = 2;
				pThis->unk0x30 = 0.0f;
			}
			break;
	}
	FUN_00422342(&a->unk0x0c, 0.0f, 0.0f, 0.0f, pThis->unk0x14->unk0x0c.x, pThis->unk0x14->unk0x0c.y, pThis->unk0x14->unk0x0c.z,
		pThis->unk0x38, pThis->unk0x34, pThis->unk0x38);
	a->unk0x62 = pThis->unk0x14->unk0x62;
	a->unk0x64 = pThis->unk0x14->unk0x64;
	return 1;
}

// FUNCTION: ISLAND2 0x00671432
int FUN_00671432(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00671000* pThis = (struct sUnk00671000*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0067144c
int FUN_0067144c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00671000* pThis = (struct sUnk00671000*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00671466
int FUN_00671466(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00671000* pThis = (struct sUnk00671000*) a;

	*b = &pThis->unk0x2c;
	return SAVED_TO(0x40, 0x2c);
}

// FUNCTION: ISLAND2 0x0067148b
int FUN_0067148b(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00671000* pThis = (struct sUnk00671000*) a;

	memcpy(&pThis->unk0x2c, b, SAVED_TO(0x40, 0x2c));
	return 1;
}

// Unused space: one word that is not used, between pData and pThis.
// FUNCTION: ISLAND2 0x006714c4
struct sUnk0041abfe* FUN_006714c4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk006714c4* pData = (struct sUnk006714c4*) b;
	float range;
	struct sUnk00671000* pThis;

	if (!c) {
		pThis = (struct sUnk00671000*) FUN_0041c028(sizeof(struct sUnk00671000), 1, FILE_NAME, 312);
		pThis->unk0x00.unk0x04 = &g_unk0x008f9d08;
		pThis->unk0x00.unk0x00 = d;
		pThis->unk0x00.unk0x0c = e;
		pThis->unk0x00.unk0x0e = f;
		pThis->unk0x14 = pData->unk0x00;
		pThis->unk0x18 = &g_unk0x00975e44[38];
		pThis->unk0x1c = 128.0f;
		pThis->unk0x20 = pThis->unk0x1c * pThis->unk0x1c;
		pThis->unk0x24 = 8.0f;
		pThis->unk0x28 = pThis->unk0x24 * pThis->unk0x24;
	}
	else
		pThis = (struct sUnk00671000*) c;
	pThis->unk0x38 = 0.03125f;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x30 = 30.0f;
	pThis->unk0x2c = 5;
	return &pThis->unk0x00;
}
