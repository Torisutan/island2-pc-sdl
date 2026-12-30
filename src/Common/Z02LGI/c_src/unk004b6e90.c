// No assert names this file.
#include "Common/Z02LGI/c_hdrs/unk004b6e90.h"
#include "notset.h"
#include "unk00401a20.h"
#include "unk00418c80.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"

struct sUnk00418d7f g_unk0x008b8e10[11] = {
	{166, 0, (void*) NOT_SET, 0, 177, NOT_SET},
	{164, 0, (void*) NOT_SET, 8, 215, NOT_SET},
	{171, 0, (void*) NOT_SET, 20, 52, NOT_SET},
	{163, 0, (void*) NOT_SET, 28, 174, NOT_SET},
	{170, 0, (void*) NOT_SET, 39, 70, NOT_SET},
	{165, 0, (void*) NOT_SET, 46, 210, NOT_SET},
	{167, 0, (void*) NOT_SET, 55, 36, NOT_SET},
	{168, 0, (void*) NOT_SET, 55, 217, NOT_SET},
	{169, 0, (void*) NOT_SET, 55, 76, NOT_SET},
	{173, 0, (void*) NOT_SET, 65, 153, NOT_SET},
	{-1, 0, (void*) NOT_SET, 0, -1, 0},
};
int g_unk0x008b8f18[20] = {305, 306, 307, 308, 309, 310, 311, 312, 313, 315, 316, 317, 314, 347, 348, 349, 371, 372, 373, -1};

// FUNCTION: ISLAND2 0x004b6e90
void FUN_004b6e90()
{
	FUN_00419104(0);
	FUN_00418d7f(g_unk0x008b8e10);
}

// Prepares the actors that are built from bricks and fall apart again.
// FUNCTION: ISLAND2 0x004b6eb3
void FUN_004b6eb3(struct sUnk00401b8e* a)
{
	unsigned int i;
	struct sUnk0042ca50 pieces;

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++)
		g_unk0x00975e44[i].unk0x64 = 0;
	for (i = 0; g_unk0x008b8f18[i] != -1; i++) {
		FUN_0042b150(&g_unk0x00975e44[g_unk0x008b8f18[i]], 255, 1);
		g_unk0x00975e44[g_unk0x008b8f18[i]].unk0x60 &= ~2;
	}
	FUN_004192c7(0);
	FUN_004b6e90();
	for (i = 0; g_unk0x008b8e10[i].unk0x00 != -1; i++)
		g_unk0x00975e44[g_unk0x008b8e10[i].unk0x00].unk0x64 = 2;
	for (i = 0; g_unk0x008b8e10[i].unk0x00 != -1; i++) {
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
		switch (g_unk0x008b8e10[i].unk0x00) {
		case 170:
			g_unk0x008b8e10[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008b8e10[i].unk0x00], g_unk0x008b8e10[i].unk0x10);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "resqhel05.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "resqhel00.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "resqhel01.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "resqhel02.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "resqhel03.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "resqhel04.txt", 0);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 5, 11, &pieces, 1);
			break;
		case 165:
			g_unk0x008b8e10[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008b8e10[i].unk0x00], g_unk0x008b8e10[i].unk0x10);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "phel03.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "phel00.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "phel07.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "phel04.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "phel01.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "phel02.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "phel06.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "phel05.txt", 0);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 6, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 7, 11, &pieces, 1);
			break;
		case 163:
			g_unk0x008b8e10[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008b8e10[i].unk0x00], g_unk0x008b8e10[i].unk0x10);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat07.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat00.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat01.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat02.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat03.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat04.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat05.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat06.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat09.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedboat08.txt", 0);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 6, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 7, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 8, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 9, 11, &pieces, 1);
			break;
		case 173:
			g_unk0x008b8e10[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008b8e10[i].unk0x00], g_unk0x008b8e10[i].unk0x10);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "policecar07.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "policecar00.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "policecar02.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "policecar03.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "policecar04.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "policecar05.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "policecar06.txt", 0);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 6, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 7, 11, &pieces, 1);
			break;
		case 171:
			g_unk0x008b8e10[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008b8e10[i].unk0x00], g_unk0x008b8e10[i].unk0x10);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "jetski06.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "jetski00.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "jetski01.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "jetski02.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "jetski03.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "jetski04.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "jetski05.txt", 0);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 6, 10, &pieces, 1);
			break;
		case 164:
			g_unk0x008b8e10[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008b8e10[i].unk0x00], g_unk0x008b8e10[i].unk0x10);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy10.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy00.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy01.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy02.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy03.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy04.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy05.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy06.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy07.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy08.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "dinghy09.txt", 0);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 6, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 7, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 8, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 9, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 10, 10, &pieces, 1);
			break;
		case 166:
			g_unk0x008b8e10[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008b8e10[i].unk0x00], g_unk0x008b8e10[i].unk0x10);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "ambulance06.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "ambulance00.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "ambulance01.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "ambulance02.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "ambulance03.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "ambulance04.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "ambulance05.txt", 0);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 6, 10, &pieces, 1);
			break;
		case 167:
		case 168:
		case 169:
			g_unk0x008b8e10[i].unk0x14 = FUN_0042ca00(&g_unk0x00975e44[g_unk0x008b8e10[i].unk0x00], g_unk0x008b8e10[i].unk0x10);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedster08.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedster00.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedster01.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedster02.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedster03.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedster04.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedster05.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedster06.txt", 0);
			FUN_0042ca80(g_unk0x008b8e10[i].unk0x14, "speedster07.txt", 0);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 0, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 1, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 2, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 3, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 4, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 5, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 6, 10, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 7, 11, &pieces, 1);
			FUN_0042ca50(g_unk0x008b8e10[i].unk0x14, 8, 10, &pieces, 1);
			break;
		}
	}
}

// FUNCTION: ISLAND2 0x004b81ec
void FUN_004b81ec(struct sUnk00401b8e* a)
{
	int index = FUN_00418c80(a);

	if (index == -1)
		return;
	if ((g_unk0x00975e44[index].unk0x64 & 0xff) == 1)
		FUN_00419647(index, 0);
	if (g_unk0x00975e44[index].unk0x64 == 2)
		FUN_00419000(g_unk0x008b8e10, index);
}

// FUNCTION: ISLAND2 0x004b8267
void FUN_004b8267(struct sUnk00401b8e* a)
{
	FUN_00419020(g_unk0x008b8e10);
	FUN_00419854(0, a);
}

// FUNCTION: ISLAND2 0x004b828e
void FUN_004b828e(struct sUnk00401b8e* a)
{
	int i;

	for (i = 0; g_unk0x008b8e10[i].unk0x00 != -1; i++) {
	}
	FUN_004190b2(g_unk0x008b8e10);
}
