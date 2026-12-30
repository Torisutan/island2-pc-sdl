#include <math.h>
#include <stddef.h>
#include <string.h>

#include "compiler.h"
#include "hOLO.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGMFIG.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk004431f0.h"
#include "Common/CSM/c_hdrs/unk00440fe0.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\hOLO.C"

struct sUnk0041af55 g_unk0x00974f78 = {FUN_0087de2f, FUN_0087e076, FUN_0087ea13, FUN_0087e8f0, FUN_0087e939, FUN_0087e91b};
// GLOBAL: ISLAND2 0x00974f90
float g_unk0x00974f90 = 0.1f;

// GLOBAL: ISLAND2 0x05de20f4
struct sUnk00421226* g_unk0x05de20f4;
// GLOBAL: ISLAND2 0x05de20f8
unsigned char g_unk0x05de20f8;
// GLOBAL: ISLAND2 0x05de20fc
float g_unk0x05de20fc;

// FUNCTION: ISLAND2 0x0087dc90
void FUN_0087dc90(const char* a)
{
	g_unk0x05de20f4 = FUN_00421226(a);
}

// FUNCTION: ISLAND2 0x0087dca6
void FUN_0087dca6()
{
	if (g_unk0x05de20f4) {
		FUN_004216f7(g_unk0x05de20f4);
		g_unk0x05de20f4 = NULL;
	}
}

// FUNCTION: ISLAND2 0x0087dccc
void FUN_0087dccc()
{
	g_unk0x05de20fc = 90.0f;
}

// FUNCTION: ISLAND2 0x0087dcdb
void FUN_0087dcdb(struct sUnk00401b8e* a, struct sUnk0087de2f* b, struct sUnk0044406e* c, int d)
{
	int id;
	char letter;
	char* ptr;

	g_unk0x05de20f8 = 0;
	strcpy(b->unk0x18.unk0x38, "HOLO");
	b->unk0x18.unk0x07++;
	letter = b->unk0x18.unk0x07;
	b->unk0x18.unk0x38[4] = letter;
	b->unk0x18.unk0x38[5] = '\0';
	ptr = FUN_00421c4d(g_unk0x05de20f4, b->unk0x18.unk0x38, &id);
	if (!strncmp(ptr, b->unk0x18.unk0x38, 5)) {
		b->unk0x18.unk0x07 = '@';
		letter = 'A';
		b->unk0x18.unk0x38[4] = letter;
	}
	COPY_POSITION(b->unk0x18.unk0x08, a);
	b->unk0x18.unk0x14 = *(struct Vector3*) &a->unk0x4c;
	FUN_004114b7(198, 1);
	b->unk0x18.unk0x05 = 1;
	b->unk0x18.unk0x2c = 0.0f;
	b->unk0x18.unk0x30 = 0.0f;
	b->unk0x18.unk0x3f = 1;
	b->unk0x18.unk0x04 = 2;
	b->unk0x18.unk0x00 = 0.0f;
	a->unk0x60 |= 2;
	FUN_004450c0(2);
	g_unk0x05de20ec = 1;
	FUN_004232a3(a->unk0x08, 130, 0.0f);
}

// FUNCTION: ISLAND2 0x0087de2f
int FUN_0087de2f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0087de2f* pThis = (struct sUnk0087de2f*) b;

	if (g_unk0x05de20fc > 0.0f) {
		g_unk0x05de20fc -= PER_FRAME(1.0f);
		if (g_unk0x05de20fc <= 0.0f)
			g_unk0x05de20f8 = 1;
	}
	switch (pThis->unk0x18.unk0x04) {
	case 0:
		if (g_unk0x05de20f8)
			FUN_0087dcdb(a, pThis, c, d);
		else {
			if (g_unk0x00975e80 & 64) {
				pThis->unk0x18.unk0x00 = 0.0f;
				pThis->unk0x18.unk0x04 = 3;
			}
			return 0;
		}
		break;
	case 1:
		FUN_004114b7(198, 0);
		pThis->unk0x18.unk0x04 = 0;
		g_unk0x05de20ec = 0;
		return 0;
	case 3:
		if (g_unk0x05de20f8)
			FUN_0087dcdb(a, pThis, c, d);
		else {
			if (FUN_00441102() || g_unk0x05de20ec || FUN_00411495(94) & 4) {
				pThis->unk0x18.unk0x04 = 0;
				return 0;
			}
			if (g_unk0x00975e7c & 64)
				pThis->unk0x18.unk0x00 += PER_FRAME(1.0f);
			else {
				pThis->unk0x18.unk0x04 = 1;
				return 0;
			}
			if (pThis->unk0x18.unk0x00 > 20.0f)
				FUN_0087dcdb(a, pThis, c, d);
			else
				return 0;
		}
		break;
	case 2:
		pThis->unk0x18.unk0x00 += PER_FRAME(1.0f);
		if (pThis->unk0x18.unk0x00 > 210.0f)
			pThis->unk0x18.unk0x05 = 2;
		else if (FUN_00441102()) {
			pThis->unk0x18.unk0x05 = 2;
			pThis->unk0x18.unk0x2c = 0.0f;
		}
		else if (g_unk0x00975e80 & 64) {
			if (FUN_00411495(9))
				FUN_0041ddd0(0);
			pThis->unk0x18.unk0x05 = 2;
		}
		break;
	}
	g_unk0x05de20f8 = 0;
	return 1;
}

// FUNCTION: ISLAND2 0x0087e076
int FUN_0087e076(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0087de2f* pThis = (struct sUnk0087de2f*) b;
	struct Vector3 step;
	int id;
	struct Matrix4 old;
	struct Matrix4 noise;
	float distSq;
	struct Vector3 holoPos;
	float rnd;
	struct Matrix4* pMat;
	struct Vector3 vec;
	float dist;
	struct Vector3 row;
	char* str;
	float depth;
	float time;
	float heading;
	int level;

	COPY_POSITION(holoPos, g_unk0x009ccb00);
	step.x = g_unk0x009ccb18.unk0x24.x;
	step.y = g_unk0x009ccb18.unk0x24.y;
	step.z = g_unk0x009ccb18.unk0x24.z;
	step.x *= -4.0f;
	step.y *= -4.0f;
	step.z *= -4.0f;
	holoPos.x += step.x;
	holoPos.y += step.y;
	holoPos.z += step.z;
	step.x = g_unk0x009ccb18.unk0x3c.x;
	step.y = g_unk0x009ccb18.unk0x3c.y;
	step.z = g_unk0x009ccb18.unk0x3c.z;
	step.x *= 2.0f;
	step.y *= 2.0f;
	step.z *= 2.0f;
	holoPos.x += step.x;
	holoPos.y += step.y;
	holoPos.z += step.z;
	switch (pThis->unk0x18.unk0x3f) {
	case 1:
		if (FUN_0087c534(&pMat, a)) {
			FUN_004232a3(a->unk0x08, 129, 0.0f);
			vec.x = pMat->x - holoPos.x;
			vec.y = pMat->y - holoPos.y;
			vec.z = pMat->z - holoPos.z;
			heading = (float) atan2(vec.x, vec.z);
			a->unk0x50 = heading;
			pThis->unk0x18.unk0x3f = 2;
			break;
		}
		pThis->unk0x18.unk0x3f = 3;
		FALLTHROUGH;
	case 2:
		if (FUN_0087c534(&pMat, a)) {
			vec.x = pMat->x - holoPos.x;
			vec.y = pMat->y - holoPos.y;
			vec.z = pMat->z - holoPos.z;
			heading = (float) atan2(vec.x, vec.z);
			a->unk0x50 = heading;
			time = FUN_0042333f(a->unk0x08);
			if (time < 15.0f)
				FUN_0042336a(a->unk0x08, 1.0f);
			break;
		}
		FALLTHROUGH;
	case 0:
	case 3:
		vec.x = g_unk0x009ccb00->unk0x0c.x - holoPos.x;
		vec.y = g_unk0x009ccb00->unk0x0c.y - holoPos.y;
		vec.z = g_unk0x009ccb00->unk0x0c.z - holoPos.z;
		heading = (float) atan2(vec.x, vec.z);
		a->unk0x50 = heading;
		FUN_0042336a(a->unk0x08, 1.0f);
		break;
	}
	switch (pThis->unk0x18.unk0x05) {
	case 0:
		level = FUN_00411495(88);
		if (level >= 7 && level <= 8)
			dist = 0.75f;
		else {
			vec.x = g_unk0x009ccb00->unk0x0c.x - holoPos.x;
			vec.y = g_unk0x009ccb00->unk0x0c.y - holoPos.y;
			vec.z = g_unk0x009ccb00->unk0x0c.z - holoPos.z;
			distSq = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
			if (distSq < 0.008f)
				dist = 0.3f;
			else
				dist = 0.5f;
		}
		if (pThis->unk0x18.unk0x40 >= 0 && FUN_0041dd9c() == 1) {
			FUN_0041dd01(pThis->unk0x18.unk0x40, -1);
			pThis->unk0x18.unk0x40 = -1;
		}
		rnd = FUN_004209ae(10.0f);
		if (rnd > 10.0f - dist) {
			pThis->unk0x18.unk0x05 = 4;
			pThis->unk0x18.unk0x34 = 0.0f;
		}
		else if (rnd > 10.0f - dist * 2.0f) {
			pThis->unk0x18.unk0x05 = 3;
			pThis->unk0x18.unk0x34 = 0.0f;
			pThis->unk0x18.unk0x30 = FUN_004209ae(1.0f) - 0.5f;
		}
		break;
	case 1:
		pThis->unk0x18.unk0x2c += g_unk0x00974f90;
		if (pThis->unk0x18.unk0x2c > 0.75f) {
			pThis->unk0x18.unk0x05 = 0;
			str = FUN_00421c4d(g_unk0x05de20f4, pThis->unk0x18.unk0x38, &id);
			if (FUN_00411495(9)) {
				if (FUN_0041dd9c() == 1) {
					FUN_0041dd01(id, -1);
					pThis->unk0x18.unk0x40 = -1;
				}
				else
					pThis->unk0x18.unk0x40 = id;
			}
			else
				pThis->unk0x18.unk0x40 = -1;
			strcpy(g_unk0x05de1f7c, str);
			if (FUN_00411495(0))
				FUN_004441ec(g_unk0x05de1f7c);
		}
		break;
	case 2:
		pThis->unk0x18.unk0x2c -= g_unk0x00974f90;
		if (pThis->unk0x18.unk0x2c < g_unk0x00974f90) {
			*(struct Vector3*) &a->unk0x4c = pThis->unk0x18.unk0x14;
			FUN_004221e4(&a->unk0x0c, pThis->unk0x18.unk0x14.x, pThis->unk0x18.unk0x14.y, pThis->unk0x18.unk0x14.z, pThis->unk0x18.unk0x08.x, pThis->unk0x18.unk0x08.y, pThis->unk0x18.unk0x08.z);
			if (pThis->unk0x18.unk0x06)
				a->unk0x60 &= ~2;
			pThis->unk0x18.unk0x04 = 1;
			if (FUN_004450d7() == 2)
				FUN_004450c0(0);
			g_unk0x05d3fde0.unk0x68.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x138.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x208.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x2d8.unk0x04[0] = 0;
			return 1;
		}
		break;
	}
	depth = pThis->unk0x18.unk0x2c * 2.0f;
	holoPos.y += 2.0f - depth;
	holoPos.y += 3.0f;
	FUN_00422342(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, holoPos.x, holoPos.y, holoPos.z, pThis->unk0x18.unk0x2c, pThis->unk0x18.unk0x2c, pThis->unk0x18.unk0x2c);
	switch (pThis->unk0x18.unk0x05) {
	case 3:
		pThis->unk0x18.unk0x34 += PER_FRAME(1.0f);
		if (pThis->unk0x18.unk0x34 > 3.0f)
			pThis->unk0x18.unk0x05 = 0;
		else {
			FUN_00422878(&noise);
			row.x = noise.m[0][0];
			row.y = noise.m[0][1];
			row.z = noise.m[0][2];
			if (row.x < 0.9f)
				row.x = pThis->unk0x18.unk0x30;
			if (row.y < 0.9f)
				row.y = pThis->unk0x18.unk0x30;
			if (row.z < 0.9f)
				row.z = pThis->unk0x18.unk0x30;
			noise.m[0][0] = row.x;
			noise.m[0][1] = row.y;
			noise.m[0][2] = row.z;
			old = a->unk0x0c;
			FUN_004225e5(&a->unk0x0c, &old, &noise);
		}
		break;
	case 4:
		pThis->unk0x18.unk0x34 += PER_FRAME(1.0f);
		if (pThis->unk0x18.unk0x34 > 3.0f)
			pThis->unk0x18.unk0x05 = 0;
		else
			a->unk0x60 &= ~1;
		break;
	}
	COPY_POSITION(pThis->unk0x18.unk0x20, g_unk0x009ccb00);
	return 1;
}

// FUNCTION: ISLAND2 0x0087e8f0
int FUN_0087e8f0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0087de2f* pThis = (struct sUnk0087de2f*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0087e91b
int FUN_0087e91b(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0087de2f* pThis = (struct sUnk0087de2f*) a;

	*b = &pThis->unk0x18;
	return sizeof(pThis->unk0x18);
}

// FUNCTION: ISLAND2 0x0087e939
int FUN_0087e939(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0087de2f* pThis = (struct sUnk0087de2f*) a;

	memcpy(&pThis->unk0x18, b, sizeof(pThis->unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0087e961
struct sUnk0041abfe* FUN_0087e961(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0087de2f* pThis;

	if (!c) {
		pThis = (struct sUnk0087de2f*) FUN_0041c028(sizeof(struct sUnk0087de2f), 1, FILE_NAME, 625);
		pThis->unk0x00.unk0x04 = &g_unk0x00974f78;
	}
	else
		pThis = (struct sUnk0087de2f*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	a->unk0x60 |= 16;
	if (!b) {
		a->unk0x60 &= ~2;
		pThis->unk0x18.unk0x06 = 1;
	}
	else
		pThis->unk0x18.unk0x06 = 0;
	pThis->unk0x18.unk0x04 = 1;
	pThis->unk0x18.unk0x00 = 0.0f;
	pThis->unk0x18.unk0x07 = '@';
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0087ea13
int FUN_0087ea13(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0087de2f* pThis = (struct sUnk0087de2f*) b;

	FUN_0041c050(b);
	return 1;
}
