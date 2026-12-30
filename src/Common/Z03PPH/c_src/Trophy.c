#include <math.h>
#include <stdio.h>
#include <string.h>

#include "DrawHUD.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk00881810.h"
#include "vectormaths.h"

#include "Common/Z03PPH/c_hdrs/PeppComp.h"
#include "Common/Z03PPH/c_hdrs/Trophy.h"
#include "Common/Z03PPH/c_hdrs/unk005b8000.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z03PPH\\c_src\\Trophy.c"

struct sUnk0041af55 g_unk0x008dae38 = {FUN_005ba220, FUN_005ba23a, FUN_005ba448, FUN_005ba254, FUN_005ba353, FUN_005ba32e};
struct sUnk0041af55 g_unk0x008dae50 = {FUN_005ba478, FUN_005ba492, FUN_005ba6a0, FUN_005ba4ac, FUN_005ba5ab, FUN_005ba586};
struct sUnk0041af55 g_unk0x008dae68 = {FUN_005ba6d0, FUN_005babea, FUN_005bae76, FUN_005bad0f, FUN_005bad4e, FUN_005bad29};
struct sUnk0041af55 g_unk0x008dae80 = {FUN_005baea6, FUN_005bb07f, FUN_005bb26c, FUN_005bb12a, FUN_005bb169, FUN_005bb144};
struct Vector3 g_unk0x05d4d418;
int g_unk0x05d4d42c;

// FUNCTION: ISLAND2 0x005ba220
int FUN_005ba220(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005ba23a
int FUN_005ba23a(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) b;

	return 1;
}

// Draws the gold, silver or bronze one.
// Unused space: 64 bytes, here tempMat. The other copy of this function reserves the same 64 bytes: 0x5ba4ac.
// FUNCTION: ISLAND2 0x005ba254
int FUN_005ba254(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	int level = UNSET_INT;
	struct Matrix4 tempMat;
	void* geom;
	void* mats;
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) b;

	if (pThis->unk0x1c == -1)
		return 1;
	switch (FUN_00411495(pThis->unk0x1c)) {
	case 0:
		return 1;
	case 1:
		level = 2;
		break;
	case 2:
		level = 1;
		break;
	case 3:
		level = 0;
		break;
	}
	mats = FUN_00426100(a->unk0x04, level);
	geom = FUN_00426120(a->unk0x04, level);
	FUN_00426140(mats, &a->unk0x0c, geom, 0);
	return 1;
}

// FUNCTION: ISLAND2 0x005ba32e
int FUN_005ba32e(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) a;

	*b = &pThis->unk0x28;
	return sizeof(pThis->unk0x28);
}

// FUNCTION: ISLAND2 0x005ba353
int FUN_005ba353(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) a;

	memcpy(&pThis->unk0x28, b, sizeof(pThis->unk0x28));
	return 1;
}

// FUNCTION: ISLAND2 0x005ba38c
struct sUnk0041abfe* FUN_005ba38c(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk005ba38c* pData = (struct sUnk005ba38c*) b;
	struct sUnk005ba220* pThis;

	if (!c) {
		pThis = (struct sUnk005ba220*) FUN_0041c028(sizeof(struct sUnk005ba220), 1, FILE_NAME, 275);
		pThis->unk0x00.unk0x04 = &g_unk0x008dae38;
	}
	else
		pThis = (struct sUnk005ba220*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = 0;
	pThis->unk0x1c = pData->unk0x00;
	pThis->unk0x20 = pData->unk0x04;
	pThis->unk0x18 = FUN_00411495(pThis->unk0x20);
	pThis->unk0x24 = pData->unk0x08;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005ba448
int FUN_005ba448(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x005ba478
int FUN_005ba478(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005ba492
int FUN_005ba492(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) b;

	return 1;
}

// Unused space: 64 bytes, here tempMat. The other copy of this function reserves the same 64 bytes: 0x5ba254.
// FUNCTION: ISLAND2 0x005ba4ac
int FUN_005ba4ac(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	int level = UNSET_INT;
	struct Matrix4 tempMat;
	void* geom;
	void* mats;
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) b;

	if (pThis->unk0x1c == -1)
		return 1;
	switch (FUN_00411495(pThis->unk0x1c)) {
	case 0:
		return 1;
	case 1:
		level = 2;
		break;
	case 2:
		level = 1;
		break;
	case 3:
		level = 0;
		break;
	}
	mats = FUN_00426100(a->unk0x04, level);
	geom = FUN_00426120(a->unk0x04, level);
	FUN_00426140(mats, &a->unk0x0c, geom, 0);
	return 1;
}

// FUNCTION: ISLAND2 0x005ba586
int FUN_005ba586(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) a;

	*b = &pThis->unk0x28;
	return sizeof(pThis->unk0x28);
}

// FUNCTION: ISLAND2 0x005ba5ab
int FUN_005ba5ab(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) a;

	memcpy(&pThis->unk0x28, b, sizeof(pThis->unk0x28));
	return 1;
}

// FUNCTION: ISLAND2 0x005ba5e4
struct sUnk0041abfe* FUN_005ba5e4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk005ba38c* pData = (struct sUnk005ba38c*) b;
	struct sUnk005ba220* pThis;

	if (!c) {
		pThis = (struct sUnk005ba220*) FUN_0041c028(sizeof(struct sUnk005ba220), 1, FILE_NAME, 589);
		pThis->unk0x00.unk0x04 = &g_unk0x008dae50;
	}
	else
		pThis = (struct sUnk005ba220*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = 1;
	pThis->unk0x1c = pData->unk0x00;
	pThis->unk0x20 = pData->unk0x04;
	pThis->unk0x18 = FUN_00411495(pThis->unk0x20);
	pThis->unk0x24 = pData->unk0x08;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005ba6a0
int FUN_005ba6a0(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005ba220* pThis = (struct sUnk005ba220*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x005ba6d0
int FUN_005ba6d0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0044406e* node;
	char* text;
	struct sUnk005ba220* info;
	struct Vector3 delta;
	float len;
	char buffer[16];
	struct sUnk005ba6d0* pThis = (struct sUnk005ba6d0*) b;
	struct Vector3 target;

	node = pThis->unk0x18->unk0x5c;
	info = (struct sUnk005ba220*) node->unk0x00;
	if (!pThis->unk0x4c && g_unk0x00975e80 & 0x40) {
		sprintf(buffer, "Z%02d%s", pThis->unk0x18->unk0x64, &pThis->unk0x18->unk0x00[1]);
		buffer[6] = '\0';
	}
	if (!pThis->unk0x4c && g_unk0x00975e80 & ~3)
		pThis->unk0x4c = 1;
	if (g_unk0x00975e80 & 0x20)
		pThis->unk0x4c = 1;
	if (g_unk0x00975e80 & 0x80)
		pThis->unk0x4c = 1;
	if (g_unk0x00975e80 & 1) {
		pThis->unk0x18--;
		if (pThis->unk0x18 < &g_unk0x00975e44[8])
			pThis->unk0x18 = &g_unk0x00975e44[30];
	}
	if (g_unk0x00975e80 & 2) {
		pThis->unk0x18++;
		if (pThis->unk0x18 > &g_unk0x00975e44[30])
			pThis->unk0x18 = &g_unk0x00975e44[8];
	}
	if (pThis->unk0x4c == -1) {
		pThis->unk0x1c.x = 10.4f;
		pThis->unk0x28.x = 10.4f;
		pThis->unk0x1c.y = 10.0f;
		pThis->unk0x28.y = 10.0f;
		pThis->unk0x1c.z = -11.52f;
		pThis->unk0x28.z = -11.52f;
		pThis->unk0x4c = 0;
	}
	if (pThis->unk0x4c == 1) {
		target.x = pThis->unk0x28.x;
		target.y = pThis->unk0x28.y;
		target.z = pThis->unk0x28.z;
	}
	else {
		target.x = pThis->unk0x18->unk0x0c.x;
		target.y = pThis->unk0x18->unk0x0c.y;
		target.z = pThis->unk0x18->unk0x0c.z;
	}
	delta.x = target.x - pThis->unk0x1c.x;
	delta.y = target.y - pThis->unk0x1c.y;
	delta.z = target.z - pThis->unk0x1c.z;
	len = (float) sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
	FUN_00881810(&delta);
	g_unk0x05d3fde0.unk0x68.unk0x04[0] = '\0';
	g_unk0x05d3fde0.unk0x208.unk0x04[0] = '\0';
	if (len < 0.1f) {
		pThis->unk0x1c = target;
		g_unk0x05d4d418 = pThis->unk0x1c;
		if (!pThis->unk0x4c) {
			g_unk0x05d3fde0.unk0x68.unk0x00 = g_unk0x05d4d430;
			if (IsEnglishEdition())
				sprintf(g_unk0x05d3fde0.unk0x68.unk0x04, "HiScore: %d", FUN_00411495(info->unk0x20));
			else {
				// The German program takes the word from its texts.
				sprintf(g_unk0x05d3fde0.unk0x68.unk0x04, "HISCORE");
				sprintf(g_unk0x05d3fde0.unk0x138.unk0x04, "%d", FUN_00411495(info->unk0x20));
			}
			if (pThis->unk0x18->unk0x00[1] == 'S' && pThis->unk0x18->unk0x00[2] == 'K' && pThis->unk0x18->unk0x00[3] == 'P')
				sprintf(g_unk0x05d3fde0.unk0x208.unk0x04, "LEVBPK");
			else if (pThis->unk0x18->unk0x00[1] == 'A' && pThis->unk0x18->unk0x00[2] == 'D' && pThis->unk0x18->unk0x00[3] == 'V')
				sprintf(g_unk0x05d3fde0.unk0x208.unk0x04, "LEVCAI");
			else if (pThis->unk0x18->unk0x00[1] == 'B' && pThis->unk0x18->unk0x00[2] == 'P' && pThis->unk0x18->unk0x00[3] == 'L')
				sprintf(g_unk0x05d3fde0.unk0x208.unk0x04, "LEVBRP");
			else
				sprintf(g_unk0x05d3fde0.unk0x208.unk0x04, "LEV%s", &pThis->unk0x18->unk0x00[1]);
			g_unk0x05d3fde0.unk0x208.unk0x04[6] = '\0';
			text = FUN_00421888(g_unk0x009cc4ec, g_unk0x05d3fde0.unk0x208.unk0x04);
			if (!strcmp(text, g_unk0x05d3fde0.unk0x208.unk0x04))
				g_unk0x05d3fde0.unk0x208.unk0x00 = g_unk0x05d4d430;
			else
				g_unk0x05d3fde0.unk0x208.unk0x00 = g_unk0x009cc4ec;
			if (pThis->unk0x54) {
				if (FUN_00411495(info->unk0x1c)) {
					if (info->unk0x24 == -1)
						FUN_0042a1a0(g_unk0x05d4d40c);
					else
						FUN_0042a1a0(g_unk0x05d4d3a8[info->unk0x24]);
				}
				else
					FUN_0042a1a0(g_unk0x05d4d3a0);
				pThis->unk0x54 = 0;
			}
		}
		if (pThis->unk0x4c == 1) {
			pThis->unk0x4c = -1;
			FUN_004114b7(94, 1);
			pThis->unk0x50 = 800;
			g_unk0x05d4d42c = 800;
		}
	}
	else {
		len *= 0.2f;
		delta.x *= len;
		delta.y *= len;
		delta.z *= len;
		ADD_TO_VECTOR(pThis->unk0x1c, delta);
		g_unk0x05d4d418 = pThis->unk0x1c;
		pThis->unk0x54 = 1;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x005babea
int FUN_005babea(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0044406e* node;
	struct sUnk005ba220* info;
	struct Matrix4 camMatrix;
	struct sUnk005ba6d0* pThis = (struct sUnk005ba6d0*) b;

	node = pThis->unk0x18->unk0x5c;
	info = (struct sUnk005ba220*) node->unk0x00;
	if (info->unk0x14 == 1) {
		g_unk0x009ccb18.unk0x00.x = pThis->unk0x1c.x;
		g_unk0x009ccb18.unk0x00.y = pThis->unk0x1c.y;
		g_unk0x009ccb18.unk0x00.z = pThis->unk0x1c.z - 2.24f;
		g_unk0x009ccb18.unk0x0c.x = pThis->unk0x1c.x;
		g_unk0x009ccb18.unk0x0c.y = pThis->unk0x1c.y;
		g_unk0x009ccb18.unk0x0c.z = pThis->unk0x1c.z;
	}
	else {
		g_unk0x009ccb18.unk0x00.x = pThis->unk0x1c.x;
		g_unk0x009ccb18.unk0x00.y = pThis->unk0x1c.y + 1.44f;
		g_unk0x009ccb18.unk0x00.z = pThis->unk0x1c.z - 2.24f;
		g_unk0x009ccb18.unk0x0c.x = pThis->unk0x1c.x;
		g_unk0x009ccb18.unk0x0c.y = pThis->unk0x1c.y + 0.64f;
		g_unk0x009ccb18.unk0x0c.z = pThis->unk0x1c.z;
	}
	g_unk0x009ccb18.unk0x18.x = g_unk0x009ccb18.unk0x18.z = 0.0f;
	g_unk0x009ccb18.unk0x18.y = 1.0f;
	FUN_00424c9c(&camMatrix, &g_unk0x009ccb18);
	return 1;
}

// FUNCTION: ISLAND2 0x005bad0f
int FUN_005bad0f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk005ba6d0* pThis = (struct sUnk005ba6d0*) b;

	return 1;
}

static const struct FilePart saved005ba6d0[] = {
	FILE_POINTER(0x18, struct sUnk005ba6d0, unk0x18)
};

// FUNCTION: ISLAND2 0x005bad29
int FUN_005bad29(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005ba6d0* pThis = (struct sUnk005ba6d0*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x58, saved005ba6d0, PART_COUNT(saved005ba6d0));
}

// FUNCTION: ISLAND2 0x005bad4e
int FUN_005bad4e(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005ba6d0* pThis = (struct sUnk005ba6d0*) a;

	LoadLayout(pThis, b, 0x58, saved005ba6d0, PART_COUNT(saved005ba6d0));
	return 1;
}

// FUNCTION: ISLAND2 0x005bad87
struct sUnk0041abfe* FUN_005bad87(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk005ba6d0* pThis;

	if (!c) {
		pThis = (struct sUnk005ba6d0*) FUN_0041c028(sizeof(struct sUnk005ba6d0), 1, FILE_NAME, 1150);
		pThis->unk0x00.unk0x04 = &g_unk0x008dae68;
	}
	else
		pThis = (struct sUnk005ba6d0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = &g_unk0x00975e44[8];
	pThis->unk0x4c = -1;
	pThis->unk0x1c.x = 0.0f;
	pThis->unk0x1c.y = 0.0f;
	pThis->unk0x1c.z = 0.0f;
	g_unk0x05d4d418 = pThis->unk0x1c;
	pThis->unk0x50 = 800;
	g_unk0x05d4d42c = 800;
	pThis->unk0x54 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005bae76
int FUN_005bae76(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005ba6d0* pThis = (struct sUnk005ba6d0*) b;

	FUN_0041c050(b);
	return 1;
}

// Unused space: 20 bytes, here buffer and k.
// FUNCTION: ISLAND2 0x005baea6
int FUN_005baea6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct Vector3 delta;
	float len;
	char buffer[16];
	int k;
	struct sUnk005baea6* pThis = (struct sUnk005baea6*) b;
	struct Vector3 target;

	if (!pThis->unk0x54 && g_unk0x00975e80)
		pThis->unk0x54 = 1;
	if (pThis->unk0x54 == -1) {
		pThis->unk0x18.x = 10.4f;
		pThis->unk0x24.x = 10.4f;
		pThis->unk0x18.y = 10.0f;
		pThis->unk0x24.y = 10.0f;
		pThis->unk0x18.z = -11.52f;
		pThis->unk0x24.z = -11.52f;
		pThis->unk0x54 = 0;
	}
	if (pThis->unk0x54 == 1) {
		target.x = pThis->unk0x24.x;
		target.y = pThis->unk0x24.y;
		target.z = pThis->unk0x24.z;
	}
	else {
		target.x = pThis->unk0x48.x;
		target.y = pThis->unk0x48.y;
		target.z = pThis->unk0x48.z;
	}
	delta.x = target.x - pThis->unk0x18.x;
	delta.y = target.y - pThis->unk0x18.y;
	delta.z = target.z - pThis->unk0x18.z;
	len = (float) sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
	FUN_00881810(&delta);
	if (len < 0.1f) {
		pThis->unk0x18 = target;
		if (pThis->unk0x54 == 1) {
			pThis->unk0x54 = -1;
			FUN_004114b7(94, 1);
			pThis->unk0x58 = 800;
		}
	}
	else {
		len *= 0.2f;
		delta.x *= len;
		delta.y *= len;
		delta.z *= len;
		ADD_TO_VECTOR(pThis->unk0x18, delta);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x005bb07f
int FUN_005bb07f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct Matrix4 camMatrix;
	struct sUnk005baea6* pThis = (struct sUnk005baea6*) b;

	g_unk0x009ccb18.unk0x00.x = pThis->unk0x18.x + 2.8f;
	g_unk0x009ccb18.unk0x00.y = pThis->unk0x18.y;
	g_unk0x009ccb18.unk0x00.z = pThis->unk0x18.z;
	g_unk0x009ccb18.unk0x0c.x = pThis->unk0x18.x;
	g_unk0x009ccb18.unk0x0c.y = pThis->unk0x18.y;
	g_unk0x009ccb18.unk0x0c.z = pThis->unk0x18.z;
	g_unk0x009ccb18.unk0x18.x = g_unk0x009ccb18.unk0x18.z = 0.0f;
	g_unk0x009ccb18.unk0x18.y = 1.0f;
	FUN_00424c9c(&camMatrix, &g_unk0x009ccb18);
	return 1;
}

// FUNCTION: ISLAND2 0x005bb12a
int FUN_005bb12a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk005baea6* pThis = (struct sUnk005baea6*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005bb144
int FUN_005bb144(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005baea6* pThis = (struct sUnk005baea6*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk005baea6, unk0x18);
}

// FUNCTION: ISLAND2 0x005bb169
int FUN_005bb169(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005baea6* pThis = (struct sUnk005baea6*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk005baea6, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x005bb1a2
struct sUnk0041abfe* FUN_005bb1a2(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk005baea6* pThis;

	if (!c) {
		pThis = (struct sUnk005baea6*) FUN_0041c028(sizeof(struct sUnk005baea6), 1, FILE_NAME, 1487);
		pThis->unk0x00.unk0x04 = &g_unk0x008dae80;
	}
	else
		pThis = (struct sUnk005baea6*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x54 = -1;
	pThis->unk0x48.x = -15.0f;
	pThis->unk0x48.y = 7.0f;
	pThis->unk0x48.z = 6.0f;
	pThis->unk0x18.x = 0.0f;
	pThis->unk0x18.y = 0.0f;
	pThis->unk0x18.z = 0.0f;
	pThis->unk0x58 = 800;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005bb26c
int FUN_005bb26c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005baea6* pThis = (struct sUnk005baea6*) b;

	FUN_0041c050(b);
	return 1;
}
