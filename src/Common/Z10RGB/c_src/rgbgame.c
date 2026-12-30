#include <math.h>
#include <stdio.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z10RGB/c_hdrs/GameLoop.h"
#include "Common/Z10RGB/c_hdrs/Init.h"
#include "Common/Z10RGB/c_hdrs/rgbgame.h"
#include "Common/Z10RGB/c_hdrs/unk005354d0.h"
#include "Common/Z10RGB/c_hdrs/unk00535600.h"
#include "Common/Z10RGB/c_hdrs/unk00538370.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00404d20.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00444330.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z10RGB\\c_src\\rgbgame.c"

float g_unk0x008c7ed0 = -1.0f;
struct sUnk0041af55 g_unk0x008c7ed8 = {FUN_00536450, FUN_0053687f, FUN_005369cd, FUN_00536899, FUN_00536904, FUN_005368df};
struct sUnk00428ab0 g_unk0x008c7fe0 = {0, 0, 0, 0, 2, 0.01f, 0.0f};
struct Vector3 g_unk0x008c8000 = {0.0f, -2400.0f, 0.0f};
struct sUnk00428ab0 g_unk0x008c8010 = {0, 0, 0, 0, 2, 0.01f, 0.0f};
int g_unk0x008c802c = 1;
int g_unk0x008c8030 = 0;
int g_unk0x008c8034 = 2;
int g_unk0x008c8038 = 3;
int g_unk0x008c803c = 4;
float g_unk0x008c8040 = 0.1f;
float g_unk0x008c8044 = 0.1f;
int g_unk0x05d4c9e8;
int g_unk0x05d4c9ec;
struct sUnk00537327 g_unk0x05d4c9f8[10];
short g_unk0x05d4d088;
short g_unk0x05d4d08a;
struct Vector3 g_unk0x05d4d0d8;

// FUNCTION: ISLAND2 0x00536450
int FUN_00536450(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00536450* pThis = (struct sUnk00536450*) b;
	int random;

	g_unk0x05d4c918 += PER_FRAME(1.0f);
	g_unk0x05d4c910 = (int) g_unk0x05d4c918;
	random = (int) FUN_004209ae(200.0f);
	if (random >= 199)
		FUN_0042a1a0(g_unk0x05d4c9ac);
	else if (random <= 1)
		FUN_0042a1a0(g_unk0x05d4c9a8);
	FUN_0042a1a0(g_unk0x05d4c958);
	switch (g_unk0x05d4c908) {
	case 1:
		g_unk0x05d4c9ec = 0;
		g_unk0x05d4c9e8 = 0;
		if (!g_unk0x008c7d24) {
			if (g_unk0x008c7ed0 < 0.0f)
				g_unk0x008c7ed0 = 3.0f;
			g_unk0x008c7ed0 -= PER_FRAME(PER_FRAME(0.03333f));
			if (g_unk0x008c7ed0 < 0.0f) {
				g_unk0x008c7d24 = 1;
				g_unk0x00975e44[146].unk0x60 |= 2;
			}
			else
				g_unk0x00975e44[146].unk0x60 = (g_unk0x05d4c910 & 2 ? g_unk0x00975e44[146].unk0x60 & ~2 : g_unk0x00975e44[146].unk0x60 | 2);
		}
		else
			g_unk0x00975e44[146].unk0x60 |= 2;
		g_unk0x008c7d28 = (1000 - (int) (g_unk0x05d4c918 - g_unk0x05d4c914) < 0 ? 0 : 1000 - (int) (g_unk0x05d4c918 - g_unk0x05d4c914));
		break;
	case 2:
		g_unk0x05d4c908 = 3;
		g_unk0x008c7d18 = 4.0f;
		g_unk0x05d4c90c = 0;
		g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
		g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x00 = -1;
		g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
		g_unk0x05d3fde0.unk0x3a8.unk0x78 = 12.0f;
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = g_unk0x008c7d1c;
		g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
		g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 6;
		if (!g_unk0x05d4c9e8) {
			FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB08", &g_unk0x05d4c860);
			FUN_0041dd01(g_unk0x05d4c860, -1);
			g_unk0x05d4c9e8 = 1;
		}
		break;
	case 3:
		if (!g_unk0x008c7d24) {
			if (g_unk0x008c7ed0 < 0.0f)
				g_unk0x008c7ed0 = 3.0f;
			g_unk0x008c7ed0 -= PER_FRAME(PER_FRAME(0.03333f));
			if (g_unk0x008c7ed0 < 0.0f) {
				g_unk0x008c7d24 = 1;
				g_unk0x00975e44[146].unk0x60 |= 2;
			}
			else
				g_unk0x00975e44[146].unk0x60 = (g_unk0x05d4c910 & 2 ? g_unk0x00975e44[146].unk0x60 & ~2 : g_unk0x00975e44[146].unk0x60 | 2);
		}
		else
			g_unk0x00975e44[146].unk0x60 |= 2;
		break;
	case 4:
		FUN_004114b7(250, 0);
		FUN_004114b7(83, 1);
		g_unk0x05d4c86c = 1;
		if (!pThis->unk0x15) {
			FUN_00536e7c();
			pThis->unk0x15 = 1;
		}
		break;
	case 5:
		FUN_004114b7(250, 0);
		FUN_004114b7(83, 1);
		g_unk0x05d4c86c = 2;
		break;
	}
	FUN_00536f1a();
	return 1;
}

// FUNCTION: ISLAND2 0x0053687f
int FUN_0053687f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00536450* pThis = (struct sUnk00536450*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00536899
int FUN_00536899(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00536450* pThis = (struct sUnk00536450*) b;

	FUN_0042b100(0.0f);
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x005368df
int FUN_005368df(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00536450* pThis = (struct sUnk00536450*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x00536904
int FUN_00536904(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00536450* pThis = (struct sUnk00536450*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x0053693d
struct sUnk0041abfe* FUN_0053693d(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00536450* pThis;

	if (!c) {
		pThis = (struct sUnk00536450*) FUN_0041c028(sizeof(struct sUnk00536450), 1, FILE_NAME, 371);
		pThis->unk0x00.unk0x04 = &g_unk0x008c7ed8;
	}
	else
		pThis = (struct sUnk00536450*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x15 = 0;
	FUN_004114b7(250, 1);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005369cd
int FUN_005369cd(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00536450* pThis = (struct sUnk00536450*) b;

	FUN_0041c050(b);
	FUN_005358ea();
	return 1;
}

// FUNCTION: ISLAND2 0x00536a02
void FUN_00536a02()
{
	FUN_0044472d(22, 20, 0);
	FUN_00421cc4(g_unk0x05d4c9f0, g_unk0x05d4c8fc, "HOLOA", 1, 0, 320, 200, 30);
}

// FUNCTION: ISLAND2 0x00536a46
void FUN_00536a46()
{
	char buffer[80];

	g_unk0x008c7d28 = (g_unk0x008c7d28 < 0 ? 0 : g_unk0x008c7d28);
	switch (g_unk0x05d4c908) {
	default:
		break;
	case 1:
	case 2:
	case 3:
		sprintf(buffer, "%i", g_unk0x008c7d28);
		strcpy(g_unk0x05d3fde0.unk0x4c.unk0x04, buffer);
		break;
	case 4:
		g_unk0x05d3fde0.unk0x0c.unk0x04[0] = 0;
		g_unk0x05d3fde0.unk0x30.unk0x04[0] = 0;
		FUN_00536b1f();
		break;
	case 5:
		g_unk0x05d3fde0.unk0x0c.unk0x04[0] = 0;
		g_unk0x05d3fde0.unk0x30.unk0x04[0] = 0;
		FUN_00536dcd();
		break;
	}
}

// FUNCTION: ISLAND2 0x00536b1f
void FUN_00536b1f()
{
	char buffer[12];

	FUN_0044472d(22, 20, 0);
	sprintf(buffer, "%5d", g_unk0x008c7d28);
	FUN_00421cc4(0, g_unk0x05d4c8fc, buffer, 1, 0, 320, 100, 30);
	if (!g_unk0x05d4c9ec)
		FUN_0041ddd0(0);
	if (g_unk0x008c7d28 > 7000) {
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d4c8fc, "SGGOLD", 1, 0, 320, 150, 30);
		FUN_00421cc4(g_unk0x05d4c9f0, g_unk0x05d4c8fc, "CASGRB01", 1, 0, 320, 200, 30);
		if (!g_unk0x05d4c9ec) {
			FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB01", &g_unk0x05d4c860);
			FUN_0041dd01(g_unk0x05d4c860, -1);
			g_unk0x05d4c9ec = 1;
		}
	}
	else if (g_unk0x008c7d28 > 4000) {
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d4c8fc, "SGSILVER", 1, 0, 320, 150, 30);
		FUN_00421cc4(g_unk0x05d4c9f0, g_unk0x05d4c8fc, "CASGRB02", 1, 0, 320, 200, 30);
		FUN_00421cc4(g_unk0x05d4c9f0, g_unk0x05d4c8fc, "CASGRB03", 1, 0, 320, 320, 30);
		if (!g_unk0x05d4c9ec) {
			FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB02", &g_unk0x05d4c860);
			FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB03", &g_unk0x05d4c85c);
			FUN_0041dd01(g_unk0x05d4c860, g_unk0x05d4c85c);
			g_unk0x05d4c9ec = 1;
		}
	}
	else {
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d4c8fc, "SGBRONZE", 1, 0, 320, 150, 30);
		FUN_00421cc4(g_unk0x05d4c9f0, g_unk0x05d4c8fc, "CASGRB04", 1, 0, 320, 200, 30);
		if (!g_unk0x05d4c9ec) {
			FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB04", &g_unk0x05d4c860);
			FUN_0041dd01(g_unk0x05d4c860, -1);
			g_unk0x05d4c9ec = 1;
		}
	}
}

// FUNCTION: ISLAND2 0x00536dcd
void FUN_00536dcd()
{
	FUN_0044472d(22, 20, 0);
	FUN_00421cc4(g_unk0x05d4c9f0, g_unk0x05d4c8fc, "CASGRB05", 1, 0, 320, 100, 30);
	if (!g_unk0x05d4c9ec)
		FUN_0041ddd0(0);
	if (!g_unk0x05d4c9ec) {
		FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB05", &g_unk0x05d4c860);
		FUN_0041dd01(g_unk0x05d4c860, -1);
		g_unk0x05d4c9ec = 1;
	}
	if (g_unk0x00975e80) {
		g_unk0x05d4c908 = 1;
		g_unk0x05d4c914 = g_unk0x05d4c918;
	}
}

// FUNCTION: ISLAND2 0x00536e7c
void FUN_00536e7c()
{
	int state;

	state = FUN_00411495(35);
	if (FUN_00411495(59) < g_unk0x008c7d28)
		FUN_004114b7(59, g_unk0x008c7d28);
	if (g_unk0x008c7d28 > 7000)
		FUN_004114b7(35, 3);
	else if (g_unk0x008c7d28 > 4000) {
		if (state < 2)
			FUN_004114b7(35, 2);
	}
	else if (state < 1)
		FUN_004114b7(35, 1);
}

// FUNCTION: ISLAND2 0x00536f1a
void FUN_00536f1a()
{
	FUN_0042336a(g_unk0x00975e44[5].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[6].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[7].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[8].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[9].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[10].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[11].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[12].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[13].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[14].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[15].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[16].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[17].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[18].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[19].unk0x08, FUN_004209ae(0.5f) + 0.75f);
	FUN_0042336a(g_unk0x00975e44[20].unk0x08, FUN_004209ae(0.5f) + 0.75f);
}

// FUNCTION: ISLAND2 0x005371e0
void FUN_005371e0()
{
	int i;

	g_unk0x05d4c9f8[9].unk0x00 = &g_unk0x00975e44[122];
	g_unk0x05d4c9f8[8].unk0x00 = &g_unk0x00975e44[121];
	g_unk0x05d4c9f8[7].unk0x00 = &g_unk0x00975e44[119];
	g_unk0x05d4c9f8[6].unk0x00 = &g_unk0x00975e44[118];
	g_unk0x05d4c9f8[5].unk0x00 = &g_unk0x00975e44[120];
	g_unk0x05d4c9f8[4].unk0x00 = &g_unk0x00975e44[113];
	g_unk0x05d4c9f8[3].unk0x00 = &g_unk0x00975e44[114];
	g_unk0x05d4c9f8[2].unk0x00 = &g_unk0x00975e44[117];
	g_unk0x05d4c9f8[1].unk0x00 = &g_unk0x00975e44[115];
	g_unk0x05d4c9f8[0].unk0x00 = &g_unk0x00975e44[116];
	for (i = 0; i < 10; i++) {
		g_unk0x05d4c9f8[i].unk0x4c = FUN_00429900("impact01.par", &g_unk0x05d4c9f8[i].unk0x00->unk0x0c, 0.0f, 0.8f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		FUN_004299f0(g_unk0x05d4c9f8[i].unk0x4c, &g_unk0x00975e44[4]);
	}
}

// FUNCTION: ISLAND2 0x00537327
struct sUnk00537327* FUN_00537327()
{
	struct sUnk00537327* pBall;
	unsigned short i;

	pBall = 0;
	g_unk0x05d4d088 = -1;
	for (i = 0; i < 10; i++) {
		if (!g_unk0x05d4c9f8[i].unk0x04) {
			g_unk0x05d4c9f8[i].unk0x04 = 1;
			pBall = &g_unk0x05d4c9f8[i];
			g_unk0x05d4d08a++;
			pBall->unk0x00->unk0x60 |= 2;
			break;
		}
	}
	return pBall;
}

// FUNCTION: ISLAND2 0x005373ea
void FUN_005373ea(struct sUnk00537327* a)
{
	a->unk0x00->unk0x0c.y = -8000.0f;
	a->unk0x44 = 0;
	a->unk0x04 = 0;
	g_unk0x05d4d08a--;
}

// FUNCTION: ISLAND2 0x00537421
void FUN_00537421(struct sUnk00537327* a)
{
	struct Vector3 pos;
	int rand;
	int found;
	struct Vector3 dir;
	struct Vector3 point;
	struct Vector3 vNormal;

	found = 0;
	g_unk0x008c7fe0.unk0x0c = &point;
	g_unk0x008c7fe0.unk0x08 = &vNormal;
	g_unk0x008c7fe0.unk0x04 = &a->unk0x20;
	g_unk0x008c7fe0.unk0x00 = &a->unk0x00->unk0x0c.position;
	dir = a->unk0x20;
	g_unk0x009d0cf4 = 1;
	dir.x = -dir.x;
	dir.y = -dir.y;
	dir.z = -dir.z;
	a->unk0x44 = FUN_00428a30(a->unk0x00, &a->unk0x00->unk0x0c.position, &dir, &vNormal, &point, 2);
	if (a->unk0x44)
		a->unk0x00->unk0x60 &= ~2;
	found = (int) !!FUN_00428ab0(&g_unk0x00975e44[4], &g_unk0x008c7fe0, 0) | (int) !!FUN_00428ab0(&g_unk0x00975e44[124], &g_unk0x008c7fe0, 0);
	if (found) {
		a->unk0x00->unk0x0c.x = point.x;
		a->unk0x00->unk0x0c.y = point.y;
		a->unk0x00->unk0x0c.z = point.z;
		a->unk0x44 = &g_unk0x00975e44[4];
		if (strncmp((char*) a->unk0x00, "CB00", 4))
			FUN_00429ff0(g_unk0x05d4c978, &point.x);
		else if (strncmp((char*) a->unk0x00, "CB01", 4))
			FUN_00429ff0(g_unk0x05d4c994, &point.x);
		else if (strncmp((char*) a->unk0x00, "CB02", 4))
			FUN_00429ff0(g_unk0x05d4c990, &point.x);
		else if (strncmp((char*) a->unk0x00, "CB03", 4))
			FUN_00429ff0(g_unk0x05d4c99c, &point.x);
		else if (strncmp((char*) a->unk0x00, "CB04", 4))
			FUN_00429ff0(g_unk0x05d4c998, &point.x);
		else if (strncmp((char*) a->unk0x00, "CB05", 4))
			FUN_00429ff0(g_unk0x05d4c984, &point.x);
		else if (strncmp((char*) a->unk0x00, "CB06", 4))
			FUN_00429ff0(g_unk0x05d4c980, &point.x);
		else if (strncmp((char*) a->unk0x00, "CB07", 4))
			FUN_00429ff0(g_unk0x05d4c98c, &point.x);
		else if (strncmp((char*) a->unk0x00, "CB08", 4))
			FUN_00429ff0(g_unk0x05d4c988, &point.x);
		else if (strncmp((char*) a->unk0x00, "CB09", 4))
			FUN_00429ff0(g_unk0x05d4c97c, &point.x);
		if ((unsigned int) a->unk0x4c != 0xbabababa) {
			FUN_004299c0(a->unk0x4c, 2, 1, 1);
			FUN_004299a0(a->unk0x4c, &a->unk0x00->unk0x0c);
		}
		dir.x = g_unk0x05d4c8e0.x - point.x;
		dir.y = g_unk0x05d4c8e0.y - point.y;
		dir.z = g_unk0x05d4c8e0.z - point.z;
		if (dir.x > -20.0f && dir.x < 20.0f && dir.z > -20.0f && dir.z < 20.0f) {
			if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < 16.0f) {
				g_unk0x05d4d0d8 = a->unk0x08;
				a->unk0x44 = &g_unk0x00975e44[146];
			}
			else if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < 36.0f) {
				COPY_VECTOR(pos, g_unk0x00975e44[146].unk0x0c);
				rand = (int) FUN_004209ae(90.0f);
				if (rand >= 60)
					FUN_00429ff0(g_unk0x05d4c9b0, &pos.x);
				else if (rand >= 30)
					FUN_00429ff0(g_unk0x05d4c9b4, &pos.x);
				else
					FUN_00429ff0(g_unk0x05d4c9b8, &pos.x);
				FUN_00421c4d(g_unk0x05d4c9f0, "CASGRB07", &g_unk0x05d4c860);
				FUN_0041dd01(g_unk0x05d4c860, -1);
			}
		}
	}
	if (a->unk0x00->unk0x0c.y < 0.0f) {
		a->unk0x44 = &g_unk0x00975e44[4];
		FUN_00429ff0(g_unk0x05d4c994, &point.x);
	}
}

// FUNCTION: ISLAND2 0x00537971
int FUN_00537971(struct Vector3* a, struct Vector3* b, float c, float* d, float* e)
{
	struct Matrix4 rot;
	float ratio;
	float side;
	float drop;
	float length;
	float angle;
	float factor;
	struct Matrix4 moved;
	struct Matrix4 mat;
	float value;

	side = b->x - a->x;
	drop = b->y - a->y;
	length = b->z - a->z;
	angle = -(float) atan2(side, length);
	FUN_004221e4(&mat, 0.0f, 0.0f, 0.0f, side, drop, length);
	FUN_00422878(&rot);
	FUN_00422929(&rot, angle);
	FUN_004225e5(&moved, &rot, &mat);
	side = moved.x;
	drop = moved.y;
	length = moved.z;
	value = g_unk0x008c7d20 * length * length;
	factor = c * c * 2.0f;
	ratio = -value / factor;
	if (!FUN_00537b59(ratio, length, -drop + ratio, e, d))
		return 0;
	return 1;
}

// FUNCTION: ISLAND2 0x00537aed
void FUN_00537aed(struct sUnk00537327* a, struct sUnk00401b8e* b, float c, float d)
{
	a->unk0x40 = 0.0f;
	a->unk0x2c = *&a->unk0x00->unk0x0c.position;
	a->unk0x38 = cos(c);
	a->unk0x3c = sin(c);
	a->unk0x04 = 2;
}

// FUNCTION: ISLAND2 0x00537b59
int FUN_00537b59(float a, float b, float c, float* d, float* e)
{
	float bSquare;
	float ac;
	float under;
	float root;

	if (a == 0.0f)
		return 0;
	bSquare = b * b;
	ac = 4.0f * a * c;
	under = bSquare - ac;
	if (under < 0.0f)
		return 0;
	root = FUN_00538370(under);
	*d = (-b - root) / (2.0f * a);
	*e = (-b + root) / (2.0f * a);
	return 1;
}

// FUNCTION: ISLAND2 0x00537c0b
void FUN_00537c0b(struct sUnk00537327* a)
{
	struct Vector3 pos;
	struct Vector3 normal;
	float time;

	time = PER_FRAME(1.0f);
	a->unk0x40 += time;
	a->unk0x20.x = SCALED(a->unk0x08.x, SCALED(a->unk0x38, time));
	a->unk0x20.y = SCALED(a->unk0x08.y, a->unk0x3c) - SCALED(a->unk0x40, g_unk0x008c7d20);
	a->unk0x20.y = SCALED(a->unk0x20.y, time);
	a->unk0x20.z = SCALED(a->unk0x08.z, SCALED(a->unk0x38, time));
	a->unk0x00->unk0x0c.x += a->unk0x20.x;
	a->unk0x00->unk0x0c.y += a->unk0x20.y;
	a->unk0x00->unk0x0c.z += a->unk0x20.z;
	COPY_POSITION(pos, a->unk0x00);
	pos.y += 80.0f;
	a->unk0x68 = 0;
	g_unk0x008c8010.unk0x0c = &a->unk0x50;
	g_unk0x008c8010.unk0x08 = &normal;
	g_unk0x008c8010.unk0x00 = &pos;
	g_unk0x008c8010.unk0x04 = &g_unk0x008c8000;
	if (FUN_00428ab0(&g_unk0x00975e44[4], &g_unk0x008c8010, 0)) {
		a->unk0x68 = 1;
		a->unk0x6c[g_unk0x008c802c] = a->unk0x50;
		a->unk0x6c[g_unk0x008c8030].x = -g_unk0x008c8040 * 8.0f + a->unk0x50.x;
		a->unk0x6c[g_unk0x008c8030].z = g_unk0x008c8040 * 8.0f + a->unk0x50.z;
		a->unk0x6c[g_unk0x008c8034].x = -g_unk0x008c8040 * 8.0f + a->unk0x50.x;
		a->unk0x6c[g_unk0x008c8034].z = -g_unk0x008c8040 * 8.0f + a->unk0x50.z;
		a->unk0x6c[g_unk0x008c8038].x = g_unk0x008c8040 * 8.0f + a->unk0x50.x;
		a->unk0x6c[g_unk0x008c8038].z = -g_unk0x008c8040 * 8.0f + a->unk0x50.z;
		a->unk0x6c[g_unk0x008c803c].x = g_unk0x008c8040 * 8.0f + a->unk0x50.x;
		a->unk0x6c[g_unk0x008c803c].z = g_unk0x008c8040 * 8.0f + a->unk0x50.z;
		a->unk0x6c[g_unk0x008c8030].y = a->unk0x50.y + 80.0f;
		a->unk0x6c[g_unk0x008c8034].y = a->unk0x50.y + 80.0f;
		a->unk0x6c[g_unk0x008c8038].y = a->unk0x50.y + 80.0f;
		a->unk0x6c[g_unk0x008c803c].y = a->unk0x50.y + 80.0f;
		g_unk0x008c8010.unk0x0c = &a->unk0x6c[g_unk0x008c8030];
		g_unk0x008c8010.unk0x00 = &a->unk0x6c[g_unk0x008c8030];
		if (!FUN_00428ab0(&g_unk0x00975e44[4], &g_unk0x008c8010, 0))
			a->unk0x6c[g_unk0x008c8030].y = 0.0f;
		g_unk0x008c8010.unk0x0c = &a->unk0x6c[g_unk0x008c8034];
		g_unk0x008c8010.unk0x00 = &a->unk0x6c[g_unk0x008c8034];
		if (!FUN_00428ab0(&g_unk0x00975e44[4], &g_unk0x008c8010, 0))
			a->unk0x6c[g_unk0x008c8034].y = 0.0f;
		g_unk0x008c8010.unk0x0c = &a->unk0x6c[g_unk0x008c8038];
		g_unk0x008c8010.unk0x00 = &a->unk0x6c[g_unk0x008c8038];
		if (!FUN_00428ab0(&g_unk0x00975e44[4], &g_unk0x008c8010, 0))
			a->unk0x6c[g_unk0x008c8038].y = 0.0f;
		g_unk0x008c8010.unk0x0c = &a->unk0x6c[g_unk0x008c803c];
		g_unk0x008c8010.unk0x00 = &a->unk0x6c[g_unk0x008c803c];
		if (!FUN_00428ab0(&g_unk0x00975e44[4], &g_unk0x008c8010, 0))
			a->unk0x6c[g_unk0x008c803c].y = 0.0f;
		a->unk0x6c[0].y += g_unk0x008c8044 * 8.0f;
		a->unk0x6c[1].y += g_unk0x008c8044 * 8.0f;
		a->unk0x6c[2].y += g_unk0x008c8044 * 8.0f;
		a->unk0x6c[3].y += g_unk0x008c8044 * 8.0f;
		a->unk0x6c[4].y += g_unk0x008c8044 * 8.0f;
	}
}

// FUNCTION: ISLAND2 0x00538121
void FUN_00538121()
{
	struct sUnk00537327* pBall;
	struct Vector3 vPos;
	int i;

	for (i = 0; i < 10; i++) {
		pBall = &g_unk0x05d4c9f8[i];
		switch (pBall->unk0x04) {
		case 2:
			COPY_POSITION(vPos, pBall->unk0x00);
			if (!i)
				FUN_00429ff0(g_unk0x05d4c92c[i], &vPos.x);
			FUN_00537c0b(pBall);
			FUN_00537421(pBall);
			if (pBall->unk0x44) {
				pBall->unk0x48 = 0;
				pBall->unk0x04 = 3;
				if (!i)
					FUN_0042a0b0(g_unk0x05d4c92c[i]);
			}
			break;
		case 3:
			pBall->unk0x48++;
			if (pBall->unk0x48 == 2)
				FUN_004299c0(pBall->unk0x4c, 1, 1, 1);
			if (pBall->unk0x48 >= 50)
				pBall->unk0x04 = 4;
			break;
		case 4:
			FUN_005373ea(pBall);
			break;
		}
	}
}

// FUNCTION: ISLAND2 0x00538287
void FUN_00538287()
{
	struct sUnk00537327* pBall;
	int i;

	g_unk0x00975e44[123].unk0x60 |= 3;
	for (i = 0; i < 10; i++) {
		pBall = &g_unk0x05d4c9f8[i];
		if (pBall->unk0x04 == 2 && pBall->unk0x68) {
			FUN_00425b80(g_unk0x00975e44[123].unk0x04, 2, pBall->unk0x6c, 0);
			FUN_0042b080(&g_unk0x00975e44[123], 0, &g_unk0x05d4c890, &g_unk0x009ccb18);
		}
	}
	g_unk0x00975e44[123].unk0x60 &= ~2;
}
