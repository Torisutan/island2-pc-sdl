#include <string.h>

#include "GSMS_MI.h"
#include "GSMS_TXT.h"
#include "notset.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "SwapText.h"
#include "unattributed/opt/c_hdrs/unk0040e1c0.h"
#include "unattributed/opt/c_hdrs/unk0042a870.h"
#include "unattributed/opt/c_hdrs/unk0042b6c0.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\GSMS\\c_src\\SwapText.c"

struct sUnk0042a410 {
	int unk0x00;
	struct sUnk0042a5f0* unk0x04;
	struct sUnk00425a90* unk0x08;
	int unk0x0c;
	int unk0x10;
};

// Tables for six more material changes lie between these; nothing uses them, and they are not written.
// The texture animations: the textures of each picture, the lists of materials, and the table of both.
// GLOBAL: ISLAND2 0x008a0c7c
int g_unk0x008a0c7c[25] = {12, 1, 2, 3, 13, 5, 6, 0, 8, 9, 12, 10, 3, 12, 10, 3, 12, 10, 3, 12, 10, 3, 12, 1, 2};
// GLOBAL: ISLAND2 0x008a0ce0
int g_unk0x008a0ce0[18] = {12, 3, 13, 8, 5, 1, 6, 0, 2, 9, 3, 11, 3, 11, 3, 11, 3, 11};
// GLOBAL: ISLAND2 0x008a0d28
int g_unk0x008a0d28[10] = {3, 11, 12, 13, 5, 8, 1, 6, 0, 9};
// GLOBAL: ISLAND2 0x008a0d6c
int g_unk0x008a0d6c[25] = {14, 1, 2, 3, 15, 5, 16, 17, 8, 9, 14, 10, 3, 14, 10, 3, 14, 10, 3, 14, 10, 3, 14, 1, 2};
// GLOBAL: ISLAND2 0x008a0dd0
int g_unk0x008a0dd0[18] = {14, 3, 15, 8, 5, 1, 16, 17, 2, 9, 3, 11, 3, 11, 3, 11, 3, 11};
// GLOBAL: ISLAND2 0x008a0e18
int g_unk0x008a0e18[10] = {3, 11, 14, 15, 5, 8, 1, 16, 17, 9};
// GLOBAL: ISLAND2 0x008a0e5c
int g_unk0x008a0e5c[25] = {6, 1, 2, 3, 18, 5, 14, 14, 8, 9, 6, 10, 3, 6, 10, 3, 6, 10, 3, 6, 10, 3, 6, 1, 2};
// GLOBAL: ISLAND2 0x008a0ec0
int g_unk0x008a0ec0[18] = {6, 3, 18, 8, 5, 1, 14, 14, 2, 9, 3, 11, 3, 11, 3, 11, 3, 11};
// GLOBAL: ISLAND2 0x008a0f08
int g_unk0x008a0f08[10] = {3, 11, 6, 18, 5, 8, 1, 14, 14, 9};
// GLOBAL: ISLAND2 0x008a0f4c
int g_unk0x008a0f4c[25] = {16, 1, 2, 3, 19, 5, 7, 14, 8, 9, 16, 10, 3, 16, 10, 3, 16, 10, 3, 16, 10, 3, 16, 1, 2};
// GLOBAL: ISLAND2 0x008a0fb0
int g_unk0x008a0fb0[18] = {16, 3, 19, 8, 5, 1, 7, 14, 2, 9, 3, 11, 3, 11, 3, 11, 3, 11};
// GLOBAL: ISLAND2 0x008a0ff8
int g_unk0x008a0ff8[10] = {3, 11, 16, 19, 5, 8, 1, 7, 14, 9};
// GLOBAL: ISLAND2 0x008a103c
int g_unk0x008a103c[25] = {20, 1, 2, 3, 21, 5, 0, 0, 8, 9, 20, 10, 3, 20, 10, 3, 20, 10, 3, 20, 10, 3, 20, 1, 2};
// GLOBAL: ISLAND2 0x008a10a0
int g_unk0x008a10a0[18] = {20, 3, 21, 8, 5, 1, 0, 0, 2, 9, 3, 11, 3, 11, 3, 11, 3, 11};
// GLOBAL: ISLAND2 0x008a10e8
int g_unk0x008a10e8[10] = {3, 11, 20, 21, 5, 8, 1, 0, 0, 9};
// GLOBAL: ISLAND2 0x008a112c
int g_unk0x008a112c[25] = {7, 1, 2, 3, 22, 5, 0, 6, 8, 9, 7, 10, 3, 7, 10, 3, 7, 10, 3, 7, 10, 3, 7, 1, 2};
// GLOBAL: ISLAND2 0x008a1190
int g_unk0x008a1190[18] = {7, 3, 22, 8, 5, 1, 0, 6, 2, 9, 3, 11, 3, 11, 3, 11, 3, 11};
// GLOBAL: ISLAND2 0x008a11d8
int g_unk0x008a11d8[10] = {3, 11, 7, 22, 5, 8, 1, 0, 6, 9};
// GLOBAL: ISLAND2 0x008a1220
struct sUnk0042b490 g_unk0x008a1220[3] = {
	{NOT_SET, 25, 0},
	{NOT_SET, 18, 0},
	{NOT_SET, 10, 0},
};
// GLOBAL: ISLAND2 0x008a1248
struct sUnk0042b490 g_unk0x008a1248[3] = {
	{NOT_SET, 25, g_unk0x008a0c7c},
	{NOT_SET, 18, g_unk0x008a0ce0},
	{NOT_SET, 10, g_unk0x008a0d28},
};
// GLOBAL: ISLAND2 0x008a1270
struct sUnk0042b490 g_unk0x008a1270[3] = {
	{NOT_SET, 25, g_unk0x008a0d6c},
	{NOT_SET, 18, g_unk0x008a0dd0},
	{NOT_SET, 10, g_unk0x008a0e18},
};
// GLOBAL: ISLAND2 0x008a1298
struct sUnk0042b490 g_unk0x008a1298[3] = {
	{NOT_SET, 25, g_unk0x008a0e5c},
	{NOT_SET, 18, g_unk0x008a0ec0},
	{NOT_SET, 10, g_unk0x008a0f08},
};
// GLOBAL: ISLAND2 0x008a12c0
struct sUnk0042b490 g_unk0x008a12c0[3] = {
	{NOT_SET, 25, g_unk0x008a0f4c},
	{NOT_SET, 18, g_unk0x008a0fb0},
	{NOT_SET, 10, g_unk0x008a0ff8},
};
// GLOBAL: ISLAND2 0x008a12e8
struct sUnk0042b490 g_unk0x008a12e8[3] = {
	{NOT_SET, 25, g_unk0x008a103c},
	{NOT_SET, 18, g_unk0x008a10a0},
	{NOT_SET, 10, g_unk0x008a10e8},
};
// GLOBAL: ISLAND2 0x008a1310
struct sUnk0042b490 g_unk0x008a1310[3] = {
	{NOT_SET, 25, g_unk0x008a112c},
	{NOT_SET, 18, g_unk0x008a1190},
	{NOT_SET, 10, g_unk0x008a11d8},
};
// GLOBAL: ISLAND2 0x008a1334
int g_unk0x008a1334[5] = {9, 24, 0, 16, 9};
// GLOBAL: ISLAND2 0x008a1348
int g_unk0x008a1348[5] = {24, 9, 0, 16, 9};
// GLOBAL: ISLAND2 0x008a135c
int g_unk0x008a135c[4] = {24, 0, 16, 9};
// GLOBAL: ISLAND2 0x008a136c
int g_unk0x008a136c[5] = {9, 6, 25, 7, 0};
// GLOBAL: ISLAND2 0x008a1380
int g_unk0x008a1380[5] = {6, 9, 25, 7, 0};
// GLOBAL: ISLAND2 0x008a1394
int g_unk0x008a1394[4] = {6, 25, 7, 0};
// GLOBAL: ISLAND2 0x008a13a4
int g_unk0x008a13a4[5] = {3, 6, 7, 0, 9};
// GLOBAL: ISLAND2 0x008a13b8
int g_unk0x008a13b8[5] = {6, 3, 7, 0, 9};
// GLOBAL: ISLAND2 0x008a13cc
int g_unk0x008a13cc[4] = {6, 7, 0, 9};
// GLOBAL: ISLAND2 0x008a13dc
int g_unk0x008a13dc[5] = {9, 24, 26, 16, 0};
// GLOBAL: ISLAND2 0x008a13f0
int g_unk0x008a13f0[5] = {24, 9, 26, 16, 0};
// GLOBAL: ISLAND2 0x008a1404
int g_unk0x008a1404[4] = {24, 26, 16, 0};
// GLOBAL: ISLAND2 0x008a1414
int g_unk0x008a1414[5] = {9, 0, 17, 14, 0};
// GLOBAL: ISLAND2 0x008a1428
int g_unk0x008a1428[5] = {0, 9, 17, 14, 0};
// GLOBAL: ISLAND2 0x008a143c
int g_unk0x008a143c[4] = {0, 17, 14, 0};
// GLOBAL: ISLAND2 0x008a144c
int g_unk0x008a144c[5] = {0, 26, 16, 3, 9};
// GLOBAL: ISLAND2 0x008a1460
int g_unk0x008a1460[5] = {26, 0, 16, 3, 9};
// GLOBAL: ISLAND2 0x008a1474
int g_unk0x008a1474[4] = {26, 16, 3, 9};
// GLOBAL: ISLAND2 0x008a1484
int g_unk0x008a1484[5] = {9, 16, 27, 28, 0};
// GLOBAL: ISLAND2 0x008a1498
int g_unk0x008a1498[5] = {16, 9, 27, 28, 0};
// GLOBAL: ISLAND2 0x008a14ac
int g_unk0x008a14ac[4] = {16, 27, 28, 0};
// GLOBAL: ISLAND2 0x008a14bc
int g_unk0x008a14bc[5] = {3, 25, 6, 26, 9};
// GLOBAL: ISLAND2 0x008a14d0
int g_unk0x008a14d0[5] = {25, 3, 6, 26, 9};
// GLOBAL: ISLAND2 0x008a14e4
int g_unk0x008a14e4[4] = {25, 6, 26, 9};
// GLOBAL: ISLAND2 0x008a14f4
int g_unk0x008a14f4[5] = {28, 7, 3, 6, 7};
// GLOBAL: ISLAND2 0x008a1508
int g_unk0x008a1508[5] = {7, 28, 3, 6, 7};
// GLOBAL: ISLAND2 0x008a151c
int g_unk0x008a151c[4] = {7, 3, 6, 7};
// GLOBAL: ISLAND2 0x008a152c
int g_unk0x008a152c[5] = {9, 24, 14, 6, 0};
// GLOBAL: ISLAND2 0x008a1540
int g_unk0x008a1540[5] = {24, 9, 14, 6, 0};
// GLOBAL: ISLAND2 0x008a1554
int g_unk0x008a1554[4] = {24, 14, 6, 0};
// GLOBAL: ISLAND2 0x008a1568
struct sUnk0042b490 g_unk0x008a1568[3] = {
	{NOT_SET, 5, 0},
	{NOT_SET, 5, 0},
	{NOT_SET, 4, 0},
};
// GLOBAL: ISLAND2 0x008a1590
struct sUnk0042b490 g_unk0x008a1590[3] = {
	{NOT_SET, 5, g_unk0x008a1334},
	{NOT_SET, 5, g_unk0x008a1348},
	{NOT_SET, 4, g_unk0x008a135c},
};
// GLOBAL: ISLAND2 0x008a15b8
struct sUnk0042b490 g_unk0x008a15b8[3] = {
	{NOT_SET, 5, g_unk0x008a136c},
	{NOT_SET, 5, g_unk0x008a1380},
	{NOT_SET, 4, g_unk0x008a1394},
};
// GLOBAL: ISLAND2 0x008a15e0
struct sUnk0042b490 g_unk0x008a15e0[3] = {
	{NOT_SET, 5, g_unk0x008a13a4},
	{NOT_SET, 5, g_unk0x008a13b8},
	{NOT_SET, 4, g_unk0x008a13cc},
};
// GLOBAL: ISLAND2 0x008a1608
struct sUnk0042b490 g_unk0x008a1608[3] = {
	{NOT_SET, 5, g_unk0x008a13dc},
	{NOT_SET, 5, g_unk0x008a13f0},
	{NOT_SET, 4, g_unk0x008a1404},
};
// GLOBAL: ISLAND2 0x008a1630
struct sUnk0042b490 g_unk0x008a1630[3] = {
	{NOT_SET, 5, g_unk0x008a1414},
	{NOT_SET, 5, g_unk0x008a1428},
	{NOT_SET, 4, g_unk0x008a143c},
};
// GLOBAL: ISLAND2 0x008a1658
struct sUnk0042b490 g_unk0x008a1658[3] = {
	{NOT_SET, 5, g_unk0x008a144c},
	{NOT_SET, 5, g_unk0x008a1460},
	{NOT_SET, 4, g_unk0x008a1474},
};
// GLOBAL: ISLAND2 0x008a1680
struct sUnk0042b490 g_unk0x008a1680[3] = {
	{NOT_SET, 5, g_unk0x008a1484},
	{NOT_SET, 5, g_unk0x008a1498},
	{NOT_SET, 4, g_unk0x008a14ac},
};
// GLOBAL: ISLAND2 0x008a16a8
struct sUnk0042b490 g_unk0x008a16a8[3] = {
	{NOT_SET, 5, g_unk0x008a14bc},
	{NOT_SET, 5, g_unk0x008a14d0},
	{NOT_SET, 4, g_unk0x008a14e4},
};
// GLOBAL: ISLAND2 0x008a16d0
struct sUnk0042b490 g_unk0x008a16d0[3] = {
	{NOT_SET, 5, g_unk0x008a14f4},
	{NOT_SET, 5, g_unk0x008a1508},
	{NOT_SET, 4, g_unk0x008a151c},
};
// GLOBAL: ISLAND2 0x008a16f8
struct sUnk0042b490 g_unk0x008a16f8[3] = {
	{NOT_SET, 5, g_unk0x008a152c},
	{NOT_SET, 5, g_unk0x008a1540},
	{NOT_SET, 4, g_unk0x008a1554},
};
// GLOBAL: ISLAND2 0x008a171c
int g_unk0x008a171c[4] = {3, 6, 31, 9};
// GLOBAL: ISLAND2 0x008a172c
int g_unk0x008a172c[4] = {3, 6, 31, 9};
// GLOBAL: ISLAND2 0x008a173c
int g_unk0x008a173c[4] = {6, 3, 31, 9};
// GLOBAL: ISLAND2 0x008a174c
int g_unk0x008a174c[5] = {6, 3, 32, 31, 9};
// GLOBAL: ISLAND2 0x008a1760
int g_unk0x008a1760[3] = {32, 3, 9};
// GLOBAL: ISLAND2 0x008a176c
int g_unk0x008a176c[4] = {3, 16, 33, 9};
// GLOBAL: ISLAND2 0x008a177c
int g_unk0x008a177c[4] = {3, 16, 33, 9};
// GLOBAL: ISLAND2 0x008a178c
int g_unk0x008a178c[4] = {16, 3, 33, 9};
// GLOBAL: ISLAND2 0x008a179c
int g_unk0x008a179c[5] = {16, 3, 34, 33, 9};
// GLOBAL: ISLAND2 0x008a17b0
int g_unk0x008a17b0[3] = {34, 3, 9};
// GLOBAL: ISLAND2 0x008a17bc
int g_unk0x008a17bc[4] = {3, 17, 35, 9};
// GLOBAL: ISLAND2 0x008a17cc
int g_unk0x008a17cc[4] = {3, 17, 35, 9};
// GLOBAL: ISLAND2 0x008a17dc
int g_unk0x008a17dc[4] = {17, 3, 35, 9};
// GLOBAL: ISLAND2 0x008a17ec
int g_unk0x008a17ec[5] = {17, 3, 36, 35, 9};
// GLOBAL: ISLAND2 0x008a1800
int g_unk0x008a1800[3] = {36, 3, 9};
// GLOBAL: ISLAND2 0x008a180c
int g_unk0x008a180c[4] = {3, 26, 37, 9};
// GLOBAL: ISLAND2 0x008a181c
int g_unk0x008a181c[4] = {3, 26, 37, 9};
// GLOBAL: ISLAND2 0x008a182c
int g_unk0x008a182c[4] = {26, 3, 37, 9};
// GLOBAL: ISLAND2 0x008a183c
int g_unk0x008a183c[5] = {26, 3, 38, 37, 9};
// GLOBAL: ISLAND2 0x008a1850
int g_unk0x008a1850[3] = {38, 3, 9};
// GLOBAL: ISLAND2 0x008a185c
int g_unk0x008a185c[4] = {3, 7, 39, 9};
// GLOBAL: ISLAND2 0x008a186c
int g_unk0x008a186c[4] = {3, 7, 39, 9};
// GLOBAL: ISLAND2 0x008a187c
int g_unk0x008a187c[4] = {7, 3, 39, 9};
// GLOBAL: ISLAND2 0x008a188c
int g_unk0x008a188c[5] = {7, 3, 40, 39, 9};
// GLOBAL: ISLAND2 0x008a18a0
int g_unk0x008a18a0[3] = {40, 3, 9};
// GLOBAL: ISLAND2 0x008a18ac
int g_unk0x008a18ac[4] = {3, 0, 41, 9};
// GLOBAL: ISLAND2 0x008a18bc
int g_unk0x008a18bc[4] = {3, 0, 41, 9};
// GLOBAL: ISLAND2 0x008a18cc
int g_unk0x008a18cc[4] = {0, 3, 41, 9};
// GLOBAL: ISLAND2 0x008a18dc
int g_unk0x008a18dc[5] = {0, 3, 42, 41, 9};
// GLOBAL: ISLAND2 0x008a18f0
int g_unk0x008a18f0[3] = {42, 3, 9};
// GLOBAL: ISLAND2 0x008a1900
struct sUnk0042b490 g_unk0x008a1900[5] = {
	{NOT_SET, 4, 0},
	{NOT_SET, 4, 0},
	{NOT_SET, 4, 0},
	{NOT_SET, 5, 0},
	{NOT_SET, 3, 0},
};
// GLOBAL: ISLAND2 0x008a1940
struct sUnk0042b490 g_unk0x008a1940[5] = {
	{NOT_SET, 4, g_unk0x008a171c},
	{NOT_SET, 4, g_unk0x008a172c},
	{NOT_SET, 4, g_unk0x008a173c},
	{NOT_SET, 5, g_unk0x008a174c},
	{NOT_SET, 3, g_unk0x008a1760},
};
// GLOBAL: ISLAND2 0x008a1980
struct sUnk0042b490 g_unk0x008a1980[5] = {
	{NOT_SET, 4, g_unk0x008a176c},
	{NOT_SET, 4, g_unk0x008a177c},
	{NOT_SET, 4, g_unk0x008a178c},
	{NOT_SET, 5, g_unk0x008a179c},
	{NOT_SET, 3, g_unk0x008a17b0},
};
// GLOBAL: ISLAND2 0x008a19c0
struct sUnk0042b490 g_unk0x008a19c0[5] = {
	{NOT_SET, 4, g_unk0x008a17bc},
	{NOT_SET, 4, g_unk0x008a17cc},
	{NOT_SET, 4, g_unk0x008a17dc},
	{NOT_SET, 5, g_unk0x008a17ec},
	{NOT_SET, 3, g_unk0x008a1800},
};
// GLOBAL: ISLAND2 0x008a1a00
struct sUnk0042b490 g_unk0x008a1a00[5] = {
	{NOT_SET, 4, g_unk0x008a180c},
	{NOT_SET, 4, g_unk0x008a181c},
	{NOT_SET, 4, g_unk0x008a182c},
	{NOT_SET, 5, g_unk0x008a183c},
	{NOT_SET, 3, g_unk0x008a1850},
};
// GLOBAL: ISLAND2 0x008a1a40
struct sUnk0042b490 g_unk0x008a1a40[5] = {
	{NOT_SET, 4, g_unk0x008a185c},
	{NOT_SET, 4, g_unk0x008a186c},
	{NOT_SET, 4, g_unk0x008a187c},
	{NOT_SET, 5, g_unk0x008a188c},
	{NOT_SET, 3, g_unk0x008a18a0},
};
// GLOBAL: ISLAND2 0x008a1a80
struct sUnk0042b490 g_unk0x008a1a80[5] = {
	{NOT_SET, 4, g_unk0x008a18ac},
	{NOT_SET, 4, g_unk0x008a18bc},
	{NOT_SET, 4, g_unk0x008a18cc},
	{NOT_SET, 5, g_unk0x008a18dc},
	{NOT_SET, 3, g_unk0x008a18f0},
};
// GLOBAL: ISLAND2 0x008a1abc
int g_unk0x008a1abc[13] = {6, 3, 9, 1, 0, 17, 43, 44, 5, 45, 50, 47, 17};
// GLOBAL: ISLAND2 0x008a1af0
int g_unk0x008a1af0[15] = {3, 1, 47, 32, 0, 43, 6, 5, 45, 9, 17, 51, 44, 50, 17};
// GLOBAL: ISLAND2 0x008a1b2c
int g_unk0x008a1b2c[11] = {3, 9, 0, 1, 47, 32, 5, 45, 6, 49, 17};
// GLOBAL: ISLAND2 0x008a1b58
int g_unk0x008a1b58[8] = {3, 1, 32, 5, 45, 9, 6, 17};
// GLOBAL: ISLAND2 0x008a1b78
int g_unk0x008a1b78[3] = {3, 32, 17};
// GLOBAL: ISLAND2 0x008a1b84
int g_unk0x008a1b84[13] = {16, 3, 9, 1, 0, 17, 43, 44, 5, 45, 52, 47, 17};
// GLOBAL: ISLAND2 0x008a1bb8
int g_unk0x008a1bb8[15] = {3, 1, 47, 34, 0, 43, 16, 5, 45, 9, 17, 53, 44, 52, 17};
// GLOBAL: ISLAND2 0x008a1bf4
int g_unk0x008a1bf4[11] = {3, 9, 0, 1, 47, 34, 5, 45, 16, 49, 17};
// GLOBAL: ISLAND2 0x008a1c20
int g_unk0x008a1c20[8] = {3, 1, 34, 5, 45, 9, 16, 17};
// GLOBAL: ISLAND2 0x008a1c40
int g_unk0x008a1c40[3] = {3, 34, 17};
// GLOBAL: ISLAND2 0x008a1c4c
int g_unk0x008a1c4c[13] = {7, 3, 9, 1, 0, 17, 43, 44, 5, 45, 54, 47, 17};
// GLOBAL: ISLAND2 0x008a1c80
int g_unk0x008a1c80[15] = {3, 1, 47, 40, 0, 43, 7, 5, 45, 9, 17, 55, 44, 54, 17};
// GLOBAL: ISLAND2 0x008a1cbc
int g_unk0x008a1cbc[11] = {3, 9, 0, 1, 47, 40, 5, 45, 7, 49, 17};
// GLOBAL: ISLAND2 0x008a1ce8
int g_unk0x008a1ce8[8] = {3, 1, 40, 5, 45, 9, 7, 17};
// GLOBAL: ISLAND2 0x008a1d08
int g_unk0x008a1d08[3] = {3, 40, 17};
// GLOBAL: ISLAND2 0x008a1d14
int g_unk0x008a1d14[13] = {0, 3, 9, 1, 0, 17, 43, 44, 5, 45, 56, 47, 17};
// GLOBAL: ISLAND2 0x008a1d48
int g_unk0x008a1d48[15] = {3, 1, 47, 42, 0, 43, 0, 5, 45, 9, 17, 57, 44, 56, 17};
// GLOBAL: ISLAND2 0x008a1d84
int g_unk0x008a1d84[11] = {3, 9, 0, 1, 47, 42, 5, 45, 0, 49, 17};
// GLOBAL: ISLAND2 0x008a1db0
int g_unk0x008a1db0[8] = {3, 1, 42, 5, 45, 9, 0, 17};
// GLOBAL: ISLAND2 0x008a1dd0
int g_unk0x008a1dd0[3] = {3, 42, 17};
// GLOBAL: ISLAND2 0x008a1ddc
int g_unk0x008a1ddc[13] = {26, 3, 9, 1, 0, 17, 43, 44, 5, 45, 58, 47, 17};
// GLOBAL: ISLAND2 0x008a1e10
int g_unk0x008a1e10[15] = {3, 1, 47, 38, 0, 43, 26, 5, 45, 9, 17, 59, 44, 58, 17};
// GLOBAL: ISLAND2 0x008a1e4c
int g_unk0x008a1e4c[11] = {3, 9, 0, 1, 47, 38, 5, 45, 26, 49, 17};
// GLOBAL: ISLAND2 0x008a1e78
int g_unk0x008a1e78[8] = {3, 1, 38, 5, 45, 9, 26, 17};
// GLOBAL: ISLAND2 0x008a1e98
int g_unk0x008a1e98[3] = {3, 38, 17};
// GLOBAL: ISLAND2 0x008a1ea4
int g_unk0x008a1ea4[13] = {17, 6, 9, 1, 0, 17, 43, 60, 5, 45, 61, 47, 17};
// GLOBAL: ISLAND2 0x008a1ed8
int g_unk0x008a1ed8[15] = {6, 1, 47, 62, 0, 43, 17, 5, 45, 9, 17, 63, 60, 61, 17};
// GLOBAL: ISLAND2 0x008a1f14
int g_unk0x008a1f14[11] = {6, 9, 0, 1, 47, 62, 5, 45, 17, 49, 17};
// GLOBAL: ISLAND2 0x008a1f40
int g_unk0x008a1f40[8] = {6, 1, 62, 5, 45, 9, 17, 17};
// GLOBAL: ISLAND2 0x008a1f60
int g_unk0x008a1f60[3] = {6, 62, 17};
// GLOBAL: ISLAND2 0x008a1f6c
int g_unk0x008a1f6c[13] = {0, 7, 9, 1, 0, 17, 43, 64, 5, 45, 56, 47, 17};
// GLOBAL: ISLAND2 0x008a1fa0
int g_unk0x008a1fa0[15] = {7, 1, 47, 65, 0, 43, 0, 5, 45, 9, 17, 57, 64, 56, 17};
// GLOBAL: ISLAND2 0x008a1fdc
int g_unk0x008a1fdc[11] = {7, 9, 0, 1, 47, 65, 5, 45, 0, 49, 17};
// GLOBAL: ISLAND2 0x008a2008
int g_unk0x008a2008[8] = {7, 1, 65, 5, 45, 9, 0, 17};
// GLOBAL: ISLAND2 0x008a2028
int g_unk0x008a2028[3] = {7, 65, 17};
// GLOBAL: ISLAND2 0x008a2034
int g_unk0x008a2034[13] = {17, 0, 9, 1, 0, 17, 43, 66, 5, 45, 61, 47, 17};
// GLOBAL: ISLAND2 0x008a2068
int g_unk0x008a2068[15] = {0, 1, 47, 67, 0, 43, 17, 5, 45, 9, 17, 57, 66, 61, 17};
// GLOBAL: ISLAND2 0x008a20a4
int g_unk0x008a20a4[11] = {0, 9, 0, 1, 47, 67, 5, 45, 17, 49, 17};
// GLOBAL: ISLAND2 0x008a20d0
int g_unk0x008a20d0[8] = {0, 1, 67, 5, 45, 9, 17, 17};
// GLOBAL: ISLAND2 0x008a20f0
int g_unk0x008a20f0[3] = {0, 67, 17};
// GLOBAL: ISLAND2 0x008a20fc
int g_unk0x008a20fc[13] = {23, 16, 9, 1, 0, 17, 43, 68, 5, 45, 46, 47, 17};
// GLOBAL: ISLAND2 0x008a2130
int g_unk0x008a2130[15] = {16, 1, 47, 69, 0, 43, 23, 5, 45, 9, 17, 48, 68, 46, 17};
// GLOBAL: ISLAND2 0x008a216c
int g_unk0x008a216c[11] = {16, 9, 0, 1, 47, 69, 5, 45, 23, 49, 17};
// GLOBAL: ISLAND2 0x008a2198
int g_unk0x008a2198[8] = {16, 1, 69, 5, 45, 9, 23, 17};
// GLOBAL: ISLAND2 0x008a21b8
int g_unk0x008a21b8[3] = {16, 69, 17};
// GLOBAL: ISLAND2 0x008a21c8
struct sUnk0042b490 g_unk0x008a21c8[5] = {
	{NOT_SET, 13, 0},
	{NOT_SET, 15, 0},
	{NOT_SET, 11, 0},
	{NOT_SET, 8, 0},
	{NOT_SET, 3, 0},
};
// GLOBAL: ISLAND2 0x008a2208
struct sUnk0042b490 g_unk0x008a2208[5] = {
	{NOT_SET, 13, g_unk0x008a1abc},
	{NOT_SET, 15, g_unk0x008a1af0},
	{NOT_SET, 11, g_unk0x008a1b2c},
	{NOT_SET, 8, g_unk0x008a1b58},
	{NOT_SET, 3, g_unk0x008a1b78},
};
// GLOBAL: ISLAND2 0x008a2248
struct sUnk0042b490 g_unk0x008a2248[5] = {
	{NOT_SET, 13, g_unk0x008a1b84},
	{NOT_SET, 15, g_unk0x008a1bb8},
	{NOT_SET, 11, g_unk0x008a1bf4},
	{NOT_SET, 8, g_unk0x008a1c20},
	{NOT_SET, 3, g_unk0x008a1c40},
};
// GLOBAL: ISLAND2 0x008a2288
struct sUnk0042b490 g_unk0x008a2288[5] = {
	{NOT_SET, 13, g_unk0x008a1c4c},
	{NOT_SET, 15, g_unk0x008a1c80},
	{NOT_SET, 11, g_unk0x008a1cbc},
	{NOT_SET, 8, g_unk0x008a1ce8},
	{NOT_SET, 3, g_unk0x008a1d08},
};
// GLOBAL: ISLAND2 0x008a22c8
struct sUnk0042b490 g_unk0x008a22c8[5] = {
	{NOT_SET, 13, g_unk0x008a1d14},
	{NOT_SET, 15, g_unk0x008a1d48},
	{NOT_SET, 11, g_unk0x008a1d84},
	{NOT_SET, 8, g_unk0x008a1db0},
	{NOT_SET, 3, g_unk0x008a1dd0},
};
// GLOBAL: ISLAND2 0x008a2308
struct sUnk0042b490 g_unk0x008a2308[5] = {
	{NOT_SET, 13, g_unk0x008a1ddc},
	{NOT_SET, 15, g_unk0x008a1e10},
	{NOT_SET, 11, g_unk0x008a1e4c},
	{NOT_SET, 8, g_unk0x008a1e78},
	{NOT_SET, 3, g_unk0x008a1e98},
};
// GLOBAL: ISLAND2 0x008a2348
struct sUnk0042b490 g_unk0x008a2348[5] = {
	{NOT_SET, 13, g_unk0x008a1ea4},
	{NOT_SET, 15, g_unk0x008a1ed8},
	{NOT_SET, 11, g_unk0x008a1f14},
	{NOT_SET, 8, g_unk0x008a1f40},
	{NOT_SET, 3, g_unk0x008a1f60},
};
// GLOBAL: ISLAND2 0x008a2388
struct sUnk0042b490 g_unk0x008a2388[5] = {
	{NOT_SET, 13, g_unk0x008a1f6c},
	{NOT_SET, 15, g_unk0x008a1fa0},
	{NOT_SET, 11, g_unk0x008a1fdc},
	{NOT_SET, 8, g_unk0x008a2008},
	{NOT_SET, 3, g_unk0x008a2028},
};
// GLOBAL: ISLAND2 0x008a23c8
struct sUnk0042b490 g_unk0x008a23c8[5] = {
	{NOT_SET, 13, g_unk0x008a2034},
	{NOT_SET, 15, g_unk0x008a2068},
	{NOT_SET, 11, g_unk0x008a20a4},
	{NOT_SET, 8, g_unk0x008a20d0},
	{NOT_SET, 3, g_unk0x008a20f0},
};
// GLOBAL: ISLAND2 0x008a2408
struct sUnk0042b490 g_unk0x008a2408[5] = {
	{NOT_SET, 13, g_unk0x008a20fc},
	{NOT_SET, 15, g_unk0x008a2130},
	{NOT_SET, 11, g_unk0x008a216c},
	{NOT_SET, 8, g_unk0x008a2198},
	{NOT_SET, 3, g_unk0x008a21b8},
};
// GLOBAL: ISLAND2 0x008a2444
int g_unk0x008a2444[20] = {14, 17, 5, 7, 6, 34, 3, 47, 70, 44, 71, 50, 14, 73, 44, 14, 3, 14, 14, 1};
// GLOBAL: ISLAND2 0x008a2494
int g_unk0x008a2494[17] = {3, 71, 14, 47, 5, 6, 32, 34, 44, 50, 14, 14, 44, 3, 14, 14, 1};
// GLOBAL: ISLAND2 0x008a24d8
int g_unk0x008a24d8[18] = {1, 3, 71, 14, 47, 5, 6, 32, 34, 44, 50, 14, 14, 73, 44, 3, 14, 14};
// GLOBAL: ISLAND2 0x008a2520
int g_unk0x008a2520[20] = {7, 17, 5, 7, 6, 74, 6, 47, 70, 60, 75, 50, 7, 76, 60, 7, 6, 7, 7, 1};
// GLOBAL: ISLAND2 0x008a2570
int g_unk0x008a2570[17] = {6, 75, 7, 47, 5, 6, 77, 74, 60, 50, 7, 7, 60, 6, 7, 7, 1};
// GLOBAL: ISLAND2 0x008a25b4
int g_unk0x008a25b4[18] = {1, 6, 75, 7, 47, 5, 6, 77, 74, 60, 50, 7, 7, 76, 60, 6, 7, 7};
// GLOBAL: ISLAND2 0x008a25fc
int g_unk0x008a25fc[20] = {28, 17, 5, 7, 7, 40, 3, 47, 70, 44, 71, 54, 28, 76, 44, 28, 3, 7, 28, 1};
// GLOBAL: ISLAND2 0x008a264c
int g_unk0x008a264c[17] = {3, 71, 28, 47, 5, 7, 40, 40, 44, 54, 28, 28, 44, 3, 7, 28, 1};
// GLOBAL: ISLAND2 0x008a2690
int g_unk0x008a2690[18] = {1, 3, 71, 28, 47, 5, 7, 40, 40, 44, 54, 28, 28, 76, 44, 3, 7, 28};
// GLOBAL: ISLAND2 0x008a26d8
int g_unk0x008a26d8[20] = {7, 17, 5, 7, 16, 34, 3, 47, 70, 44, 71, 52, 7, 76, 44, 7, 3, 7, 7, 1};
// GLOBAL: ISLAND2 0x008a2728
int g_unk0x008a2728[17] = {3, 71, 7, 47, 5, 16, 40, 34, 44, 52, 7, 7, 44, 3, 7, 7, 1};
// GLOBAL: ISLAND2 0x008a276c
int g_unk0x008a276c[18] = {1, 3, 71, 7, 47, 5, 16, 40, 34, 44, 52, 7, 7, 76, 44, 3, 7, 7};
// GLOBAL: ISLAND2 0x008a27b4
int g_unk0x008a27b4[20] = {3, 17, 5, 7, 17, 78, 14, 47, 70, 79, 80, 61, 3, 76, 79, 3, 14, 7, 3, 1};
// GLOBAL: ISLAND2 0x008a2804
int g_unk0x008a2804[17] = {14, 80, 3, 47, 5, 17, 81, 78, 79, 61, 3, 3, 79, 14, 7, 3, 1};
// GLOBAL: ISLAND2 0x008a2848
int g_unk0x008a2848[18] = {1, 14, 80, 3, 47, 5, 17, 81, 78, 79, 61, 3, 3, 76, 79, 14, 7, 3};
// GLOBAL: ISLAND2 0x008a2890
struct sUnk0042b490 g_unk0x008a2890[3] = {
	{NOT_SET, 20, 0},
	{NOT_SET, 17, 0},
	{NOT_SET, 18, 0},
};
// GLOBAL: ISLAND2 0x008a28b8
struct sUnk0042b490 g_unk0x008a28b8[3] = {
	{NOT_SET, 20, g_unk0x008a2444},
	{NOT_SET, 17, g_unk0x008a2494},
	{NOT_SET, 18, g_unk0x008a24d8},
};
// GLOBAL: ISLAND2 0x008a28e0
struct sUnk0042b490 g_unk0x008a28e0[3] = {
	{NOT_SET, 20, g_unk0x008a2520},
	{NOT_SET, 17, g_unk0x008a2570},
	{NOT_SET, 18, g_unk0x008a25b4},
};
// GLOBAL: ISLAND2 0x008a2908
struct sUnk0042b490 g_unk0x008a2908[3] = {
	{NOT_SET, 20, g_unk0x008a25fc},
	{NOT_SET, 17, g_unk0x008a264c},
	{NOT_SET, 18, g_unk0x008a2690},
};
// GLOBAL: ISLAND2 0x008a2930
struct sUnk0042b490 g_unk0x008a2930[3] = {
	{NOT_SET, 20, g_unk0x008a26d8},
	{NOT_SET, 17, g_unk0x008a2728},
	{NOT_SET, 18, g_unk0x008a276c},
};
// GLOBAL: ISLAND2 0x008a2958
struct sUnk0042b490 g_unk0x008a2958[3] = {
	{NOT_SET, 20, g_unk0x008a27b4},
	{NOT_SET, 17, g_unk0x008a2804},
	{NOT_SET, 18, g_unk0x008a2848},
};
// GLOBAL: ISLAND2 0x008a297c
int g_unk0x008a297c[25] = {3, 9, 14, 17, 79, 82, 44, 80, 83, 84, 5, 85, 86, 87, 88, 1, 89, 71, 17, 84, 9, 3, 82, 90, 1};
// GLOBAL: ISLAND2 0x008a29e0
int g_unk0x008a29e0[21] = {87, 9, 17, 3, 1, 5, 83, 85, 80, 84, 14, 82, 79, 44, 89, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2a34
int g_unk0x008a2a34[19] = {87, 9, 17, 3, 1, 5, 85, 84, 14, 82, 79, 44, 49, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2a80
int g_unk0x008a2a80[25] = {3, 9, 3, 17, 44, 82, 44, 71, 83, 84, 5, 91, 86, 87, 88, 1, 89, 71, 17, 84, 9, 3, 82, 90, 1};
// GLOBAL: ISLAND2 0x008a2ae4
int g_unk0x008a2ae4[21] = {87, 9, 17, 3, 1, 5, 83, 91, 71, 84, 3, 82, 44, 44, 89, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2b38
int g_unk0x008a2b38[19] = {87, 9, 17, 3, 1, 5, 91, 84, 3, 82, 44, 44, 49, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2b84
int g_unk0x008a2b84[25] = {3, 9, 6, 17, 60, 82, 44, 92, 83, 84, 5, 93, 86, 87, 88, 1, 89, 71, 17, 84, 9, 3, 82, 90, 1};
// GLOBAL: ISLAND2 0x008a2be8
int g_unk0x008a2be8[21] = {87, 9, 17, 3, 1, 5, 83, 93, 92, 84, 6, 82, 60, 44, 89, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2c3c
int g_unk0x008a2c3c[19] = {87, 9, 17, 3, 1, 5, 93, 84, 6, 82, 60, 44, 49, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2c88
int g_unk0x008a2c88[25] = {3, 9, 16, 17, 68, 82, 44, 94, 83, 84, 5, 95, 86, 87, 88, 1, 89, 71, 17, 84, 9, 3, 82, 90, 1};
// GLOBAL: ISLAND2 0x008a2cec
int g_unk0x008a2cec[21] = {87, 9, 17, 3, 1, 5, 83, 95, 94, 84, 16, 82, 68, 44, 89, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2d40
int g_unk0x008a2d40[19] = {87, 9, 17, 3, 1, 5, 95, 84, 16, 82, 68, 44, 49, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2d8c
int g_unk0x008a2d8c[25] = {3, 9, 17, 17, 89, 82, 44, 90, 83, 84, 5, 96, 86, 87, 88, 1, 89, 71, 17, 84, 9, 3, 82, 90, 1};
// GLOBAL: ISLAND2 0x008a2df0
int g_unk0x008a2df0[21] = {87, 9, 17, 3, 1, 5, 83, 96, 90, 84, 17, 82, 89, 44, 89, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2e44
int g_unk0x008a2e44[19] = {87, 9, 17, 3, 1, 5, 96, 84, 17, 82, 89, 44, 49, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2e90
int g_unk0x008a2e90[25] = {3, 9, 26, 17, 97, 82, 44, 98, 83, 84, 5, 99, 86, 87, 88, 1, 89, 71, 17, 84, 9, 3, 82, 90, 1};
// GLOBAL: ISLAND2 0x008a2ef4
int g_unk0x008a2ef4[21] = {87, 9, 17, 3, 1, 5, 83, 99, 98, 84, 26, 82, 97, 44, 89, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2f48
int g_unk0x008a2f48[19] = {87, 9, 17, 3, 1, 5, 99, 84, 26, 82, 97, 44, 49, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a2f94
int g_unk0x008a2f94[25] = {3, 9, 7, 17, 64, 82, 44, 100, 83, 84, 5, 101, 86, 87, 88, 1, 89, 71, 17, 84, 9, 3, 82, 90, 1};
// GLOBAL: ISLAND2 0x008a2ff8
int g_unk0x008a2ff8[21] = {87, 9, 17, 3, 1, 5, 83, 101, 100, 84, 7, 82, 64, 44, 89, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a304c
int g_unk0x008a304c[19] = {87, 9, 17, 3, 1, 5, 101, 84, 7, 82, 64, 44, 49, 71, 17, 90, 1, 9, 82};
// GLOBAL: ISLAND2 0x008a3098
struct sUnk0042b490 g_unk0x008a3098[3] = {
	{NOT_SET, 25, 0},
	{NOT_SET, 21, 0},
	{NOT_SET, 19, 0},
};
// GLOBAL: ISLAND2 0x008a30c0
struct sUnk0042b490 g_unk0x008a30c0[3] = {
	{NOT_SET, 25, g_unk0x008a297c},
	{NOT_SET, 21, g_unk0x008a29e0},
	{NOT_SET, 19, g_unk0x008a2a34},
};
// GLOBAL: ISLAND2 0x008a30e8
struct sUnk0042b490 g_unk0x008a30e8[3] = {
	{NOT_SET, 25, g_unk0x008a2a80},
	{NOT_SET, 21, g_unk0x008a2ae4},
	{NOT_SET, 19, g_unk0x008a2b38},
};
// GLOBAL: ISLAND2 0x008a3110
struct sUnk0042b490 g_unk0x008a3110[3] = {
	{NOT_SET, 25, g_unk0x008a2b84},
	{NOT_SET, 21, g_unk0x008a2be8},
	{NOT_SET, 19, g_unk0x008a2c3c},
};
// GLOBAL: ISLAND2 0x008a3138
struct sUnk0042b490 g_unk0x008a3138[3] = {
	{NOT_SET, 25, g_unk0x008a2c88},
	{NOT_SET, 21, g_unk0x008a2cec},
	{NOT_SET, 19, g_unk0x008a2d40},
};
// GLOBAL: ISLAND2 0x008a3160
struct sUnk0042b490 g_unk0x008a3160[3] = {
	{NOT_SET, 25, g_unk0x008a2d8c},
	{NOT_SET, 21, g_unk0x008a2df0},
	{NOT_SET, 19, g_unk0x008a2e44},
};
// GLOBAL: ISLAND2 0x008a3188
struct sUnk0042b490 g_unk0x008a3188[3] = {
	{NOT_SET, 25, g_unk0x008a2e90},
	{NOT_SET, 21, g_unk0x008a2ef4},
	{NOT_SET, 19, g_unk0x008a2f48},
};
// GLOBAL: ISLAND2 0x008a31b0
struct sUnk0042b490 g_unk0x008a31b0[3] = {
	{NOT_SET, 25, g_unk0x008a2f94},
	{NOT_SET, 21, g_unk0x008a2ff8},
	{NOT_SET, 19, g_unk0x008a304c},
};
// GLOBAL: ISLAND2 0x008a31d4
int g_unk0x008a31d4[20] = {3, 17, 14, 9, 79, 82, 80, 103, 104, 83, 105, 9, 108, 10, 108, 10, 108, 10, 108, 10};
// GLOBAL: ISLAND2 0x008a3224
int g_unk0x008a3224[21] = {3, 17, 14, 9, 79, 82, 0, 103, 104, 83, 109, 105, 9, 108, 3, 108, 3, 108, 3, 108, 3};
// GLOBAL: ISLAND2 0x008a3278
int g_unk0x008a3278[9] = {17, 14, 79, 3, 0, 109, 108, 83, 9};
// GLOBAL: ISLAND2 0x008a329c
int g_unk0x008a329c[20] = {3, 17, 6, 9, 60, 82, 92, 103, 104, 83, 105, 9, 108, 10, 108, 10, 108, 10, 108, 10};
// GLOBAL: ISLAND2 0x008a32ec
int g_unk0x008a32ec[21] = {3, 17, 6, 9, 60, 82, 0, 103, 104, 83, 110, 105, 9, 108, 3, 108, 3, 108, 3, 108, 3};
// GLOBAL: ISLAND2 0x008a3340
int g_unk0x008a3340[9] = {17, 6, 60, 3, 0, 110, 108, 83, 9};
// GLOBAL: ISLAND2 0x008a3364
int g_unk0x008a3364[20] = {3, 17, 16, 9, 68, 82, 111, 103, 104, 83, 105, 9, 106, 10, 106, 10, 106, 10, 106, 10};
// GLOBAL: ISLAND2 0x008a33b4
int g_unk0x008a33b4[21] = {3, 17, 16, 9, 68, 82, 0, 103, 104, 83, 112, 105, 9, 106, 3, 106, 3, 106, 3, 106, 3};
// GLOBAL: ISLAND2 0x008a3408
int g_unk0x008a3408[9] = {17, 16, 68, 3, 0, 112, 106, 83, 9};
// GLOBAL: ISLAND2 0x008a342c
int g_unk0x008a342c[20] = {3, 17, 0, 9, 66, 82, 75, 103, 104, 83, 105, 9, 113, 10, 113, 10, 113, 10, 113, 10};
// GLOBAL: ISLAND2 0x008a347c
int g_unk0x008a347c[21] = {3, 17, 0, 9, 66, 82, 0, 103, 104, 83, 114, 105, 9, 113, 3, 113, 3, 113, 3, 113, 3};
// GLOBAL: ISLAND2 0x008a34d0
int g_unk0x008a34d0[9] = {17, 0, 66, 3, 0, 114, 113, 83, 9};
// GLOBAL: ISLAND2 0x008a34f4
int g_unk0x008a34f4[20] = {3, 17, 25, 9, 115, 82, 116, 103, 104, 83, 105, 9, 108, 10, 108, 10, 108, 10, 108, 10};
// GLOBAL: ISLAND2 0x008a3544
int g_unk0x008a3544[21] = {3, 17, 25, 9, 115, 82, 0, 103, 104, 83, 117, 105, 9, 108, 3, 108, 3, 108, 3, 108, 3};
// GLOBAL: ISLAND2 0x008a3598
int g_unk0x008a3598[9] = {17, 25, 115, 3, 0, 117, 108, 83, 9};
// GLOBAL: ISLAND2 0x008a35bc
int g_unk0x008a35bc[20] = {3, 17, 26, 9, 97, 82, 98, 103, 104, 83, 105, 9, 113, 10, 113, 10, 113, 10, 113, 10};
// GLOBAL: ISLAND2 0x008a360c
int g_unk0x008a360c[21] = {3, 17, 26, 9, 97, 82, 0, 103, 104, 83, 118, 105, 9, 113, 3, 113, 3, 113, 3, 113, 3};
// GLOBAL: ISLAND2 0x008a3660
int g_unk0x008a3660[9] = {17, 26, 97, 3, 0, 118, 113, 83, 9};
// GLOBAL: ISLAND2 0x008a3684
int g_unk0x008a3684[20] = {3, 17, 3, 9, 44, 82, 98, 103, 104, 83, 105, 9, 108, 10, 108, 10, 108, 10, 108, 10};
// GLOBAL: ISLAND2 0x008a36d4
int g_unk0x008a36d4[21] = {3, 17, 3, 9, 44, 82, 0, 103, 104, 83, 119, 105, 9, 108, 3, 108, 3, 108, 3, 108, 3};
// GLOBAL: ISLAND2 0x008a3728
int g_unk0x008a3728[9] = {17, 3, 44, 3, 0, 119, 108, 83, 9};
// GLOBAL: ISLAND2 0x008a374c
int g_unk0x008a374c[20] = {3, 17, 120, 9, 121, 82, 122, 103, 104, 83, 105, 9, 108, 10, 108, 10, 108, 10, 108, 10};
// GLOBAL: ISLAND2 0x008a379c
int g_unk0x008a379c[21] = {3, 17, 120, 9, 121, 82, 0, 103, 104, 83, 123, 105, 9, 108, 3, 108, 3, 108, 3, 108, 3};
// GLOBAL: ISLAND2 0x008a37f0
int g_unk0x008a37f0[9] = {17, 120, 121, 3, 0, 123, 108, 83, 9};
// GLOBAL: ISLAND2 0x008a3818
struct sUnk0042b490 g_unk0x008a3818[3] = {
	{NOT_SET, 20, 0},
	{NOT_SET, 21, 0},
	{NOT_SET, 9, 0},
};
// GLOBAL: ISLAND2 0x008a3840
struct sUnk0042b490 g_unk0x008a3840[3] = {
	{NOT_SET, 20, g_unk0x008a31d4},
	{NOT_SET, 21, g_unk0x008a3224},
	{NOT_SET, 9, g_unk0x008a3278},
};
// GLOBAL: ISLAND2 0x008a3868
struct sUnk0042b490 g_unk0x008a3868[3] = {
	{NOT_SET, 20, g_unk0x008a329c},
	{NOT_SET, 21, g_unk0x008a32ec},
	{NOT_SET, 9, g_unk0x008a3340},
};
// GLOBAL: ISLAND2 0x008a3890
struct sUnk0042b490 g_unk0x008a3890[3] = {
	{NOT_SET, 20, g_unk0x008a3364},
	{NOT_SET, 21, g_unk0x008a33b4},
	{NOT_SET, 9, g_unk0x008a3408},
};
// GLOBAL: ISLAND2 0x008a38b8
struct sUnk0042b490 g_unk0x008a38b8[3] = {
	{NOT_SET, 20, g_unk0x008a342c},
	{NOT_SET, 21, g_unk0x008a347c},
	{NOT_SET, 9, g_unk0x008a34d0},
};
// GLOBAL: ISLAND2 0x008a38e0
struct sUnk0042b490 g_unk0x008a38e0[3] = {
	{NOT_SET, 20, g_unk0x008a34f4},
	{NOT_SET, 21, g_unk0x008a3544},
	{NOT_SET, 9, g_unk0x008a3598},
};
// GLOBAL: ISLAND2 0x008a3908
struct sUnk0042b490 g_unk0x008a3908[3] = {
	{NOT_SET, 20, g_unk0x008a35bc},
	{NOT_SET, 21, g_unk0x008a360c},
	{NOT_SET, 9, g_unk0x008a3660},
};
// GLOBAL: ISLAND2 0x008a3930
struct sUnk0042b490 g_unk0x008a3930[3] = {
	{NOT_SET, 20, g_unk0x008a3684},
	{NOT_SET, 21, g_unk0x008a36d4},
	{NOT_SET, 9, g_unk0x008a3728},
};
// GLOBAL: ISLAND2 0x008a3958
struct sUnk0042b490 g_unk0x008a3958[3] = {
	{NOT_SET, 20, g_unk0x008a374c},
	{NOT_SET, 21, g_unk0x008a379c},
	{NOT_SET, 9, g_unk0x008a37f0},
};
// GLOBAL: ISLAND2 0x008a3a60
int g_unk0x008a3a60[23] = {16, 7, 0, 9, 127, 95, 1, 84, 9, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 125};
// GLOBAL: ISLAND2 0x008a3abc
int g_unk0x008a3abc[18] = {16, 84, 127, 95, 0, 125, 7, 9, 1, 9, 11, 3, 11, 3, 11, 3, 11, 3};
// GLOBAL: ISLAND2 0x008a3b04
int g_unk0x008a3b04[16] = {16, 9, 84, 125, 0, 7, 1, 9, 11, 16, 11, 16, 11, 16, 11, 16};
// GLOBAL: ISLAND2 0x008a3b44
int g_unk0x008a3b44[23] = {24, 7, 0, 6, 128, 129, 1, 84, 6, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 125};
// GLOBAL: ISLAND2 0x008a3ba0
int g_unk0x008a3ba0[18] = {24, 84, 128, 129, 0, 125, 7, 6, 1, 6, 11, 3, 11, 3, 11, 3, 11, 3};
// GLOBAL: ISLAND2 0x008a3be8
int g_unk0x008a3be8[16] = {24, 6, 84, 125, 0, 7, 1, 6, 11, 24, 11, 24, 11, 24, 11, 24};
// GLOBAL: ISLAND2 0x008a3c28
int g_unk0x008a3c28[23] = {7, 6, 0, 9, 130, 101, 1, 84, 9, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 125};
// GLOBAL: ISLAND2 0x008a3c84
int g_unk0x008a3c84[18] = {7, 84, 130, 101, 0, 125, 6, 9, 1, 9, 11, 3, 11, 3, 11, 3, 11, 3};
// GLOBAL: ISLAND2 0x008a3ccc
int g_unk0x008a3ccc[16] = {7, 9, 84, 125, 0, 6, 1, 9, 11, 7, 11, 7, 11, 7, 11, 7};
// GLOBAL: ISLAND2 0x008a3d0c
int g_unk0x008a3d0c[23] = {0, 6, 0, 9, 131, 102, 1, 84, 9, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 125};
// GLOBAL: ISLAND2 0x008a3d68
int g_unk0x008a3d68[18] = {0, 84, 131, 102, 0, 125, 6, 9, 1, 9, 11, 3, 11, 3, 11, 3, 11, 3};
// GLOBAL: ISLAND2 0x008a3db0
int g_unk0x008a3db0[16] = {0, 9, 84, 125, 0, 6, 1, 9, 11, 0, 11, 0, 11, 0, 11, 0};
// GLOBAL: ISLAND2 0x008a3df0
int g_unk0x008a3df0[23] = {23, 6, 0, 9, 132, 133, 1, 84, 9, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 125};
// GLOBAL: ISLAND2 0x008a3e4c
int g_unk0x008a3e4c[18] = {23, 84, 132, 133, 0, 125, 6, 9, 1, 9, 11, 3, 11, 3, 11, 3, 11, 3};
// GLOBAL: ISLAND2 0x008a3e94
int g_unk0x008a3e94[16] = {23, 9, 84, 125, 0, 6, 1, 9, 11, 23, 11, 23, 11, 23, 11, 23};
// GLOBAL: ISLAND2 0x008a3ed4
int g_unk0x008a3ed4[23] = {120, 16, 0, 9, 134, 135, 1, 84, 9, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 10, 3, 0, 125};
// GLOBAL: ISLAND2 0x008a3f30
int g_unk0x008a3f30[18] = {120, 84, 134, 135, 0, 125, 16, 9, 1, 9, 11, 3, 11, 3, 11, 3, 11, 3};
// GLOBAL: ISLAND2 0x008a3f78
int g_unk0x008a3f78[16] = {120, 9, 84, 125, 0, 16, 1, 9, 11, 120, 11, 120, 11, 120, 11, 120};
// GLOBAL: ISLAND2 0x008a3fb8
struct sUnk0042b490 g_unk0x008a3fb8[3] = {
	{NOT_SET, 23, 0},
	{NOT_SET, 18, 0},
	{NOT_SET, 16, 0},
};
// GLOBAL: ISLAND2 0x008a3fe0
struct sUnk0042b490 g_unk0x008a3fe0[3] = {
	{NOT_SET, 23, g_unk0x008a3a60},
	{NOT_SET, 18, g_unk0x008a3abc},
	{NOT_SET, 16, g_unk0x008a3b04},
};
// GLOBAL: ISLAND2 0x008a4008
struct sUnk0042b490 g_unk0x008a4008[3] = {
	{NOT_SET, 23, g_unk0x008a3b44},
	{NOT_SET, 18, g_unk0x008a3ba0},
	{NOT_SET, 16, g_unk0x008a3be8},
};
// GLOBAL: ISLAND2 0x008a4030
struct sUnk0042b490 g_unk0x008a4030[3] = {
	{NOT_SET, 23, g_unk0x008a3c28},
	{NOT_SET, 18, g_unk0x008a3c84},
	{NOT_SET, 16, g_unk0x008a3ccc},
};
// GLOBAL: ISLAND2 0x008a4058
struct sUnk0042b490 g_unk0x008a4058[3] = {
	{NOT_SET, 23, g_unk0x008a3d0c},
	{NOT_SET, 18, g_unk0x008a3d68},
	{NOT_SET, 16, g_unk0x008a3db0},
};
// GLOBAL: ISLAND2 0x008a4080
struct sUnk0042b490 g_unk0x008a4080[3] = {
	{NOT_SET, 23, g_unk0x008a3df0},
	{NOT_SET, 18, g_unk0x008a3e4c},
	{NOT_SET, 16, g_unk0x008a3e94},
};
// GLOBAL: ISLAND2 0x008a40a8
struct sUnk0042b490 g_unk0x008a40a8[3] = {
	{NOT_SET, 23, g_unk0x008a3ed4},
	{NOT_SET, 18, g_unk0x008a3f30},
	{NOT_SET, 16, g_unk0x008a3f78},
};
// GLOBAL: ISLAND2 0x008a40d0
struct sUnk0042a5f0 g_unk0x008a40d0[74] = {
	{3, g_unk0x008a1220, 0, 0, 0, 0},
	{3, g_unk0x008a1248, 0, 0, 0, 0},
	{3, g_unk0x008a1270, 0, 0, 0, 0},
	{3, g_unk0x008a1298, 0, 0, 0, 0},
	{3, g_unk0x008a12c0, 0, 0, 0, 0},
	{3, g_unk0x008a12e8, 0, 0, 0, 0},
	{3, g_unk0x008a1310, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 1},
	{3, g_unk0x008a1568, 0, 0, 0, 0},
	{3, g_unk0x008a1590, 0, 0, 0, 0},
	{3, g_unk0x008a15b8, 0, 0, 0, 0},
	{3, g_unk0x008a15e0, 0, 0, 0, 0},
	{3, g_unk0x008a1608, 0, 0, 0, 0},
	{3, g_unk0x008a1630, 0, 0, 0, 0},
	{3, g_unk0x008a1658, 0, 0, 0, 0},
	{3, g_unk0x008a1680, 0, 0, 0, 0},
	{3, g_unk0x008a16a8, 0, 0, 0, 0},
	{3, g_unk0x008a16d0, 0, 0, 0, 0},
	{3, g_unk0x008a16f8, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 1},
	{5, g_unk0x008a1900, 0, 0, 0, 0},
	{5, g_unk0x008a1940, 0, 0, 0, 0},
	{5, g_unk0x008a1980, 0, 0, 0, 0},
	{5, g_unk0x008a19c0, 0, 0, 0, 0},
	{5, g_unk0x008a1a00, 0, 0, 0, 0},
	{5, g_unk0x008a1a40, 0, 0, 0, 0},
	{5, g_unk0x008a1a80, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 1},
	{5, g_unk0x008a21c8, 0, 0, 0, 0},
	{5, g_unk0x008a2208, 0, 0, 0, 0},
	{5, g_unk0x008a2248, 0, 0, 0, 0},
	{5, g_unk0x008a2288, 0, 0, 0, 0},
	{5, g_unk0x008a22c8, 0, 0, 0, 0},
	{5, g_unk0x008a2308, 0, 0, 0, 0},
	{5, g_unk0x008a2348, 0, 0, 0, 0},
	{5, g_unk0x008a2388, 0, 0, 0, 0},
	{5, g_unk0x008a23c8, 0, 0, 0, 0},
	{5, g_unk0x008a2408, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 1},
	{3, g_unk0x008a2890, 0, 0, 0, 0},
	{3, g_unk0x008a28b8, 0, 0, 0, 0},
	{3, g_unk0x008a28e0, 0, 0, 0, 0},
	{3, g_unk0x008a2908, 0, 0, 0, 0},
	{3, g_unk0x008a2930, 0, 0, 0, 0},
	{3, g_unk0x008a2958, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 1},
	{3, g_unk0x008a3098, 0, 0, 0, 0},
	{3, g_unk0x008a30c0, 0, 0, 0, 0},
	{3, g_unk0x008a30e8, 0, 0, 0, 0},
	{3, g_unk0x008a3110, 0, 0, 0, 0},
	{3, g_unk0x008a3138, 0, 0, 0, 0},
	{3, g_unk0x008a3160, 0, 0, 0, 0},
	{3, g_unk0x008a3188, 0, 0, 0, 0},
	{3, g_unk0x008a31b0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 1},
	{3, g_unk0x008a3818, 0, 0, 0, 0},
	{3, g_unk0x008a3840, 0, 0, 0, 0},
	{3, g_unk0x008a3868, 0, 0, 0, 0},
	{3, g_unk0x008a3890, 0, 0, 0, 0},
	{3, g_unk0x008a38b8, 0, 0, 0, 0},
	{3, g_unk0x008a38e0, 0, 0, 0, 0},
	{3, g_unk0x008a3908, 0, 0, 0, 0},
	{3, g_unk0x008a3930, 0, 0, 0, 0},
	{3, g_unk0x008a3958, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 1},
	{3, g_unk0x008a3fb8, 0, 0, 0, 0},
	{3, g_unk0x008a3fe0, 0, 0, 0, 0},
	{3, g_unk0x008a4008, 0, 0, 0, 0},
	{3, g_unk0x008a4030, 0, 0, 0, 0},
	{3, g_unk0x008a4058, 0, 0, 0, 0},
	{3, g_unk0x008a4080, 0, 0, 0, 0},
	{3, g_unk0x008a40a8, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 1},
	{0, 0, 0, 0, 0, 1},
};

// GLOBAL: ISLAND2 0x008a47c0
int g_unk0x008a47c0 = -1;
// GLOBAL: ISLAND2 0x009d27c0
int g_unk0x009d27c0;
// GLOBAL: ISLAND2 0x009d27c4
char g_unk0x009d27c4[260];

// FUNCTION: ISLAND2 0x0042a3d0
void FUN_0042a3d0(const char* a)
{
	strcpy(g_unk0x009d27c4, a);
	g_unk0x009d27c0 = 1;
	g_unk0x008a47c0 = -1;
}

// FUNCTION: ISLAND2 0x0042a410
void* FUN_0042a410(int a, struct sUnk00425a90* b)
{
	struct sUnk0042a410* p;
	int before;
	int i, j, n;

	if (!g_unk0x009d27c0)
		return (void*) NOT_SET;
	if (g_unk0x008a47c0 == -1) {
		if (FUN_0041cec4(g_unk0x009d27c4, 0))
			return (void*) NOT_SET;
		before = FUN_0042b6c0();
		FUN_0042b4d0(g_unk0x009d27c4, "Text.txl");
		g_unk0x008a47c0 = FUN_0042b6c0() - before;
	}
	p = (struct sUnk0042a410*) FUN_0041c028(sizeof(struct sUnk0042a410), 1, FILE_NAME, 925);
	p->unk0x08 = b;
	p->unk0x00 = 0;
	p->unk0x0c = 0;
	p->unk0x10 = 0;
	p->unk0x04 = &g_unk0x008a40d0[a];
	for (n = a; g_unk0x008a40d0[n].unk0x00 > 0; n++) {
		if (!g_unk0x008a40d0[n].unk0x14) {
			for (i = 0; i < g_unk0x008a40d0[n].unk0x00; i++) {
				if (g_unk0x008a40d0[n].unk0x04[i].unk0x08) {
					for (j = 0; j < g_unk0x008a40d0[n].unk0x04[i].unk0x04; j++)
						g_unk0x008a40d0[n].unk0x04[i].unk0x08[j] -= g_unk0x008a47c0;
					g_unk0x008a40d0[n].unk0x04[i].unk0x00 = FUN_0042b490(g_unk0x008a40d0[n].unk0x04[i].unk0x04, g_unk0x008a40d0[n].unk0x04[i].unk0x08);
				}
				else {
					g_unk0x008a40d0[n].unk0x04[i].unk0x00 = FUN_00425b30(b, i);
				}
			}
			for (i = 0; i < g_unk0x008a40d0[n].unk0x08; i++) {
				if (!g_unk0x008a40d0[n].unk0x10[i].unk0x08) {
					for (j = 0; j < g_unk0x008a40d0[n].unk0x0c; j++)
						g_unk0x008a40d0[n].unk0x10[i].unk0x04[j] -= g_unk0x008a47c0;
					g_unk0x008a40d0[n].unk0x10[i].unk0x08 = 1;
				}
			}
			g_unk0x008a40d0[n].unk0x14 = 1;
		}
		p->unk0x00++;
	}
	return p;
}

// FUNCTION: ISLAND2 0x0042a5c0
void FUN_0042a5c0(void* a, int* b, int* c)
{
	struct sUnk0042a410* p = (struct sUnk0042a410*) a;

	if (g_unk0x009d27c0 && p && p != (struct sUnk0042a410*) NOT_SET) {
		*b = p->unk0x0c;
		*c = p->unk0x10;
	}
}

// FUNCTION: ISLAND2 0x0042a5f0
void FUN_0042a5f0(void* a, int b, int c)
{
	struct sUnk0042a410* p = (struct sUnk0042a410*) a;
	int i, j;

	if (!g_unk0x009d27c0 || !p || p == (struct sUnk0042a410*) NOT_SET)
		return;
	if (b < 0 && b >= p->unk0x00)
		return;
	if (c < 0 && c >= p->unk0x04[b].unk0x0c)
		return;
	p->unk0x0c = b;
	p->unk0x10 = c;
	for (i = 0; i < p->unk0x04[b].unk0x00; i++) {
		FUN_00425b10(p->unk0x08, i, p->unk0x04[b].unk0x04[i].unk0x00);
		for (j = 0; j < p->unk0x04[b].unk0x08; j++)
			FUN_0040e290(p->unk0x04[b].unk0x04[i].unk0x00, p->unk0x04[b].unk0x10[j].unk0x00[i], p->unk0x04[b].unk0x10[j].unk0x04[c]);
	}
}

// FUNCTION: ISLAND2 0x0042a700
void FUN_0042a700(void* a)
{
	struct sUnk0042a410* p = (struct sUnk0042a410*) a;

	if (!g_unk0x009d27c0 || !p || p == (struct sUnk0042a410*) NOT_SET)
		return;
	p->unk0x10++;
	if (p->unk0x10 >= p->unk0x04[p->unk0x0c].unk0x0c) {
		p->unk0x10 = 0;
		p->unk0x0c++;
		if (p->unk0x0c >= p->unk0x00)
			p->unk0x0c = 0;
	}
	FUN_0042a5f0(p, p->unk0x0c, p->unk0x10);
}

// FUNCTION: ISLAND2 0x0042a770
void FUN_0042a770(void* a)
{
	if (a && a != (void*) NOT_SET)
		FUN_0041c050(a);
}

// FUNCTION: ISLAND2 0x0042a790
void FUN_0042a790()
{
	int a = 0;
	int i, j;

	g_unk0x009d27c0 = 0;
	while (g_unk0x008a40d0[a].unk0x00 > 0 || g_unk0x008a40d0[a + 1].unk0x00 > 0) {
		if (g_unk0x008a40d0[a].unk0x14) {
			g_unk0x008a40d0[a].unk0x14 = 0;
			for (i = 0; i < g_unk0x008a40d0[a].unk0x00; i++) {
				if (g_unk0x008a40d0[a].unk0x04[i].unk0x08) {
					for (j = 0; j < g_unk0x008a40d0[a].unk0x04[i].unk0x04; j++)
						g_unk0x008a40d0[a].unk0x04[i].unk0x08[j] += g_unk0x008a47c0;
				}
			}
			for (i = 0; i < g_unk0x008a40d0[a].unk0x08; i++) {
				for (j = 0; j < g_unk0x008a40d0[a].unk0x0c; j++) {
					g_unk0x008a40d0[a].unk0x10[i].unk0x04[j] += g_unk0x008a47c0;
					g_unk0x008a40d0[a].unk0x10[i].unk0x08 = 0;
				}
			}
		}
		a++;
	}
}
