#include <math.h>
#include <string.h>

#include "Common/Z41MAP/c_hdrs/citizen.h"
#include "Common/Z41MAP/c_hdrs/GameLoop.h"
#include "Common/Z41MAP/c_hdrs/Papa.h"
#include "Common/Z41MAP/c_hdrs/unk0070ed00.h"
#include "DrawHUD.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z41MAP\\c_src\\Papa.c"

struct sUnk0041af55 g_unk0x00909d00 = {FUN_0070db99, FUN_0070e68b, FUN_0070eca8, FUN_0070e6a5, FUN_0070eaa4, FUN_0070ea7f};
int g_unk0x00909d18[5] = {2, 3, 4, 4, 4};
struct Vector3 g_unk0x00909d30 = {-0.3f, -1.0f, 0.3f};
float g_unk0x00909d3c = DEGREES(126);
struct sUnk0070db99* g_unk0x05d50270;
float g_unk0x05d50274;
int g_unk0x05d50278;

// FUNCTION: ISLAND2 0x0070daa0
int FUN_0070daa0(struct sUnk0070db99* a)
{
	int j;
	int i;
	int count;

	count = g_unk0x00909d18[a->unk0x1c];
	a->unk0x94 = count;
	for (i = 0; i < 4; i++) {
		if (i < count) {
			j = (int) FUN_004209ae(4.0f);
			a->unk0x98[i].unk0x00 = 1 << j;
			a->unk0x98[i].unk0x08 = 1;
			g_unk0x05d3fde0.unk0x42c.unk0x08[i].unk0x00 = j;
		}
		else {
			a->unk0x98[i].unk0x00 = -1;
			a->unk0x98[i].unk0x08 = 0;
			g_unk0x05d3fde0.unk0x42c.unk0x08[i].unk0x00 = -1;
		}
	}
	return count;
}

// Unused space: 132 bytes, here rot, spin and flag.
// FUNCTION: ISLAND2 0x0070db99
int FUN_0070db99(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct Matrix4 rot;
	int nResult;
	struct sUnk0070db99* pThis = (struct sUnk0070db99*) b;
	float nextAngle;
	struct Matrix4 spin;
	struct Matrix4 rotation;
	struct Matrix4* matrix;
	int j;
	int mismatch;
	int ended;
	int current;
	float angle;
	int flag;
	int count;

	ended = FUN_0042336a(a->unk0x08, 1.0f);
	current = (int) FUN_0042333f(a->unk0x08);
	FUN_00422878(&rotation);
	FUN_00422b16(&rotation, g_unk0x00909d3c);
	COPY_VECTOR(rotation, g_unk0x00909d30);
	if (ended)
		FUN_0042a1a0(g_unk0x05d502a8);
	nResult = FUN_0042367a(g_unk0x00975e44[3].unk0x08, &g_unk0x00975e44[3].unk0x0c);
	matrix = FUN_00423822(g_unk0x00975e44[3].unk0x08);
	FUN_004225e5(&pThis->unk0x38, &matrix[14], &rotation);
	switch (g_unk0x05d50270->unk0x18) {
	case 0:
		pThis->unk0x18 = 1;
		break;
	case 1:
		if (FUN_0070f714()) {
			FUN_0070daa0(pThis);
			pThis->unk0xc8 = 12.0f;
			pThis->unk0x84 = 0;
			pThis->unk0x90 = 0;
			pThis->unk0x18 = 2;
		}
		break;
	case 2:
		pThis->unk0x30 = (float) (sin(pThis->unk0x34) * 3.0f);
		angle = pThis->unk0x8c;
		nextAngle = PER_FRAME(angle) + pThis->unk0x34;
		if (nextAngle < -PI)
			nextAngle += 2 * PI;
		else if (nextAngle > PI)
			nextAngle -= 2 * PI;
		if (((nextAngle < 0.0f && pThis->unk0x34 >= 0.0f) || (nextAngle >= 0.0f && pThis->unk0x34 < 0.0f)) && !((int) FUN_004209ae(FUN_0041df61()) & 1)) {
			pThis->unk0x18 = 3;
			pThis->unk0x78 = 1;
		}
		pThis->unk0x34 = nextAngle;
		pThis->unk0x24.x = pThis->unk0x30;
		pThis->unk0xc8 -= PER_FRAME(0.005f);
		if (pThis->unk0xc8 < 0.0f)
			pThis->unk0xc8 = 0.0f;
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = pThis->unk0xc8;
		break;
	case 3:
		pThis->unk0x30 = (float) (sin(pThis->unk0x34) * 0.75f);
		angle = pThis->unk0x8c;
		nextAngle = pThis->unk0x34;
		for (j = 0; j < 4; j++) {
			nextAngle += PER_FRAME(angle);
			if (nextAngle < -PI)
				nextAngle += 2 * PI;
			else if (nextAngle > PI)
				nextAngle -= 2 * PI;
			if ((nextAngle < 0.0f && pThis->unk0x34 >= 0.0f) || (nextAngle >= 0.0f && pThis->unk0x34 < 0.0f)) {
				pThis->unk0x18 = 2;
				pThis->unk0x78 = 0;
				break;
			}
		}
		pThis->unk0x34 = nextAngle;
		pThis->unk0x24.x = pThis->unk0x30;
		pThis->unk0xc8 -= PER_FRAME(0.005f);
		if (pThis->unk0xc8 < 0.0f)
			pThis->unk0xc8 = 0.0f;
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = pThis->unk0xc8;
		break;
	case 4:
		g_unk0x05d50274 = FUN_004209ae(4.0f);
		if (g_unk0x05d50274 <= 1.0f) {
			g_unk0x05d50274 = FUN_004209ae(3.0f);
			if (g_unk0x05d50274 <= 1.0f)
				FUN_00421c4d(g_unk0x05d502a0, "OGSGMP08", &g_unk0x05d5025c);
			else if (g_unk0x05d50274 <= 2.0f)
				FUN_00421c4d(g_unk0x05d502a0, "OGSGMP09", &g_unk0x05d5025c);
			else
				FUN_00421c4d(g_unk0x05d502a0, "OGSGMP10", &g_unk0x05d5025c);
			FUN_0041dd01(g_unk0x05d5025c, -1);
		}
		FUN_004232a3(a->unk0x08, 13, 0.0f);
		pThis->unk0x18 = 5;
		pThis->unk0xc8 -= PER_FRAME(0.005f);
		if (pThis->unk0xc8 < 0.0f)
			pThis->unk0xc8 = 0.0f;
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = pThis->unk0xc8;
		break;
	case 5:
		if (ended) {
			pThis->unk0x18 = pThis->unk0x78 ? 3 : 2;
			FUN_004232a3(a->unk0x08, 10, 0.0f);
			FUN_004299c0(pThis->unk0x88, 1, 1, 1);
		}
		pThis->unk0xc8 -= PER_FRAME(0.005f);
		if (pThis->unk0xc8 < 0.0f)
			pThis->unk0xc8 = 0.0f;
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = pThis->unk0xc8;
		break;
	case 6:
		mismatch = 0;
		pThis->unk0xcc += 250;
		for (j = 0; j < pThis->unk0x94; j++) {
			if (pThis->unk0x98[j].unk0x04 != pThis->unk0x98[j].unk0x00)
				mismatch = 1;
		}
		if (!mismatch) {
			pThis->unk0xcc += (int) pThis->unk0xc8 * 100 >> 1;
			count = (int) FUN_004209ae(FUN_0041df61()) % 5;
			if (count < 3)
				FUN_0042a1a0(g_unk0x05d502ac);
			else
				FUN_0042a1a0(g_unk0x05d50298);
		}
		pThis->unk0x1c++;
		pThis->unk0x18 = 7;
		FUN_004232a3(a->unk0x08, 5, 0.0f);
		break;
	case 7:
		if (current >= 24.0f) {
			FUN_0070f66c();
			pThis->unk0x20 = 0;
			pThis->unk0x84 = 0;
			pThis->unk0x18 = 8;
		}
		break;
	case 8:
		if (pThis->unk0x1c >= 5) {
			if (ended) {
				pThis->unk0x18 = 9;
				FUN_004232a3(g_unk0x00975e44[1].unk0x08, 1, 0.0f);
				FUN_004232a3(g_unk0x00975e44[2].unk0x08, 1, 0.0f);
			}
		}
		else {
			if (current >= 62.0f) {
				pThis->unk0xd4[pThis->unk0x1c - 1]->unk0x60 &= ~2;
				pThis->unk0x20 = 1;
			}
			if (ended == 2) {
				FUN_004232a3(a->unk0x08, 10, 0.0f);
				g_unk0x05d50270->unk0x18 = 1;
				pThis->unk0x8c += 0.0075f;
				pThis->unk0x20 = 1;
			}
		}
		break;
	case 9:
		g_unk0x05d50270->unk0x18 = 10;
		g_unk0x05d50270->unk0xd0 = FUN_0070e5bb(pThis->unk0xcc);
		break;
	case 10:
		if (ended)
			FUN_004232a3(a->unk0x08, 10, 0.0f);
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0070e5bb
int FUN_0070e5bb(int a)
{
	int status;
	int place;
	int value;

	status = FUN_00411495(218);
	if (a > 7500)
		place = 3;
	else if (a > 5000)
		place = 2;
	else if (a > 2500)
		place = 1;
	else
		place = 0;
	value = FUN_00411495(63);
	if (place > value) {
		value = place;
		FUN_004114b7(63, value);
	}
	g_unk0x05d5026c = value ? 1 : 2;
	if (a > status) {
		status = a;
		FUN_004114b7(218, status);
	}
	return place;
}

// FUNCTION: ISLAND2 0x0070e68b
int FUN_0070e68b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0070db99* pThis = (struct sUnk0070db99*) b;

	return 1;
}

// Unused space: 64 bytes, here turned.
// FUNCTION: ISLAND2 0x0070e6a5
int FUN_0070e6a5(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0070db99* pThis = (struct sUnk0070db99*) b;
	struct Vector3 pos;
	void* mesh;
	void* pTextures;
	struct Matrix4 turned;
	struct Matrix4 mat;

	g_unk0x05d50278++;
	FUN_00422878(&a->unk0x0c);
	COPY_VECTOR(a->unk0x0c, pThis->unk0x24);
	FUN_0042b080(a, b, c, d);
	if (!(a->unk0x60 & 1))
		return 1;
	if (pThis->unk0x20) {
		mesh = FUN_00426100(g_unk0x00975e44[14].unk0x04, 0);
		pTextures = FUN_00426120(g_unk0x00975e44[14].unk0x04, 0);
		FUN_00426140(mesh, &pThis->unk0x38, pTextures, 0);
		COPY_VECTOR(pos, pThis->unk0x38);
		mat = pThis->unk0x38;
		pos.z -= 0.1f;
		if (pThis->unk0x84 & 4) {
			mesh = FUN_00426100(g_unk0x00975e44[29].unk0x04, 0);
			pTextures = FUN_00426120(g_unk0x00975e44[29].unk0x04, 0);
			pos.z -= 0.1f;
			COPY_VECTOR(mat, pos);
			FUN_00426140(mesh, &mat, pTextures, 0);
		}
		if (pThis->unk0x84 & 8) {
			mesh = FUN_00426100(g_unk0x00975e44[30].unk0x04, 0);
			pTextures = FUN_00426120(g_unk0x00975e44[30].unk0x04, 0);
			pos.z -= 0.05f;
			COPY_VECTOR(mat, pos);
			FUN_00426140(mesh, &mat, pTextures, 0);
		}
		if (pThis->unk0x84 & 2) {
			mesh = FUN_00426100(g_unk0x00975e44[31].unk0x04, 0);
			pTextures = FUN_00426120(g_unk0x00975e44[31].unk0x04, 0);
			pos.z -= 0.05f;
			COPY_VECTOR(mat, pos);
			FUN_00426140(mesh, &mat, pTextures, 0);
		}
		if (pThis->unk0x84 & 1) {
			mesh = FUN_00426100(g_unk0x00975e44[32].unk0x04, 0);
			pTextures = FUN_00426120(g_unk0x00975e44[32].unk0x04, 0);
			pos.z -= 0.05f;
			COPY_VECTOR(mat, pos);
			FUN_00426140(mesh, &mat, pTextures, 0);
		}
	}
	return 1;
}

static const struct FilePart saved0070db99[] = {
	FILE_PART(0x18, struct sUnk0070db99, unk0x18),
	FILE_POINTER(0xd4, struct sUnk0070db99, unk0xd4)
};

// FUNCTION: ISLAND2 0x0070ea7f
int FUN_0070ea7f(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0070db99* pThis = (struct sUnk0070db99*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0xd8, saved0070db99, PART_COUNT(saved0070db99));
}

// FUNCTION: ISLAND2 0x0070eaa4
int FUN_0070eaa4(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0070db99* pThis = (struct sUnk0070db99*) a;

	LoadLayout(pThis, b, 0xd8, saved0070db99, PART_COUNT(saved0070db99));
	return 1;
}

// FUNCTION: ISLAND2 0x0070eae0
struct sUnk0041abfe* FUN_0070eae0(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0070eae0* pData = (struct sUnk0070eae0*) b;
	struct sUnk0070db99* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk0070db99*) FUN_0041c028(sizeof(struct sUnk0070db99), 1, FILE_NAME, 643);
		pThis->unk0x00.unk0x04 = &g_unk0x00909d00;
	}
	else
		pThis = (struct sUnk0070db99*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	g_unk0x05d50270 = pThis;
	pThis->unk0x24.x = 0.0f;
	pThis->unk0x24.y = 0.0f;
	pThis->unk0x24.z = 0.0f;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x18 = 0;
	pThis->unk0x1c = 0;
	pThis->unk0x80 = 0;
	pThis->unk0x20 = 1;
	pThis->unk0x84 = 0;
	pThis->unk0xcc = 0;
	pThis->unk0xd4 = pData->unk0x00;
	pThis->unk0x78 = 0;
	for (i = 0; i < 5; i++) {
		if (pThis->unk0xd4[i])
			pThis->unk0xd4[i]->unk0x60 |= 2;
	}
	for (i = 0; i < 4; i++) {
		pThis->unk0x98[i].unk0x00 = -1;
		pThis->unk0x98[i].unk0x08 = 0;
	}
	pThis->unk0x8c = 0.015f;
	FUN_004232a3(a->unk0x08, 10, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0070eca8
int FUN_0070eca8(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0070db99* pThis = (struct sUnk0070db99*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0070ecd8
int FUN_0070ecd8()
{
	return 1;
}

// FUNCTION: ISLAND2 0x0070ece2
int FUN_0070ece2()
{
	return g_unk0x05d50270->unk0x18 == 2;
}
