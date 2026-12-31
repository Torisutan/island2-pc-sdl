#include <math.h>
#include <string.h>

#include "Restored.h"
#include "Common/z22bip/c_hdrs/Init.h"
#include "Common/z22bip/c_hdrs/monkey.h"
#include "Common/z22bip/c_hdrs/unk0071cfe0.h"
#include "Common/z22bip/c_hdrs/Walk.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00412d60.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00881810.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\monkey.c"

struct sUnk0041af55 g_unk0x0090d638 = {FUN_00723dc3, FUN_00724062, 0, FUN_0072407c, FUN_0072444f, FUN_0072442a};

// FUNCTION: ISLAND2 0x00723950
void FUN_00723950(struct sUnk00723dc3* a)
{
	struct sUnk00723dc3* step;
	int n;
	struct sUnk00723950* pFruit;
	struct sUnk00401b8e* pBip;
	int k;
	struct Vector3 from;
	struct sUnk0041abfe* pActor;
	struct sUnk0071e94c* other;
	float dist;

	step = a;
	pFruit = step->unk0x28;
	pBip = &g_unk0x00975e44[74];
	n = 0;
	for (k = 0; k < 10; k++) {
		if (pFruit->unk0x54 == 1) {
			if (step->unk0x398 > (unsigned int) (pFruit->unk0x50 + 50))
				pFruit->unk0x54 = 0;
			else {
				pFruit->unk0x00.x += pFruit->unk0x40.x * 4.0f;
				pFruit->unk0x00.y += pFruit->unk0x40.y * 4.0f;
				pFruit->unk0x00.z += pFruit->unk0x40.z * 4.0f;
				pFruit->unk0x4c += DEGREES(30);
				FUN_004220a1(&pFruit->unk0x00, 0.0f, 0.0f, pFruit->unk0x4c);
				from.x = pBip->unk0x0c.x - pFruit->unk0x00.x;
				from.y = pBip->unk0x0c.y - pFruit->unk0x00.y;
				from.z = pBip->unk0x0c.z - pFruit->unk0x00.z;
				dist = sqrt(from.x * from.x + from.y * from.y + from.z * from.z);
				if (dist < 6.4f) {
					from.y = FABS(g_unk0x05d5057c[g_unk0x05d50794]);
					if (g_unk0x05d50794 == 39)
						g_unk0x05d50794 = 0;
					else
						g_unk0x05d50794++;
					from.x = g_unk0x05d5057c[g_unk0x05d50794];
					if (g_unk0x05d50794 == 39)
						g_unk0x05d50794 = 0;
					else
						g_unk0x05d50794++;
					from.z = FABS(g_unk0x05d5057c[g_unk0x05d50794]);
					if (g_unk0x05d50794 == 39)
						g_unk0x05d50794 = 0;
					else
						g_unk0x05d50794++;
					FUN_00881810(&from);
					pFruit->unk0x40.x = from.x;
					pFruit->unk0x40.y = from.y;
					pFruit->unk0x40.z = from.z;
					pBip = &g_unk0x00975e44[74];
					pActor = FUN_0086d629(pBip->unk0x5c);
					other = (struct sUnk0071e94c*) pActor->unk0x10;
					if (!other->unk0x80) {
						static const char* const lines[] = {"ADSGBI11"};

						FUN_0042a1a0(g_unk0x05d5052c);
						RestoredSay(g_unk0x05d50378, lines, 1);
						other->unk0x80 = 1;
						other->unk0x84 = 0.0f;
						other->unk0x74 -= 100;
						if (other->unk0x74 < 0)
							other->unk0x74 = 0;
					}
				}
			}
			n++;
		}
		pFruit++;
	}
	step->unk0x398++;
}

// FUNCTION: ISLAND2 0x00723c4e
void FUN_00723c4e(struct sUnk00723dc3* a, struct sUnk00401b8e* b)
{
	struct sUnk00723dc3* next;
	struct sUnk00723950* pFruit;
	struct Matrix4* matrix;
	struct sUnk00401b8e* pActor;
	int loop;
	struct Vector3 diff;
	struct sUnk0041abfe* pOther;
	struct sUnk0071e94c* node;

	next = a;
	pFruit = next->unk0x28;
	matrix = &b->unk0x0c;
	pActor = &g_unk0x00975e44[74];
	pOther = FUN_0086d629(pActor->unk0x5c);
	node = (struct sUnk0071e94c*) pOther->unk0x10;
	if (node->unk0x60 < 320.0f)
		return;
	for (loop = 0; loop < 10; loop++) {
		if (!pFruit->unk0x54) {
			pFruit->unk0x54 = 1;
			pFruit->unk0x50 = next->unk0x398;
			diff.x = b->unk0x0c.x;
			diff.y = b->unk0x0c.y;
			diff.z = b->unk0x0c.z;
			pFruit->unk0x4c = 0.0f;
			FUN_004221e4(&pFruit->unk0x00, 0.0f, DEGREES(315), 0.0f, diff.x, diff.y, diff.z);
			pFruit->unk0x40.x = pActor->unk0x0c.x - b->unk0x0c.x;
			pFruit->unk0x40.y = pActor->unk0x0c.y - b->unk0x0c.y;
			pFruit->unk0x40.z = pActor->unk0x0c.z - b->unk0x0c.z;
			FUN_00881810(&pFruit->unk0x40);
			loop = 11;
			FUN_00429ff0(g_unk0x05d50538, &b->unk0x0c.x);
		}
		pFruit++;
	}
}

// FUNCTION: ISLAND2 0x00723dc3
int FUN_00723dc3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00723dc3* pThis = (struct sUnk00723dc3*) b;
	int nFrame;
	struct sUnk00401b8e* pBip;
	float distSq;
	float xDist;
	int number;

	pBip = &g_unk0x00975e44[74];
	xDist = FABS(pBip->unk0x0c.x - a->unk0x0c.x);
	distSq = FABS(pBip->unk0x0c.z - a->unk0x0c.z);
	if (distSq < 160.0f) {
		if (xDist < 160.0f) {
			xDist *= xDist;
			distSq *= distSq;
			xDist += distSq;
			if (xDist < 25600.0f) {
				if (!pThis->unk0x39c) {
					FUN_004232a3(a->unk0x08, pThis->unk0x20, 0.0f);
					pThis->unk0x39c = 1;
				}
			}
			else
				pThis->unk0x39c = 0;
		}
		else
			pThis->unk0x39c = 0;
	}
	else
		pThis->unk0x39c = 0;
	FUN_0042336a(a->unk0x08, 1.0f);
	nFrame = (int) FUN_0042333f(a->unk0x08);
	if (pThis->unk0x39c == 1) {
		number = (int) FUN_004209ae(FUN_0041df61()) % 90;
		switch (number) {
		case 15:
			FUN_00429ff0(g_unk0x05d50518, &a->unk0x0c.x);
			break;
		case 52:
			FUN_00429ff0(g_unk0x05d5051c, &a->unk0x0c.x);
			break;
		case 71:
			FUN_00429ff0(g_unk0x05d50510, &a->unk0x0c.x);
			break;
		}
		if ((nFrame >= 15.0f && nFrame < 16.0f) || (nFrame >= 35.0f && nFrame < 36.0f) || (nFrame >= 54.0f && nFrame < 55.0f))
			FUN_00723c4e((struct sUnk00723dc3*) b, a);
	}
	else if (pThis->unk0x39c == 2) {
		FUN_004232a3(a->unk0x08, pThis->unk0x24, 0.0f);
		pThis->unk0x39c = 3;
	}
	FUN_00723950((struct sUnk00723dc3*) b);
	return 1;
}

// FUNCTION: ISLAND2 0x00724062
int FUN_00724062(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00723dc3* pThis = (struct sUnk00723dc3*) b;

	return 1;
}

// Unused space: 64 bytes, here rotMat.
// FUNCTION: ISLAND2 0x0072407c
int FUN_0072407c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00723dc3* pThis = (struct sUnk00723dc3*) b;
	struct Matrix4 rot;
	int n;
	struct Vector3 dir;
	struct Vector3 vecUp;
	struct Matrix4 matrix;
	struct Vector3 cross;
	struct sUnk00723950* pShot;
	struct Matrix4 rotMat;
	struct Matrix4 transform;
	struct Vector3 to;
	struct Vector3 diff;

	pShot = pThis->unk0x28;
	rot.m[0][0] = 4.0f;
	rot.m[0][1] = 0.0f;
	rot.m[0][2] = 0.0f;
	rot.m[0][3] = 0.0f;
	rot.m[1][0] = 0.0f;
	rot.m[1][1] = 4.0f;
	rot.m[1][2] = 0.0f;
	rot.m[1][3] = 0.0f;
	rot.m[2][0] = 0.0f;
	rot.m[2][1] = 0.0f;
	rot.m[2][2] = 4.0f;
	rot.m[2][3] = 0.0f;
	rot.x = 0.0f;
	rot.y = 0.0f;
	rot.z = 0.0f;
	rot.w = 1.0f;
	matrix.m[0][0] = 2.0f;
	matrix.m[0][1] = 0.0f;
	matrix.m[0][2] = 0.0f;
	matrix.m[0][3] = 0.0f;
	matrix.m[1][0] = 0.0f;
	matrix.m[1][1] = 2.0f;
	matrix.m[1][2] = 0.0f;
	matrix.m[1][3] = 0.0f;
	matrix.m[2][0] = 0.0f;
	matrix.m[2][1] = 0.0f;
	matrix.m[2][2] = 2.0f;
	matrix.m[2][3] = 0.0f;
	matrix.x = 0.0f;
	matrix.y = 0.0f;
	matrix.z = 0.0f;
	matrix.w = 1.0f;
	vecUp.x = 0.0f;
	vecUp.y = 1.0f;
	vecUp.z = 0.0f;
	COPY_VECTOR(diff, g_unk0x00975e44[74].unk0x0c);
	COPY_POSITION(to, a);
	dir.x = diff.x - to.x;
	dir.y = diff.y - to.y;
	dir.z = diff.z - to.z;
	FUN_00881810(&dir);
	cross.x = vecUp.y * dir.z - vecUp.z * dir.y;
	cross.y = vecUp.z * dir.x - vecUp.x * dir.z;
	cross.z = vecUp.x * dir.y - vecUp.y * dir.x;
	FUN_00881810(&cross);
	a->unk0x0c.m[2][0] = dir.x;
	a->unk0x0c.m[2][1] = dir.y;
	a->unk0x0c.m[2][2] = dir.z;
	a->unk0x0c.m[1][0] = vecUp.x;
	a->unk0x0c.m[1][1] = vecUp.y;
	a->unk0x0c.m[1][2] = vecUp.z;
	a->unk0x0c.m[0][0] = cross.x;
	a->unk0x0c.m[0][1] = cross.y;
	a->unk0x0c.m[0][2] = cross.z;
	FUN_0042acd0(&matrix);
	FUN_0042b080(a, 0, c, d);
	FUN_0042acd0(0);
	for (n = 0; n < 10; n++) {
		if (pShot->unk0x54 == 1) {
			FUN_004225e5(&transform, &pShot->unk0x00, &rot);
			FUN_00426140(pThis->unk0x18, &transform, pThis->unk0x14, 0);
		}
		pShot++;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0072442a
int FUN_0072442a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00723dc3* pThis = (struct sUnk00723dc3*) a;

	*b = &pThis->unk0x1c;
	return SAVED_TO(0x3a0, 0x1c);
}

// FUNCTION: ISLAND2 0x0072444f
int FUN_0072444f(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00723dc3* pThis = (struct sUnk00723dc3*) a;

	memcpy(&pThis->unk0x1c, b, SAVED_TO(0x3a0, 0x1c));
	return 1;
}

// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x0072448b
struct sUnk0041abfe* FUN_0072448b(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0072448b* pData = (struct sUnk0072448b*) b;
	struct sUnk00723dc3* pThis;
	int i;
	int loop;

	if (!c) {
		pThis = (struct sUnk00723dc3*) FUN_0041c028(sizeof(struct sUnk00723dc3), 1, FILE_NAME, 472);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d638;
		pThis->unk0x00.unk0x00 = d;
		pThis->unk0x00.unk0x0c = e;
		pThis->unk0x00.unk0x0e = f;
	}
	else
		pThis = (struct sUnk00723dc3*) c;
	pThis->unk0x18 = pData->unk0x10;
	pThis->unk0x14 = pData->unk0x0c;
	pThis->unk0x398 = 0;
	pThis->unk0x39c = 0;
	for (loop = 0; loop < 10; loop++) {
		pThis->unk0x28[loop].unk0x54 = 0;
		FUN_004221e4(&pThis->unk0x28[loop].unk0x00, 0.0f, DEGREES(315), 0.0f, 0.0f, 0.0f, 0.0f);
	}
	pThis->unk0x20 = pData->unk0x04;
	pThis->unk0x24 = pData->unk0x08;
	FUN_004232a3(a->unk0x08, pThis->unk0x1c, 0.0f);
	return &pThis->unk0x00;
}
