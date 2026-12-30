#include <string.h>

#include "Common/Z27TRX/c_hdrs/gate.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00421f40.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z27TRX\\c_src\\gate.c"

struct sUnk0041af55 g_unk0x008fdee0 = {FUN_006a4fd0, FUN_006a5071, 0, 0, FUN_006a50ca, FUN_006a50a5};

// FUNCTION: ISLAND2 0x006a4fd0
int FUN_006a4fd0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006a4fd0* pThis = (struct sUnk006a4fd0*) b;
	int state;

	state = FUN_00411495(250);
	if (state == 5 && pThis->unk0x1c < PI / 2) {
		pThis->unk0x1c += 0.0174532f;
		FUN_004220a1(pThis->unk0x14, 0.0f, pThis->unk0x1c, 0.0f);
		FUN_004220a1(pThis->unk0x18, 0.0f, -pThis->unk0x1c, 0.0f);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006a5071
int FUN_006a5071(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006a4fd0* pThis = (struct sUnk006a4fd0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006a508b
int FUN_006a508b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006a4fd0* pThis = (struct sUnk006a4fd0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006a50a5
int FUN_006a50a5(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006a4fd0* pThis = (struct sUnk006a4fd0*) a;

	*b = &pThis->unk0x1c;
	return SAVED_TO(0x20, 0x1c);
}

// FUNCTION: ISLAND2 0x006a50ca
int FUN_006a50ca(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006a4fd0* pThis = (struct sUnk006a4fd0*) a;

	memcpy(&pThis->unk0x1c, b, SAVED_TO(0x20, 0x1c));
	return 1;
}

// FUNCTION: ISLAND2 0x006a5103
struct sUnk0041abfe* FUN_006a5103(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006a4fd0* pThis;

	if (!c) {
		pThis = (struct sUnk006a4fd0*) FUN_0041c028(sizeof(struct sUnk006a4fd0), 1, FILE_NAME, 184);
		pThis->unk0x00.unk0x04 = &g_unk0x008fdee0;
	}
	else {
		pThis = (struct sUnk006a4fd0*) c;
		pThis->unk0x14 = FUN_00425a00(g_unk0x00975e44[57].unk0x04, 1);
		pThis->unk0x18 = FUN_00425a00(g_unk0x00975e44[57].unk0x04, 2);
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x1c = 0.0f;
	return &pThis->unk0x00;
}
