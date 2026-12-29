#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/BOTMUSIC.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "SoundClass.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk00421f40.h"
#include "unk00426290.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk008765e0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\BOTMUSIC.c"

struct sUnk0041af55 g_unk0x008ba0b8 = {FUN_004d0d40, FUN_004d0e49, FUN_004d10a4, FUN_004d0e96, FUN_004d0fb8, FUN_004d0f93};

struct Vector3 g_unk0x008ba0d0 = {0.0f, -1.12f, 0.2f};

struct sUnk0041af55 g_unk0x008ba0e0 = {FUN_004d10d4, FUN_004d13f2, FUN_004d1559, FUN_004d140c, FUN_004d146d, FUN_004d1448};

unsigned char g_unk0x05d4a3a4;

// Unused space: 4 bytes, here time.
// FUNCTION: ISLAND2 0x004d0d40
int FUN_004d0d40(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d0d40* pThis = (struct sUnk004d0d40*) b;
	int value = FUN_00411495(88);
	float time;

	if (value < 56 || value >= 61) {
		a->unk0x60 &= ~2;
		return 0;
	}
	a->unk0x60 |= 0x12;
	FUN_004114b7(pThis->unk0x00.unk0x00, 1);
	pThis->unk0x24 += DEGREES(30);
	if (pThis->unk0x24 < -PI)
		pThis->unk0x24 += 2 * PI;
	else if (pThis->unk0x24 > PI)
		pThis->unk0x24 -= 2 * PI;
	pThis->unk0x1c = (float) (sin(pThis->unk0x24) * 0.2f) + 0.8f;
	return 1;
}

// FUNCTION: ISLAND2 0x004d0e49
int FUN_004d0e49(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d0d40* pThis = (struct sUnk004d0d40*) b;

	if (g_unk0x05d4a3a4)
		FUN_00857f50(0);
	else
		FUN_00857f50(1);
	g_unk0x05d4a3a4 = 0;
	return 1;
}

// FUNCTION: ISLAND2 0x004d0e96
int FUN_004d0e96(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d0d40* pThis = (struct sUnk004d0d40*) b;
	struct Matrix4 mat;
	struct Matrix4 offset;
	struct Matrix4 parent;
	struct Matrix4* pBone = &offset;

	a->unk0x60 |= 3;
	FUN_00422342(&mat, 0.0f, 0.0f, 0.0f, g_unk0x008ba0d0.x, g_unk0x008ba0d0.y, g_unk0x008ba0d0.z, pThis->unk0x1c, pThis->unk0x1c, pThis->unk0x1c);
	pBone = FUN_00423858(g_unk0x009ccb00->unk0x08, 16);
	FUN_004225e5(&parent, pBone, &mat);
	FUN_004225e5(&a->unk0x0c, &g_unk0x009ccb00->unk0x0c, &parent);
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d0f93
int FUN_004d0f93(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d0d40* pThis = (struct sUnk004d0d40*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk004d0d40, unk0x18);
}

// FUNCTION: ISLAND2 0x004d0fb8
int FUN_004d0fb8(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d0d40* pThis = (struct sUnk004d0d40*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk004d0d40, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x004d0ff1
struct sUnk0041abfe* FUN_004d0ff1(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk004d0d40* pThis;

	if (!c) {
		pThis = (struct sUnk004d0d40*) FUN_0041c028(sizeof(struct sUnk004d0d40), 1, FILE_NAME, 627);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba0b8;
	}
	else
		pThis = (struct sUnk004d0d40*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	a->unk0x60 |= 0x10;
	pThis->unk0x18 = 0;
	pThis->unk0x24 = 0.0f;
	pThis->unk0x20 = 0.01f;
	pThis->unk0x1c = 0.8f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d10a4
int FUN_004d10a4(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d0d40* pThis = (struct sUnk004d0d40*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004d10d4
int FUN_004d10d4(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d10d4* pThis = (struct sUnk004d10d4*) b;
	int loop;
	float vol;
	float pace;

	if (!FUN_00411495(34)) {
		if (d & 0x4000000)
			FUN_0041158c(pThis->unk0x00.unk0x00, 0x4000000);
		return 0;
	}
	if (c->unk0x18 > 576.0f) {
		pThis->unk0x18 -= PER_FRAME(5.0f);
		if (pThis->unk0x18 <= 0.0f) {
			if (d & 0x4000000) {
				FUN_0041158c(pThis->unk0x00.unk0x00, 0x4000000);
				FUN_00426290(a->unk0x04, 0);
				FUN_004299c0(pThis->unk0x14, 1, 1, 1);
			}
			return 0;
		}
	}
	FUN_008765e0(c);
	g_unk0x05d4a3a4 = 1;
	if (g_unk0x009ccafc != pThis->unk0x00.unk0x08) {
		pThis->unk0x18 = 0.0f;
		FUN_004232a3(a->unk0x08, 250, 0.0f);
		FUN_0041158c(pThis->unk0x00.unk0x00, 0x1000000);
		FUN_0041153b(pThis->unk0x00.unk0x00, 1);
		FUN_004299c0(pThis->unk0x14, 2, 1, 1);
		FUN_004225e5(&pThis->unk0x1c, &a->unk0x0c, FUN_00423858(a->unk0x08, 10));
		FUN_004299a0(pThis->unk0x14, &pThis->unk0x1c);
	}
	if (!(d & 0x4000000))
		FUN_0041153b(pThis->unk0x00.unk0x00, 0x4000000);
	FUN_00426290(a->unk0x04, 7);
	pThis->unk0x18 += PER_FRAME(1.0f);
	loop = pThis->unk0x18;
	loop /= 120;
	loop++;
	if (loop > 3 && c->unk0x18 > 144.0f) {
		loop = 3;
		pThis->unk0x18 = 240.0f;
	}
	FUN_004225e5(&pThis->unk0x1c, &a->unk0x0c, FUN_00423858(a->unk0x08, 10));
	vol = pThis->unk0x18 / 610.0f;
	FUN_004338a0(pThis->unk0x14, 8, &vol);
	FUN_004338a0(pThis->unk0x14, 9, &vol);
	vol = (float) (vol * 0.3) + 0.1;
	FUN_004338a0(pThis->unk0x14, 0, &vol);
	pace = loop;
	if (loop >= 6) {
		FUN_0041153b(pThis->unk0x00.unk0x00, 0x1000000);
		pThis->unk0x18 = 0.0f;
		FUN_004299c0(pThis->unk0x14, 1, 1, 1);
	}
	else
		FUN_0042336a(a->unk0x08, pace);
	return 1;
}

// FUNCTION: ISLAND2 0x004d13f2
int FUN_004d13f2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d10d4* pThis = (struct sUnk004d10d4*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004d140c
int FUN_004d140c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d10d4* pThis = (struct sUnk004d10d4*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d1448
int FUN_004d1448(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d10d4* pThis = (struct sUnk004d10d4*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk004d10d4, unk0x18);
}

// FUNCTION: ISLAND2 0x004d146d
int FUN_004d146d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d10d4* pThis = (struct sUnk004d10d4*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk004d10d4, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x004d14a6
struct sUnk0041abfe* FUN_004d14a6(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk004d10d4* pThis;

	if (!c) {
		pThis = (struct sUnk004d10d4*) FUN_0041c028(sizeof(struct sUnk004d10d4), 1, FILE_NAME, 1022);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba0e0;
		pThis->unk0x14 = FUN_00429900("music01.par", &pThis->unk0x1c, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	}
	else
		pThis = (struct sUnk004d10d4*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d1559
int FUN_004d1559(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d10d4* pThis = (struct sUnk004d10d4*) b;

	FUN_0041c050(b);
	return 1;
}
