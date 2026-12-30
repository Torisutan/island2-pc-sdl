#include <math.h>
#include <string.h>

#include "Common/z22bip/c_hdrs/Landing.h"
#include "Common/z22bip/c_hdrs/unk0071cfe0.h"
#include "Common/z22bip/c_hdrs/Walk.h"
#include "Manager.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\Landing.c"

struct sUnk0041af55 g_unk0x0090d4a8 = {FUN_00722dbc, FUN_0072318c, FUN_007233b2, FUN_007231a6, FUN_00723207, FUN_007231e2};

// FUNCTION: ISLAND2 0x00722c50
void FUN_00722c50(struct sUnk00722dbc* a)
{
}

// FUNCTION: ISLAND2 0x00722c55
void FUN_00722c55(struct sUnk00401b8e* a, struct sUnk00722dbc* b)
{
	struct Vector3 pos;

	COPY_POSITION(pos, a);
	pos.x = b->unk0x28.x - pos.x;
	pos.y = b->unk0x28.y - pos.y;
	pos.z = b->unk0x28.z - pos.z;
	b->unk0x58.x = pos.x * 0.02f;
	b->unk0x58.y = pos.y * 0.02f;
	b->unk0x58.z = pos.z * 0.02f;
	b->unk0x80 = (float) atan2(b->unk0x58.x, b->unk0x58.z);
	b->unk0x1c = 50;
	b->unk0x20 = 30;
	b->unk0x70.x = b->unk0x34.x - b->unk0x28.x;
	b->unk0x70.y = b->unk0x34.y - b->unk0x28.y;
	b->unk0x70.z = b->unk0x34.z - b->unk0x28.z;
	b->unk0x70.x *= 0.02f;
	b->unk0x70.y *= 0.02f;
	b->unk0x70.z *= 0.02f;
	b->unk0x84 = (float) atan2(b->unk0x70.x, b->unk0x70.z);
}

// Unused space: 120 bytes, here pos, transform, newPos, vNorm, vEnd, loop and count.
// FUNCTION: ISLAND2 0x00722dbc
int FUN_00722dbc(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00722dbc* pThis = (struct sUnk00722dbc*) b;
	struct Vector3 pos;
	struct sUnk00424c9c* pCamera;
	struct sUnk0071e94c* pActor;
	struct Matrix4 transform;
	struct Vector3 newPos;
	struct Vector3 vNorm;
	struct Vector3 vEnd;
	struct Vector3 to;
	int loop;
	int count;
	struct Matrix4* turned;
	float speed;

	pCamera = &g_unk0x009ccb18;
	pActor = (struct sUnk0071e94c*) FUN_0086d629(a->unk0x5c);
	pActor = (struct sUnk0071e94c*) pActor->unk0x00.unk0x10;
	if (!pThis->unk0x18) {
		FUN_00722c55(a, pThis);
		pThis->unk0x18 = 1;
		COPY_POSITION(pThis->unk0x64, a);
	}
	FUN_00722c50(pThis);
	if (pThis->unk0x1c > 0) {
		pActor->unk0x4c += pThis->unk0x58.y;
		FUN_004220a1(&a->unk0x0c, 0.0f, pThis->unk0x80, 0.0f);
		pThis->unk0x64.x += pThis->unk0x58.x;
		pThis->unk0x64.y += pThis->unk0x58.y;
		pThis->unk0x64.z += pThis->unk0x58.z;
		a->unk0x0c.x = pThis->unk0x64.x;
		a->unk0x0c.y = pThis->unk0x64.y;
		a->unk0x0c.z = pThis->unk0x64.z;
		pThis->unk0x1c--;
		pActor->unk0x7c = pThis->unk0x80;
	}
	else {
		FUN_0042a1a0(g_unk0x05d50508);
		FUN_0042a1b0(g_unk0x05d5050c);
		FUN_0042a1b0(g_unk0x05d50550);
		FUN_0042a1b0(g_unk0x05d50564);
		pThis->unk0x24 = 1;
		FUN_004220a1(&a->unk0x0c, 0.0f, pThis->unk0x84, 0.0f);
		pThis->unk0x64.x += pThis->unk0x70.x;
		pThis->unk0x64.y += pThis->unk0x70.y;
		pThis->unk0x64.z += pThis->unk0x70.z;
		a->unk0x0c.x = pThis->unk0x64.x;
		a->unk0x0c.y = pThis->unk0x64.y;
		a->unk0x0c.z = pThis->unk0x64.z;
		pThis->unk0x20--;
		if (pThis->unk0x20 <= 0) {
			pThis->unk0x70.z = 0.0f;
			pThis->unk0x70.y = 0.0f;
			pThis->unk0x70.x = 0.0f;
			pActor->unk0x9c = 1;
			FUN_004114b7(250, 2);
			pActor->unk0x40 = 0.0f;
			pActor->unk0x34 = 0.0f;
			FUN_0042a1b0(g_unk0x05d50508);
		}
		pActor->unk0x7c = pThis->unk0x84;
	}
	to.x = 0.0f;
	to.y = 6.0f;
	to.z = -20.0f;
	turned = &a->unk0x0c;
	speed = 0.65f;
	pCamera->unk0x0c.x = turned->x;
	pCamera->unk0x0c.y = turned->y + 4.0f;
	pCamera->unk0x0c.z = turned->z;
	pCamera->unk0x00.x = -900.0f;
	pCamera->unk0x00.y = 70.0f;
	pCamera->unk0x00.z = 400.0f;
	return 1;
}

// FUNCTION: ISLAND2 0x0072318c
int FUN_0072318c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00722dbc* pThis = (struct sUnk00722dbc*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007231a6
int FUN_007231a6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00722dbc* pThis = (struct sUnk00722dbc*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007231e2
int FUN_007231e2(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00722dbc* pThis = (struct sUnk00722dbc*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x88, 0x18);
}

// FUNCTION: ISLAND2 0x00723207
int FUN_00723207(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00722dbc* pThis = (struct sUnk00722dbc*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x88, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00723240
struct sUnk0041abfe* FUN_00723240(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00723240* pData = (struct sUnk00723240*) b;
	struct sUnk00722dbc* pThis;
	FILE* fp;
	int number;

	if (!c) {
		pThis = (struct sUnk00722dbc*) FUN_0041c028(sizeof(struct sUnk00722dbc), 1, FILE_NAME, 339);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d4a8;
	}
	else
		pThis = (struct sUnk00722dbc*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	pThis->unk0x7c = 0;
	fp = FUN_0041db33(pData->unk0x00, "rb", FILE_NAME, 356);
	FUN_0041d640(&number, sizeof(int), 1, fp);
	FUN_0041d640(&number, sizeof(int), 1, fp);
	FUN_0041d640(&pThis->unk0x28, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&pThis->unk0x40, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&pThis->unk0x34, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&pThis->unk0x4c, sizeof(struct Vector3), 1, fp);
	FUN_0041dbd9(fp, FILE_NAME, 365);
	pThis->unk0x28.y += 2.0;
	pThis->unk0x34.y += 2.0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007233b2
int FUN_007233b2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00722dbc* pThis = (struct sUnk00722dbc*) b;

	FUN_0041c050(b);
	return 1;
}
