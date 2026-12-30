#include <string.h>

#include "Common/z22bip/c_hdrs/Recover.h"
#include "Common/z22bip/c_hdrs/Walk.h"
#include "compiler.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\Recover.c"

struct Vector3 g_unk0x05d50818;
struct Vector3 g_unk0x05d50828;
float g_unk0x05d50834;
float g_unk0x05d50838;
struct sUnk0041af55 g_unk0x0090d6d8 = {FUN_00724750, FUN_00724a43, FUN_00724b7b, FUN_00724a5d, FUN_00724abe, FUN_00724a99};

// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x00724750
int FUN_00724750(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00724750* pThis = (struct sUnk00724750*) b;
	struct sUnk00424c9c* pCam;
	struct Vector3 from;
	int i;
	struct sUnk0071e94c* pActor;

	pActor = g_unk0x05d507a8;
	pCam = &g_unk0x009ccb18;
	switch (pThis->unk0x18) {
	case 0:
		pThis->unk0x1c.x = g_unk0x05d50828.x - g_unk0x05d50818.x;
		pThis->unk0x1c.y = g_unk0x05d50828.y - g_unk0x05d50818.y;
		pThis->unk0x1c.z = g_unk0x05d50828.z - g_unk0x05d50818.z;
		pThis->unk0x1c.x *= 1.0f / 30.0f;
		pThis->unk0x1c.y *= 1.0f / 30.0f;
		pThis->unk0x1c.z *= 1.0f / 30.0f;
		COPY_POSITION(pThis->unk0x28, a);
		pThis->unk0x18 = 1;
		pThis->unk0x3c = (g_unk0x05d50834 - g_unk0x05d50838) / 30.0f;
		pThis->unk0x34 = 0;
		FALLTHROUGH;
	case 1:
		from.x = PER_FRAME(1.0f) * pThis->unk0x1c.x;
		from.y = PER_FRAME(1.0f) * pThis->unk0x1c.y;
		from.z = PER_FRAME(1.0f) * pThis->unk0x1c.z;
		pThis->unk0x28.x += pThis->unk0x1c.x;
		pThis->unk0x28.y += pThis->unk0x1c.y;
		pThis->unk0x28.z += pThis->unk0x1c.z;
		COPY_VECTOR(a->unk0x0c, pThis->unk0x28);
		pThis->unk0x38 = pThis->unk0x28.y;
		g_unk0x05d50838 += PER_FRAME(pThis->unk0x3c);
		a->unk0x50 = g_unk0x05d50838;
		pActor->unk0x7c = g_unk0x05d50838;
		pActor->unk0x4c = pThis->unk0x28.y;
		pThis->unk0x34++;
		if (pThis->unk0x34 >= 30) {
			pThis->unk0x18 = 0;
			FUN_004114b7(250, 2);
		}
		break;
	}
	FUN_004220a1(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f);
	{
		struct Vector3 pos;
		struct Vector3 dir;
		struct Matrix4* matrix;
		float angle;

		dir.x = 0.0f;
		dir.y = 6.0f;
		dir.z = -20.0f;
		matrix = &a->unk0x0c;
		angle = 0.06f;
		pCam->unk0x0c.x = matrix->x;
		pCam->unk0x0c.y = matrix->y + 4.0f;
		pCam->unk0x0c.z = matrix->z;
		FUN_00422772(&pos, matrix, &dir);
		pCam->unk0x00.x += (pos.x - pCam->unk0x00.x) * angle;
		pCam->unk0x00.z += (pos.z - pCam->unk0x00.z) * angle;
		pCam->unk0x00.y += (pos.y - pCam->unk0x00.y) * 8.0f * angle;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00724a43
int FUN_00724a43(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00724750* pThis = (struct sUnk00724750*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00724a5d
int FUN_00724a5d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00724750* pThis = (struct sUnk00724750*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00724a99
int FUN_00724a99(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00724750* pThis = (struct sUnk00724750*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x40, 0x18);
}

// FUNCTION: ISLAND2 0x00724abe
int FUN_00724abe(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00724750* pThis = (struct sUnk00724750*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x40, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00724af7
struct sUnk0041abfe* FUN_00724af7(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00724750* pThis;

	if (!c) {
		pThis = (struct sUnk00724750*) FUN_0041c028(sizeof(struct sUnk00724750), 1, FILE_NAME, 289);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d6d8;
	}
	else
		pThis = (struct sUnk00724750*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00724b7b
int FUN_00724b7b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00724750* pThis = (struct sUnk00724750*) b;

	FUN_0041c050(b);
	return 1;
}
