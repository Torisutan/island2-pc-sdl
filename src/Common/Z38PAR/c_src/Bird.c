#include <string.h>
#include <math.h>

#include "Platform.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

#include "Common/Z38PAR/c_hdrs/Bird.h"
#include "Common/Z38PAR/c_hdrs/unk006d7510.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z38PAR\\c_src\\Bird.c"

struct sUnk0041af55 g_unk0x00901ab0 = {FUN_006d7940, FUN_006d7e54, FUN_006d7fb2, FUN_006d7e67, FUN_006d7eb0, FUN_006d7e92};

static float fourth;

// Unused space: 4 bytes, here angle.
// FUNCTION: ISLAND2 0x006d7940
int FUN_006d7940(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006d7940* pThis = (struct sUnk006d7940*) b;
	float chance;
	struct Vector3 oldPos;
	float angle;
	struct Vector3 newPos;
	struct Vector3 dir;

	COPY_POSITION(newPos, &g_unk0x00975e44[9]);
	chance = FUN_004209ae(50.0f);
	if (chance < 1.0f)
		FUN_00429ff0(g_unk0x05d4e394, &newPos.x);
	FUN_00429ff0(g_unk0x05d4e354, &newPos.x);
	COPY_POSITION(oldPos, &g_unk0x00975e44[9]);
	newPos.x = (float) (sin(pThis->unk0x1c * 2.0f) * 60.0) + 35.784f;
	newPos.y = 934.517f;
	newPos.z = (float) (cos(pThis->unk0x1c) * 60.0) + 29.474f;
	pThis->unk0x1c += PER_FRAME(0.016f);
	dir.x = newPos.x - oldPos.x;
	dir.y = newPos.y - oldPos.y;
	dir.z = newPos.z - oldPos.z;
	pThis->unk0x18 = (float) (atan2(dir.x, dir.z) - PI / 20);
	FUN_00421f40(&g_unk0x00975e44[9].unk0x0c, 0.0f, pThis->unk0x18, 0.0f);
	COPY_VECTOR(g_unk0x00975e44[9].unk0x0c, newPos);
	FUN_0042336a(g_unk0x00975e44[9].unk0x08, 2.0f);
	COPY_POSITION(newPos, &g_unk0x00975e44[10]);
	chance = FUN_004209ae(50.0f);
	if (chance < 1.0f)
		FUN_00429ff0(g_unk0x05d4e398, &newPos.x);
	FUN_00429ff0(g_unk0x05d4e35c, &newPos.x);
	COPY_POSITION(oldPos, &g_unk0x00975e44[10]);
	newPos.x = (float) (sin(pThis->unk0x20 * 2.0f) * 65.0) + 35.784f;
	newPos.y = 954.517f;
	newPos.z = (float) (cos(pThis->unk0x20) * 65.0) + 29.474f;
	pThis->unk0x20 += PER_FRAME(0.011f);
	dir.x = newPos.x - oldPos.x;
	dir.y = newPos.y - oldPos.y;
	dir.z = newPos.z - oldPos.z;
	pThis->unk0x18 = (float) atan2(dir.x, dir.z);
	FUN_00421f40(&g_unk0x00975e44[10].unk0x0c, 0.0f, pThis->unk0x18, 0.0f);
	COPY_VECTOR(g_unk0x00975e44[10].unk0x0c, newPos);
	FUN_0042336a(g_unk0x00975e44[10].unk0x08, 2.0f);
	COPY_POSITION(newPos, &g_unk0x00975e44[11]);
	chance = FUN_004209ae(50.0f);
	if (chance < 1.0f)
		FUN_00429ff0(g_unk0x05d4e364, &newPos.x);
	FUN_00429ff0(g_unk0x05d4e358, &newPos.x);
	COPY_POSITION(oldPos, &g_unk0x00975e44[11]);
	newPos.x = (float) (sin(pThis->unk0x24 * 2.0f) * 48.0) + 35.784f;
	newPos.y = 944.517f;
	newPos.z = (float) (cos(pThis->unk0x24) * 48.0) + 29.474f;
	pThis->unk0x24 += PER_FRAME(0.014f);
	dir.x = newPos.x - oldPos.x;
	dir.y = newPos.y - oldPos.y;
	dir.z = newPos.z - oldPos.z;
	pThis->unk0x18 = (float) atan2(dir.x, dir.z);
	FUN_00421f40(&g_unk0x00975e44[11].unk0x0c, 0.0f, pThis->unk0x18, 0.0f);
	COPY_VECTOR(g_unk0x00975e44[11].unk0x0c, newPos);
	FUN_0042336a(g_unk0x00975e44[11].unk0x08, 2.0f);
	if (PlatformIsHarder()) {
		// The original hides the fourth one. Its way is like those of the others, below them.
		COPY_POSITION(oldPos, &g_unk0x00975e44[12]);
		newPos.x = (float) (sin(fourth * 2.0f) * 55.0) + 35.784f;
		newPos.y = 924.517f;
		newPos.z = (float) (cos(fourth) * 55.0) + 29.474f;
		fourth += PER_FRAME(0.012f);
		dir.x = newPos.x - oldPos.x;
		dir.z = newPos.z - oldPos.z;
		FUN_00421f40(&g_unk0x00975e44[12].unk0x0c, 0.0f, (float) atan2(dir.x, dir.z), 0.0f);
		COPY_VECTOR(g_unk0x00975e44[12].unk0x0c, newPos);
		FUN_0042336a(g_unk0x00975e44[12].unk0x08, 2.0f);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006d7e54
int FUN_006d7e54(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d7940* pThis = (struct sUnk006d7940*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006d7e67
int FUN_006d7e67(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006d7940* pThis = (struct sUnk006d7940*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x006d7e92
int FUN_006d7e92(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006d7940* pThis = (struct sUnk006d7940*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk006d7940, unk0x18);
}

// FUNCTION: ISLAND2 0x006d7eb0
int FUN_006d7eb0(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006d7940* pThis = (struct sUnk006d7940*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk006d7940, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x006d7ed8
struct sUnk0041abfe* FUN_006d7ed8(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006d7940* pThis;

	if (!c) {
		pThis = (struct sUnk006d7940*) FUN_0041c028(sizeof(struct sUnk006d7940), 1, FILE_NAME, 271);
		pThis->unk0x00.unk0x04 = &g_unk0x00901ab0;
	}
	else
		pThis = (struct sUnk006d7940*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0.0f;
	pThis->unk0x1c = 0.0f;
	pThis->unk0x20 = 8.0f;
	pThis->unk0x24 = 15.0f;
	FUN_004232a3(g_unk0x00975e44[9].unk0x08, 1, 0.0f);
	FUN_004232a3(g_unk0x00975e44[10].unk0x08, 1, 4.0f);
	FUN_004232a3(g_unk0x00975e44[11].unk0x08, 1, 8.0f);
	if (PlatformIsHarder()) {
		fourth = 3.0f;
		g_unk0x00975e44[12].unk0x60 |= 2;
		FUN_004232a3(g_unk0x00975e44[12].unk0x08, 1, 5.0f);
	}
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006d7fb2
int FUN_006d7fb2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d7940* pThis = (struct sUnk006d7940*) b;

	FUN_0041c050(b);
	return 1;
}
