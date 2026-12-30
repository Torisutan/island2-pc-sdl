#include <math.h>
#include <string.h>

#include "Common/Z10RGB/c_hdrs/cedric.h"
#include "Common/Z10RGB/c_hdrs/GameLoop.h"
#include "Common/Z10RGB/c_hdrs/Init.h"
#include "Common/Z10RGB/c_hdrs/rgbgame.h"
#include "Common/Z10RGB/c_hdrs/unk005354d0.h"
#include "Common/Z10RGB/c_hdrs/unk00535600.h"
#include "FileLayout.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk0087ea40.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z10RGB\\c_src\\cedric.c"

float g_unk0x008ce050[9][9] = {
	{12.32f, 1.6f, 1.84f, 2.4f, 2.4f, 2.4f, 2.4f, 2.4f, 2.4f},
	{1.6f, 12.32f, 1.68f, 2.08f, 2.4f, 2.4f, 2.4f, 2.4f, 2.4f},
	{1.92f, 1.84f, 12.32f, 2.24f, 2.4f, 2.4f, 2.4f, 2.4f, 2.4f},
	{1.2f, 1.2f, 1.2f, 12.32f, 1.68f, 1.68f, 1.68f, 1.36f, 1.36f},
	{1.36f, 1.36f, 1.36f, 0.8f, 12.32f, 1.12f, 1.12f, 0.96f, 0.96f},
	{0.96f, 1.04f, 1.36f, 1.04f, 1.12f, 12.32f, 1.36f, 1.36f, 1.04f},
	{2.0f, 2.0f, 1.6f, 1.2f, 1.12f, 1.36f, 12.32f, 0.96f, 1.36f},
	{1.84f, 1.6f, 1.2f, 0.96f, 1.52f, 1.68f, 1.52f, 12.32f, 1.12f},
	{1.52f, 1.12f, 1.36f, 0.96f, 1.52f, 1.52f, 1.68f, 1.12f, 12.32f},
};
struct Vector3 g_unk0x008ce198 = {0.0f, 5.0f, 2.0f};
struct sUnk0041af55 g_unk0x008ce1a8 = {FUN_00557d36, FUN_0055893c, FUN_00558d08, FUN_00558956, FUN_005589b7, FUN_00558992};
float g_unk0x008ce1c0 = 4.5f;
int g_unk0x05d4d0e8;
int g_unk0x05d4d0ec;
int g_unk0x05d4d0f0;
struct Matrix4 g_unk0x05d4d0f8;

// FUNCTION: ISLAND2 0x00557af0
void FUN_00557af0(struct sUnk00557d36* a, struct sUnk00401b8e* b)
{
	int emitter;

	a->unk0x10c = FUN_00429900("problow.par", &b->unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 1, 1);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[104].unk0x0c, 0.0f, 0.0f, 4.0f, -PI / 2, 0.0f, 0.0f, 254, 1, 1);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[105].unk0x0c, 0.0f, 0.0f, 4.0f, -PI / 2, 0.0f, 0.0f, 254, 2, 2);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[106].unk0x0c, 0.0f, 0.0f, 4.0f, -PI / 2, 0.0f, 0.0f, 254, 4, 4);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[107].unk0x0c, 0.0f, 0.0f, 4.0f, -PI / 2, 0.0f, 0.0f, 254, 8, 8);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[108].unk0x0c, 0.0f, 0.0f, 4.0f, -PI / 2, 0.0f, 0.0f, 254, 16, 16);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[109].unk0x0c, 0.0f, 0.0f, 4.0f, -PI / 2, 0.0f, 0.0f, 254, 32, 32);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[110].unk0x0c, 0.0f, 0.0f, 4.0f, -PI / 2, 0.0f, 0.0f, 254, 64, 64);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[111].unk0x0c, 0.0f, 0.0f, 4.0f, -PI / 2, 0.0f, 0.0f, 254, 128, 128);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[112].unk0x0c, 0.0f, 0.0f, 4.0f, -PI / 2, 0.0f, 0.0f, 254, 256, 256);
}

// FUNCTION: ISLAND2 0x00557d36
int FUN_00557d36(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00557d36* pThis = (struct sUnk00557d36*) b;
	struct Vector3 pos;
	int i;
	struct Vector3 place;
	struct Vector3 offset;
	float angle;
	struct Matrix4* bone;
	float speed;

	g_unk0x05d4c900 = pThis->unk0x18[pThis->unk0xfc].unk0x00;
	pThis->unk0xf4 += PER_FRAME(1.0f);
	FUN_0042336a(a->unk0x08, pThis->unk0x108);
	bone = FUN_00423822(a->unk0x08);
	FUN_004225e5(&g_unk0x05d4d0f8, &a->unk0x0c, &bone[16]);
	FUN_004299a0(pThis->unk0x10c, &g_unk0x05d4d0f8);
	switch (pThis->unk0xf0) {
	case 0:
		if (!pThis->unk0x100) {
			FUN_004232a3(a->unk0x08, 218, 0.0f);
			i = (int) FUN_004209ae(10.0f);
			if (i >= 5)
				FUN_00429ff0(g_unk0x05d4c924, &a->unk0x0c.x);
			else
				FUN_00429ff0(g_unk0x05d4c920, &a->unk0x0c.x);
			pThis->unk0x11c = g_unk0x008ce1c0 * 8.0f;
			if (FUN_00411495(251) == 4)
				g_unk0x05d4c8d0 = *&g_unk0x05d4c904->unk0x0c.position;
			else
				g_unk0x05d4c8d0 = *&g_unk0x00975e44[146].unk0x0c.position;
			g_unk0x05d4c8d0.x += FUN_004209ae(pThis->unk0x11c) - pThis->unk0x11c * 0.5f;
			g_unk0x05d4c8d0.z += FUN_004209ae(pThis->unk0x11c) - pThis->unk0x11c * 0.5f;
			pThis->unk0xf4 = 0.0f;
			pThis->unk0xf8 = 100.0f;
			pThis->unk0x100 = 1;
		}
		if (!(g_unk0x05d4c900->unk0x60 & 2)) {
			if (g_unk0x008c7d1c >= 1) {
				pThis->unk0x120++;
				switch (pThis->unk0x120) {
				case 1:
					FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB09", &g_unk0x05d4c860);
					FUN_0041dd01(g_unk0x05d4c860, -1);
					break;
				case 2:
					FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB10", &g_unk0x05d4c860);
					FUN_0041dd01(g_unk0x05d4c860, -1);
					break;
				case 3:
					FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB11", &g_unk0x05d4c860);
					FUN_0041dd01(g_unk0x05d4c860, -1);
					break;
				case 4:
					FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB12", &g_unk0x05d4c860);
					FUN_0041dd01(g_unk0x05d4c860, -1);
					break;
				case 5:
					FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB13", &g_unk0x05d4c860);
					FUN_0041dd01(g_unk0x05d4c860, -1);
					break;
				case 6:
					FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB14", &g_unk0x05d4c860);
					FUN_0041dd01(g_unk0x05d4c860, -1);
					break;
				default:
					pThis->unk0x120 = 10;
					break;
				}
			}
			g_unk0x008c7d28 += 300;
			pThis->unk0xf0 = 1;
			pThis->unk0x100 = 0;
		}
		angle = FUN_0087ea40(g_unk0x05d4c900, &g_unk0x05d4c8d0, &offset);
		if (angle > 0.001f)
			angle = 0.001f;
		else if (angle < -0.001f)
			angle = -0.001f;
		g_unk0x05d4c900->unk0x50 -= PER_FRAME(angle);
		if (g_unk0x05d4c900->unk0x50 < -PI)
			g_unk0x05d4c900->unk0x50 += 2 * PI;
		else if (g_unk0x05d4c900->unk0x50 > PI)
			g_unk0x05d4c900->unk0x50 -= 2 * PI;
		FUN_004221e4(&g_unk0x05d4c900->unk0x0c, g_unk0x05d4c900->unk0x4c, g_unk0x05d4c900->unk0x50, g_unk0x05d4c900->unk0x54, g_unk0x05d4c900->unk0x0c.x, g_unk0x05d4c900->unk0x0c.y, g_unk0x05d4c900->unk0x0c.z);
		a->unk0x0c = g_unk0x05d4c900->unk0x0c;
		FUN_00422772(&a->unk0x0c.position, &g_unk0x05d4c900->unk0x0c, &g_unk0x008ce198);
		COPY_POSITION(pThis->unk0x18[pThis->unk0xfc].unk0x04, a);
		*(struct Vector3*) &a->unk0x4c = *(struct Vector3*) &g_unk0x05d4c900->unk0x4c;
		if ((float) fabs(angle) < 0.001f) {
			pThis->unk0xf0 = 1;
			pThis->unk0x100 = 0;
			g_unk0x05d4c90c = 0;
			FUN_00429ff0(g_unk0x05d4c95c, &pThis->unk0x18[pThis->unk0xfc].unk0x04.x);
		}
		break;
	case 1:
		if (!pThis->unk0x100) {
			FUN_004232a3(a->unk0x08, 217, 0.0f);
			pThis->unk0x108 = 1.0f;
			pThis->unk0xf4 = 0.0f;
			pThis->unk0xf8 = g_unk0x05d4d0e8;
			pThis->unk0x100 = 1;
			g_unk0x05d4c90c = 0;
		}
		if (!(g_unk0x05d4c900->unk0x60 & 2))
			pThis->unk0xf8 = 0.0f;
		if (pThis->unk0xf4 > pThis->unk0xf8) {
			if (g_unk0x008c7d1c > 1) {
				do {
					pThis->unk0xfe = (short) FUN_004209ae(9.0f) % 9;
				} while (pThis->unk0xfe == pThis->unk0xfc || !(pThis->unk0x18[pThis->unk0xfe].unk0x00->unk0x60 & 2));
			}
			else if (g_unk0x008c7d1c == 1) {
				for (pThis->unk0xfe = 0; pThis->unk0xfe < 9; pThis->unk0xfe++) {
					if (pThis->unk0x18[pThis->unk0xfe].unk0x00->unk0x60 & 2)
						break;
				}
			}
			else {
				g_unk0x05d4c908 = 4;
				FUN_004114b7(252, 0);
				FUN_00420610(0, 0, 0);
			}
			if (pThis->unk0xfe != pThis->unk0xfc) {
				float time2;
				float time1;
				struct Vector3 delta;

				COPY_POSITION(pos, a);
				place = pThis->unk0x18[pThis->unk0xfe].unk0x04;
				speed = g_unk0x008ce050[pThis->unk0xfc][pThis->unk0xfe];
				speed /= 2.0f;
				pThis->unk0x104 = 1.0f;
				delta.x = place.x - pos.x;
				delta.y = place.y - pos.y;
				delta.z = place.z - pos.z;
				pThis->unk0x110.y = speed;
				while (!FUN_00537b59(-(g_unk0x008c7d20 * 64.0f), pThis->unk0x110.y * 64.0f, -(delta.y * 64.0f), &time2, &time1))
					pThis->unk0x110.y += 0.4f;
				pThis->unk0xf8 = (time1 > time2 ? time1 : time2);
				pThis->unk0x110.x = DIVIDED(delta.x, pThis->unk0xf8);
				pThis->unk0x110.z = DIVIDED(delta.z, pThis->unk0xf8);
			}
			else {
				pThis->unk0x110.x = 0.0f;
				pThis->unk0x110.y = 1.6f;
				pThis->unk0x110.z = 0.0f;
				pThis->unk0x104 = 1.0f;
				pThis->unk0xf8 = 30.0f;
			}
			if (pThis->unk0xf8 > 20.0f) {
				if (pThis->unk0x110.z >= 0.0f) {
					FUN_004232a3(a->unk0x08, 179, 0.0f);
					pThis->unk0x108 = g_unk0x05d4d0ec / pThis->unk0xf8;
				}
				else {
					FUN_004232a3(a->unk0x08, 186, 0.0f);
					pThis->unk0x108 = g_unk0x05d4d0f0 / pThis->unk0xf8;
				}
			}
			else {
				FUN_004232a3(a->unk0x08, 218, 0.0f);
				pThis->unk0x108 = 1.0f;
			}
			if (g_unk0x05d4c900->unk0x60 & 2)
				g_unk0x05d4c90c = 1;
			pThis->unk0xf4 = 0.0f;
			pThis->unk0xf0 = 3;
			pThis->unk0x100 = 0;
		}
		break;
	case 3:
		if (pThis->unk0xf4 >= pThis->unk0xf8) {
			pThis->unk0xf4 = 0.0f;
			pThis->unk0xf8 = 10.0f;
			pThis->unk0xfc = pThis->unk0xfe;
			pThis->unk0xf0 = 0;
			pThis->unk0x100 = 0;
			a->unk0x0c.x = pThis->unk0x18[pThis->unk0xfe].unk0x04.x;
			a->unk0x0c.y = pThis->unk0x18[pThis->unk0xfe].unk0x04.y;
			a->unk0x0c.z = pThis->unk0x18[pThis->unk0xfe].unk0x04.z;
			FUN_0042a0b0(g_unk0x05d4c9c0);
			FUN_0042a0b0(g_unk0x05d4c9bc);
		}
		else {
			a->unk0x0c.x += PER_FRAME(pThis->unk0x110.x);
			a->unk0x0c.y = pThis->unk0x18[pThis->unk0xfc].unk0x04.y + (SCALED(pThis->unk0x110.y, pThis->unk0x104) - SCALED(pThis->unk0xf4, g_unk0x008c7d20)) * pThis->unk0xf4;
			a->unk0x0c.z += PER_FRAME(pThis->unk0x110.z);
			i = (int) FUN_004209ae(100.0f);
			if (i >= 50)
				FUN_00429ff0(g_unk0x05d4c9c0, &a->unk0x0c.x);
			else
				FUN_00429ff0(g_unk0x05d4c9bc, &a->unk0x0c.x);
		}
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0055893c
int FUN_0055893c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00557d36* pThis = (struct sUnk00557d36*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00558956
int FUN_00558956(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00557d36* pThis = (struct sUnk00557d36*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved00557d36[] = {
	FILE_POINTER(0x18, struct sUnk00557d36, unk0x18[0].unk0x00),
	FILE_POINTER(0x30, struct sUnk00557d36, unk0x18[1].unk0x00),
	FILE_POINTER(0x48, struct sUnk00557d36, unk0x18[2].unk0x00),
	FILE_POINTER(0x60, struct sUnk00557d36, unk0x18[3].unk0x00),
	FILE_POINTER(0x78, struct sUnk00557d36, unk0x18[4].unk0x00),
	FILE_POINTER(0x90, struct sUnk00557d36, unk0x18[5].unk0x00),
	FILE_POINTER(0xa8, struct sUnk00557d36, unk0x18[6].unk0x00),
	FILE_POINTER(0xc0, struct sUnk00557d36, unk0x18[7].unk0x00),
	FILE_POINTER(0xd8, struct sUnk00557d36, unk0x18[8].unk0x00),
	FILE_PART(0xf0, struct sUnk00557d36, unk0xf0)
};

// FUNCTION: ISLAND2 0x00558992
int FUN_00558992(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00557d36* pThis = (struct sUnk00557d36*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x124, saved00557d36, PART_COUNT(saved00557d36));
}

// FUNCTION: ISLAND2 0x005589b7
int FUN_005589b7(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00557d36* pThis = (struct sUnk00557d36*) a;

	LoadLayout(pThis, b, 0x124, saved00557d36, PART_COUNT(saved00557d36));
	return 1;
}

// FUNCTION: ISLAND2 0x005589f3
struct sUnk0041abfe* FUN_005589f3(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00557d36* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk00557d36*) FUN_0041c028(sizeof(struct sUnk00557d36), 1, FILE_NAME, 618);
		pThis->unk0x00.unk0x04 = &g_unk0x008ce1a8;
		FUN_00557af0(pThis, a);
	}
	else {
		pThis = (struct sUnk00557d36*) c;
		FUN_00433900();
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18[0].unk0x00 = &g_unk0x00975e44[104];
	pThis->unk0x18[1].unk0x00 = &g_unk0x00975e44[105];
	pThis->unk0x18[2].unk0x00 = &g_unk0x00975e44[106];
	pThis->unk0x18[3].unk0x00 = &g_unk0x00975e44[107];
	pThis->unk0x18[4].unk0x00 = &g_unk0x00975e44[108];
	pThis->unk0x18[5].unk0x00 = &g_unk0x00975e44[109];
	pThis->unk0x18[6].unk0x00 = &g_unk0x00975e44[110];
	pThis->unk0x18[7].unk0x00 = &g_unk0x00975e44[111];
	pThis->unk0x18[8].unk0x00 = &g_unk0x00975e44[112];
	pThis->unk0x18[0].unk0x14 = 1;
	pThis->unk0x18[1].unk0x14 = 2;
	pThis->unk0x18[2].unk0x14 = 4;
	pThis->unk0x18[3].unk0x14 = 8;
	pThis->unk0x18[4].unk0x14 = 16;
	pThis->unk0x18[5].unk0x14 = 32;
	pThis->unk0x18[6].unk0x14 = 64;
	pThis->unk0x18[7].unk0x14 = 128;
	pThis->unk0x18[8].unk0x14 = 256;
	for (i = 0; i < 9; i++)
		pThis->unk0x18[i].unk0x00->unk0x50 = -pThis->unk0x18[i].unk0x00->unk0x50;
	pThis->unk0xf4 = 30.0f;
	pThis->unk0xfc = 5;
	pThis->unk0xfe = 1;
	pThis->unk0xf0 = 0;
	pThis->unk0x100 = 0;
	pThis->unk0x108 = 1.0f;
	pThis->unk0x120 = 0;
	FUN_004232a3(a->unk0x08, 217, 0.0f);
	g_unk0x05d4d0e8 = (int) FUN_00423353(a->unk0x08);
	FUN_004232a3(a->unk0x08, 179, 0.0f);
	g_unk0x05d4d0ec = (int) FUN_00423353(a->unk0x08);
	FUN_004232a3(a->unk0x08, 186, 0.0f);
	g_unk0x05d4d0f0 = (int) FUN_00423353(a->unk0x08);
	for (i = 0; i < 9; i++)
		FUN_00422772(&pThis->unk0x18[i].unk0x04, &pThis->unk0x18[i].unk0x00->unk0x0c, &g_unk0x008ce198);
	a->unk0x60 |= 0x100;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00558d08
int FUN_00558d08(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00557d36* pThis = (struct sUnk00557d36*) b;

	FUN_0041c050(b);
	return 1;
}
