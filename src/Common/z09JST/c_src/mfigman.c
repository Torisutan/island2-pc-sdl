#include <math.h>
#include <string.h>

#include "Common/z09JST/c_hdrs/JSTGame.h"
#include "Common/z09JST/c_hdrs/mfigman.h"
#include "DrawHUD.h"
#include "F_CurveMgr.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z09JST\\c_src\\mfigman.c"

struct Vector3 g_unk0x008e4b70 = {184.0f, 24.0f, -96.0f};
int g_unk0x008e4b7c = 5;
struct Vector3 g_unk0x008e4b80[8] = {
	{25.0f, 21.3f, -80.0f},
	{28.0f, 30.0f, -120.0f},
	{55.0f, 30.0f, -120.0f},
	{95.0f, 30.0f, -120.0f},
};
float g_unk0x008e4be0 = 1.0f;
int g_unk0x008e4be4 = 150;
int g_unk0x008e4be8 = 150;
float g_unk0x008e4bec = 0.99f;
float g_unk0x008e4bf0 = 0.4f;
struct Vector3 g_unk0x008e4bf8 = {-5.0f, 8.35f, -12.5f};
struct sUnk008e4c04 g_unk0x008e4c04[19] = {
	{{7, 7, 7, 116}},
	{{2, 2, 2, 170}},
	{{6, 6, 6, 152}},
	{{1, 1, 1, 153}},
	{{3, 3, 3, 187}},
	{{6, 6, 6, 194}},
	{{4, 4, 4, 143}},
	{{13, 13, 13, 146}},
	{{8, 8, 8, 189}},
	{{5, 5, 5, 222}},
	{{9, 9, 9, 213}},
	{{3, 3, 3, 214}},
	{{3, 3, 3, 192}},
	{{3, 3, 3, 191}},
	{{7, 7, 7, 36}},
	{{3, 3, 3, 187}},
	{{3, 3, 3, 193}},
	{{5, 5, 5, 222}},
	{{11, 11, 11, 188}},
};
struct sUnk008e4c04 g_unk0x008e4d34[19] = {
	{{7, 7, 115, 0}},
	{{2, 2, 115, 0}},
	{{6, 6, 152, 0}},
	{{1, 1, 153, 0}},
	{{3, 3, 158, 0}},
	{{3, 3, 194, 0}},
	{{3, 3, 158, 0}},
	{{3, 3, 158, 0}},
	{{3, 3, 158, 0}},
	{{3, 3, 158, 0}},
	{{3, 3, 158, 0}},
	{{3, 3, 158, 0}},
	{{3, 3, 192, 0}},
	{{3, 3, 191, 0}},
	{{7, 7, 36, 0}},
	{{3, 3, 214, 0}},
	{{3, 3, 193, 0}},
	{{10, 10, 154, 0}},
	{{12, 12, 156, 0}},
};
int g_unk0x05d4d9cc;

// FUNCTION: ISLAND2 0x005f1b30
void FUN_005f1b30()
{
	g_unk0x05d4d9cc = FUN_00881e20(g_unk0x008e4b80, g_unk0x008e4b7c, 0, 1);
}

// FUNCTION: ISLAND2 0x005f1b58
void FUN_005f1b58(int a, float b, struct sUnk00424c9c* c)
{
	FUN_00882160(a, b, &c->unk0x00, 0, 0);
}

// FUNCTION: ISLAND2 0x005f1b7c
void FUN_005f1b7c()
{
	struct sUnk00424c9c* pCamera;
	struct Vector3 to;
	float angle;

	angle = 0.25f;
	pCamera = &g_unk0x009ccb18;
	pCamera->unk0x0c = g_unk0x05d4d840->unk0xb4;
	pCamera->unk0x00 = g_unk0x05d4d840->unk0xa8;
	to.x = g_unk0x05d4d840->unk0x90.x - g_unk0x05d4d840->unk0xa8.x;
	to.y = g_unk0x05d4d840->unk0x90.y - g_unk0x05d4d840->unk0xa8.y;
	to.z = g_unk0x05d4d840->unk0x90.z - g_unk0x05d4d840->unk0xa8.z;
	to.x *= angle;
	to.y *= angle;
	to.z *= angle;
	g_unk0x05d4d840->unk0xa8.x += to.x;
	g_unk0x05d4d840->unk0xa8.y += to.y;
	g_unk0x05d4d840->unk0xa8.z += to.z;
	to.x = g_unk0x05d4d840->unk0x9c.x - g_unk0x05d4d840->unk0xb4.x;
	to.y = g_unk0x05d4d840->unk0x9c.y - g_unk0x05d4d840->unk0xb4.y;
	to.z = g_unk0x05d4d840->unk0x9c.z - g_unk0x05d4d840->unk0xb4.z;
	to.x *= angle;
	to.y *= angle;
	to.z *= angle;
	g_unk0x05d4d840->unk0xb4.x += to.x;
	g_unk0x05d4d840->unk0xb4.y += to.y;
	g_unk0x05d4d840->unk0xb4.z += to.z;
}

// FUNCTION: ISLAND2 0x005f1d59
void FUN_005f1d59()
{
	struct sUnk00424c9c* camera;
	struct Matrix4* turned;
	struct Matrix4* mat;

	camera = &g_unk0x009ccb18;
	mat = FUN_005f2c61(g_unk0x05d4da1c);
	FUN_00422772(&g_unk0x05d4d840->unk0x90, mat, &g_unk0x008e4bf8);
	g_unk0x05d4d840->unk0xa8 = g_unk0x05d4d840->unk0x90;
	turned = FUN_005f2c76(g_unk0x05d4da20, 10);
	mat = FUN_005f2c61(g_unk0x05d4da20);
	FUN_00422772(&g_unk0x05d4d840->unk0x9c, mat, (struct Vector3*) &turned->x);
	g_unk0x05d4d840->unk0xb4 = g_unk0x05d4d840->unk0x9c;
	camera->unk0x0c = g_unk0x05d4d840->unk0xb4;
	camera->unk0x00 = g_unk0x05d4d840->unk0xa8;
}

// Unused space: 128 bytes, here rot and loop.
// FUNCTION: ISLAND2 0x005f1e8b
void FUN_005f1e8b(int a)
{
	struct Matrix4 rot;
	struct Vector3 pos;
	struct sUnk00424c9c* pCam;
	float duration;
	struct Matrix4* mTurn;
	struct Matrix4* local;
	struct Vector3 here;
	struct Matrix4* transform;
	float length;
	struct Matrix4 loop;
	struct Matrix4 mat2;
	struct Vector3 opponent;
	struct Vector3 first;

	pCam = &g_unk0x009ccb18;
	switch (a) {
	case 0:
		if (g_unk0x05d4d840->unk0x54 == 1) {
			FUN_008820c0(g_unk0x05d4d9cc);
			g_unk0x05d4d840->unk0x54 = 0;
		}
		local = FUN_005f2c61(g_unk0x05d4da1c);
		FUN_00422772(&g_unk0x05d4d840->unk0x90, local, &g_unk0x008e4bf8);
		g_unk0x05d4d840->unk0x90.y = 20.0f;
		g_unk0x05d4d840->unk0x90.z -= 3.2f;
		g_unk0x05d4d840->unk0x90.z += g_unk0x05d3fde0.unk0x3a8.unk0x80 / 15.0f;
		transform = FUN_005f2c76(g_unk0x05d4da20, 10);
		local = FUN_005f2c61(g_unk0x05d4da20);
		FUN_004225e5(&mat2, local, transform);
		COPY_VECTOR(g_unk0x05d4d840->unk0x9c, mat2);
		FUN_005f1b7c();
		g_unk0x008e4be0 = 1.0f;
		g_unk0x008e4be8 = g_unk0x008e4be4;
		break;
	case 1:
		if (!g_unk0x05d4d840->unk0x54) {
			g_unk0x05d4d840->unk0xe0 = 0.0f;
			length = (g_unk0x05d4d840->unk0x78.x - g_unk0x05d4d840->unk0x60.x) * 0.5f;
			duration = DIVIDED(length, g_unk0x05d4d840->unk0xcc);
			g_unk0x05d4d840->unk0xdc = 1.0f / duration;
			COPY_VECTOR(first, g_unk0x05d4da1c->unk0x50[0]->unk0x0c);
			COPY_VECTOR(opponent, g_unk0x05d4da20->unk0x50[0]->unk0x0c);
			here.x = first.x - opponent.x;
			here.y = first.y - opponent.y;
			here.z = first.z - opponent.z;
			here.x *= 0.5f;
			here.y *= 0.5f;
			here.z *= 0.5f;
			g_unk0x008e4b80[g_unk0x008e4b7c - 1].x = here.x + g_unk0x008e4b70.x;
			g_unk0x008e4b80[g_unk0x008e4b7c - 1].y = here.y + g_unk0x008e4b70.y;
			g_unk0x008e4b80[g_unk0x008e4b7c - 1].z = here.z + g_unk0x008e4b70.z;
			a = 2;
			FUN_005f1b30();
			g_unk0x05d4d840->unk0x54 = 1;
		}
		else {
			FUN_005f1b58(g_unk0x05d4d9cc, g_unk0x05d4d840->unk0xe0, pCam);
			COPY_VECTOR(first, g_unk0x05d4da1c->unk0x50[0]->unk0x0c);
			COPY_VECTOR(opponent, g_unk0x05d4da20->unk0x50[0]->unk0x0c);
			here.x = first.x - opponent.x;
			here.y = first.y - opponent.y;
			here.z = first.z - opponent.z;
			here.x *= g_unk0x008e4bf0;
			here.y *= g_unk0x008e4bf0;
			here.z *= g_unk0x008e4bf0;
			pCam->unk0x0c.x = first.x - here.x;
			pCam->unk0x0c.y = first.y - here.y;
			pCam->unk0x0c.z = first.z - here.z;
			pCam->unk0x0c.y += 6.4f;
			if (g_unk0x05d4d840->unk0xe0 < 1.0f)
				g_unk0x05d4d840->unk0xe0 += PER_FRAME(g_unk0x05d4d840->unk0xdc);
		}
		break;
	case 3:
		COPY_VECTOR(pCam->unk0x0c, g_unk0x05d4da20->unk0x50[2]->unk0x0c);
		break;
	case 9:
		COPY_VECTOR(pCam->unk0x0c, g_unk0x05d4da1c->unk0x50[3]->unk0x0c);
		pCam->unk0x0c.y += 8.0f;
		pCam->unk0x00.z = -68.0f;
		if (pCam->unk0x00.x < 240.0f)
			pCam->unk0x00.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		break;
	case 4:
		COPY_VECTOR(pCam->unk0x0c, g_unk0x05d4da20->unk0x50[2]->unk0x0c);
		break;
	case 5:
		mTurn = FUN_00423858(g_unk0x00975e44[15].unk0x08, 0);
		COPY_VECTOR(pos, g_unk0x00975e44[15].unk0x0c);
		mTurn->x = pos.x + 64.0f;
		mTurn->y += mTurn->y;
		COPY_VECTOR(pCam->unk0x0c, *mTurn);
		break;
	case 10:
		mTurn = FUN_00423858(g_unk0x00975e44[11].unk0x08, 0);
		COPY_VECTOR(pos, g_unk0x00975e44[11].unk0x0c);
		mTurn->x = pos.x + 200.0f;
		mTurn->y += mTurn->y;
		COPY_VECTOR(pCam->unk0x0c, *mTurn);
		if (pCam->unk0x00.z < -75.0f) {
			pCam->unk0x00.z += PER_FRAME(0.3f);
			pCam->unk0x00.x -= PER_FRAME(0.3f);
		}
		break;
	case 6:
		COPY_VECTOR(pCam->unk0x0c, g_unk0x05d4da1c->unk0x50[3]->unk0x0c);
		pCam->unk0x0c.y += 8.0f;
		pCam->unk0x00.y = 24.8f;
		if (pCam->unk0x00.x < 245.0f)
			pCam->unk0x00.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		break;
	case 11:
		COPY_VECTOR(pCam->unk0x0c, g_unk0x05d4da20->unk0x50[2]->unk0x0c);
		pCam->unk0x0c.y += 4.0f;
		pCam->unk0x00.y = 24.8f;
		if (pCam->unk0x00.x > 50.0f)
			pCam->unk0x00.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f) * 0.5f;
		break;
	case 7:
		COPY_VECTOR(pCam->unk0x0c, g_unk0x05d4da20->unk0x50[2]->unk0x0c);
		pCam->unk0x0c.y += 8.0f;
		break;
	case 8:
		if (pCam->unk0x00.x < 170.0f)
			pCam->unk0x00.x += PER_FRAME(0.55f);
		break;
	case 12:
		COPY_VECTOR(pCam->unk0x0c, g_unk0x05d4da1c->unk0x50[3]->unk0x0c);
		pCam->unk0x0c.y += 8.0f;
		break;
	case 13:
		if (pCam->unk0x00.x > 60.0f) {
			pCam->unk0x00.x -= PER_FRAME(0.55f);
			pCam->unk0x00.z += PER_FRAME(0.6f);
		}
		break;
	case 14:
		pCam->unk0x00.x = 120.0f;
		pCam->unk0x00.y = 20.0f;
		pCam->unk0x00.z = -82.0f;
		COPY_VECTOR(pCam->unk0x0c, g_unk0x00975e44[19].unk0x0c);
		pCam->unk0x0c.y -= 16.0f;
		pCam->unk0x0c.x += (float) (sin(g_unk0x05d4d840->unk0x40) * pCam->unk0x0c.x);
		pCam->unk0x0c.z -= (float) (cos(g_unk0x05d4d840->unk0x40) * pCam->unk0x0c.z);
		break;
	case 15:
		COPY_VECTOR(pCam->unk0x0c, g_unk0x00975e44[22].unk0x0c);
		break;
	}
}

// FUNCTION: ISLAND2 0x005f2a10
struct sUnk005f2a10* FUN_005f2a10(struct sUnk008e4c04* a, struct Vector3* b, struct Vector3* c)
{
	struct sUnk005f2a10* actor;

	actor = (struct sUnk005f2a10*) FUN_0041c028(sizeof(struct sUnk005f2a10), 1, FILE_NAME, 232);
	memset(actor, 0, sizeof(struct sUnk005f2a10));
	actor->unk0x70 = a;
	actor->unk0x04 = c;
	actor->unk0x00 = b;
	return actor;
}

// FUNCTION: ISLAND2 0x005f2a6f
void FUN_005f2a6f(struct sUnk005f2a10* a, struct sUnk008e4c04* b, struct Vector3* c, struct Vector3* d)
{
	memset(a, 0, sizeof(struct sUnk005f2a10));
	a->unk0x70 = b;
	a->unk0x04 = d;
	a->unk0x00 = c;
}

// FUNCTION: ISLAND2 0x005f2aa5
void FUN_005f2aa5(struct sUnk005f2a10* a)
{
	FUN_0041c050(a);
}

// FUNCTION: ISLAND2 0x005f2abd
void FUN_005f2abd(struct sUnk005f2a10* a, struct sUnk00401b8e* b)
{
	a->unk0x50[a->unk0x2c] = b;
	a->unk0x2c++;
}

// FUNCTION: ISLAND2 0x005f2ae1
void FUN_005f2ae1(struct sUnk005f2a10* a, int b, struct sUnk00401b8e** c, int d)
{
	unsigned int i;

	a->unk0x2c = b;
	a->unk0x08 = 1;
	for (i = 0; i < a->unk0x2c; i++) {
		if (a->unk0x50[i])
			a->unk0x50[i]->unk0x60 &= ~2;
		a->unk0x50[i] = c[i];
		a->unk0x30[i] = a->unk0x70[d].unk0x00[i];
		FUN_004232a3(a->unk0x50[i]->unk0x08, a->unk0x30[i], 0.0f);
		a->unk0x50[i]->unk0x60 |= 2;
	}
}

// FUNCTION: ISLAND2 0x005f2bd4
void FUN_005f2bd4(struct sUnk005f2a10* a, int b, struct sUnk00401b8e* c)
{
	a->unk0x50[b] = c;
}

// FUNCTION: ISLAND2 0x005f2be6
void FUN_005f2be6(struct sUnk005f2a10* a, int b)
{
	unsigned int i;

	for (i = 0; i < a->unk0x2c; i++) {
		a->unk0x30[i] = a->unk0x70[b].unk0x00[i];
		FUN_004232a3(a->unk0x50[i]->unk0x08, a->unk0x30[i], 0.0f);
	}
}

// FUNCTION: ISLAND2 0x005f2c61
struct Matrix4* FUN_005f2c61(struct sUnk005f2a10* a)
{
	return &a->unk0x50[a->unk0x2c - 1]->unk0x0c;
}

// FUNCTION: ISLAND2 0x005f2c76
struct Matrix4* FUN_005f2c76(struct sUnk005f2a10* a, int b)
{
	struct Matrix4* matrix;
	struct Matrix4 local;
	struct sUnk00401b8e* pActor;
	int loop;

	pActor = a->unk0x50[a->unk0x2c - 1];
	FUN_00422878(&local);
	loop = FUN_0042367a(pActor->unk0x08, &local);
	matrix = FUN_00423822(pActor->unk0x08);
	return &matrix[b];
}

// FUNCTION: ISLAND2 0x005f2cea
void FUN_005f2cea(struct sUnk005f2a10* a, int b)
{
	a->unk0x08 = b;
}

// FUNCTION: ISLAND2 0x005f2cf8
int FUN_005f2cf8(float* a, struct sUnk005f2a10* b, float c, char d)
{
	unsigned int i;
	int ended;
	struct sUnk00401b8e* other;

	other = b->unk0x50[0];
	FUN_004221e4(&other->unk0x0c, b->unk0x04->x, b->unk0x04->y, b->unk0x04->z, b->unk0x00->x, b->unk0x00->y, b->unk0x00->z);
	ended = FUN_0042336a(other->unk0x08, c);
	*a = FUN_0042333f(other->unk0x08);
	for (i = 1; i < b->unk0x2c - 1; i++) {
		b->unk0x50[i]->unk0x0c = other->unk0x0c;
		FUN_0042324d(b->unk0x50[i]->unk0x08, *a);
	}
	if (b->unk0x08) {
		b->unk0x50[i]->unk0x0c = other->unk0x0c;
		FUN_0042324d(b->unk0x50[i]->unk0x08, *a);
	}
	else {
		ended = FUN_0042336a(b->unk0x50[i]->unk0x08, c);
		if (ended == 2 && !d)
			FUN_0042324d(b->unk0x50[i]->unk0x08, FUN_00423353(b->unk0x50[i]->unk0x08) - 1.0f);
	}
	return ended;
}

// FUNCTION: ISLAND2 0x005f2e9b
int FUN_005f2e9b(float* a, struct sUnk005f2a10* b, float c)
{
	unsigned int i;
	int loop;
	struct sUnk00401b8e* pOther;

	pOther = b->unk0x50[0];
	FUN_004221e4(&pOther->unk0x0c, b->unk0x04->x, b->unk0x04->y, b->unk0x04->z, b->unk0x00->x, b->unk0x00->y, b->unk0x00->z);
	loop = FUN_0042324d(pOther->unk0x08, c);
	*a = FUN_0042333f(pOther->unk0x08);
	for (i = 1; i < b->unk0x2c - 1; i++) {
		b->unk0x50[i]->unk0x0c = pOther->unk0x0c;
		FUN_0042324d(b->unk0x50[i]->unk0x08, *a);
	}
	if (b->unk0x08) {
		b->unk0x50[i]->unk0x0c = pOther->unk0x0c;
		FUN_0042324d(b->unk0x50[i]->unk0x08, *a);
	}
	else {
		loop = FUN_0042324d(b->unk0x50[i]->unk0x08, c);
		if (loop == 2)
			FUN_0042324d(b->unk0x50[i]->unk0x08, FUN_00423353(b->unk0x50[i]->unk0x08) - 1.0f);
	}
	return loop;
}
