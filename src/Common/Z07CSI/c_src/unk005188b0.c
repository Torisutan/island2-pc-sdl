// No assert names this file.

#include <stddef.h>

#include "Common/Z07CSI/c_hdrs/unk005188b0.h"
#include "notset.h"
#include "unk00401a20.h"
#include "unk00418c80.h"
#include "unk0041b4e0.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk008764c0.h"

struct sUnk00418d7f g_unk0x008c57e8[4] = {
	{87, NULL, (void*) NOT_SET, 28, 174, NOT_SET},
	{182, NULL, (void*) NOT_SET, 8, 215, NOT_SET},
	{183, NULL, (void*) NOT_SET, 20, 52, NOT_SET},
	{-1, NULL, (void*) NOT_SET, 0, -1, 0},
};
int g_unk0x008c5848[27] = {166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 194, 195, 196, 72, 48, 49, 50, 51, 52, 53, 54, 55, 68, -1};

// FUNCTION: ISLAND2 0x005188b0
void FUN_005188b0()
{
	FUN_00419104(1);
	FUN_00418d7f(g_unk0x008c57e8);
}

// Prepares the actors that are built from bricks and fall apart again.
// Unused space: 4 bytes, here j. The copies of this function in the other zones reserve the same four bytes: 0x62e673, 0x600049, 0x651c33, 0x5b6fc3, 0x7a8553.
// FUNCTION: ISLAND2 0x005188d3
void FUN_005188d3(struct sUnk00401b8e* a)
{
	struct sUnk0042ca50 pieces;
	int j;	// not used
	unsigned int i;

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++)
		g_unk0x00975e44[i].unk0x64 = 0;
	for (i = 0; g_unk0x008c5848[i] != -1; i++) {
		FUN_0042b150(&g_unk0x00975e44[g_unk0x008c5848[i]], 255, 1);
		g_unk0x00975e44[g_unk0x008c5848[i]].unk0x60 &= ~2;
	}
	FUN_004192c7(1);
	FUN_005188b0();
	for (i = 0; g_unk0x008c57e8[i].unk0x00 != -1; i++)
		g_unk0x00975e44[g_unk0x008c57e8[i].unk0x00].unk0x64 = 2;
	for (i = 0; g_unk0x008c57e8[i].unk0x00 != -1; i++) {
		pieces.unk0x04 = 24.0f;
		pieces.unk0x00 = 2.0f;
		pieces.unk0x50.x = 0.0f;
		pieces.unk0x50.y = -3.0f;
		pieces.unk0x50.z = 0.0f;
		pieces.unk0x08.x = 0.3f;
		pieces.unk0x08.y = 0.5f;
		pieces.unk0x08.z = 0.2f;
		pieces.unk0x2c.x = 0.0f;
		pieces.unk0x2c.y = 0.5f;
		pieces.unk0x2c.z = 0.0f;
		pieces.unk0x14.x = pieces.unk0x08.x;
		pieces.unk0x14.y = pieces.unk0x08.y;
		pieces.unk0x14.z = pieces.unk0x08.z;
		pieces.unk0x3c = pieces.unk0x2c.y / 10.0f;
		pieces.unk0x20.x = 0.0f;
		pieces.unk0x20.y = 0.0f;
		pieces.unk0x20.z = 0.0f;
		pieces.unk0x44.x = 0.0f;
		pieces.unk0x44.y = 0.0f;
		pieces.unk0x44.z = 0.0f;
		switch (g_unk0x008c57e8[i].unk0x00) {
		case 87:
			g_unk0x008c57e8[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008c57e8[i].unk0x00], g_unk0x008c57e8[i].unk0x10);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat07.txt", NULL);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat00.txt", NULL);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat01.txt", NULL);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat02.txt", NULL);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat03.txt", NULL);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat04.txt", NULL);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat05.txt", NULL);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat06.txt", NULL);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat09.txt", NULL);
			FUN_0042ca80(g_unk0x008c57e8[i].unk0x14, "speedboat08.txt", NULL);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 6, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 7, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 8, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008c57e8[i].unk0x14, 9, 11, &pieces, 1);
			break;
		}
	}
}

// Unused space: 4 bytes, here next. The copies of this function in the other zones reserve the same four bytes: 0x62ea79, 0x652074, 0x5b70a1, 0x7a866d, 0x6003cf.
// FUNCTION: ISLAND2 0x00518d4f
void FUN_00518d4f(struct sUnk00401b8e* a)
{
	int next;  // not used; found and count are only set
	int found;
	int index;
	int count;

	count = 91;
	found = 0;
	index = FUN_00418c80(a);
	if (index == -1)
		return;
	if ((g_unk0x00975e44[index].unk0x64 & 0xff) == 1)
		FUN_00419647(index, 1);
	if (g_unk0x00975e44[index].unk0x64 == 2)
		FUN_00419000(g_unk0x008c57e8, index);
}

// Unused space: 28 bytes, here unused.
// FUNCTION: ISLAND2 0x00518de4
void FUN_00518de4(struct sUnk00401b8e* a)
{
	int unused[7];

	FUN_00419020(g_unk0x008c57e8);
	FUN_00419854(1, a);
}

// FUNCTION: ISLAND2 0x00518e2d
void FUN_00518e2d(struct sUnk00401b8e* a)
{
	FUN_004190b2(g_unk0x008c57e8);
}
