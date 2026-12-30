#include "notset.h"
#include "unk00401a20.h"
#include "unk00418c80.h"
#include "unk0042b6c0.h"

#include "Common/Z13CAI/c_hdrs/unk00600030.h"

// No assert names this file.

struct sUnk00418d7f g_unk0x008e7838[2] = {
	{50, 0, (void*) NOT_SET, 46, 210, NOT_SET},
	{-1, 0, (void*) NOT_SET, 0, -1, 0},
};

// FUNCTION: ISLAND2 0x00600030
void FUN_00600030()
{
	FUN_00418d7f(g_unk0x008e7838);
}

// Unused space: 4 bytes, here j. The copies of this function in the other zones reserve the same four bytes: 0x5188d3, 0x62e673, 0x651c33, 0x5b6fc3, 0x7a8553.
// FUNCTION: ISLAND2 0x00600049
void FUN_00600049(struct sUnk00401b8e* a)
{
	unsigned int i;
	int j; // not used
	struct sUnk0042ca50 pieces;

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++)
		g_unk0x00975e44[i].unk0x64 = 0;
	FUN_00600030();
	for (i = 0; g_unk0x008e7838[i].unk0x00 != -1; i++)
		g_unk0x00975e44[g_unk0x008e7838[i].unk0x00].unk0x64 = 2;
	for (i = 0; g_unk0x008e7838[i].unk0x00 != -1; i++) {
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
		switch (g_unk0x008e7838[i].unk0x00) {
		case 50:
			g_unk0x008e7838[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008e7838[i].unk0x00], g_unk0x008e7838[i].unk0x10);
			FUN_0042ca80(g_unk0x008e7838[i].unk0x14, "phel03.txt", 0);
			FUN_0042ca80(g_unk0x008e7838[i].unk0x14, "phel00.txt", 0);
			FUN_0042ca80(g_unk0x008e7838[i].unk0x14, "phel07.txt", 0);
			FUN_0042ca80(g_unk0x008e7838[i].unk0x14, "phel04.txt", 0);
			FUN_0042ca80(g_unk0x008e7838[i].unk0x14, "phel01.txt", 0);
			FUN_0042ca80(g_unk0x008e7838[i].unk0x14, "phel02.txt", 0);
			FUN_0042ca80(g_unk0x008e7838[i].unk0x14, "phel06.txt", 0);
			FUN_0042ca80(g_unk0x008e7838[i].unk0x14, "phel05.txt", 0);
			FUN_0042ca50(g_unk0x008e7838[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008e7838[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008e7838[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008e7838[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008e7838[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008e7838[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008e7838[i].unk0x14, 6, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008e7838[i].unk0x14, 7, 11, &pieces, 1);
			break;
		}
	}
}

// Unused space: 4 bytes, here next. The copies of this function in the other zones reserve the same four bytes: 0x518d4f, 0x62ea79, 0x652074, 0x5b70a1, 0x7a866d.
// FUNCTION: ISLAND2 0x006003cf
void FUN_006003cf(struct sUnk00401b8e* a)
{
	int next; // not used; found and count are only set
	int found;
	int index;
	int count;

	count = 91;
	found = 0;
	index = 50;
	if (index == -1)
		return;
	if (g_unk0x00975e44[index].unk0x64 == 2)
		FUN_00419000(g_unk0x008e7838, index);
}

// Unused space: 28 bytes, here unused.
// FUNCTION: ISLAND2 0x00600435
void FUN_00600435(struct sUnk00401b8e* a)
{
	int unused[7];

	FUN_00419020(g_unk0x008e7838);
}

// FUNCTION: ISLAND2 0x00600470
void FUN_00600470(struct sUnk00401b8e* a)
{
	FUN_004190b2(g_unk0x008e7838);
}
