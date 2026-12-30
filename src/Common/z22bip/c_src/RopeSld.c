#include <string.h>

#include "Common/z22bip/c_hdrs/RopeSld.h"
#include "FileLayout.h"
#include "Manager.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\RopeSld.c"

struct sUnk0041af55 g_unk0x0090d570 = {FUN_007233f0, FUN_00723641, FUN_00723918, FUN_0072365b, FUN_007236bc, FUN_00723697};

// FUNCTION: ISLAND2 0x007233f0
int FUN_007233f0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007233f0* pThis = (struct sUnk007233f0*) b;

	if (!pThis->unk0x48) {
		pThis->unk0x5c--;
		if (pThis->unk0x5c <= 0) {
			pThis->unk0x48 = 1;
			pThis->unk0x58 = 0;
			pThis->unk0x30 = pThis->unk0x18;
		}
		return 1;
	}
	if (pThis->unk0x4c) {
		if (pThis->unk0x64 == 0.0f) {
			pThis->unk0x88 = pThis->unk0x6c->unk0x0c;
			pThis->unk0xc8 = pThis->unk0x68->unk0x0c;
		}
		pThis->unk0x60 = 0.4f;
		FUN_00422a1e(&pThis->unk0x6c->unk0x0c, pThis->unk0x60);
		FUN_00422a1e(&pThis->unk0x68->unk0x0c, pThis->unk0x60);
		pThis->unk0x64 += 1.0f;
		if (pThis->unk0x64 == 50.0f) {
			pThis->unk0x64 = 0.0f;
			pThis->unk0x60 = 0.0f;
			pThis->unk0x4c = 0;
			pThis->unk0x6c->unk0x0c = pThis->unk0x88;
			pThis->unk0x68->unk0x0c = pThis->unk0xc8;
		}
		return 1;
	}
	pThis->unk0x30.x += pThis->unk0x3c.x;
	pThis->unk0x30.y += pThis->unk0x3c.y;
	pThis->unk0x30.z += pThis->unk0x3c.z;
	pThis->unk0x58++;
	if (pThis->unk0x58 >= pThis->unk0x50) {
		pThis->unk0x48 = 0;
		pThis->unk0x5c = 50;
	}
	COPY_VECTOR(pThis->unk0x68->unk0x0c, pThis->unk0x30);
	COPY_VECTOR(pThis->unk0x6c->unk0x0c, pThis->unk0x30);
	return 1;
}

// FUNCTION: ISLAND2 0x00723641
int FUN_00723641(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007233f0* pThis = (struct sUnk007233f0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0072365b
int FUN_0072365b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007233f0* pThis = (struct sUnk007233f0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved007233f0[] = {
	FILE_PART(0x18, struct sUnk007233f0, unk0x18),
	FILE_POINTER(0x68, struct sUnk007233f0, unk0x68),
	FILE_POINTER(0x6c, struct sUnk007233f0, unk0x6c)
};

// FUNCTION: ISLAND2 0x00723697
int FUN_00723697(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007233f0* pThis = (struct sUnk007233f0*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x108, saved007233f0, PART_COUNT(saved007233f0));
}

// FUNCTION: ISLAND2 0x007236bc
int FUN_007236bc(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007233f0* pThis = (struct sUnk007233f0*) a;

	LoadLayout(pThis, b, 0x108, saved007233f0, PART_COUNT(saved007233f0));
	return 1;
}

// FUNCTION: ISLAND2 0x007236f8
struct sUnk0041abfe* FUN_007236f8(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk007236f8* pData = (struct sUnk007236f8*) b;
	struct sUnk007233f0* pThis;
	FILE* fp;
	int number;

	if (!c) {
		pThis = (struct sUnk007233f0*) FUN_0041c028(sizeof(struct sUnk007233f0), 1, FILE_NAME, 218);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d570;
	}
	else
		pThis = (struct sUnk007233f0*) c;
	fp = FUN_0041db33(pData->unk0x00, "rb", FILE_NAME, 228);
	FUN_0041d640(&number, sizeof(int), 1, fp);
	FUN_0041d640(&number, sizeof(int), 1, fp);
	FUN_0041d640(&pThis->unk0x18, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&pThis->unk0x70, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&pThis->unk0x24, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&pThis->unk0x7c, sizeof(struct Vector3), 1, fp);
	FUN_0041dbd9(fp, FILE_NAME, 237);
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x50 = pData->unk0x1c;
	pThis->unk0x3c.x = pThis->unk0x24.x - pThis->unk0x18.x;
	pThis->unk0x3c.y = pThis->unk0x24.y - pThis->unk0x18.y;
	pThis->unk0x3c.z = pThis->unk0x24.z - pThis->unk0x18.z;
	pThis->unk0x3c.x *= 1.0f / pThis->unk0x50;
	pThis->unk0x3c.y *= 1.0f / pThis->unk0x50;
	pThis->unk0x3c.z *= 1.0f / pThis->unk0x50;
	pThis->unk0x48 = 1;
	pThis->unk0x58 = 0;
	pThis->unk0x68 = pData->unk0x24;
	pThis->unk0x6c = pData->unk0x28;
	pThis->unk0x30 = pThis->unk0x18;
	pThis->unk0x4c = 0;
	pThis->unk0x64 = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00723918
int FUN_00723918(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007233f0* pThis = (struct sUnk007233f0*) b;

	FUN_0041c050(b);
	return 1;
}
