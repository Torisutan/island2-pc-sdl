// No assert names this file.

#include "notset.h"
#include "unk00418c80.h"
#include "unk0042a870.h"
#include "Common/Z23DIP/c_hdrs/unk005b6fa0.h"

struct sUnk00418d7f g_unk0x008daa20[1] = {{-1, NULL, (void*) NOT_SET, 0, -1, 0}};
int g_unk0x008daa38[17] = {253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 267, 268, 269, -1};

// FUNCTION: ISLAND2 0x005b6fa0
void FUN_005b6fa0()
{
	FUN_00419104(4);
	FUN_00418d7f(g_unk0x008daa20);
}

// Unused space: 4 bytes, here j. The copies of this function in the other zones reserve the same four bytes: 0x5188d3, 0x62e673, 0x600049, 0x651c33, 0x7a8553.
// FUNCTION: ISLAND2 0x005b6fc3
void FUN_005b6fc3(struct sUnk00401b8e* a)
{
	int j;
	unsigned int i;

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++)
		g_unk0x00975e44[i].unk0x64 = 0;
	for (i = 0; g_unk0x008daa38[i] != -1; i++)
		g_unk0x00975e44[g_unk0x008daa38[i]].unk0x60 = 0;
	FUN_004192c7(4);
	FUN_005b6fa0();
	for (i = 0; g_unk0x008daa20[i].unk0x00 != -1; i++)
		g_unk0x00975e44[g_unk0x008daa20[i].unk0x00].unk0x64 = 2;
}

// Unused space: 4 bytes, here next. The copies of this function in the other zones reserve the same four bytes: 0x518d4f, 0x62ea79, 0x652074, 0x7a866d, 0x6003cf.
// FUNCTION: ISLAND2 0x005b70a1
void FUN_005b70a1(struct sUnk00401b8e* a)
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
		FUN_00419647(index, 4);
	if (g_unk0x00975e44[index].unk0x64 == 2)
		FUN_00419000(g_unk0x008daa20, index);
}

// FUNCTION: ISLAND2 0x005b7136
void FUN_005b7136(struct sUnk00401b8e* a)
{
	FUN_00419020(g_unk0x008daa20);
	FUN_00419854(4, a);
}

// FUNCTION: ISLAND2 0x005b715d
void FUN_005b715d(struct sUnk00401b8e* a)
{
	FUN_004190b2(g_unk0x008daa20);
}
