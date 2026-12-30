#include <stdio.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z10RGB/c_hdrs/GameLoop.h"
#include "Common/Z10RGB/c_hdrs/PepSwitc.h"
#include "Common/Z10RGB/c_hdrs/rgbgame.h"
#include "Common/Z10RGB/c_hdrs/unk005354d0.h"
#include "Common/Z10RGB/c_hdrs/unk00535600.h"
#include "DrawHUD.h"
#include "FileLayout.h"
#include "GSMS_TXT.h"
#include "Manager.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "unk00404210.h"
#include "unk0040a640.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z10RGB\\c_src\\PepSwitc.c"

struct sUnk0041af55 g_unk0x008c7c08 = {FUN_00533b55, FUN_00533e93, FUN_0053458f, FUN_00534007, FUN_00534068, FUN_00534043};
float g_unk0x008c7c20 = 0.21f;
struct Vector3 g_unk0x008c7c28 = {0.0f, 3.878f, 0.0f};
struct Vector3 g_unk0x008c7c38 = {0.0f, 5.17f, 3.209f};
int g_unk0x008c7c44 = 0xbabababa;
int g_unk0x008c7c48 = 1;
int g_unk0x008c7c4c = 1;
struct Vector3 g_unk0x008c7c50 = {0.0f, 4.8f, 11.2f};
float g_unk0x008c7c5c = 8.0f;
float g_unk0x008c7c60 = 0.8f;
float g_unk0x008c7c64 = 2.5f;
struct sUnk0040e260 g_unk0x05d4c870;
struct sUnk00424245 g_unk0x05d4c878;
struct sUnk005351a7* g_unk0x05d4c888;

// FUNCTION: ISLAND2 0x00533a60
void FUN_00533a60(struct sUnk00533b55* a)
{
	int emitter;

	emitter = FUN_00429900("dust", &g_unk0x00975e44[135].unk0x0c, 0.0f, 0.0f, 4.0f, -0.33f, 0.0f, 0.0f, 253, 1, 1);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[136].unk0x0c, 0.0f, 0.0f, 4.0f, -0.33f, 0.0f, 0.0f, 253, 2, 2);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[137].unk0x0c, 0.0f, 0.0f, 4.0f, -0.33f, 0.0f, 0.0f, 253, 4, 4);
	emitter = FUN_00429900("dust", &g_unk0x00975e44[138].unk0x0c, 0.0f, 0.0f, 4.0f, -0.33f, 0.0f, 0.0f, 253, 8, 8);
}

// FUNCTION: ISLAND2 0x00533b55
int FUN_00533b55(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00533b55* pThis = (struct sUnk00533b55*) b;
	int i;

	g_unk0x008c7c4c = g_unk0x008c7c48;
	g_unk0x008c7c48 = FUN_00411495(251);
	pThis->unk0x18.y = a->unk0x0c.y * 0.125f;
	pThis->unk0x18.x = a->unk0x0c.x * 0.125f;
	pThis->unk0x18.z = a->unk0x0c.z * 0.125f;
	for (i = 0; i < 4; i++)
		pThis->unk0x70[i].unk0x34 = (pThis->unk0x70[i].unk0x34 - PER_FRAME(1.0f) > 0.0f ? pThis->unk0x70[i].unk0x34 - PER_FRAME(1.0f) : 0.0f);
	switch (g_unk0x008c7c48) {
	case 8:
	case 16:
		return 2;
	case 2:
		if (g_unk0x008c7c4c == 4) {
			FUN_005346db(pThis);
			FUN_005345bf(pThis);
		}
		return 2;
	case 4:
		FUN_00534869(pThis);
		return 3;
	default:
		switch (g_unk0x05d4c908) {
		case 3:
			if (g_unk0x00975e80 & 0x10) {
				FUN_005351a7(pThis);
				if (g_unk0x05d4c888) {
					pThis->unk0x24 = g_unk0x009ccb18;
					g_unk0x05d4c904 = g_unk0x05d4c888->unk0x00;
					FUN_004114b7(251, 4);
				}
			}
			break;
		case 0:
		case 1:
			if (g_unk0x00975e44[146].unk0x0c.x < g_unk0x05d4c8f0.x)
				g_unk0x05d4c908 = 2;
			break;
		}
		break;
	}
	if (a->unk0x0c.y < 0.0f)
		a->unk0x0c.y = 0.0f;
	if (g_unk0x008c7c48 == 1 && g_unk0x00975e44[146].unk0x0c.y < 4.0f) {
		struct Vector3 to;

		to.x = g_unk0x009ccb18.unk0x00.x - g_unk0x009ccb18.unk0x0c.x;
		to.y = g_unk0x009ccb18.unk0x00.y - g_unk0x009ccb18.unk0x0c.y;
		to.z = g_unk0x009ccb18.unk0x00.z - g_unk0x009ccb18.unk0x0c.z;
		to.x += g_unk0x05d4c8f0.x;
		to.y += g_unk0x05d4c8f0.y;
		to.z += g_unk0x05d4c8f0.z;
		FUN_004221e4(&g_unk0x00975e44[146].unk0x0c, 0.0f, 0.0f, 0.0f, g_unk0x05d4c8f0.x, g_unk0x05d4c8f0.y, g_unk0x05d4c8f0.z);
		g_unk0x009ccb18.unk0x0c.x = g_unk0x05d4c8f0.x;
		g_unk0x009ccb18.unk0x0c.y = g_unk0x05d4c8f0.y;
		g_unk0x009ccb18.unk0x0c.z = g_unk0x05d4c8f0.z;
		g_unk0x009ccb18.unk0x00.x = to.x;
		g_unk0x009ccb18.unk0x00.y = to.y;
		g_unk0x009ccb18.unk0x00.z = to.z;
	}
	return 3;
}

// FUNCTION: ISLAND2 0x00533e93
int FUN_00533e93(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00533b55* pThis = (struct sUnk00533b55*) b;
	struct Vector3 pos;
	struct Vector3 down;
	struct Vector3 feet;
	struct Vector3 norm;
	struct Vector3 hit;

	feet.y = a->unk0x0c.y * 0.125f;
	feet.x = a->unk0x0c.x * 0.125f;
	feet.z = a->unk0x0c.z * 0.125f;
	pos.x = feet.x;
	pos.y = feet.y;
	pos.z = feet.z;
	pos.y += 2.0f;
	down.x = 0.0f;
	down.y = -20.0f;
	down.z = 0.0f;
	FUN_00428a30(a, &pos, &down, &norm, &hit, 1);
	FUN_00428a30(a, &pThis->unk0x18, &feet, &norm, &hit, 8);
	return 1;
}

// FUNCTION: ISLAND2 0x00533f62
void FUN_00533f62()
{
	float third;
	float height;
	float w;
	int state;

	state = FUN_00411495(251);
	if (state == 4) {
		FUN_0040a6b0(&w, &height, &third);
		g_unk0x05d4c878.unk0x00 = 0;
		g_unk0x05d4c878.unk0x04 = 0;
		g_unk0x05d4c878.unk0x08 = (int) w;
		g_unk0x05d4c878.unk0x0c = (int) height;
		g_unk0x05d4c870.unk0x00 = g_unk0x008c7c44;
		g_unk0x05d4c870.unk0x04 = 0;
		FUN_00423e67(&g_unk0x05d4c878, -1, &g_unk0x05d4c870);
	}
}

// FUNCTION: ISLAND2 0x00534007
int FUN_00534007(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00533b55* pThis = (struct sUnk00533b55*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved00533b55[] = {
	FILE_PART(0x18, struct sUnk00533b55, unk0x18),
	FILE_POINTER(0x70, struct sUnk00533b55, unk0x70[0].unk0x00),
	FILE_POINTER(0xac, struct sUnk00533b55, unk0x70[1].unk0x00),
	FILE_POINTER(0xe8, struct sUnk00533b55, unk0x70[2].unk0x00),
	FILE_POINTER(0x124, struct sUnk00533b55, unk0x70[3].unk0x00),
	FILE_POINTER(0x160, struct sUnk00533b55, unk0x160)
};

// FUNCTION: ISLAND2 0x00534043
int FUN_00534043(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00533b55* pThis = (struct sUnk00533b55*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x188, saved00533b55, PART_COUNT(saved00533b55));
}

// FUNCTION: ISLAND2 0x00534068
int FUN_00534068(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00533b55* pThis = (struct sUnk00533b55*) a;

	LoadLayout(pThis, b, 0x188, saved00533b55, PART_COUNT(saved00533b55));
	return 1;
}

// Unused space: 4 bytes, here loop.
// FUNCTION: ISLAND2 0x005340a4
struct sUnk0041abfe* FUN_005340a4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00533b55* pThis;
	int endTex;
	float fov;
	int* texList;
	int j;
	float z;
	float h2;
	char text[256];
	int loop;
	float w2;
	int first;

	if (!c) {
		pThis = (struct sUnk00533b55*) FUN_0041c028(sizeof(struct sUnk00533b55), 1, FILE_NAME, 457);
		pThis->unk0x00.unk0x04 = &g_unk0x008c7c08;
		FUN_00533a60(pThis);
	}
	else
		pThis = (struct sUnk00533b55*) c;
	pThis->unk0x00.unk0x00 = 2;
	pThis->unk0x00.unk0x0c = 1;
	pThis->unk0x00.unk0x0e = 1;
	pThis->unk0x70[0].unk0x00 = &g_unk0x00975e44[135];
	pThis->unk0x70[1].unk0x00 = &g_unk0x00975e44[136];
	pThis->unk0x70[2].unk0x00 = &g_unk0x00975e44[137];
	pThis->unk0x70[3].unk0x00 = &g_unk0x00975e44[138];
	pThis->unk0x70[0].unk0x38 = 1;
	pThis->unk0x70[1].unk0x38 = 1;
	pThis->unk0x70[2].unk0x38 = 1;
	pThis->unk0x70[3].unk0x38 = 1;
	pThis->unk0x160 = 0;
	pThis->unk0x184 = 0;
	pThis->unk0x70[0].unk0x00->unk0x4c = 0.029f;
	pThis->unk0x70[0].unk0x00->unk0x50 = 1.885f;
	pThis->unk0x70[0].unk0x00->unk0x54 = -0.15f;
	pThis->unk0x70[1].unk0x00->unk0x4c = 0.029f;
	pThis->unk0x70[1].unk0x00->unk0x50 = 1.585f;
	pThis->unk0x70[1].unk0x00->unk0x54 = -0.15f;
	pThis->unk0x70[2].unk0x00->unk0x4c = 0.121f;
	pThis->unk0x70[2].unk0x00->unk0x50 = 1.291f;
	pThis->unk0x70[2].unk0x00->unk0x54 = 0.004f;
	pThis->unk0x70[3].unk0x00->unk0x4c = 0.208f;
	pThis->unk0x70[3].unk0x00->unk0x50 = 1.515f;
	pThis->unk0x70[3].unk0x00->unk0x54 = -0.12f;
	FUN_0040a6b0(&fov, &fov, &pThis->unk0x6c);
	FUN_0040a6b0(&w2, &h2, &z);
	g_unk0x05d4c878.unk0x00 = 0;
	g_unk0x05d4c878.unk0x04 = 0;
	g_unk0x05d4c878.unk0x08 = (int) w2;
	g_unk0x05d4c878.unk0x0c = (int) h2;
	first = FUN_0042b6c0();
	sprintf(text, "%sz10rgb/barrel/", g_unk0x00975d38);
	FUN_0042b4d0(text, "Text.opt");
	endTex = FUN_0042b6c0();
	texList = (int*) FUN_0041c028((endTex - first) * 4 + 4, 1, FILE_NAME, 532);
	for (j = 0; j < endTex - first; j++)
		texList[j] = j - (endTex - first);
	g_unk0x008c7c44 = FUN_0042b490(endTex - first, texList);
	FUN_0041c050(texList);
	for (j = 0; j < 4; j++) {
		pThis->unk0x70[j].unk0x28 = *(struct Vector3*) &pThis->unk0x70[j].unk0x00->unk0x4c;
		pThis->unk0x70[j].unk0x1c = *&pThis->unk0x70[j].unk0x00->unk0x0c.position;
		FUN_004221e4(&pThis->unk0x70[j].unk0x00->unk0x0c, -pThis->unk0x70[j].unk0x00->unk0x4c, -pThis->unk0x70[j].unk0x00->unk0x50, -pThis->unk0x70[j].unk0x00->unk0x54, pThis->unk0x70[j].unk0x00->unk0x0c.x, pThis->unk0x70[j].unk0x00->unk0x0c.y, pThis->unk0x70[j].unk0x00->unk0x0c.z);
	}
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0053458f
int FUN_0053458f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00533b55* pThis = (struct sUnk00533b55*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x005345bf
void FUN_005345bf(struct sUnk00533b55* a)
{
	g_unk0x05d4c888->unk0x00->unk0x60 &= ~2;
	g_unk0x008c7d1d--;
	g_unk0x008c7d28 -= 1000;
	FUN_004114b7(251, 2);
	if (g_unk0x05d4c888->unk0x00 == &g_unk0x00975e44[135])
		FUN_004114b7(253, 1);
	else if (g_unk0x05d4c888->unk0x00 == &g_unk0x00975e44[136])
		FUN_004114b7(253, 2);
	else if (g_unk0x05d4c888->unk0x00 == &g_unk0x00975e44[137])
		FUN_004114b7(253, 4);
	else if (g_unk0x05d4c888->unk0x00 == &g_unk0x00975e44[138])
		FUN_004114b7(253, 8);
	if (!g_unk0x008c7d1d) {
		FUN_004114b7(251, 8);
		FUN_00420610(0, 0, 0);
		g_unk0x05d4c908 = 5;
	}
}

// FUNCTION: ISLAND2 0x005346db
void FUN_005346db(struct sUnk00533b55* a)
{
	g_unk0x05d4c888->unk0x00->unk0x60 |= 2;
	g_unk0x00975e44[146].unk0x60 |= 2;
	g_unk0x05d4c888->unk0x00->unk0x0c.x = g_unk0x05d4c888->unk0x1c.x;
	g_unk0x05d4c888->unk0x00->unk0x0c.y = g_unk0x05d4c888->unk0x1c.y;
	g_unk0x05d4c888->unk0x00->unk0x0c.z = g_unk0x05d4c888->unk0x1c.z;
	FUN_004221e4(&g_unk0x05d4c888->unk0x00->unk0x0c, -g_unk0x05d4c888->unk0x28.x, -g_unk0x05d4c888->unk0x28.y, -g_unk0x05d4c888->unk0x28.z, g_unk0x05d4c888->unk0x00->unk0x0c.x, g_unk0x05d4c888->unk0x00->unk0x0c.y, g_unk0x05d4c888->unk0x00->unk0x0c.z);
	g_unk0x009ccb18 = a->unk0x24;
	FUN_0040a700(a->unk0x6c);
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 12.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = g_unk0x008c7d1c;
	g_unk0x05d3fde0.unk0x30.unk0x04[0] = 0;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 6;
	FUN_004114b7(251, 1);
	g_unk0x05d4c904 = 0;
	FUN_0042a1b0(g_unk0x05d4c954);
	FUN_0042a1b0(g_unk0x05d4c9a0);
	FUN_0042a1b0(g_unk0x05d4c9d0);
}

// FUNCTION: ISLAND2 0x00534869
void FUN_00534869(struct sUnk00533b55* a)
{
	short bit;
	unsigned char held;
	struct Vector3 there;
	struct Vector3 point;
	int rnd;
	int j;
	int stickHoriz;
	int vert;

	held = 0;
	j = g_unk0x00975e88.unk0x00;
	stickHoriz = g_unk0x00975e88.unk0x04;
	vert = g_unk0x00975e88.unk0x08;
	FUN_0040a700(g_unk0x008c7c20);
	g_unk0x05d4c888->unk0x00->unk0x0c.y = 16.0f;
	if (g_unk0x05d4c888->unk0x38) {
		g_unk0x05d4c888->unk0x00->unk0x4c = -0.3f;
		g_unk0x05d4c888->unk0x38 = 0;
	}
	if (g_unk0x00975e80 & 0x10)
		FUN_005346db(a);
	else if (g_unk0x00975e80 & 0x80)
		FUN_005352b0(a);
	else {
		if (g_unk0x00975e7c & 8) {
			g_unk0x05d4c888->unk0x00->unk0x4c -= PER_FRAME(0.0025f);
			g_unk0x05d4c888->unk0x00->unk0x4c = (g_unk0x05d4c888->unk0x00->unk0x4c < -0.5f ? -0.5f : (g_unk0x05d4c888->unk0x00->unk0x4c));
			FUN_0042a1a0(g_unk0x05d4c954);
			held = 1;
		}
		else if (g_unk0x00975e7c & 4) {
			g_unk0x05d4c888->unk0x00->unk0x4c += PER_FRAME(0.0025f);
			g_unk0x05d4c888->unk0x00->unk0x4c = (g_unk0x05d4c888->unk0x00->unk0x4c > 0.3f ? 0.3f : (g_unk0x05d4c888->unk0x00->unk0x4c));
			FUN_0042a1a0(g_unk0x05d4c954);
			held = 1;
		}
		else if (vert < -20) {
			g_unk0x05d4c888->unk0x00->unk0x4c += PER_FRAME(0.0025f);
			g_unk0x05d4c888->unk0x00->unk0x4c = (g_unk0x05d4c888->unk0x00->unk0x4c > 0.3f ? 0.3f : (g_unk0x05d4c888->unk0x00->unk0x4c));
			FUN_0042a1a0(g_unk0x05d4c954);
			held = 1;
		}
		else if (vert > 20) {
			g_unk0x05d4c888->unk0x00->unk0x4c -= PER_FRAME(0.0025f);
			g_unk0x05d4c888->unk0x00->unk0x4c = (g_unk0x05d4c888->unk0x00->unk0x4c < -0.5f ? -0.5f : (g_unk0x05d4c888->unk0x00->unk0x4c));
			FUN_0042a1a0(g_unk0x05d4c954);
			held = 1;
		}
		if (g_unk0x00975e7c & 2 || stickHoriz > 20) {
			FUN_0042a1a0(g_unk0x05d4c9a0);
			held = 1;
			g_unk0x05d4c888->unk0x00->unk0x50 -= PER_FRAME(0.0025f);
		}
		else if (g_unk0x00975e7c & 1 || stickHoriz < -20) {
			FUN_0042a1a0(g_unk0x05d4c9a0);
			held = 1;
			g_unk0x05d4c888->unk0x00->unk0x50 += PER_FRAME(0.0025f);
		}
		if (!held) {
			FUN_0042a1b0(g_unk0x05d4c9a0);
			FUN_0042a1b0(g_unk0x05d4c954);
		}
		g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
		g_unk0x05d3fde0.unk0x3a8.unk0x78 = 100.0f;
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = g_unk0x05d4c888->unk0x34;
		g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x04 = -1;
		if (g_unk0x05d4c888->unk0x34 > 0.0f) {
			a->unk0x184 = 0;
			g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 4;
			FUN_0042a1a0(g_unk0x05d4c9d0);
		}
		else {
			if (!a->unk0x184) {
				FUN_0042a1a0(g_unk0x05d4c928);
				a->unk0x184 = 1;
			}
			if (g_unk0x05d4c910 & 0x10)
				g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 5;
			else
				g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 7;
		}
		FUN_004221e4(&g_unk0x05d4c888->unk0x00->unk0x0c, -g_unk0x05d4c888->unk0x00->unk0x4c, -g_unk0x05d4c888->unk0x00->unk0x50, 0.0f, g_unk0x05d4c888->unk0x00->unk0x0c.x, g_unk0x05d4c888->unk0x00->unk0x0c.y, g_unk0x05d4c888->unk0x00->unk0x0c.z);
		FUN_00422772(&g_unk0x05d4c888->unk0x04, &g_unk0x05d4c888->unk0x00->unk0x0c, &g_unk0x008c7c28);
		FUN_00422772(&g_unk0x05d4c888->unk0x10, &g_unk0x05d4c888->unk0x00->unk0x0c, &g_unk0x008c7c38);
		g_unk0x009ccb18.unk0x00 = g_unk0x05d4c888->unk0x04;
		g_unk0x009ccb18.unk0x0c = g_unk0x05d4c888->unk0x10;
		if (a->unk0x160 && a->unk0x160->unk0x44) {
			bit = 0;
			if ((a->unk0x160->unk0x44 == &g_unk0x00975e44[104] && g_unk0x00975e44[104].unk0x60 & 2) || (a->unk0x160->unk0x44 == &g_unk0x00975e44[105] && g_unk0x00975e44[105].unk0x60 & 2) || (a->unk0x160->unk0x44 == &g_unk0x00975e44[106] && g_unk0x00975e44[106].unk0x60 & 2) || (a->unk0x160->unk0x44 == &g_unk0x00975e44[107] && g_unk0x00975e44[107].unk0x60 & 2) || (a->unk0x160->unk0x44 == &g_unk0x00975e44[108] && g_unk0x00975e44[108].unk0x60 & 2) || (a->unk0x160->unk0x44 == &g_unk0x00975e44[109] && g_unk0x00975e44[109].unk0x60 & 2) || (a->unk0x160->unk0x44 == &g_unk0x00975e44[110] && g_unk0x00975e44[110].unk0x60 & 2) || (a->unk0x160->unk0x44 == &g_unk0x00975e44[111] && g_unk0x00975e44[111].unk0x60 & 2) || (a->unk0x160->unk0x44 == &g_unk0x00975e44[112] && g_unk0x00975e44[112].unk0x60 & 2)) {
				COPY_POSITION(there, a->unk0x160->unk0x44);
				COPY_VECTOR(point, g_unk0x00975e44[22].unk0x0c);
				FUN_00429ff0(g_unk0x05d4c968, &there.x);
				rnd = (int) FUN_004209ae(100.0f);
				if (rnd >= 50)
					FUN_00429ff0(g_unk0x05d4c964, &point.x);
				else
					FUN_00429ff0(g_unk0x05d4c960, &point.x);
				if (a->unk0x160->unk0x44 == &g_unk0x00975e44[104])
					bit = 1;
				else if (a->unk0x160->unk0x44 == &g_unk0x00975e44[105])
					bit = 2;
				else if (a->unk0x160->unk0x44 == &g_unk0x00975e44[106])
					bit = 4;
				else if (a->unk0x160->unk0x44 == &g_unk0x00975e44[107])
					bit = 8;
				else if (a->unk0x160->unk0x44 == &g_unk0x00975e44[108])
					bit = 16;
				else if (a->unk0x160->unk0x44 == &g_unk0x00975e44[109])
					bit = 32;
				else if (a->unk0x160->unk0x44 == &g_unk0x00975e44[110])
					bit = 64;
				else if (a->unk0x160->unk0x44 == &g_unk0x00975e44[111])
					bit = 128;
				else if (a->unk0x160->unk0x44 == &g_unk0x00975e44[112])
					bit = 256;
				FUN_004114b7(254, bit);
				a->unk0x160->unk0x44->unk0x60 &= ~2;
				g_unk0x008c7d1c--;
				g_unk0x008c7d28 += 500;
				FUN_005373ea(a->unk0x160);
			}
		}
		if (g_unk0x05d4c86c == 1)
			FUN_005346db(a);
	}
}

// FUNCTION: ISLAND2 0x005351a7
void FUN_005351a7(struct sUnk00533b55* a)
{
	float distSquared;
	float limit;
	int i;
	struct Vector3 diff;

	limit = 72.0f;
	g_unk0x05d4c888 = 0;
	for (i = 0; i < 4; i++) {
		if ((a->unk0x70[i].unk0x00->unk0x60 & 2) != 2)
			continue;
		diff.x = a->unk0x70[i].unk0x00->unk0x0c.x - g_unk0x00975e44[146].unk0x0c.x;
		diff.y = a->unk0x70[i].unk0x00->unk0x0c.y - g_unk0x00975e44[146].unk0x0c.y;
		diff.z = a->unk0x70[i].unk0x00->unk0x0c.z - g_unk0x00975e44[146].unk0x0c.z;
		distSquared = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
		if (distSquared < limit) {
			g_unk0x05d4c888 = &a->unk0x70[i];
			limit = distSquared;
		}
	}
}

// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x005352b0
void FUN_005352b0(struct sUnk00533b55* a)
{
	float pitch;
	struct Matrix4 matrix;
	struct Matrix4 mat;

	if (g_unk0x05d4c888->unk0x34 > 0.0f)
		FUN_0042a1a0(g_unk0x05d4c91c);
	else {
		a->unk0x160 = FUN_00537327();
		if (a->unk0x160) {
			FUN_0042a1a0(g_unk0x05d4c970);
			FUN_00422772(&a->unk0x164, &g_unk0x05d4c888->unk0x00->unk0x0c, &g_unk0x008c7c50);
			FUN_00422878(&matrix);
			FUN_004225e5(&mat, &g_unk0x05d4c888->unk0x00->unk0x0c, &matrix);
			a->unk0x170.x = mat.m[2][0];
			a->unk0x170.y = mat.m[2][1];
			a->unk0x170.z = mat.m[2][2];
			a->unk0x170.y = 1.0f;
			a->unk0x170.x *= g_unk0x008c7c5c;
			a->unk0x170.y *= g_unk0x008c7c5c;
			a->unk0x170.z *= g_unk0x008c7c5c;
			a->unk0x160->unk0x00->unk0x0c.x = a->unk0x164.x;
			a->unk0x160->unk0x00->unk0x0c.y = a->unk0x164.y;
			a->unk0x160->unk0x00->unk0x0c.z = a->unk0x164.z;
			a->unk0x160->unk0x08 = a->unk0x170;
			pitch = g_unk0x008c7c64 * 1.0f * g_unk0x05d4c888->unk0x00->unk0x4c + g_unk0x008c7c60;
			g_unk0x008c7c5c = 6.0f;
			FUN_00537aed(a->unk0x160, g_unk0x05d4c888->unk0x00, pitch, g_unk0x008c7c5c);
			g_unk0x05d4c888->unk0x34 = 100.0f;
		}
	}
}
