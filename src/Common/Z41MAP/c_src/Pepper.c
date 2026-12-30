#include <string.h>

#include "Common/Z41MAP/c_hdrs/citizen.h"
#include "Common/Z41MAP/c_hdrs/Papa.h"
#include "Common/Z41MAP/c_hdrs/Pepper.h"
#include "Common/Z41MAP/c_hdrs/Topping.h"
#include "Common/Z41MAP/c_hdrs/unk0070ed00.h"
#include "compiler.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "Material2.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z41MAP\\c_src\\Pepper.c"

struct sUnk0041af55 g_unk0x0090a1d0 = {FUN_00711d62, FUN_007122ec, FUN_0071246d, FUN_00712306, FUN_00712367, FUN_00712342};
struct Vector3 g_unk0x0090a1e8[2] = {{1.5f, 2.0f, 8.0f}, {0.0f, 3.2f, 2.0f}};
struct Vector3 g_unk0x0090a200[2] = {{2.0f, 4.0f, -5.0f}, {0.0f, 5.65f, 1.5f}};
struct sUnk00711d62* g_unk0x05d5033c;

// FUNCTION: ISLAND2 0x00711a20
void FUN_00711a20(struct Matrix4* a, int b, int c)
{
	struct Vector3 pos;
	struct sUnk00424c9c* pCamera;
	struct Vector3 to;
	float angle;

	angle = 0.25f;
	pCamera = &g_unk0x009ccb18;
	pCamera->unk0x0c.x = a->x + g_unk0x0090a1e8[b].x;
	pCamera->unk0x0c.y = a->y + g_unk0x0090a1e8[b].y;
	pCamera->unk0x0c.z = a->z + g_unk0x0090a1e8[b].z;
	FUN_00422772(&pos, a, &g_unk0x0090a200[b]);
	to.x = pos.x - pCamera->unk0x00.x;
	to.y = pos.y - pCamera->unk0x00.y;
	to.z = pos.z - pCamera->unk0x00.z;
	if (c) {
		pCamera->unk0x00.x += to.x * angle;
		pCamera->unk0x00.z += to.z * angle;
		pCamera->unk0x00.y += to.y * angle;
	}
	else {
		pCamera->unk0x00.x = pos.x;
		pCamera->unk0x00.y = pos.y;
		pCamera->unk0x00.z = pos.z;
	}
	switch (b) {
	case 0:
		if (to.x * to.x + to.y * to.y + to.z * to.z < 0.1f) {
			g_unk0x008929ac = 3.0f;
			return;
		}
		FALLTHROUGH;
	case 1:
		g_unk0x008929ac = 1.0f;
		break;
	}
}

// FUNCTION: ISLAND2 0x00711b8c
void FUN_00711b8c(struct sUnk00710c3e* a, int b)
{
	int choice;

	if (a && a->unk0x00 == 1) {
		choice = (int) FUN_004209ae(FUN_0041df61()) & 3;
		switch (choice) {
		case 0:
			FUN_0042a1a0(g_unk0x05d50308);
			break;
		case 1:
			FUN_0042a1a0(g_unk0x05d50310);
			break;
		case 2:
			FUN_0042a1a0(g_unk0x05d50314);
			break;
		case 3:
			FUN_0042a1a0(g_unk0x05d5030c);
			break;
		}
		choice = (int) FUN_004209ae(FUN_0041df61()) & 1;
		if (choice)
			FUN_0042a1a0(g_unk0x05d502b0);
		else
			FUN_0042a1a0(g_unk0x05d502b4);
		a->unk0x00 = 2;
		a->unk0x10 = 0.0f;
		a->unk0x0c = b;
		g_unk0x05d50334++;
	}
}

// FUNCTION: ISLAND2 0x00711cd6
struct sUnk00710c3e* FUN_00711cd6(int a, void* b, void* c)
{
	struct sUnk00710c3e* pObject;
	struct sUnk00710c3e* found;
	unsigned int i;

	found = NULL;
	pObject = g_unk0x05d50330->unk0x1c;
	for (i = 0; i < 10; i++) {
		if (!pObject->unk0x04) {
			pObject->unk0x14 = b;
			pObject->unk0x18 = c;
			pObject->unk0x00 = 1;
			pObject->unk0x08 = a;
			found = pObject;
			break;
		}
		pObject++;
	}
	return found;
}

// FUNCTION: ISLAND2 0x00711d62
int FUN_00711d62(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00711d62* pThis = (struct sUnk00711d62*) b;
	struct sUnk00710c3e* pObject;
	int found;
	int bEnded;
	void* mesh;
	void* pTextures;
	int frame;

	found = 0;
	switch (pThis->unk0x18) {
	case 0:
		if (FUN_0070ecd8())
			pThis->unk0x18 = 1;
		break;
	case 1:
		if (FUN_0070ece2()) {
			pThis->unk0x18 = 2;
			pThis->unk0x20 = 60.0f;
		}
		break;
	case 2:
		if (!g_unk0x05d50334 && !g_unk0x05d50324) {
			pThis->unk0x20 -= PER_FRAME(1.0f);
			if (pThis->unk0x20 < 0.0f)
				found = 1;
		}
		if (g_unk0x00975e80 & 4) {
			mesh = FUN_00426100(g_unk0x00975e44[27].unk0x04, 0);
			pTextures = FUN_00426120(g_unk0x00975e44[27].unk0x04, 0);
			pObject = FUN_00711cd6(4, mesh, pTextures);
			pThis->unk0x1c = pObject;
			if (pObject) {
				FUN_004232a3(a->unk0x08, 4, 0.0f);
				pThis->unk0x18 = 3;
				found = 1;
			}
		}
		else if (g_unk0x00975e80 & 8) {
			mesh = FUN_00426100(g_unk0x00975e44[25].unk0x04, 0);
			pTextures = FUN_00426120(g_unk0x00975e44[25].unk0x04, 0);
			pObject = FUN_00711cd6(8, mesh, pTextures);
			pThis->unk0x1c = pObject;
			if (pObject) {
				FUN_004232a3(a->unk0x08, 9, 0.0f);
				pThis->unk0x18 = 3;
				found = 1;
			}
		}
		else if (g_unk0x00975e80 & 1) {
			mesh = FUN_00426100(g_unk0x00975e44[28].unk0x04, 0);
			pTextures = FUN_00426120(g_unk0x00975e44[28].unk0x04, 0);
			pObject = FUN_00711cd6(2, mesh, pTextures);
			pThis->unk0x1c = pObject;
			if (pObject) {
				FUN_004232a3(a->unk0x08, 8, 0.0f);
				pThis->unk0x18 = 3;
				found = 1;
			}
		}
		else if (g_unk0x00975e80 & 2) {
			mesh = FUN_00426100(g_unk0x00975e44[26].unk0x04, 0);
			pTextures = FUN_00426120(g_unk0x00975e44[26].unk0x04, 0);
			pObject = FUN_00711cd6(1, mesh, pTextures);
			pThis->unk0x1c = pObject;
			if (pObject) {
				FUN_004232a3(a->unk0x08, 6, 0.0f);
				pThis->unk0x18 = 3;
				found = 1;
			}
		}
		break;
	case 3:
		bEnded = FUN_0042336a(a->unk0x08, 1.0f);
		frame = (int) FUN_0042333f(a->unk0x08);
		if (frame > 16.0f && !pThis->unk0x1c->unk0x04) {
			switch (pThis->unk0x1c->unk0x08) {
			case 1:
				FUN_0042a1a0(g_unk0x05d502b8);
				break;
			case 2:
				FUN_0042a1a0(g_unk0x05d502fc);
				break;
			case 4:
				FUN_0042a1a0(g_unk0x05d502f0);
				break;
			case 8:
				FUN_0042a1a0(g_unk0x05d50294);
				break;
			}
			pThis->unk0x1c->unk0x04 = 1;
		}
		if (frame < 25.0f && bEnded != 2)
			found = 1;
		if (bEnded == 2) {
			pThis->unk0x18 = 4;
			FUN_004232a3(a->unk0x08, 7, 0.0f);
		}
		break;
	case 4:
		frame = (int) FUN_0042333f(a->unk0x08);
		if (frame < 14.0f)
			bEnded = FUN_0042336a(a->unk0x08, 1.0f);
		if (g_unk0x00975e80 & 0x80)
			pThis->unk0x18 = 5;
		break;
	case 5: {
		int side;

		bEnded = FUN_0042336a(a->unk0x08, 1.0f);
		frame = (int) FUN_0042333f(a->unk0x08);
		side = 0;
		if (g_unk0x00975e7c & 1 || g_unk0x00975e88.unk0x04 < -20)
			side--;
		if (g_unk0x00975e7c & 2 || g_unk0x00975e88.unk0x04 > 20)
			side++;
		if (frame >= 18.0f) {
			FUN_00711b8c(pThis->unk0x1c, side);
			pThis->unk0x1c = NULL;
		}
		if (bEnded == 2)
			pThis->unk0x18 = 6;
		break;
	}
	case 6:
		pThis->unk0x18 = 2;
		pThis->unk0x20 = 60.0f;
		break;
	}
	FUN_00711a20(&a->unk0x0c, found, 1);
	return 1;
}

// FUNCTION: ISLAND2 0x007122ec
int FUN_007122ec(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00711d62* pThis = (struct sUnk00711d62*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00712306
int FUN_00712306(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00711d62* pThis = (struct sUnk00711d62*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved00711d62[] = {
	FILE_PART(0x18, struct sUnk00711d62, unk0x18),
	FILE_POINTER(0x1c, struct sUnk00711d62, unk0x1c)
};

// FUNCTION: ISLAND2 0x00712342
int FUN_00712342(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00711d62* pThis = (struct sUnk00711d62*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x24, saved00711d62, PART_COUNT(saved00711d62));
}

// FUNCTION: ISLAND2 0x00712367
int FUN_00712367(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00711d62* pThis = (struct sUnk00711d62*) a;

	LoadLayout(pThis, b, 0x24, saved00711d62, PART_COUNT(saved00711d62));
	return 1;
}

// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x007123a0
struct sUnk0041abfe* FUN_007123a0(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00711d62* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk00711d62*) FUN_0041c028(sizeof(struct sUnk00711d62), 1, FILE_NAME, 542);
		pThis->unk0x00.unk0x04 = &g_unk0x0090a1d0;
	}
	else
		pThis = (struct sUnk00711d62*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	g_unk0x05d5033c = pThis;
	pThis->unk0x18 = 0;
	pThis->unk0x1c = NULL;
	pThis->unk0x20 = 0.0f;
	FUN_004232a3(a->unk0x08, 4, 0.0f);
	FUN_00711a20(&a->unk0x0c, 0, 0);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0071246d
int FUN_0071246d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00711d62* pThis = (struct sUnk00711d62*) b;

	FUN_0041c050(b);
	return 1;
}
