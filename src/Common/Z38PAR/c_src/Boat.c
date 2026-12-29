#include <string.h>
#include <math.h>

#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

#include "Common/Z38PAR/c_hdrs/Boat.h"
#include "Common/Z38PAR/c_hdrs/unk006d7510.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z38PAR\\c_src\\Boat.c"

struct sUnk0041af55 g_unk0x00901a58 = {FUN_006d76c0, FUN_006d77e9, FUN_006d7918, FUN_006d77fc, FUN_006d7845, FUN_006d7827};

// FUNCTION: ISLAND2 0x006d76c0
int FUN_006d76c0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006d76c0* pThis = (struct sUnk006d76c0*) b;
	struct Vector3 newPos;
	struct Vector3 oldPos;
	struct Vector3 dir;

	FUN_004299a0(pThis->unk0x20, &a->unk0x0c);
	COPY_POSITION(newPos, a);
	COPY_POSITION(oldPos, a);
	newPos.x = (float) (sin(pThis->unk0x1c) * 400.0);
	newPos.z = (float) (cos(pThis->unk0x1c) * 400.0);
	pThis->unk0x1c += PER_FRAME(0.003f);
	dir.x = newPos.x - oldPos.x;
	dir.y = newPos.y - oldPos.y;
	dir.z = newPos.z - oldPos.z;
	pThis->unk0x18 = (float) (atan2(dir.x, dir.z) + PI * 0.11f);
	FUN_00421f40(&a->unk0x0c, 0.0f, pThis->unk0x18, 0.0f);
	COPY_VECTOR(a->unk0x0c, newPos);
	return 1;
}

// FUNCTION: ISLAND2 0x006d77e9
int FUN_006d77e9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d76c0* pThis = (struct sUnk006d76c0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006d77fc
int FUN_006d77fc(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006d76c0* pThis = (struct sUnk006d76c0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x006d7827
int FUN_006d7827(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006d76c0* pThis = (struct sUnk006d76c0*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk006d76c0, unk0x18);
}

// FUNCTION: ISLAND2 0x006d7845
int FUN_006d7845(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006d76c0* pThis = (struct sUnk006d76c0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk006d76c0, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x006d786d
struct sUnk0041abfe* FUN_006d786d(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006d76c0* pThis;

	if (!c) {
		pThis = (struct sUnk006d76c0*) FUN_0041c028(sizeof(struct sUnk006d76c0), 1, FILE_NAME, 235);
		pThis->unk0x00.unk0x04 = &g_unk0x00901a58;
		pThis->unk0x20 = FUN_00429900("James01", &g_unk0x00975e44[40].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
	}
	else
		pThis = (struct sUnk006d76c0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0.0f;
	pThis->unk0x1c = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006d7918
int FUN_006d7918(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d76c0* pThis = (struct sUnk006d76c0*) b;

	FUN_0041c050(b);
	return 1;
}
