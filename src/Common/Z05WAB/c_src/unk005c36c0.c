#include <stdio.h>

#include "DrawHUD.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00401a20.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00420990.h"
#include "unk004296d0.h"

#include "Common/Z05WAB/c_hdrs/AGobs.h"
#include "Common/Z05WAB/c_hdrs/botwab.h"
#include "Common/Z05WAB/c_hdrs/pepwab.h"
#include "Common/Z05WAB/c_hdrs/unk005c36c0.h"
#include "Common/Z05WAB/c_hdrs/unk005c3910.h"

// No assert names this file.

int g_unk0x05d4d440;
struct sUnk00421226* g_unk0x05d4d444;
class cUnk860c80* g_unk0x05d4d448;

// Loads the pictures of the display and sets which of them it uses.
// FUNCTION: ISLAND2 0x005c36c0
void FUN_005c36c0()
{
	g_unk0x05d3fde0.unk0x00 = FUN_00445fab("_data\\Overlays\\z05WAB\\");
	g_unk0x05d3fde0.unk0x04.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x04.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x28.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x28.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x4c.unk0x18 = 0;
	g_unk0x05d3fde0.unk0x4c.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x68.unk0xcc = 0;
	g_unk0x05d3fde0.unk0x68.unk0x00 = 0;
}

// FUNCTION: ISLAND2 0x005c372e
void FUN_005c372e()
{
}

// Gives the actors their behaviours, the first time (1) or again (0).
// FUNCTION: ISLAND2 0x005c3733
void FUN_005c3733(int a)
{
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d507(g_unk0x00975e44[0].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_005c687b, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_005c4e15, 0, 0, 2, 1, 1);
}

// FUNCTION: ISLAND2 0x005c37d5
void FUN_005c37d5()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x005c37e6
void FUN_005c37e6()
{
	FUN_004298a0("z05wab");
	FUN_00429d30(4.0f, 100.0f, 100.0f, 10.0f, 0, 0);
	FUN_005c3910();
	FUN_005ca1b9();
	FUN_005c3733(1);
	g_unk0x05d4d448 = FUN_00429eb0("Z05WAB1");
	g_unk0x05d4d440 = g_unk0x05d3fdd8;
	FUN_00420a5b();
	g_unk0x05d4d444 = FUN_00421226("_data/messages/LI/English/wab.str");
	FUN_005c36c0();
	if (!g_unk0x05d4d444)
		printf("Failed to load WAB Game text\n");
	g_unk0x009ccb10 = 4;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, g_unk0x009ccb10);
}

// FUNCTION: ISLAND2 0x005c38a6
void FUN_005c38a6()
{
	FUN_005c6990();
	FUN_005c3733(0);
}

// FUNCTION: ISLAND2 0x005c38c1
void FUN_005c38c1()
{
	FUN_005c372e();
	FUN_005c37d5();
	FUN_00429f20();
	FUN_0086cef0();
	FUN_005c3a71();
	g_unk0x009ccb10 = 0;
	FUN_004216f7(g_unk0x05d4d444);
	g_unk0x05d4d440 = 0;
}
