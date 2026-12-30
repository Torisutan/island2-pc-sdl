// No assert names this file.
#include <stdio.h>
#include "Common/Z21FSH/c_hdrs/FSwitch.h"
#include "Common/Z21FSH/c_hdrs/Fishing.h"
#include "DrawHUD.h"
#include "Common/Z21FSH/c_hdrs/unk0081b690.h"
#include "unk00420990.h"

int g_unk0x05d516dc;
int g_unk0x05d516e0;

// Chooses the pictures of the display. a is the folder they are in, or NULL if they are loaded.
// FUNCTION: ISLAND2 0x0081b690
void FUN_0081b690(const char* a)
{
	int i;

	if (a)
		g_unk0x05d516dc = FUN_00445fab(a);
	g_unk0x05d3fde0.unk0x00 = g_unk0x05d516dc;
	g_unk0x05d3fde0.unk0x04.unk0x00 = 4;
	g_unk0x05d3fde0.unk0x04.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x28.unk0x00 = 5;
	g_unk0x05d3fde0.unk0x28.unk0x04 = -1;
	for (i = 0; i < 12; i++) {
		g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x04 = -1;
		if (i < 4)
			g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x00 = 1;
		else if (i < 8)
			g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x00 = 2;
		else
			g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x00 = 3;
	}
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = g_unk0x05d3fde0.unk0x00;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 60.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
}

// Shows the numbers of the fishing. The score rises bit by bit.
// Unused space: 17 words that are not used, 8 before amount and 9 behind it.
// FUNCTION: ISLAND2 0x0081b794
void FUN_0081b794()
{
	int unused1[9];
	float amount;
	int unused2[8];

	sprintf(g_unk0x05d3fde0.unk0x0c.unk0x04, "x%d", g_unk0x05d51570->unk0xe4);
	sprintf(g_unk0x05d3fde0.unk0x30.unk0x04, "x%d", g_unk0x05d51570->unk0xa4);
	sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%d", g_unk0x05d51570->unk0x9c);
	if (g_unk0x05d51570->unk0x9c < g_unk0x05d51570->unk0xa0) {
		amount = FUN_004209ae(20.0f);
		g_unk0x05d51570->unk0x9c += amount;
		if (g_unk0x05d51570->unk0x9c > g_unk0x05d51570->unk0xa0)
			g_unk0x05d51570->unk0x9c = g_unk0x05d51570->unk0xa0;
	}
	g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = g_unk0x05d516e0 + 8;
	if (g_unk0x05d51570->unk0x84 == 11 || g_unk0x05d51570->unk0x84 == 7)
		g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
	else
		g_unk0x05d3fde0.unk0x3a8.unk0x00 = 0;
	if (g_unk0x05d51570->unk0x84 == 7) {
		g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 6;
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = g_unk0x05d51570->unk0xb0;
	}
	if (g_unk0x05d51570->unk0x84 == 11) {
		g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 7;
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = g_unk0x05d51570->unk0x30;
	}
}
