// No assert names this file.
#include <stddef.h>
#include "Common/Z14OSD/c_hdrs/unk0062e650.h"
#include "notset.h"
#include "unk00401a20.h"
#include "unk00418c80.h"
#include "unk0041b4e0.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk008764c0.h"

struct sUnk00418d7f g_unk0x008ef0d8[2] = {
	{124, NULL, (void*) NOT_SET, 46, 210, NOT_SET},
	{-1, NULL, (void*) NOT_SET, 0, -1, 0},
};
int g_unk0x008ef108[15] = {125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 207, 208, 209, -1};

// FUNCTION: ISLAND2 0x0062e650
void FUN_0062e650()
{
	FUN_00419104(2);
	FUN_00418d7f(g_unk0x008ef0d8);
}

// Prepares the actors that are built from bricks and fall apart again.
// Unused space: 4 bytes, here j. The copies of this function in the other zones reserve the same four bytes: 0x5188d3, 0x600049, 0x651c33, 0x5b6fc3, 0x7a8553.
// FUNCTION: ISLAND2 0x0062e673
void FUN_0062e673(struct sUnk00401b8e* a)
{
	struct sUnk0042ca50 pieces;
	int j;	// not used
	unsigned int i;

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++)
		g_unk0x00975e44[i].unk0x64 = 0;
	for (i = 0; g_unk0x008ef108[i] != -1; i++) {
		FUN_0042b150(&g_unk0x00975e44[g_unk0x008ef108[i]], 255, 1);
		g_unk0x00975e44[g_unk0x008ef108[i]].unk0x60 &= ~2;
	}
	FUN_004192c7(2);
	FUN_0062e650();
	for (i = 0; g_unk0x008ef0d8[i].unk0x00 != -1; i++)
		g_unk0x00975e44[g_unk0x008ef0d8[i].unk0x00].unk0x64 = 2;
	for (i = 0; g_unk0x008ef0d8[i].unk0x00 != -1; i++) {
		pieces.unk0x04 = 24.0f;
		pieces.unk0x00 = 2.0f;
		pieces.unk0x50.x = 0.0f;
		pieces.unk0x50.y = -3.0f;
		pieces.unk0x50.z = 0.0f;
		pieces.unk0x08.x = 0.3f;
		pieces.unk0x08.y = 0.4f;
		pieces.unk0x08.z = 0.5f;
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
		switch (g_unk0x008ef0d8[i].unk0x00) {
		case 124:
			g_unk0x008ef0d8[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008ef0d8[i].unk0x00], g_unk0x008ef0d8[i].unk0x10);
			FUN_0042ca80(g_unk0x008ef0d8[i].unk0x14, "phel03.txt", NULL);
			FUN_0042ca80(g_unk0x008ef0d8[i].unk0x14, "phel00.txt", NULL);
			FUN_0042ca80(g_unk0x008ef0d8[i].unk0x14, "phel07.txt", NULL);
			FUN_0042ca80(g_unk0x008ef0d8[i].unk0x14, "phel04.txt", NULL);
			FUN_0042ca80(g_unk0x008ef0d8[i].unk0x14, "phel01.txt", NULL);
			FUN_0042ca80(g_unk0x008ef0d8[i].unk0x14, "phel02.txt", NULL);
			FUN_0042ca80(g_unk0x008ef0d8[i].unk0x14, "phel06.txt", NULL);
			FUN_0042ca80(g_unk0x008ef0d8[i].unk0x14, "phel05.txt", NULL);
			FUN_0042ca50(g_unk0x008ef0d8[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008ef0d8[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008ef0d8[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008ef0d8[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008ef0d8[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008ef0d8[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008ef0d8[i].unk0x14, 6, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008ef0d8[i].unk0x14, 7, 11, &pieces, 1);
			break;
		}
	}
}

// Unused space: 4 bytes, here next. The copies of this function in the other zones reserve the same four bytes: 0x518d4f, 0x652074, 0x5b70a1, 0x7a866d, 0x6003cf.
// FUNCTION: ISLAND2 0x0062ea79
void FUN_0062ea79(struct sUnk00401b8e* a)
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
		FUN_00419647(index, 2);
	if (g_unk0x00975e44[index].unk0x64 == 2)
		FUN_00419000(g_unk0x008ef0d8, index);
}

// Unused space: 28 bytes, here unused.
// FUNCTION: ISLAND2 0x0062eb0e
void FUN_0062eb0e(struct sUnk00401b8e* a)
{
	int unused[7];

	FUN_00419020(g_unk0x008ef0d8);
	FUN_00419854(2, a);
}

// FUNCTION: ISLAND2 0x0062eb57
void FUN_0062eb57(struct sUnk00401b8e* a)
{
	FUN_004190b2(g_unk0x008ef0d8);
}
