#include "Common/Z16PYA/c_hdrs/unk00651c10.h"
#include "notset.h"
#include "unk00418c80.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"

struct sUnk00418d7f g_unk0x008f5d68[2] = {
	{112, NULL, (void*) NOT_SET, 55, 36, NOT_SET},
	{-1, NULL, (void*) NOT_SET, 0, -1, 0},
};
int g_unk0x008f5d98[16] = {88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, -1};

// FUNCTION: ISLAND2 0x00651c10
void FUN_00651c10()
{
	FUN_00419104(3);
	FUN_00418d7f(g_unk0x008f5d68);
}

// Unused space: 4 bytes, here j. The copies of this function in the other zones reserve the same four bytes: 0x5188d3, 0x62e673, 0x600049, 0x5b6fc3, 0x7a8553.
// FUNCTION: ISLAND2 0x00651c33
void FUN_00651c33(struct sUnk00401b8e* a)
{
	struct sUnk0042ca50 pieces;
	int j;
	unsigned int i;

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++)
		g_unk0x00975e44[i].unk0x64 = 0;
	for (i = 0; g_unk0x008f5d98[i] != -1; i++) {
		FUN_0042b150(&g_unk0x00975e44[g_unk0x008f5d98[i]], 255, 1);
		g_unk0x00975e44[g_unk0x008f5d98[i]].unk0x60 &= ~2;
	}
	FUN_004192c7(3);
	FUN_00651c10();
	for (i = 0; g_unk0x008f5d68[i].unk0x00 != -1; i++)
		g_unk0x00975e44[g_unk0x008f5d68[i].unk0x00].unk0x64 = 2;
	for (i = 0; g_unk0x008f5d68[i].unk0x00 != -1; i++) {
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
		switch (g_unk0x008f5d68[i].unk0x00) {
		case 112:
			g_unk0x008f5d68[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008f5d68[i].unk0x00], g_unk0x008f5d68[i].unk0x10);
			FUN_0042ca80(g_unk0x008f5d68[i].unk0x14, "speedster08.txt", 0);
			FUN_0042ca80(g_unk0x008f5d68[i].unk0x14, "speedster00.txt", 0);
			FUN_0042ca80(g_unk0x008f5d68[i].unk0x14, "speedster01.txt", 0);
			FUN_0042ca80(g_unk0x008f5d68[i].unk0x14, "speedster02.txt", 0);
			FUN_0042ca80(g_unk0x008f5d68[i].unk0x14, "speedster03.txt", 0);
			FUN_0042ca80(g_unk0x008f5d68[i].unk0x14, "speedster04.txt", 0);
			FUN_0042ca80(g_unk0x008f5d68[i].unk0x14, "speedster05.txt", 0);
			FUN_0042ca80(g_unk0x008f5d68[i].unk0x14, "speedster06.txt", 0);
			FUN_0042ca80(g_unk0x008f5d68[i].unk0x14, "speedster07.txt", 0);
			FUN_0042ca50(g_unk0x008f5d68[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008f5d68[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008f5d68[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008f5d68[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008f5d68[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008f5d68[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008f5d68[i].unk0x14, 6, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008f5d68[i].unk0x14, 7, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008f5d68[i].unk0x14, 8, 10, &pieces, 1);
			break;
		}
	}
}

// Unused space: 4 bytes, here next. The copies of this function in the other zones reserve the same four bytes: 0x518d4f, 0x62ea79, 0x5b70a1, 0x7a866d, 0x6003cf.
// FUNCTION: ISLAND2 0x00652074
void FUN_00652074(struct sUnk00401b8e* a)
{
	int next;
	int found;
	int index;
	int count;

	count = 91;
	found = 0;
	index = FUN_00418c80(a);
	if (index == -1)
		return;
	if ((g_unk0x00975e44[index].unk0x64 & 0xff) == 1)
		FUN_00419647(index, 3);
	if (g_unk0x00975e44[index].unk0x64 == 2)
		FUN_00419000(g_unk0x008f5d68, index);
}

// FUNCTION: ISLAND2 0x00652109
void FUN_00652109(struct sUnk00401b8e* a)
{
	FUN_00419020(g_unk0x008f5d68);
	FUN_00419854(3, a);
}

// FUNCTION: ISLAND2 0x00652130
void FUN_00652130(struct sUnk00401b8e* a)
{
	FUN_004190b2(g_unk0x008f5d68);
}
