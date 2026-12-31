#include <math.h>
#include <string.h>

#include "Common/Z42BRP/c_hdrs/pepbrp.h"
#include "Common/Z42BRP/c_hdrs/unk007ce6a0.h"
#include "Common/Z42BRP/c_hdrs/zonebrp.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041df20.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z42BRP\\c_src\\zonebrp.c"

struct sUnk0041af55 g_unk0x0093e090 = {FUN_007d3380, FUN_007d3f8c, FUN_007d463d, FUN_007d3fa6, FUN_007d400a, FUN_007d3fe2};

// Unused space: 40 bytes, here vec, to, angle and dir.
// FUNCTION: ISLAND2 0x007d3380
int FUN_007d3380(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007d3380* pThis = (struct sUnk007d3380*) b;
	int n;
	float height;
	struct Vector3 where = UNSET_VECTOR;
	struct Vector3 vec;
	struct Vector3 to;
	float angle;
	int offs;
	int time;

	time = FUN_0041df8b();
	if (g_unk0x05d50d60) {
		FUN_007d3c15(pThis);
		g_unk0x05d50d60 = 0;
	}
	if (!FUN_007d0656(5, &g_unk0x00975e44[90]))
		FUN_007d3f72();
	else
		FUN_007d3f77();
	pThis->unk0x1e8 += PER_FRAME(1.0f);
	if (pThis->unk0x1ec == 1) {
		for (n = 0; n < 6; n++) {
			pThis->unk0x14[n]->unk0x0c.x += PER_FRAME(pThis->unk0x2c[n].x / 30.0f);
			pThis->unk0x14[n]->unk0x0c.z += PER_FRAME(pThis->unk0x2c[n].z / 30.0f);
		}
		if (pThis->unk0x1e8 >= 30.0f) {
			pThis->unk0x1ec = 0;
			pThis->unk0x1e8 = 0.0f;
			for (n = 0; n < 6; n++) {
				struct Vector3 soundPos;

				COPY_VECTOR(soundPos, pThis->unk0x14[n]->unk0x0c);
				FUN_00429ff0(g_unk0x05d50c5c[n], &soundPos.x);
			}
		}
	}
	else {
		for (n = 0; n < 6; n++) {
			pThis->unk0x14[n]->unk0x0c.x -= PER_FRAME(pThis->unk0x2c[n].x / 30.0f);
			pThis->unk0x14[n]->unk0x0c.z -= PER_FRAME(pThis->unk0x2c[n].z / 30.0f);
			if (pThis->unk0x1e8 >= 30.0f) {
				pThis->unk0x1ec = 1;
				pThis->unk0x1e8 = 0.0f;
				pThis->unk0x14[n]->unk0x0c.x = pThis->unk0x74[n].x;
				pThis->unk0x14[n]->unk0x0c.y = pThis->unk0x74[n].y;
				pThis->unk0x14[n]->unk0x0c.z = pThis->unk0x74[n].z;
			}
		}
	}
	if (FUN_007d0656(1, &g_unk0x00975e44[90])) {
		g_unk0x00975e44[15].unk0x60 = 0;
		g_unk0x00975e44[17].unk0x60 |= 1;
		g_unk0x00975e44[17].unk0x60 |= 2;
		memcpy(&g_unk0x00975e44[17].unk0x0c, &pThis->unk0x124, sizeof(struct Matrix4));
		if (pThis->unk0xbc->unk0x0c.y > pThis->unk0xc0)
			pThis->unk0xbc->unk0x0c.y -= PER_FRAME(0.375f);
	}
	else
		g_unk0x00975e44[17].unk0x60 = 0;
	if (FUN_007d0656(2, &g_unk0x00975e44[90])) {
		g_unk0x00975e44[16].unk0x60 = 0;
		g_unk0x00975e44[18].unk0x60 |= 1;
		g_unk0x00975e44[18].unk0x60 |= 2;
		memcpy(&g_unk0x00975e44[18].unk0x0c, &pThis->unk0x164, sizeof(struct Matrix4));
		if (pThis->unk0x114->unk0x0c.y > pThis->unk0x118)
			pThis->unk0x114->unk0x0c.y -= PER_FRAME(0.625f);
	}
	else
		g_unk0x00975e44[18].unk0x60 = 0;
	if (FUN_007d0656(3, &g_unk0x00975e44[90])) {
		pThis->unk0xc4->unk0x0c.y -= pThis->unk0x1f0;
		pThis->unk0x1f0 += PER_FRAME(pThis->unk0x1f0 / 10.0f);
		if (pThis->unk0xc4->unk0x0c.y < 0.0f)
			pThis->unk0xc4->unk0x60 = 0;
	}
	if (FUN_007d0656(4, &g_unk0x00975e44[90])) {
		if (pThis->unk0x204 == 1) {
			if (pThis->unk0x1f4 > pThis->unk0xd4) {
				pThis->unk0x1f4 -= PER_FRAME(0.0076794075f);
				pThis->unk0x1f8 += PER_FRAME(0.0936f);
				FUN_007d3ee4(&where, pThis->unk0x1f4, pThis->unk0xdc);
				pThis->unk0xcc->unk0x0c.x = where.x;
				pThis->unk0xcc->unk0x0c.y = pThis->unk0x1f8;
				pThis->unk0xcc->unk0x0c.z = where.z;
			}
			else
				pThis->unk0x204 = 0;
		}
		if (!pThis->unk0x204) {
			if (pThis->unk0x1f4 < pThis->unk0xd0) {
				pThis->unk0x1f4 += PER_FRAME(0.0076794075f);
				pThis->unk0x1f8 -= PER_FRAME(0.0936f);
				FUN_007d3ee4(&where, pThis->unk0x1f4, pThis->unk0xdc);
				pThis->unk0xcc->unk0x0c.x = where.x;
				pThis->unk0xcc->unk0x0c.y = pThis->unk0x1f8;
				pThis->unk0xcc->unk0x0c.z = where.z;
			}
			else
				pThis->unk0x204 = 1;
		}
	}
	if (FUN_007d0656(5, &g_unk0x00975e44[90])) {
		g_unk0x00975e44[89].unk0x60 = 0;
		g_unk0x00975e44[88].unk0x60 = 0;
		g_unk0x00975e44[76].unk0x60 = 0;
		g_unk0x00975e44[75].unk0x60 = 0;
		g_unk0x00975e44[74].unk0x60 = 0;
		g_unk0x00975e44[73].unk0x60 = 0;
		if (pThis->unk0x120->unk0x0c.y < 132.70312f)
			pThis->unk0x120->unk0x0c.y += PER_FRAME((132.70312f - pThis->unk0x11c) / 240.0f);
		else {
			FUN_004114b7(250, 2);
			FUN_007d3f6d();
		}
	}
	pThis->unk0x1fc = FUN_0041df8b();
	for (n = 0; n < 4; n++) {
		offs = pThis->unk0x1fc - pThis->unk0x100 + pThis->unk0x104[n];
		offs = offs % 240;
		if (!offs || offs == 60 || offs == 120 || offs == 180) {
			struct Vector3 pos;
			struct Vector3 dir;

			COPY_VECTOR(pos, pThis->unk0xe0[n]->unk0x0c);
		}
		height = (float) (sin(offs * 0.02617994f) * 7.8125f);
		pThis->unk0xe0[n]->unk0x0c.y = height + pThis->unk0xf0[n];
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007d3c15
void FUN_007d3c15(struct sUnk007d3380* a)
{
	int i;
	struct Vector3 newPos = UNSET_VECTOR;

	a->unk0xbc->unk0x0c.y = a->unk0xc0 + 18.75f;
	a->unk0xc4->unk0x0c.y = a->unk0xc8;
	a->unk0xc4->unk0x60 |= 2;
	a->unk0xc4->unk0x60 |= 1;
	a->unk0x1f0 = 0.3125f;
	a->unk0x1f4 = a->unk0xd0;
	a->unk0x1f8 = a->unk0xd8;
	FUN_007d3ee4(&newPos, a->unk0x1f4, a->unk0xdc);
	a->unk0xcc->unk0x0c.x = newPos.x;
	a->unk0xcc->unk0x0c.y = a->unk0xd8;
	a->unk0xcc->unk0x0c.z = newPos.z;
	a->unk0x114->unk0x0c.y = a->unk0x118 + 31.25f;
	a->unk0x120->unk0x0c.y = a->unk0x11c;
	for (i = 0; i < 6; i++) {
		a->unk0x14[i]->unk0x0c.x = a->unk0x74[i].x;
		a->unk0x14[i]->unk0x0c.y = a->unk0x74[i].y;
		a->unk0x14[i]->unk0x0c.z = a->unk0x74[i].z;
	}
	a->unk0x1e8 = 0.0f;
	a->unk0x1ec = 1;
	g_unk0x00975e44[18].unk0x60 = 0;
	memcpy(&g_unk0x00975e44[18].unk0x0c, &a->unk0x1a4, sizeof(struct Matrix4));
	g_unk0x00975e44[16].unk0x60 |= 1;
	g_unk0x00975e44[16].unk0x60 |= 2;
	memcpy(&g_unk0x00975e44[16].unk0x0c, &a->unk0x164, sizeof(struct Matrix4));
	g_unk0x00975e44[17].unk0x60 = 0;
	memcpy(&g_unk0x00975e44[17].unk0x0c, &a->unk0x1a4, sizeof(struct Matrix4));
	g_unk0x00975e44[15].unk0x60 |= 1;
	g_unk0x00975e44[15].unk0x60 |= 2;
	memcpy(&g_unk0x00975e44[15].unk0x0c, &a->unk0x124, sizeof(struct Matrix4));
}

// FUNCTION: ISLAND2 0x007d3ee4
void FUN_007d3ee4(struct Vector3* a, float b, float c)
{
	float height;
	struct Vector3 dir;

	height = a->y;
	dir.x = sin(b);
	dir.y = 0.0f;
	dir.z = cos(b);
	a->x = dir.x * c;
	a->y = dir.y * c;
	a->z = dir.z * c;
	a->y = height;
}

// FUNCTION: ISLAND2 0x007d3f6d
void FUN_007d3f6d()
{
}

// FUNCTION: ISLAND2 0x007d3f72
void FUN_007d3f72()
{
}

// FUNCTION: ISLAND2 0x007d3f77
void FUN_007d3f77()
{
	short loop;

	loop = 3;
}

// FUNCTION: ISLAND2 0x007d3f8c
int FUN_007d3f8c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007d3380* pThis = (struct sUnk007d3380*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007d3fa6
int FUN_007d3fa6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007d3380* pThis = (struct sUnk007d3380*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007d3fe2
int FUN_007d3fe2(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007d3380* pThis = (struct sUnk007d3380*) a;

	*b = &pThis->unk0x1e4;
	return SAVED_TO(0x208, 0x1e4);
}

// FUNCTION: ISLAND2 0x007d400a
int FUN_007d400a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007d3380* pThis = (struct sUnk007d3380*) a;

	memcpy(&pThis->unk0x1e4, b, SAVED_TO(0x208, 0x1e4));
	return 1;
}

// FUNCTION: ISLAND2 0x007d4046
struct sUnk0041abfe* FUN_007d4046(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007d3380* pThis;
	int i;
	struct Vector3 where;
	float angle;

	where.x = 0.0f;
	where.y = 0.0f;
	where.z = 0.0f;
	if (!c) {
		pThis = (struct sUnk007d3380*) FUN_0041c028(sizeof(struct sUnk007d3380), 1, FILE_NAME, 673);
		pThis->unk0x00.unk0x04 = &g_unk0x0093e090;
		pThis->unk0x14[0] = &g_unk0x00975e44[22];
		pThis->unk0x14[1] = &g_unk0x00975e44[23];
		pThis->unk0x14[2] = &g_unk0x00975e44[24];
		pThis->unk0x14[3] = &g_unk0x00975e44[25];
		pThis->unk0x14[4] = &g_unk0x00975e44[26];
		pThis->unk0x14[5] = &g_unk0x00975e44[27];
		for (i = 0; i < 6; i++) {
			COPY_VECTOR(where, pThis->unk0x14[i]->unk0x0c);
			pThis->unk0x74[i].x = where.x;
			pThis->unk0x74[i].y = where.y;
			pThis->unk0x74[i].z = where.z;
			pThis->unk0x2c[i].x = (float) sin(angle = atan2(where.x, where.z));
			pThis->unk0x2c[i].y = 0.0f;
			pThis->unk0x2c[i].z = (float) cos(angle);
			pThis->unk0x2c[i].x *= 8.0f;
			pThis->unk0x2c[i].y *= 8.0f;
			pThis->unk0x2c[i].z *= 8.0f;
		}
		pThis->unk0xbc = &g_unk0x00975e44[28];
		pThis->unk0xc0 = g_unk0x00975e44[28].unk0x0c.y;
		g_unk0x00975e44[28].unk0x0c.y += 18.75f;
		pThis->unk0x114 = &g_unk0x00975e44[29];
		pThis->unk0x118 = g_unk0x00975e44[29].unk0x0c.y;
		g_unk0x00975e44[29].unk0x0c.y += 31.25f;
		pThis->unk0xc4 = &g_unk0x00975e44[38];
		pThis->unk0xc8 = pThis->unk0xc4->unk0x0c.y;
		pThis->unk0xcc = &g_unk0x00975e44[34];
		COPY_POSITION(where, pThis->unk0xcc);
		pThis->unk0xd8 = where.y;
		pThis->unk0x1f8 = where.y;
		pThis->unk0xd0 = atan2(where.x, where.z);
		pThis->unk0x1f4 = pThis->unk0xd0;
		pThis->unk0xd4 = pThis->unk0x1f4 - DEGREES(15);
		where.y = 0.0f;
		pThis->unk0xdc = sqrt(where.x * where.x + where.y * where.y + where.z * where.z);
		pThis->unk0x120 = &g_unk0x00975e44[39];
		pThis->unk0x11c = g_unk0x00975e44[39].unk0x0c.y;
		pThis->unk0xe0[0] = &g_unk0x00975e44[30];
		pThis->unk0xe0[1] = &g_unk0x00975e44[31];
		pThis->unk0xe0[2] = &g_unk0x00975e44[32];
		pThis->unk0xe0[3] = &g_unk0x00975e44[33];
		for (i = 0; i < 4; i++)
			pThis->unk0xf0[i] = pThis->unk0xe0[i]->unk0x0c.y;
		pThis->unk0x100 = FUN_0041df8b();
		pThis->unk0x104[0] = 0;
		pThis->unk0x104[1] = 60;
		pThis->unk0x104[2] = 120;
		pThis->unk0x104[3] = 180;
		memcpy(&pThis->unk0x124, &g_unk0x00975e44[15].unk0x0c, sizeof(struct Matrix4));
		memcpy(&pThis->unk0x164, &g_unk0x00975e44[16].unk0x0c, sizeof(struct Matrix4));
		memcpy(&pThis->unk0x1a4, &g_unk0x00975e44[17].unk0x0c, sizeof(struct Matrix4));
	}
	else {
		pThis = (struct sUnk007d3380*) c;
		FUN_007d3c15(pThis);
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x1f0 = 0.3125f;
	pThis->unk0x1fc = pThis->unk0x100;
	pThis->unk0x204 = 1;
	for (i = 0; i < 6; i++) {
		pThis->unk0x14[i]->unk0x0c.x = pThis->unk0x74[i].x;
		pThis->unk0x14[i]->unk0x0c.y = pThis->unk0x74[i].y;
		pThis->unk0x14[i]->unk0x0c.z = pThis->unk0x74[i].z;
	}
	pThis->unk0x1e8 = 0.0f;
	pThis->unk0x1ec = 1;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007d463d
int FUN_007d463d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007d3380* pThis = (struct sUnk007d3380*) b;

	FUN_0041c050(b);
	return 1;
}
