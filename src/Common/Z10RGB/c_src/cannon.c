#include <math.h>
#include <string.h>

#include "Common/Z10RGB/c_hdrs/cannon.h"
#include "Common/Z10RGB/c_hdrs/rgbgame.h"
#include "Common/Z10RGB/c_hdrs/unk005354d0.h"
#include "FileLayout.h"
#include "Manager.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0087ea40.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z10RGB\\c_src\\cannon.c"

struct sUnk0041af55 g_unk0x008ce298 = {FUN_005591fa, FUN_0055965b, FUN_00559865, FUN_00559675, FUN_005596d6, FUN_005596b1};
struct sUnk005598e3 g_unk0x05d4d138[13];
int g_unk0x05d4d1e0;

// Unproven: the empty test. The registers show that one stood there that loads one value, but not what it asked for.
// FUNCTION: ISLAND2 0x00558d40
void FUN_00558d40(struct sUnk00401b8e* a)
{
	if (&g_unk0x00975e44[146] == a && g_unk0x008c7d24) {
		FUN_004114b7(251, 2);
		a = 0;
		FUN_00420610(0, 70, 70);
	}
	if (a->unk0x5c) {
	}
	if (g_unk0x05d4c904 == a) {
		FUN_004114b7(251, 2);
		FUN_00420610(0, 70, 70);
	}
}

// FUNCTION: ISLAND2 0x00558db0
void FUN_00558db0(struct sUnk005591fa* a)
{
	struct Matrix4 rot;
	struct Matrix4 mat;

	FUN_004221e4(&mat, 0.0f, 0.0f, 0.0f, 0.0f, 4.8f, 11.2f);
	FUN_004225e5(&rot, a->unk0x14, &mat);
	a->unk0x58 = *&rot.position;
}

// FUNCTION: ISLAND2 0x00558e27
void FUN_00558e27(struct sUnk00401b8e* a, struct sUnk005591fa* b, struct Vector3* c, struct Vector3* d, float e)
{
	float yaw;
	struct Vector3 diff;

	yaw = FUN_0087ea40(a, c, &diff);
	a->unk0x50 -= yaw;
	if (a->unk0x50 < -PI)
		a->unk0x50 += 2 * PI;
	else if (a->unk0x50 > PI)
		a->unk0x50 -= 2 * PI;
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	COPY_ROW(*d, a->unk0x0c, 2);
	d->y = 1.0f;
	d->x *= e;
	d->y *= e;
	d->z *= e;
}

// FUNCTION: ISLAND2 0x00558f4f
void FUN_00558f4f(struct sUnk00401b8e* a, struct sUnk005591fa* b, struct Vector3* c, struct Vector3* d, float e)
{
	float height;
	float yaw;
	struct Vector3 z;
	struct Matrix4 mat;

	height = FUN_0087ea40(a, c, &z);
	yaw = a->unk0x50;
	yaw -= height;
	if (yaw < -PI)
		yaw += 2 * PI;
	else if (yaw > PI)
		yaw -= 2 * PI;
	FUN_004221e4(&mat, a->unk0x4c, yaw, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	d->x = mat.m[2][0];
	d->y = mat.m[2][1];
	d->z = mat.m[2][2];
	d->y = 1.0f;
	d->x *= e;
	d->y *= e;
	d->z *= e;
}

// FUNCTION: ISLAND2 0x00559059
int FUN_00559059(struct sUnk00401b8e* a, struct sUnk005591fa* b, float* c, float* d)
{
	float part;
	struct Vector3 offset;
	struct Vector3 dest;

	switch (g_unk0x05d4c908) {
	case 1:
		offset.x = g_unk0x05d4c8f0.x - g_unk0x00975e44[146].unk0x0c.x;
		offset.y = g_unk0x05d4c8f0.y - g_unk0x00975e44[146].unk0x0c.y;
		offset.z = g_unk0x05d4c8f0.z - g_unk0x00975e44[146].unk0x0c.z;
		part = FUN_004209ae(1.0f);
		offset.x *= part;
		offset.y *= part;
		offset.z *= part;
		dest.x = offset.x + g_unk0x05d4c8e0.x;
		dest.y = offset.y + g_unk0x05d4c8e0.y;
		dest.z = offset.z + g_unk0x05d4c8e0.z;
		FUN_00558e27(a, b, &dest, &b->unk0x64, g_unk0x008c7d18);
		FUN_00558db0(b);
		return FUN_00537971(&b->unk0x58, &dest, b->unk0x64.y, c, d);
	case 3:
		if (g_unk0x05d4c90c && a == g_unk0x05d4c900) {
			g_unk0x05d4c90c = 0;
			FUN_00558f4f(a, b, &g_unk0x05d4c8d0, &b->unk0x64, g_unk0x008c7d18);
			FUN_00558db0(b);
			return FUN_00537971(&b->unk0x58, &g_unk0x05d4c8d0, b->unk0x64.y, c, d);
		}
		break;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x005591fa
int FUN_005591fa(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk005591fa* pThis = (struct sUnk005591fa*) b;
	float low;
	float tan2;
	struct Vector3 move;
	float angle;

	pThis->unk0x18++;
	g_unk0x05d4c8e0 = *&g_unk0x00975e44[146].unk0x0c.position;
	switch (pThis->unk0x20) {
	case 0:
		if (pThis->unk0x18 > pThis->unk0x1c) {
			pThis->unk0x20 = 1;
			pThis->unk0x50->unk0x04 = 1;
			pThis->unk0x18 = 0;
			pThis->unk0x1c = 20;
			pThis->unk0x1c = 0;
		}
		break;
	case 1:
		if (pThis->unk0x18 > pThis->unk0x1c && FUN_00559059(a, pThis, &low, &tan2)) {
			pThis->unk0x54 = FUN_00537327();
			if (pThis->unk0x54) {
				FUN_004299e0(pThis->unk0x74);
				FUN_004299e0(pThis->unk0x70);
				FUN_004299c0(pThis->unk0x74, 2, 1, 1);
				FUN_004299c0(pThis->unk0x70, 2, 1, 1);
				pThis->unk0x34 = pThis->unk0x40;
				pThis->unk0x54->unk0x00->unk0x0c.x = pThis->unk0x58.x;
				pThis->unk0x54->unk0x00->unk0x0c.y = pThis->unk0x58.y;
				pThis->unk0x54->unk0x00->unk0x0c.z = pThis->unk0x58.z;
				pThis->unk0x54->unk0x08 = pThis->unk0x64;
				if (g_unk0x05d4c908 == 1) {
					if (!(int) FUN_004209ae(2.0f))
						angle = atan2(tan2, 1.0);
					else
						angle = atan2(low, 1.0);
				}
				else
					angle = atan2(low, 1.0);
				FUN_00537aed(pThis->unk0x54, a, angle, g_unk0x008c7d18);
				pThis->unk0x20 = 2;
				pThis->unk0x50->unk0x04 = 2;
				pThis->unk0x18 = 0;
			}
		}
		break;
	case 2:
		move = pThis->unk0x34;
		FUN_004227e6(&move, &a->unk0x0c, &pThis->unk0x34);
		pThis->unk0x14->x += move.x;
		pThis->unk0x14->y += move.y;
		pThis->unk0x14->z += move.z;
		if (a->unk0x0c.y <= pThis->unk0x4c) {
			a->unk0x0c.y = pThis->unk0x4c;
			pThis->unk0x34.y *= -0.4f;
			pThis->unk0x34.z *= 0.5f;
			if ((float) fabs(pThis->unk0x34.y) < 0.6f) {
				pThis->unk0x34.y = 0.0f;
				pThis->unk0x34.z = 0.0f;
				FUN_004299a0(pThis->unk0x70, pThis->unk0x14);
				FUN_004299c0(pThis->unk0x70, 1, 1, 1);
				FUN_004299c0(pThis->unk0x74, 1, 1, 1);
				pThis->unk0x20 = 4;
				pThis->unk0x50->unk0x04 = 4;
			}
		}
		else
			pThis->unk0x34.y -= 0.5f;
		break;
	case 4:
		if (pThis->unk0x54->unk0x44)
			FUN_00558d40(pThis->unk0x54->unk0x44);
		if (!pThis->unk0x54->unk0x04) {
			pThis->unk0x20 = 3;
			pThis->unk0x50->unk0x04 = 3;
		}
		break;
	case 3:
		pThis->unk0x18 = 0;
		pThis->unk0x1c = 50;
		pThis->unk0x20 = 0;
		pThis->unk0x50->unk0x04 = 0;
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0055965b
int FUN_0055965b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005591fa* pThis = (struct sUnk005591fa*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00559675
int FUN_00559675(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk005591fa* pThis = (struct sUnk005591fa*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved005591fa[] = {
	FILE_PART(0x18, struct sUnk005591fa, unk0x18),
	FILE_POINTER(0x50, struct sUnk005591fa, unk0x50),
	FILE_POINTER(0x54, struct sUnk005591fa, unk0x54)
};

// FUNCTION: ISLAND2 0x005596b1
int FUN_005596b1(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005591fa* pThis = (struct sUnk005591fa*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x78, saved005591fa, PART_COUNT(saved005591fa));
}

// FUNCTION: ISLAND2 0x005596d6
int FUN_005596d6(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005591fa* pThis = (struct sUnk005591fa*) a;

	LoadLayout(pThis, b, 0x78, saved005591fa, PART_COUNT(saved005591fa));
	return 1;
}

// FUNCTION: ISLAND2 0x0055970f
struct sUnk0041abfe* FUN_0055970f(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0055970f* pData = (struct sUnk0055970f*) b;
	struct sUnk005591fa* pThis;

	if (!c) {
		pThis = (struct sUnk005591fa*) FUN_0041c028(sizeof(struct sUnk005591fa), 1, FILE_NAME, 489);
		pThis->unk0x00.unk0x04 = &g_unk0x008ce298;
		pThis->unk0x74 = FUN_00429900("cannon02.par", &a->unk0x0c, 0.0f, 5.2f, 3.8f, -0.33f, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x70 = FUN_00429900("cannon01.par", &a->unk0x0c, 0.0f, 5.2f, 3.8f, -0.33f, 0.0f, 0.0f, 1, 1, 1);
	}
	else
		pThis = (struct sUnk005591fa*) c;
	g_unk0x05d4d1e0 = 0;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = pData->unk0x04;
	pThis->unk0x1c = pData->unk0x00;
	pThis->unk0x20 = 0;
	pThis->unk0x14 = &a->unk0x0c;
	pThis->unk0x4c = a->unk0x0c.y;
	pThis->unk0x40 = pData->unk0x08;
	pThis->unk0x50 = FUN_005598e3(a);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00559865
int FUN_00559865(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005591fa* pThis = (struct sUnk005591fa*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00559895
int FUN_00559895(struct sUnk00401b8e* a)
{
	int i;

	for (i = 0; i < 13; i++) {
		if (a == g_unk0x05d4d138[i].unk0x00)
			return !g_unk0x05d4d138[i].unk0x04;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x005598e3
struct sUnk005598e3* FUN_005598e3(struct sUnk00401b8e* a)
{
	int count;

	count = 13;
	g_unk0x05d4d138[g_unk0x05d4d1e0].unk0x00 = a;
	g_unk0x05d4d138[g_unk0x05d4d1e0].unk0x04 = 0;
	return &g_unk0x05d4d138[g_unk0x05d4d1e0++];
}
