#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/z22bip/c_hdrs/Rocky.h"
#include "Common/z22bip/c_hdrs/unk0071cfe0.h"
#include "Common/z22bip/c_hdrs/Walk.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\Rocky.c"

int g_unk0x0090d1f8 = 9600;
int g_unk0x0090d1fc = 7200;
int g_unk0x0090d200 = 8;
int g_unk0x0090d204 = 300;
float g_unk0x0090d208 = -0.04f;
float g_unk0x0090d20c = 1.0f;
int g_unk0x0090d210 = 87;
struct Matrix4 g_unk0x05d507c8;
float g_unk0x05d5080c;
int g_unk0x05d50810;
int g_unk0x05d50814;
struct sUnk0041af55 g_unk0x0090d1e0 = {FUN_007213a7, FUN_00721730, FUN_00721a84, FUN_0072174a, FUN_0072192f, FUN_0072190a};

// Unused space: 16 bytes, here kind, j, i and loop.
// FUNCTION: ISLAND2 0x00720f80
void FUN_00720f80(struct sUnk007213a7* a, struct sUnk00401b8e* b)
{
	int kind;
	struct sUnk00401b8e* pBip;
	int k;
	int j;
	int i;
	int loop;
	struct sUnk00720f80* stone;

	pBip = &g_unk0x00975e44[74];
	stone = a->unk0x30;
	for (k = 0; k < 10; k++) {
		if (!stone->unk0x00) {
			stone->unk0x00 = 1;
			stone->unk0x10.x = b->unk0x0c.x;
			stone->unk0x10.y = b->unk0x0c.y + 8.0f;
			stone->unk0x10.z = b->unk0x0c.z;
			COPY_ROW(stone->unk0x04, b->unk0x0c, 2);
			stone->unk0x04.x *= g_unk0x0090d20c;
			stone->unk0x04.y *= g_unk0x0090d20c;
			stone->unk0x04.z *= g_unk0x0090d20c;
			stone->unk0x04.y -= g_unk0x0090d208 * 20.0f;
			stone->unk0x1c = g_unk0x0090d204;
			stone->unk0x30.x = FUN_004209ae(0.4f);
			stone->unk0x30.y = FUN_004209ae(0.4f);
			stone->unk0x30.z = FUN_004209ae(0.4f);
			stone->unk0x24.z = 0.0f;
			stone->unk0x24.y = 0.0f;
			stone->unk0x24.x = 0.0f;
			return;
		}
		stone++;
	}
}

// FUNCTION: ISLAND2 0x00721104
void FUN_00721104(struct sUnk007213a7* a, struct sUnk00401b8e* b)
{
	struct Vector3 pos;
	int k;
	struct Vector3 cross;
	struct sUnk00720f80* pShot;
	struct Vector3 collPos;
	struct sUnk00401b8e* thing;

	pShot = a->unk0x30;
	for (k = 0; k < 10; k++) {
		if (pShot->unk0x00 == 1) {
			pShot->unk0x04.y += PER_FRAME(g_unk0x0090d208);
			pos.x = PER_FRAME(1.0f) * pShot->unk0x04.x;
			pos.y = PER_FRAME(1.0f) * pShot->unk0x04.y;
			pos.z = PER_FRAME(1.0f) * pShot->unk0x04.z;
			thing = FUN_00428210(b, &pShot->unk0x10, &pShot->unk0x04, &cross, &collPos, 3, 1.6f, 1.6f);
			if (thing) {
				pShot->unk0x04.x *= -1.0f;
				pShot->unk0x04.y *= -1.0f;
				pShot->unk0x04.z *= -1.0f;
				pShot->unk0x04.y *= 0.6;
				if (thing == &g_unk0x00975e44[74] && !g_unk0x05d507a8->unk0x80) {
					g_unk0x05d507a8->unk0x80 = 1;
					g_unk0x05d507a8->unk0x84 = 0.0f;
					g_unk0x05d507a8->unk0x74 -= 100;
					if (g_unk0x05d507a8->unk0x74 < 0)
						g_unk0x05d507a8->unk0x74 = 0;
				}
			}
			pShot->unk0x10.x += pShot->unk0x04.x;
			pShot->unk0x10.y += pShot->unk0x04.y;
			pShot->unk0x10.z += pShot->unk0x04.z;
			pShot->unk0x1c = (int) (pShot->unk0x1c - PER_FRAME(1.0f));
			if (pShot->unk0x1c <= 0 || pShot->unk0x10.y <= g_unk0x05d5080c)
				pShot->unk0x00 = 0;
		}
		pShot++;
	}
}

// FUNCTION: ISLAND2 0x00721328
int FUN_00721328(struct sUnk00401b8e* a, struct sUnk007213a7* b, float c)
{
	if (g_unk0x0090d1fc > c) {
		FUN_004232a3(a->unk0x08, 1, 0.0f);
		b->unk0x34 = 0;
		return 1;
	}
	if (g_unk0x0090d1f8 > c) {
		FUN_004232a3(a->unk0x08, 4, 0.0f);
		return 2;
	}
	FUN_004232a3(a->unk0x08, 3, 0.0f);
	return 0;
}

// FUNCTION: ISLAND2 0x007213a7
int FUN_007213a7(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007213a7* pThis = (struct sUnk007213a7*) b;
	float num;
	struct Vector3 from;
	int i;
	struct sUnk0071dbf8* pShot;
	struct Vector3 vNorm;
	float dist;
	struct Vector3 diff;

	COPY_POSITION(from, a);
	COPY_VECTOR(diff, g_unk0x00975e44[74].unk0x0c);
	from.x -= diff.x;
	from.y -= diff.y;
	from.z -= diff.z;
	dist = from.x * from.x + from.y * from.y + from.z * from.z;
	if (pThis->unk0x24 != 3) {
		pShot = g_unk0x05d507a8->unk0x118;
		for (i = 0; i < 30; i++) {
			if (pShot->unk0x50 == 1) {
				vNorm.x = pShot->unk0x00.x - a->unk0x0c.x;
				vNorm.y = pShot->unk0x00.y - a->unk0x0c.y;
				vNorm.z = pShot->unk0x00.z - a->unk0x0c.z;
				dist = sqrt(vNorm.x * vNorm.x + vNorm.y * vNorm.y + vNorm.z * vNorm.z);
				if (g_unk0x0090d200 > dist && pThis->unk0x24 != 2) {
					FUN_004232a3(a->unk0x08, 2, 0.0f);
					pThis->unk0x24 = 3;
					g_unk0x05d507a8->unk0x74 += 100;
				}
			}
			pShot++;
		}
	}
	switch (pThis->unk0x24) {
	case 0:
		if (FUN_0042336a(a->unk0x08, 1.0f))
			pThis->unk0x24 = FUN_00721328(a, pThis, dist);
		break;
	case 1:
		if (FUN_0042336a(a->unk0x08, 1.0f))
			pThis->unk0x24 = FUN_00721328(a, pThis, dist);
		num = FUN_0042333f(a->unk0x08);
		if (g_unk0x0090d210 < num && !pThis->unk0x34) {
			FUN_00429ff0(g_unk0x05d50548, &a->unk0x0c.x);
			FUN_00720f80(pThis, a);
			pThis->unk0x34 = 1;
		}
		break;
	case 2:
		if (FUN_0042336a(a->unk0x08, 1.0f))
			pThis->unk0x24 = FUN_00721328(a, pThis, dist);
		break;
	case 3:
		if (FUN_0042336a(a->unk0x08, 1.0f)) {
			FUN_00429ff0(g_unk0x05d50554, &a->unk0x0c.x);
			pThis->unk0x24 = 0;
			FUN_0042324d(a->unk0x08, FUN_00423353(a->unk0x08) - 1.0f);
		}
		break;
	}
	FUN_00721104(pThis, a);
	if (g_unk0x05d50810) {
		if (!g_unk0x05d50814) {
			g_unk0x05d50814 = 1;
			g_unk0x05d507c8 = g_unk0x00975e44[74].unk0x0c;
		}
		else {
			g_unk0x00975e44[74].unk0x0c = g_unk0x05d507c8;
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00721730
int FUN_00721730(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007213a7* pThis = (struct sUnk007213a7*) b;

	return 1;
}

// Unused space: 64 bytes, here matrix.
// FUNCTION: ISLAND2 0x0072174a
int FUN_0072174a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007213a7* pThis = (struct sUnk007213a7*) b;
	struct Matrix4 matrix;
	int j;
	struct Matrix4 local;
	struct Matrix4 transform;
	struct sUnk00720f80* weapon;
	struct Matrix4 mat;

	weapon = pThis->unk0x30;
	mat.m[0][0] = 2.0f;
	mat.m[0][1] = 0.0f;
	mat.m[0][2] = 0.0f;
	mat.m[0][3] = 0.0f;
	mat.m[1][0] = 0.0f;
	mat.m[1][1] = 2.0f;
	mat.m[1][2] = 0.0f;
	mat.m[1][3] = 0.0f;
	mat.m[2][0] = 0.0f;
	mat.m[2][1] = 0.0f;
	mat.m[2][2] = 2.0f;
	mat.m[2][3] = 0.0f;
	mat.x = 0.0f;
	mat.y = 0.0f;
	mat.z = 0.0f;
	mat.w = 1.0f;
	FUN_0042b080(a, b, c, d);
	for (j = 0; j < 10; j++) {
		if (weapon->unk0x00 == 1) {
			FUN_004221e4(&transform, weapon->unk0x24.x, weapon->unk0x24.y, weapon->unk0x24.z, weapon->unk0x10.x, weapon->unk0x10.y, weapon->unk0x10.z);
			FUN_004225e5(&local, &transform, &mat);
			FUN_00426140(pThis->unk0x18, &local, pThis->unk0x1c, 1);
			weapon->unk0x24.x += weapon->unk0x30.x;
			weapon->unk0x24.y += weapon->unk0x30.y;
			weapon->unk0x24.z += weapon->unk0x30.z;
		}
		weapon++;
	}
	return 1;
}

static const struct FilePart saved007213a7[] = {
	FILE_POINTER(0x18, struct sUnk007213a7, unk0x18),
	FILE_POINTER(0x1c, struct sUnk007213a7, unk0x1c),
	FILE_POINTER(0x30, struct sUnk007213a7, unk0x30)
};

// FUNCTION: ISLAND2 0x0072190a
int FUN_0072190a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007213a7* pThis = (struct sUnk007213a7*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x3c, saved007213a7, PART_COUNT(saved007213a7));
}

// FUNCTION: ISLAND2 0x0072192f
int FUN_0072192f(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007213a7* pThis = (struct sUnk007213a7*) a;

	LoadLayout(pThis, b, 0x3c, saved007213a7, PART_COUNT(saved007213a7));
	return 1;
}

// FUNCTION: ISLAND2 0x00721968
struct sUnk0041abfe* FUN_00721968(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00721968* pData = (struct sUnk00721968*) b;
	struct sUnk007213a7* pThis;

	if (!c) {
		pThis = (struct sUnk007213a7*) FUN_0041c028(sizeof(struct sUnk007213a7), 1, FILE_NAME, 401);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d1e0;
	}
	else
		pThis = (struct sUnk007213a7*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004232a3(a->unk0x08, 3, 0.0f);
	pThis->unk0x24 = 0;
	pThis->unk0x30 = (struct sUnk00720f80*) FUN_0041c028(10 * sizeof(struct sUnk00720f80), 1, FILE_NAME, 415);
	memset(pThis->unk0x30, 0, 10 * sizeof(struct sUnk00720f80));
	pThis->unk0x18 = FUN_00426100(g_unk0x00975e44[188].unk0x04, 0);
	pThis->unk0x1c = FUN_00426120(g_unk0x00975e44[188].unk0x04, 0);
	pThis->unk0x20 = 0;
	pThis->unk0x38 = pData->unk0x04;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00721a84
int FUN_00721a84(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007213a7* pThis = (struct sUnk007213a7*) b;

	FUN_0041c050(pThis->unk0x30);
	FUN_0041c050(b);
	return 1;
}
