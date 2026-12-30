#include "MeetPepp.h"
#include <string.h>

#include "Common/Z02LGI/c_hdrs/MeetPepp.h"
#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "Common/Z02LGI/c_hdrs/Turn2Pep.h"
#include "DrawHUD.h"
#include "Pizza.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGMFIG.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\MeetPepp.c"

struct sUnk0041af55 g_unk0x008b9d20 = {FUN_004cb050, FUN_004cb345, FUN_004cb4d2, FUN_004cb35f, FUN_004cb3c0, FUN_004cb39b};

// FUNCTION: ISLAND2 0x004cb050
int FUN_004cb050(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004cb3f9* pNode = (struct sUnk004cb3f9*) b;
	struct sUnk0087d84e* pFigure = (struct sUnk0087d84e*) c->unk0x00;
	int n;
	struct Vector3 dir;
	float height;
	int finished;

	if (pNode->unk0x00.unk0x08 != g_unk0x009ccafc) {
		if (pNode->unk0x20 && pNode->unk0x22)
			FUN_004474a2(c->unk0x10, FUN_004478d8(pNode->unk0x22, pNode->unk0x20));
		if (d & 0x8000 && g_unk0x05de207c)
			FUN_00875d62(g_unk0x05de207c->unk0x5c, a, 480.0f);
		pNode->unk0x24 = pNode->unk0x18;
		if (pNode->unk0x14 == -1)
			FUN_004232a3(a->unk0x08, pFigure->unk0x30, 0.0f);
		else
			FUN_004232a3(a->unk0x08, pNode->unk0x14, 0.0f);
	}
	else {
		finished = FUN_0042336a(a->unk0x08, 1.0f);
		if (finished) {
			if (!pNode->unk0x24) {
				FUN_004b82e0(a, pNode->unk0x1e, pNode->unk0x00.unk0x00, pNode->unk0x1c);
				pNode->unk0x24 = -9;
			}
			else {
				if (pNode->unk0x24 > 0)
					pNode->unk0x24--;
				if (pNode->unk0x14 == -1)
					FUN_004232a3(a->unk0x08, pFigure->unk0x30, 0.0f);
				else
					FUN_004232a3(a->unk0x08, pNode->unk0x14, 0.0f);
			}
		}
		else if (pNode->unk0x20 && pNode->unk0x22) {
			COPY_POSITION(dir, a);
			n = FUN_00447390(c->unk0x10, &dir, &a->unk0x50, &height);
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		}
		if (pNode->unk0x24 == -9 && (d & pNode->unk0x1a) == pNode->unk0x1a)
			pNode->unk0x24 = -10;
		if (pNode->unk0x24 == -10) {
			if (d & 0x8000) {
				if (g_unk0x05de207c)
					FUN_00875d62(g_unk0x05de207c->unk0x5c, a, 0.0f);
				FUN_0041158c(pNode->unk0x00.unk0x00, 0x8000);
			}
			if (pNode->unk0x00.unk0x0c == pNode->unk0x00.unk0x0e)
				FUN_0041158c(pNode->unk0x00.unk0x00, pNode->unk0x00.unk0x0c);
			else
				FUN_0041153b(pNode->unk0x00.unk0x00, pNode->unk0x00.unk0x0c);
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004cb345
int FUN_004cb345(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cb3f9* pThis = (struct sUnk004cb3f9*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004cb35f
int FUN_004cb35f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004cb3f9* pThis = (struct sUnk004cb3f9*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004cb39b
int FUN_004cb39b(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004cb3f9* pThis = (struct sUnk004cb3f9*) a;

	*b = &pThis->unk0x24;
	return SAVED_TO(0x28, 0x24);
}

// FUNCTION: ISLAND2 0x004cb3c0
int FUN_004cb3c0(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004cb3f9* pThis = (struct sUnk004cb3f9*) a;

	memcpy(&pThis->unk0x24, b, SAVED_TO(0x28, 0x24));
	return 1;
}

// FUNCTION: ISLAND2 0x004cb3f9
struct sUnk0041abfe* FUN_004cb3f9(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004cb3f9Data* pData = (struct sUnk004cb3f9Data*) b;
	struct sUnk004cb3f9* pThis;

	if (!c) {
		pThis = (struct sUnk004cb3f9*) FUN_0041c028(sizeof(struct sUnk004cb3f9), 1, FILE_NAME, 275);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9d20;
	}
	else
		pThis = (struct sUnk004cb3f9*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x18 = pData->unk0x04;
	pThis->unk0x1c = pData->unk0x08;
	pThis->unk0x1e = pData->unk0x06;
	pThis->unk0x1a = pData->unk0x0a;
	pThis->unk0x20 = pData->unk0x0c;
	pThis->unk0x22 = pData->unk0x0e;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004cb4d2
int FUN_004cb4d2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cb3f9* pThis = (struct sUnk004cb3f9*) b;

	FUN_0041c050(b);
	return 1;
}
