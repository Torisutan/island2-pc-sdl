#include <string.h>

#include "Common/Z21FSH/c_hdrs/FSwitch.h"
#include "Common/Z21FSH/c_hdrs/Fisherman.h"
#include "Common/Z21FSH/c_hdrs/Fishing.h"
#include "DrawHUD.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00401a20.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk008819f0.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z21FSH\\c_src\\Fisherman.c"

struct sUnk0041af55 g_unk0x00949e48 = {FUN_0080ebc0, FUN_0080edf9, FUN_0080ef9c, FUN_0080ee13, FUN_0080ee74, FUN_0080ee4f};
int g_unk0x00949e60[8] = {23, 21, 19, 17, 14, 10, 8, 7};

// Walks to the place that was chosen, and then looks at the player.
// FUNCTION: ISLAND2 0x0080ebc0
int FUN_0080ebc0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0080eead* pThis = (struct sUnk0080eead*) b;
	float height;
	float dummy;
	int result;

	result = FUN_00447390(c->unk0x10, &pThis->unk0x18, &pThis->unk0x24, &dummy);
	height = FUN_00881a12(&pThis->unk0x18, 16.0f);
	if (height != -1e38f)
		pThis->unk0x18.y = height;
	FUN_0042336a(a->unk0x08, 1.0f);
	switch (pThis->unk0x28) {
	case 0:
		FUN_004468e4(c->unk0x10, 2, 0);
		FUN_00446c02(c->unk0x10);
		pThis->unk0x28 = 1;
		FUN_004232a3(a->unk0x08, 13, 0.0f);
		break;
	case 1:
		if (result == 2) {
			pThis->unk0x28 = 2;
			FUN_004232a3(a->unk0x08, 58, 0.0f);
			FUN_004473e9(c->unk0x10, &g_unk0x00975e44[6]);
		}
		break;
	case 2:
		if (g_unk0x05d51570->unk0xdc) {
			g_unk0x05d51570->unk0xdc = 0;
			pThis->unk0x2c = g_unk0x00949e60[g_unk0x05d51570->unk0xe0];
			FUN_004468e4(c->unk0x10, pThis->unk0x2c, 0);
			FUN_00446c02(c->unk0x10);
			pThis->unk0x28 = 4;
			FUN_004232a3(a->unk0x08, 13, 0.0f);
		}
		break;
	case 4:
		if (result == pThis->unk0x2c) {
			pThis->unk0x28 = 2;
			FUN_004473e9(c->unk0x10, &g_unk0x00975e44[6]);
			FUN_004232a3(a->unk0x08, 58, 0.0f);
		}
		break;
	}
	FUN_004221e4(&a->unk0x0c, 0.0f, pThis->unk0x24, 0.0f, pThis->unk0x18.x, pThis->unk0x18.y, pThis->unk0x18.z);
	return 1;
}

// FUNCTION: ISLAND2 0x0080edf9
int FUN_0080edf9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080eead* pThis = (struct sUnk0080eead*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0080ee13
int FUN_0080ee13(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0080eead* pThis = (struct sUnk0080eead*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0080ee4f
int FUN_0080ee4f(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0080eead* pThis = (struct sUnk0080eead*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x38, 0x18);
}

// FUNCTION: ISLAND2 0x0080ee74
int FUN_0080ee74(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0080eead* pThis = (struct sUnk0080eead*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x38, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0080eead
struct sUnk0041abfe* FUN_0080eead(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0080eead* pThis;

	if (!c) {
		pThis = (struct sUnk0080eead*) FUN_0041c028(sizeof(struct sUnk0080eead), 1, FILE_NAME, 317);
		pThis->unk0x00.unk0x04 = &g_unk0x00949e48;
	}
	else
		pThis = (struct sUnk0080eead*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x28 = 0;
	pThis->unk0x18 = *&a->unk0x0c.position;
	pThis->unk0x24 = 0.0f;
	pThis->unk0x30 = 0;
	pThis->unk0x34 = 0;
	FUN_004232a3(a->unk0x08, 58, 0.0f);
	pThis->unk0x18.x = 52.7f;
	pThis->unk0x18.y = 3.66f;
	pThis->unk0x18.z = -37.42f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0080ef9c
int FUN_0080ef9c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080eead* pThis = (struct sUnk0080eead*) b;

	FUN_0041c050(b);
	return 1;
}
