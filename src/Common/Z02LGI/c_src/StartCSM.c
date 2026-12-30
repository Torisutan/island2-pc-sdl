#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "compiler.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGBoat.h"
#include "SGMFIG.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"
#include "unk0045c6a0.h"
#include "unk004b9290.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\StartCSM.c"

struct sUnk00401b8e* g_unk0x05d4a358[2][3];
struct sUnk0041af55 g_unk0x008b9358 = {FUN_004b840e, FUN_004b8778, FUN_004b8abd, FUN_004b8792, FUN_004b87f3, FUN_004b87ce};
struct sUnk0041af55 g_unk0x008b9370 = {FUN_004b8c3b, 0, FUN_004b9235, 0, FUN_004b9093, FUN_004b906e};

// FUNCTION: ISLAND2 0x004b82e0
void FUN_004b82e0(struct sUnk00401b8e* a, short b, int c, short d)
{
	switch (b) {
	case 64:
		FUN_004114ea(166, 1000);
		FUN_004114ea(18, 1000);
		FUN_004114ea(176, -1);
		FALLTHROUGH;
	case 1:
		FUN_004114b7(c, d);
		return;
	case 16:
		FUN_0087b811(a, d, 0);
		FALLTHROUGH;
	case 2:
		FUN_0041153b(c, d);
		return;
	case 32:
		FUN_0087b811(a, d, 2);
		FALLTHROUGH;
	case 4:
		FUN_0041158c(c, d);
		break;
	}
}

// The decompilation has an empty test of unk0x14[unk0x3c] here. The original has no code for it, and unk0x14 can be 0.
// FUNCTION: ISLAND2 0x004b840e
int FUN_004b840e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004b840e* pThis = (struct sUnk004b840e*) b;
	struct sUnk0044406e* actor;
	float distSq;
	int k;
	struct Vector3 from;
	struct Vector3 here;
	struct Vector3 to;
	float angle;

	if (pThis->unk0x38 == -30)
		return 0;
	if (FUN_00441102())
		return 0;
	if (!(a->unk0x60 & 2) && pThis->unk0x2f)
		return 0;
	if (pThis->unk0x38 == -20) {
		FUN_004b82e0(a, pThis->unk0x2c, pThis->unk0x24, pThis->unk0x28);
		pThis->unk0x38 = -30;
		return 0;
	}
	d = FUN_00411495(94);
	if (pThis->unk0x3a) {
		if (d & 0x11 && (d & 0x401) != 0x401 && FUN_0042332b(g_unk0x009ccb00->unk0x08) != 28) {
start:
			actor = g_unk0x009ccb00->unk0x5c;
			FUN_0041158c(94, 0x1000);
			if (pThis->unk0x38 >= 0)
				FUN_004410dc(pThis->unk0x38);
			if (pThis->unk0x2e) {
				actor = g_unk0x009ccb00->unk0x5c;
				FUN_00447297(actor->unk0x10, a, pThis->unk0x14[pThis->unk0x3c]);
			}
			pThis->unk0x38 = -20;
		}
		return 0;
	}
	if (pThis->unk0x14) {
		COPY_POSITION(to, g_unk0x009ccb00);
		pThis->unk0x3c = -1;
		angle = 1e+38f;
		for (k = 0; k < pThis->unk0x18; k++) {
			FUN_004478a9(pThis->unk0x19, pThis->unk0x14[k], &here);
			from.x = here.x - to.x;
			from.y = here.y - to.y;
			from.z = here.z - to.z;
			distSq = from.x * from.x + from.y * from.y + from.z * from.z;
			if (distSq <= angle) {
				angle = distSq;
				pThis->unk0x3c = k;
			}
		}
		distSq = angle;
	}
	else {
		pThis->unk0x3a = 1;
		goto start;
	}
	if (!pThis->unk0x30 && pThis->unk0x34 && distSq < pThis->unk0x20)
		FUN_0041153b(12, pThis->unk0x34);
	if (distSq > pThis->unk0x1c)
		return 0;
	if (distSq <= pThis->unk0x1c && d & 0x1d) {
		if ((g_unk0x00975e80 & pThis->unk0x30) != pThis->unk0x30) {
			FUN_0041153b(12, pThis->unk0x34);
			return 0;
		}
		if (pThis->unk0x30) {
			FUN_004114b7(94, 256);
			pThis->unk0x3a = 1;
			goto start;
		}
		if (d & 8 && g_unk0x05de1eca != -1)
			return 0;
		pThis->unk0x3a = 1;
		if (d & 0x11)
			goto start;
		FUN_0041153b(94, 4096);
	}
	return 0;
}

// FUNCTION: ISLAND2 0x004b8778
int FUN_004b8778(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004b840e* pThis = (struct sUnk004b840e*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004b8792
int FUN_004b8792(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004b840e* pThis = (struct sUnk004b840e*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004b87ce
int FUN_004b87ce(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004b840e* pThis = (struct sUnk004b840e*) a;

	*b = &pThis->unk0x38;
	return SAVED_SIZE(struct sUnk004b840e, unk0x38);
}

// FUNCTION: ISLAND2 0x004b87f3
int FUN_004b87f3(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004b840e* pThis = (struct sUnk004b840e*) a;

	memcpy(&pThis->unk0x38, b, SAVED_SIZE(struct sUnk004b840e, unk0x38));
	return 1;
}

// FUNCTION: ISLAND2 0x004b882c
struct sUnk0041abfe* FUN_004b882c(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004b882c* pData = (struct sUnk004b882c*) b;
	struct sUnk004b840e* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk004b840e*) FUN_0041c028(sizeof(struct sUnk004b840e), 1, FILE_NAME, 382);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9358;
	}
	else
		pThis = (struct sUnk004b840e*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x3a = 0;
	pThis->unk0x38 = pData->unk0x28;
	pThis->unk0x24 = pData->unk0x1c;
	pThis->unk0x28 = pData->unk0x20;
	pThis->unk0x2c = pData->unk0x24;
	pThis->unk0x2f = pData->unk0x2a;
	pThis->unk0x30 = pData->unk0x30;
	if (pThis->unk0x30) {
		if (pData->unk0x34)
			pThis->unk0x34 = pData->unk0x34;
		else
			pThis->unk0x34 = 2;
	}
	else
		pThis->unk0x34 = pData->unk0x34;
	pThis->unk0x2e = pData->unk0x26;
	if (!pData->unk0x16) {
		if (pData->unk0x14 >= 0) {
			pThis->unk0x18 = 1;
			pThis->unk0x14 = (short*) FUN_0041c028(pThis->unk0x18 * sizeof(short), 1, FILE_NAME, 424);
			*pThis->unk0x14 = pData->unk0x14;
		}
		else {
			pThis->unk0x18 = -1;
			pThis->unk0x14 = 0;
		}
	}
	else {
		pThis->unk0x18 = pData->unk0x16;
		if (!c) {
			if (pThis->unk0x18 > 0)
				pThis->unk0x14 = (short*) FUN_0041c028(pThis->unk0x18 * sizeof(short), 1, FILE_NAME, 434);
			else
				pThis->unk0x14 = 0;
		}
		for (i = 0; i < pThis->unk0x18; i++)
			pThis->unk0x14[i] = pData->unk0x00[i];
	}
	if (pThis->unk0x14) {
		pThis->unk0x19 = pData->unk0x17;
		pThis->unk0x1c = pData->unk0x18;
		pThis->unk0x1c *= 8.0f;
		pThis->unk0x1c = SQUARE(pThis->unk0x1c);
		pThis->unk0x20 = pData->unk0x18 * 8.0f;
		pThis->unk0x20 *= 2.0f;
		pThis->unk0x20 = SQUARE(pThis->unk0x20);
	}
	else {
		pThis->unk0x19 = 0;
		pThis->unk0x1c = 1e+38f;
	}
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004b8abd
int FUN_004b8abd(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004b840e* pThis = (struct sUnk004b840e*) b;

	if (pThis->unk0x14)
		FUN_0041c050(pThis->unk0x14);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004b8b05
void FUN_004b8b05(int a, struct sUnk00401b8e* b, struct sUnk00401b8e* c, struct sUnk00401b8e* d)
{
	g_unk0x05d4a358[a - 1][0] = b;
	g_unk0x05d4a358[a - 1][1] = c;
	g_unk0x05d4a358[a - 1][2] = d;
}

// FUNCTION: ISLAND2 0x004b8b40
struct sUnk00401b8e* FUN_004b8b40(int a, int b)
{
	int i;
	int loop;

	i = FUN_00414c96(187);
	if (b) {
		for (loop = 0; loop < 3; loop++) {
			if (loop != i && g_unk0x05d4a358[a - 1][loop])
				g_unk0x05d4a358[a - 1][loop]->unk0x60 &= ~2;
		}
	}
	if (g_unk0x05d4a358[a - 1][i])
		g_unk0x05d4a358[a - 1][i]->unk0x60 |= 2;
	return g_unk0x05d4a358[a - 1][i];
}

// FUNCTION: ISLAND2 0x004b8c3b
int FUN_004b8c3b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004b8c3b* pThis = (struct sUnk004b8c3b*) b;
	struct sUnk00401b8e* actor;
	int j;
	int i;
	struct sUnk0044406e* pActor;
	struct Vector3 vec;
	int loop = UNSET_INT;

	pThis->unk0x40 += PER_FRAME(1.0f);
	if (pThis->unk0x31) {
		a->unk0x4c += 0.0087266f;
		if (a->unk0x4c < -PI)
			a->unk0x4c += 2 * PI;
		else if (a->unk0x4c > PI)
			a->unk0x4c -= 2 * PI;
	}
	if (pThis->unk0x30) {
		vec.x = a->unk0x0c.x - g_unk0x009ccb18.unk0x00.x;
		vec.y = a->unk0x0c.y - g_unk0x009ccb18.unk0x00.y;
		vec.z = a->unk0x0c.z - g_unk0x009ccb18.unk0x00.z;
		if (a->unk0x50 < -PI)
			a->unk0x50 += 2 * PI;
		else if (a->unk0x50 > PI)
			a->unk0x50 -= 2 * PI;
		a->unk0x50 = (float) (atan2(vec.x, vec.z) + PI / 2);
	}
	if (pThis->unk0x30 | pThis->unk0x31)
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	if (c->unk0x18 >= pThis->unk0x20) {
		FUN_0041158c(pThis->unk0x24, pThis->unk0x28);
		pThis->unk0x3c = -1.0f;
		return 0;
	}
	if (!pThis->unk0x34 && c->unk0x18 >= pThis->unk0x3c) {
		pThis->unk0x3c = c->unk0x18;
		return 0;
	}
	pThis->unk0x3c = c->unk0x18;
	if (pThis->unk0x40 < 30.0f)
		return 0;
	if (!pThis->unk0x34 && pThis->unk0x38)
		FUN_0041153b(12, pThis->unk0x38);
	if (pThis->unk0x2c <= 0) {
		actor = g_unk0x009ccb00;
		loop = -1;
	}
	else {
		j = pThis->unk0x2c - 1;
		actor = 0;
		for (i = 0; i < 3; i++) {
			if (g_unk0x05d4a358[j][i]) {
				pActor = g_unk0x05d4a358[j][i]->unk0x5c;
				if (pActor && pActor->unk0x18 < pThis->unk0x20) {
					actor = g_unk0x05d4a358[j][i];
					loop = i;
				}
			}
		}
		if (!actor)
			return 0;
	}
	vec.x = a->unk0x0c.x - actor->unk0x0c.x;
	vec.y = a->unk0x0c.y - actor->unk0x0c.y;
	vec.z = a->unk0x0c.z - actor->unk0x0c.z;
	if ((float) fabs(vec.x) > pThis->unk0x14.x)
		return 0;
	if ((float) fabs(vec.y) > pThis->unk0x14.y)
		return 0;
	if ((float) fabs(vec.z) > pThis->unk0x14.z)
		return 0;
	if ((g_unk0x00975e80 & pThis->unk0x34) != pThis->unk0x34) {
		FUN_0041153b(12, pThis->unk0x38);
		return 0;
	}
	if (loop >= 0)
		FUN_004114b7(187, loop);
	if (pThis->unk0x34)
		FUN_004114b7(94, 256);
	FUN_0041153b(pThis->unk0x24, pThis->unk0x28);
	if (pThis->unk0x2e)
		FUN_004114b7(5, pThis->unk0x2e);
	return 0;
}

// FUNCTION: ISLAND2 0x004b906e
int FUN_004b906e(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004b8c3b* pThis = (struct sUnk004b8c3b*) a;

	*b = &pThis->unk0x3c;
	return SAVED_SIZE(struct sUnk004b8c3b, unk0x3c);
}

// FUNCTION: ISLAND2 0x004b9093
int FUN_004b9093(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004b8c3b* pThis = (struct sUnk004b8c3b*) a;

	memcpy(&pThis->unk0x3c, b, SAVED_SIZE(struct sUnk004b8c3b, unk0x3c));
	return 1;
}

// FUNCTION: ISLAND2 0x004b90cc
struct sUnk0041abfe* FUN_004b90cc(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004b90cc* pData = (struct sUnk004b90cc*) b;
	struct sUnk004b8c3b* pThis;

	if (!c) {
		pThis = (struct sUnk004b8c3b*) FUN_0041c028(sizeof(struct sUnk004b8c3b), 1, FILE_NAME, 942);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9370;
	}
	else
		pThis = (struct sUnk004b8c3b*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x3c = -1.0f;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x24 = pData->unk0x0c;
	pThis->unk0x28 = pData->unk0x10;
	pThis->unk0x20 = pData->unk0x00.x * pData->unk0x00.x + pData->unk0x00.y * pData->unk0x00.y + pData->unk0x00.z * pData->unk0x00.z + 16.0f;
	pThis->unk0x2c = pData->unk0x14;
	pThis->unk0x2e = pData->unk0x18;
	pThis->unk0x31 = pData->unk0x1b;
	pThis->unk0x30 = pData->unk0x1a;
	pThis->unk0x34 = pData->unk0x1c;
	if (pThis->unk0x34) {
		if (pData->unk0x20)
			pThis->unk0x38 = pData->unk0x20;
		else
			pThis->unk0x38 = 2;
	}
	else
		pThis->unk0x38 = pData->unk0x20;
	pThis->unk0x40 = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004b9235
int FUN_004b9235(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004b8c3b* pThis = (struct sUnk004b8c3b*) b;

	// The original calls FUN_004b8b05(0, 0, 0, 0), which clears what lies in front of the table: these two.
	g_unk0x05d4a34c = 0;
	g_unk0x05d4a350 = 0;
	FUN_004b8b05(1, 0, 0, 0);
	FUN_0041c050(b);
	return 1;
}
