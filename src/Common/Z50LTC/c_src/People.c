#include <math.h>
#include <string.h>

#include "Collision.h"
#include "DrawHUD.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"

#include "Common/Z50LTC/c_hdrs/GameLoop.h"
#include "Common/Z50LTC/c_hdrs/People.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z50LTC\\c_src\\People.c"

struct sUnk0041af55 g_unk0x0094ca48 = {FUN_0081e2a0, FUN_0081e712, FUN_0081ee24, FUN_0081ebb5, FUN_0081ec16, FUN_0081ebf1};
int g_unk0x05d517a4;
float g_unk0x05d517a8;

// FUNCTION: ISLAND2 0x0081e2a0
int FUN_0081e2a0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0081e2a0* pThis = (struct sUnk0081e2a0*) b;

	if (pThis->unk0x24 && c->unk0x18 > 4.3264f) {
		COPY_VECTOR(a->unk0x0c, pThis->unk0x28);
	}
	if (pThis->unk0x25) {
		pThis->unk0x25--;
		if (!pThis->unk0x25) {
			pThis->unk0x25 = 0;
			FUN_00433730(pThis->unk0x18, 1, 1, 1);
		}
	}
	if (g_unk0x0094c378[pThis->unk0x14].unk0x00 >= 0 && g_unk0x0094c378[pThis->unk0x14].unk0x00 != g_unk0x05d517a4) {
		if (a->unk0x60 & 2 && g_unk0x05d517a8 <= 0.0f) {
			a->unk0x60 &= ~2;
			FUN_00433730(pThis->unk0x18, 2, 1, 1);
			pThis->unk0x25 = 3;
			g_unk0x05d517a8 = 5.0f;
		}
		return 0;
	}
	if (!(a->unk0x60 & 2) && g_unk0x05d517a8 <= 0.0f) {
		a->unk0x60 |= 2;
		FUN_00433730(pThis->unk0x18, 2, 1, 1);
		pThis->unk0x25 = 3;
		g_unk0x05d517a8 = 5.0f;
	}
	if (pThis->unk0x34 > 0) {
		if (FUN_0042336a(a->unk0x08, 1.0f))
			pThis->unk0x34--;
		switch (g_unk0x0094c378[pThis->unk0x14].unk0x14) {
		case 1:
			FUN_004225e5(&pThis->unk0x38, &a->unk0x0c, FUN_00423858(a->unk0x08, 14));
			FUN_004225e5(&pThis->unk0x78, &a->unk0x0c, FUN_00423858(a->unk0x08, 16));
			FUN_004299a0(pThis->unk0x1c, &pThis->unk0x38);
			FUN_004299a0(pThis->unk0x20, &pThis->unk0x78);
			break;
		case 2:
			if (FUN_0042333f(a->unk0x08) > 32.0f && !pThis->unk0x36) {
				FUN_004232a3(g_unk0x009ccb00->unk0x08, g_unk0x0094c378[pThis->unk0x14].unk0x20, 0.0f);
				pThis->unk0x36 = 1;
			}
			break;
		}
		if (g_unk0x00975e80 & 0x40 || pThis->unk0x34 <= 0) {
			switch (g_unk0x0094c378[pThis->unk0x14].unk0x14) {
			case 1:
				FUN_004299c0(pThis->unk0x1c, 1, 1, 1);
				FUN_004299c0(pThis->unk0x20, 1, 1, 1);
				break;
			}
			FUN_004232a3(a->unk0x08, g_unk0x0094c378[pThis->unk0x14].unk0x10, 0.0f);
			if (g_unk0x0094c378[pThis->unk0x14].unk0x00 == -1)
				g_unk0x05d517a4 = !g_unk0x05d517a4;
			pThis->unk0x34 = 0;
			g_unk0x05de1e80 = 0;
			g_unk0x00974cf8 = -1.0f;
			g_unk0x05d3fde0.unk0x68.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x138.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x208.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x2d8.unk0x04[0] = 0;
			FUN_004450c0(0);
			FUN_004114b7(94, 1);
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 27, 0.0f);
			if (FUN_0042332b(a->unk0x08) != g_unk0x0094c378[pThis->unk0x14].unk0x10)
				FUN_004232a3(a->unk0x08, g_unk0x0094c378[pThis->unk0x14].unk0x10, 0.0f);
			return 2;
		}
		return 1;
	}
	FUN_0042336a(a->unk0x08, 1.0f);
	if (g_unk0x00975e80 & 0x40 && g_unk0x00974cf8 > c->unk0x18) {
		g_unk0x05de1e80 = a;
		g_unk0x00974cf8 = c->unk0x18;
	}
	return 2;
}

// FUNCTION: ISLAND2 0x0081e712
int FUN_0081e712(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0081e2a0* pThis = (struct sUnk0081e2a0*) b;
	struct Vector3 diff;
	float heading;
	float dist;

	diff.x = g_unk0x009ccb00->unk0x0c.x - a->unk0x0c.x;
	diff.y = g_unk0x009ccb00->unk0x0c.y - a->unk0x0c.y;
	diff.z = g_unk0x009ccb00->unk0x0c.z - a->unk0x0c.z;
	heading = (float) atan2(diff.x, diff.z);
	if (heading < -PI)
		heading += 2 * PI;
	else if (heading > PI)
		heading -= 2 * PI;
	a->unk0x50 = heading;
	FUN_004220a1(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f);
	if (g_unk0x00975e80 & 0x40 && g_unk0x05de1e80 == a) {
		FUN_004114b7(94, 32);
		diff.x = a->unk0x0c.x - g_unk0x009ccb00->unk0x0c.x;
		diff.y = a->unk0x0c.y - g_unk0x009ccb00->unk0x0c.y;
		diff.z = a->unk0x0c.z - g_unk0x009ccb00->unk0x0c.z;
		heading = (float) atan2(diff.x, diff.z);
		if (heading < -PI)
			heading += 2 * PI;
		else if (heading > PI)
			heading -= 2 * PI;
		g_unk0x009ccb00->unk0x50 = heading;
		FUN_004220a1(&g_unk0x009ccb00->unk0x0c, 0.0f, g_unk0x009ccb00->unk0x50, 0.0f);
		FUN_0086e6a0(g_unk0x009ccb00);
		diff.y = 0.0f;
		dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
		if (dist < 1.28f) {
			dist = 1.28f - dist;
			if (!pThis->unk0x24) {
				COPY_POSITION(pThis->unk0x28, a);
			}
			pThis->unk0x24 = 1;
			COPY_ROW(diff, a->unk0x0c, 2);
			diff.x *= dist;
			diff.y *= dist;
			diff.z *= dist;
			a->unk0x0c.x -= diff.x;
			a->unk0x0c.y -= diff.y;
			a->unk0x0c.z -= diff.z;
		}
		FUN_004450c0(1);
		strcpy(g_unk0x05d3fde0.unk0x208.unk0x04, g_unk0x0094c378[pThis->unk0x14].unk0x08);
		strcpy(g_unk0x05d3fde0.unk0x2d8.unk0x04, g_unk0x0094c378[pThis->unk0x14].unk0x0c);
		FUN_004232a3(a->unk0x08, g_unk0x0094c378[pThis->unk0x14].unk0x12, 0.0f);
		FUN_004232a3(g_unk0x009ccb00->unk0x08, g_unk0x0094c378[pThis->unk0x14].unk0x20, 0.0f);
		pThis->unk0x34 = 1;
		switch (g_unk0x0094c378[pThis->unk0x14].unk0x14) {
		case 1:
			FUN_004299c0(pThis->unk0x1c, 2, 1, 1);
			FUN_004299c0(pThis->unk0x20, 2, 1, 1);
			FUN_004225e5(&pThis->unk0x38, &a->unk0x0c, FUN_00423858(a->unk0x08, 14));
			FUN_004225e5(&pThis->unk0x78, &a->unk0x0c, FUN_00423858(a->unk0x08, 16));
			FUN_004299a0(pThis->unk0x1c, &pThis->unk0x38);
			FUN_004299a0(pThis->unk0x20, &pThis->unk0x78);
			break;
		case 3:
			pThis->unk0x34 = 2;
			break;
		case 4:
			pThis->unk0x34 = 3;
			break;
		case 5:
			pThis->unk0x34 = 4;
			break;
		case 2:
			pThis->unk0x36 = 0;
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 120, 0.0f);
			break;
		}
		FUN_00429ff0(g_unk0x05d51728[g_unk0x0094c378[pThis->unk0x14].unk0x1c], &g_unk0x009ccb00->unk0x0c.x);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0081ebb5
int FUN_0081ebb5(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0081e2a0* pThis = (struct sUnk0081e2a0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0081ebf1
int FUN_0081ebf1(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0081e2a0* pThis = (struct sUnk0081e2a0*) a;

	*b = &pThis->unk0x24;
	return SAVED_TO(0xb8, 0x24);
}

// FUNCTION: ISLAND2 0x0081ec16
int FUN_0081ec16(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0081e2a0* pThis = (struct sUnk0081e2a0*) a;

	memcpy(&pThis->unk0x24, b, SAVED_TO(0xb8, 0x24));
	return 1;
}

// FUNCTION: ISLAND2 0x0081ec52
struct sUnk0041abfe* FUN_0081ec52(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0081ec52* pData = (struct sUnk0081ec52*) b;
	struct sUnk0081e2a0* pThis;
	struct Vector3 vHit;
	struct Vector3 offset;
	struct Vector3 dir;

	if (!c) {
		pThis = (struct sUnk0081e2a0*) FUN_0041c028(sizeof(struct sUnk0081e2a0), 1, FILE_NAME, 448);
		pThis->unk0x00.unk0x04 = &g_unk0x0094ca48;
		pThis->unk0x1c = FUN_00429900("paul01", &pThis->unk0x38, 0.0f, 0.0f, 0.0f, PI / 2, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x20 = FUN_00429900("paul01", &pThis->unk0x78, 0.0f, 0.0f, 0.0f, PI / 2, 0.0f, 0.0f, 1, 1, 1);
		FUN_004299f0(pThis->unk0x1c, &g_unk0x00975e44[1]);
		FUN_004299f0(pThis->unk0x20, &g_unk0x00975e44[1]);
	}
	else
		pThis = (struct sUnk0081e2a0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x24 = 0;
	FUN_004232a3(a->unk0x08, g_unk0x0094c378[pThis->unk0x14].unk0x10, 0.0f);
	dir.x = dir.z = 0.0f;
	dir.y = -80.0f;
	if (FUN_00428210(a, &a->unk0x0c.position, &dir, &offset, &vHit, 3, 1.0f, 0.0f)) {
		COPY_VECTOR(a->unk0x0c, vHit);
	}
	pThis->unk0x18 = FUN_004335f0("TWINKLE01.par", &a->unk0x0c, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0081ee24
int FUN_0081ee24(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0081e2a0* pThis = (struct sUnk0081e2a0*) b;

	FUN_0041c050(b);
	return 1;
}
