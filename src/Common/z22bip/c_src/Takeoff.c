#include <string.h>

#include "Restored.h"
#include "Common/z22bip/c_hdrs/csplane.h"
#include "Common/z22bip/c_hdrs/Init.h"
#include "Common/z22bip/c_hdrs/Takeoff.h"
#include "Common/z22bip/c_hdrs/unk0071cfe0.h"
#include "Common/z22bip/c_hdrs/Walk.h"
#include "F_CurveMgr.h"
#include "Manager.h"
#include "PCDBG_File.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\Takeoff.c"

struct sUnk007209a4* g_unk0x05d507c0;
struct sUnk0041af55 g_unk0x0090d118 = {FUN_007209a4, FUN_00720c44, FUN_00720f4e, FUN_00720c5e, FUN_00720cbf, FUN_00720c9a};

// FUNCTION: ISLAND2 0x00720630
void FUN_00720630(struct sUnk007209a4* a)
{
	switch (a->unk0xb4) {
	case 1:
		if (a->unk0xbc == 1) {
			a->unk0xac += PER_FRAME(1.0f);
			if (a->unk0xc0 == a->unk0xac) {
				a->unk0xbc = 2;
				a->unk0xac = 0.0f;
			}
		}
		else if (a->unk0xbc == 2) {
			a->unk0xac += PER_FRAME(1.0f);
			if (a->unk0xc0 == a->unk0xac) {
				a->unk0xbc = 1;
				a->unk0xac = 0.0f;
				a->unk0xb8--;
				if (!a->unk0xb8) {
					a->unk0xbc = 0;
					a->unk0xd4 = 1;
					a->unk0xb4 = 2;
				}
			}
		}
		break;
	case 2:
		if (a->unk0xd4 == 1) {
			a->unk0xb0 += PER_FRAME(1.0f);
			if (a->unk0xd8 == a->unk0xb0) {
				a->unk0xd4 = 2;
				a->unk0xb0 = 0.0f;
			}
		}
		else if (a->unk0xd4 == 2) {
			a->unk0xb0 += PER_FRAME(1.0f);
			if (a->unk0xdc == a->unk0xb0) {
				a->unk0xd4 = 1;
				a->unk0xb0 = 0.0f;
				a->unk0xd0--;
				if (!a->unk0xd0) {
					a->unk0xd4 = 0;
					a->unk0xb4 = 0;
				}
			}
		}
		break;
	}
}

// FUNCTION: ISLAND2 0x0072086e
void FUN_0072086e()
{
	struct sUnk007209a4* actor;
	struct Vector3 dir;
	struct sUnk00424c9c* pCamera;
	struct sUnk00401b8e* info;
	struct Vector3 here;
	struct Matrix4* rotMat;
	struct Matrix4 transform;
	struct Vector3 to;
	float angle;

	pCamera = &g_unk0x009ccb18;
	info = &g_unk0x00975e44[74];
	actor = g_unk0x05d507c0;
	FUN_00882160(g_unk0x05d5037c, actor->unk0x2c, &to, &transform, 2);
	info->unk0x0c = transform;
	info->unk0x0c.y += actor->unk0xc8 + 4.0f;
	here.x = 0.0f;
	here.y = 6.0f;
	here.z = -20.0f;
	rotMat = &info->unk0x0c;
	angle = 0.65f;
	pCamera->unk0x0c.x = rotMat->x;
	pCamera->unk0x0c.y = rotMat->y + 4.0f;
	pCamera->unk0x0c.z = rotMat->z;
	FUN_00422772(&dir, rotMat, &here);
	pCamera->unk0x00.x += (dir.x - pCamera->unk0x00.x) * angle;
	pCamera->unk0x00.z += (dir.z - pCamera->unk0x00.z) * angle;
	pCamera->unk0x00.y += (dir.y - pCamera->unk0x00.y) * angle;
}

// Unused space: 180 bytes, here transform, vEnd, state, loop, to, count, turned, diff and speed.
// FUNCTION: ISLAND2 0x007209a4
int FUN_007209a4(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007209a4* pThis = (struct sUnk007209a4*) b;
	struct Matrix4 matrix;
	struct sUnk007224f0* info;
	struct sUnk00424c9c* cam;
	struct sUnk0071e94c* pActor;
	struct Matrix4 transform;
	struct Vector3 vEnd;
	int state;
	int loop;
	struct Vector3 to;
	int count;
	struct Matrix4 turned;
	struct Vector3 diff;
	float speed;

	cam = &g_unk0x009ccb18;
	pActor = (struct sUnk0071e94c*) FUN_0086d629(a->unk0x5c);
	pActor = (struct sUnk0071e94c*) pActor->unk0x00.unk0x10;
	info = (struct sUnk007224f0*) FUN_0086d629(g_unk0x00975e44[75].unk0x5c);
	matrix.m[0][0] = 1.0f;
	matrix.m[0][1] = 0.0f;
	matrix.m[0][2] = 0.0f;
	matrix.m[0][3] = 0.0f;
	matrix.m[1][0] = 0.0f;
	matrix.m[1][1] = 1.0f;
	matrix.m[1][2] = 0.0f;
	matrix.m[1][3] = 0.0f;
	matrix.m[2][0] = 0.0f;
	matrix.m[2][1] = 0.0f;
	matrix.m[2][2] = 1.0f;
	matrix.m[2][3] = 0.0f;
	matrix.x = 0.0f;
	matrix.y = 0.0f;
	matrix.z = 0.0f;
	matrix.w = 1.0f;
	if (info->unk0x1c == 0.0f) {
		if (pThis->unk0x18) {
			if (pThis->unk0x1c > 0.0f)
				pThis->unk0x1c -= PER_FRAME(1.0f);
			else
				pThis->unk0x18 = 0;
		}
		else {
			pThis->unk0x2c += PER_FRAME(pThis->unk0x30);
			pThis->unk0x20 -= PER_FRAME(1.0f);
			if (pThis->unk0x20 < 50.0f) {
				pThis->unk0xb4 = 2;
				pThis->unk0xc8 += PER_FRAME(pThis->unk0xcc);
				pThis->unk0xcc += PER_FRAME(0.02f);
			}
			if (pThis->unk0x20 <= 0.0f) {
				pActor->unk0x60 = 400.0f;
				pActor->unk0x4c = pThis->unk0xc8;
				FUN_0042a1a0(g_unk0x05d50520);
				FUN_004114b7(250, 2);
				RestoredMessage(g_unk0x05d50378, g_unk0x05d50470, "BIP2", 200, 45);
			}
		}
	}
	FUN_0072086e();
	return 1;
}

// FUNCTION: ISLAND2 0x00720c44
int FUN_00720c44(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007209a4* pThis = (struct sUnk007209a4*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00720c5e
int FUN_00720c5e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007209a4* pThis = (struct sUnk007209a4*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00720c9a
int FUN_00720c9a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007209a4* pThis = (struct sUnk007209a4*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0xe0, 0x18);
}

// FUNCTION: ISLAND2 0x00720cbf
int FUN_00720cbf(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007209a4* pThis = (struct sUnk007209a4*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0xe0, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00720cfb
struct sUnk0041abfe* FUN_00720cfb(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00720cfb* pData = (struct sUnk00720cfb*) b;
	struct sUnk007209a4* pThis;
	FILE* fp;
	int number;

	if (!c) {
		pThis = (struct sUnk007209a4*) FUN_0041c028(sizeof(struct sUnk007209a4), 1, FILE_NAME, 357);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d118;
	}
	else
		pThis = (struct sUnk007209a4*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	fp = FUN_0041db33(pData->unk0x00, "rb", FILE_NAME, 371);
	FUN_0041d640(&number, sizeof(int), 1, fp);
	FUN_0041d640(&number, sizeof(int), 1, fp);
	FUN_0041d640(&pThis->unk0x34, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&pThis->unk0x4c, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&pThis->unk0x40, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&pThis->unk0x58, sizeof(struct Vector3), 1, fp);
	FUN_0041dbd9(fp, FILE_NAME, 380);
	pThis->unk0x64 = 0;
	g_unk0x05d507c0 = pThis;
	pThis->unk0x68 = 0;
	pThis->unk0x6c = a->unk0x0c;
	pThis->unk0xb4 = 1;
	pThis->unk0xd0 = 3;
	pThis->unk0xd4 = 0;
	pThis->unk0xb0 = 0.0f;
	pThis->unk0xd8 = 5;
	pThis->unk0xdc = 2;
	pThis->unk0xb8 = 4;
	pThis->unk0xbc = 1;
	pThis->unk0xac = 0.0f;
	pThis->unk0xc0 = 8;
	pThis->unk0xc4 = 3;
	pThis->unk0x1c = 20.0f;
	pThis->unk0x18 = 1;
	pThis->unk0x30 = 0.0003f;
	pThis->unk0x2c = 0.0f;
	pThis->unk0x28 = 0;
	pThis->unk0x20 = 100.0f;
	pThis->unk0xc8 = 0.0f;
	pThis->unk0xcc = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00720f4e
int FUN_00720f4e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007209a4* pThis = (struct sUnk007209a4*) b;

	FUN_0041c050(b);
	return 1;
}
