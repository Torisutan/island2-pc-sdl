#include <stdio.h>
#include <string.h>

#include "Common/Z01BPK/c_hdrs/GameLoop.h"
#include "Common/Z01BPK/c_hdrs/PepSwitc.h"
#include "Common/Z01BPK/c_hdrs/skate.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGVehic.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z01BPK\\c_src\\PepSwitc.c"

float g_unk0x05d50ed4;
struct sUnk0041af55 g_unk0x00942b10 = {FUN_007ed388, FUN_007ed58d, FUN_007ed702, FUN_007ed5a7, FUN_007ed608, FUN_007ed5e3};

// FUNCTION: ISLAND2 0x007ed150
void FUN_007ed150(struct sUnk007ed150* a, struct sUnk00401b8e* b)
{
	float seconds;

	if (a->unk0x04 > 0.0f && FUN_0042332b(b->unk0x08) != 22)
		a->unk0x04 -= PER_FRAME(1.0f);
	else if (a->unk0x04 <= 0.0f) {
		a->unk0x04 = 0.0f;
		g_unk0x05d50ec0 = 0.0f;
	}
	g_unk0x05d50ed4 = a->unk0x04;
	if (a->unk0x04 <= 0.0f)
		a->unk0x01 = 1;
	seconds = (int) (a->unk0x04 / 30.0f);
	if (g_unk0x05d50ec4) {
		a->unk0x00 = 1;
		g_unk0x05d50ec4 = 0;
		a->unk0x0c += g_unk0x05d50ec0;
		g_unk0x05d50ec0 = 0.0f;
	}
	if (a->unk0x00 && a->unk0x0c > 0.0f) {
		a->unk0x08 += 10.0f;
		a->unk0x0c -= 10.0f;
		if (a->unk0x0c < 0.0f) {
			a->unk0x08 += a->unk0x0c;
			a->unk0x0c = 0.0f;
			a->unk0x00 = 0;
		}
	}
	if (a->unk0x04 >= 0.0f)
		sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%01d:%02d", (int) (seconds / 60.0f), (int) seconds % 60);
	sprintf(g_unk0x05d3fde0.unk0x0c.unk0x04, "%d", (int) a->unk0x08);
	if (g_unk0x05d50ec0 != 0.0f)
		sprintf(g_unk0x05d3fde0.unk0x2d8.unk0x04, "%d", (int) g_unk0x05d50ec0);
	else {
		sprintf(g_unk0x05d3fde0.unk0x208.unk0x04, "                           ", 0);
		sprintf(g_unk0x05d3fde0.unk0x2d8.unk0x04, "    ", 0);
	}
	FUN_00445ecf();
}

// FUNCTION: ISLAND2 0x007ed388
int FUN_007ed388(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007ed388* pThis;
	char found;
	struct Vector3 here;
	int state;
	int flag;

	found = 0;
	flag = 0;
	pThis = (struct sUnk007ed388*) b;
	COPY_POSITION(here, a);
	state = FUN_00411495(pThis->unk0x00.unk0x00);
	switch (state) {
	case 4:
		FUN_007ed150(&pThis->unk0x18, a);
		if (pThis->unk0x18.unk0x01) {
			FUN_007ed47d((int) pThis->unk0x18.unk0x08);
			pThis->unk0x18.unk0x01 = 0;
			pThis->unk0x18.unk0x02 = FUN_0042336a(a->unk0x08, 1.0f);
			FUN_0042336a(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 1.0f);
		}
		break;
	}
	return 2;
}

// Keeps the score and the medal.
// FUNCTION: ISLAND2 0x007ed47d
void FUN_007ed47d(int a)
{
	int bestScore;
	int prize;
	int oldMedal;

	bestScore = FUN_00411495(192);
	if (a > 5000) {
		prize = 3;
		g_unk0x05d50ecc = 3;
	}
	else if (a <= 5000 && a > 2500) {
		prize = 2;
		g_unk0x05d50ecc = 2;
	}
	else if (a <= 2500 && a > 0) {
		prize = 1;
		g_unk0x05d50ecc = 1;
	}
	else
		prize = 0;
	oldMedal = FUN_00411495(141);
	if (prize >= oldMedal) {
		oldMedal = prize;
		FUN_004114b7(141, oldMedal);
	}
	g_unk0x05d50dd0 = oldMedal ? 1 : 2;
	g_unk0x05d50ec8 = a;
	if (a > bestScore) {
		bestScore = a;
		FUN_004114b7(192, bestScore);
		g_unk0x05d50ed0 = 1;
	}
}

// FUNCTION: ISLAND2 0x007ed58d
int FUN_007ed58d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007ed388* pThis = (struct sUnk007ed388*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007ed5a7
int FUN_007ed5a7(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007ed388* pThis = (struct sUnk007ed388*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007ed5e3
int FUN_007ed5e3(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007ed388* pThis = (struct sUnk007ed388*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x28, 0x18);
}

// FUNCTION: ISLAND2 0x007ed608
int FUN_007ed608(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007ed388* pThis = (struct sUnk007ed388*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x28, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x007ed641
struct sUnk0041abfe* FUN_007ed641(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007ed388* pThis;
	int progress;

	if (!c) {
		pThis = (struct sUnk007ed388*) FUN_0041c028(sizeof(struct sUnk007ed388), 1, FILE_NAME, 397);
		pThis->unk0x00.unk0x04 = &g_unk0x00942b10;
	}
	else
		pThis = (struct sUnk007ed388*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	progress = FUN_00411495(88);
	pThis->unk0x18.unk0x04 = 3600.0f;
	pThis->unk0x18.unk0x08 = 0.0f;
	pThis->unk0x18.unk0x00 = 0;
	pThis->unk0x18.unk0x0c = 0.0f;
	pThis->unk0x18.unk0x01 = 0;
	pThis->unk0x18.unk0x02 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007ed702
int FUN_007ed702(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007ed388* pThis = (struct sUnk007ed388*) b;

	FUN_0041c050(b);
	return 1;
}
