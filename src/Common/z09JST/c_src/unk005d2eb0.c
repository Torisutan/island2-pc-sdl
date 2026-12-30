#include <stdio.h>

#include "Common/z09JST/c_hdrs/JSTGame.h"
#include "Common/z09JST/c_hdrs/mfigman.h"
#include "Common/z09JST/c_hdrs/unk005ccae0.h"
#include "Common/z09JST/c_hdrs/unk005d2eb0.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "SDText.h"
#include "unk00404d20.h"
#include "unk00411490.h"
#include "unk0041dcc0.h"
#include "unk00421f40.h"
#include "unk00444330.h"

struct sUnk008deec0 g_unk0x008deec0[8] = {
	{{120.0f, 13.5f, -97.0f}, DEGREES(45)},
	{{120.0f, 13.5f, -97.0f}, DEGREES(45)},
	{{112.0f, 13.5f, -72.0f}, DEGREES(225)},
	{{128.0f, 13.5f, -72.0f}, DEGREES(90)},
	{{118.0f, 13.5f, -95.0f}, 0.0f},
	{{122.0f, 13.5f, -97.0f}, DEGREES(20)},
	{{120.0f, 13.5f, -72.0f}, DEGREES(225)},
	{{120.0f, 13.5f, -72.0f}, DEGREES(225)},
};
struct sUnk008deec0 g_unk0x05d4d928[8];

// FUNCTION: ISLAND2 0x005d2eb0
void FUN_005d2eb0(const char* a)
{
	int i;

	g_unk0x05d3fde0.unk0x00 = FUN_00445fab(a);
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
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 8;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 60.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x04.unk0x00 = 10;
	g_unk0x05d3fde0.unk0x04.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x28.unk0x00 = 9;
	g_unk0x05d3fde0.unk0x28.unk0x04 = -1;
	sprintf(g_unk0x05d3fde0.unk0x0c.unk0x04, "%d", g_unk0x05d4d840->unk0x5c);
	sprintf(g_unk0x05d3fde0.unk0x30.unk0x04, "%d", g_unk0x05d4d840->unk0x58);
}

// FUNCTION: ISLAND2 0x005d2feb
void FUN_005d2feb()
{
}

// FUNCTION: ISLAND2 0x005d2ff0
void FUN_005d2ff0()
{
	char buffer[48];

	switch (g_unk0x05d4d840->unk0x118) {
	case 11:
		FUN_0044472d(22, 20, 0);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST1", 1, 0, 320, 100, 60);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST4", 1, 0, 320, 150, 30);
		sprintf(buffer, "%d", g_unk0x05d4d840->unk0xf8);
		FUN_00421cc4(0, g_unk0x05d4d630, buffer, 1, 0, 320, 200, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST5", 1, 0, 320, 250, 30);
		sprintf(buffer, "%d", g_unk0x05d4d840->unk0xfc);
		FUN_00421cc4(0, g_unk0x05d4d630, buffer, 1, 0, 320, 300, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST6", 1, 0, 320, 350, 30);
		sprintf(buffer, "%d", g_unk0x05d4d840->unk0x10c);
		FUN_00421cc4(0, g_unk0x05d4d630, buffer, 1, 0, 320, 400, 30);
		break;
	case 12:
		FUN_0044472d(22, 20, 0);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST10", 1, 0, 320, 100, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST11", 1, 0, 320, 160, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST12", 1, 0, 320, 220, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST13", 1, 0, 320, 280, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST9", 1, 0, 320, 320, 30);
		break;
	case 13:
	case 14:
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST7", 1, 0, 320, 200, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST8", 1, 0, 320, 260, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST9", 1, 0, 320, 340, 30);
		FUN_0044472d(22, 20, 0);
		break;
	case 4:
		FUN_0044472d(22, 20, 0);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST14", 1, 0, 320, 100, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST15", 1, 0, 320, 220, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "JST9", 1, 0, 320, 340, 30);
		break;
	}
}

// FUNCTION: ISLAND2 0x005d33e7
void FUN_005d33e7()
{
	int i;
	int loop;
	char data[60];

	loop = g_unk0x05d4d840->unk0x110;
	i = g_unk0x05d4d840->unk0x108;
	FUN_0044472d(22, 20, 0);
	sprintf(data, "%5d", i);
	FUN_00421cc4(0, g_unk0x05d4d630, data, 1, 0, 320, 60, 30);
	switch (loop) {
	case 0:
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "CASGJO05", 1, 0, 320, 160, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "CASGJO06", 1, 0, 320, 280, 30);
		break;
	case 1:
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d4d630, "SGBRONZE", 1, 0, 320, 100, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "CASGJO04", 1, 0, 320, 160, 30);
		break;
	case 2:
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d4d630, "SGSILVER", 1, 0, 320, 100, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "CASGJO03", 1, 0, 320, 160, 30);
		break;
	case 3:
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d4d630, "SGGOLD", 1, 0, 320, 100, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "CASGJO01", 1, 0, 320, 160, 30);
		FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "CASGJO02", 1, 0, 320, 340, 35);
		break;
	}
}

// FUNCTION: ISLAND2 0x005d3618
void FUN_005d3618()
{
	int n;
	int status;
	int j;
	int i;
	int loop;
	int value;

	FUN_0041ddd0(0);
	if (g_unk0x05d4d840->unk0x58 == 3) {
		switch (g_unk0x05d4d840->unk0x5c) {
		case 0:
			n = 3;
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO01", &i);
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO02", &j);
			FUN_0041dd01(i, j);
			break;
		case 1:
			n = 2;
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO03", &i);
			FUN_0041dd01(i, -1);
			break;
		case 2:
			n = 1;
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO04", &i);
			FUN_0041dd01(i, -1);
			break;
		default:
			n = 0;
			break;
		}
	}
	else {
		n = 0;
		FUN_00421c4d(g_unk0x05d4d62c, "CASGJO05", &i);
		FUN_00421c4d(g_unk0x05d4d62c, "CASGJO06", &j);
		FUN_0041dd01(i, j);
	}
	g_unk0x05d4d840->unk0x110 = n;
	loop = g_unk0x05d4d840->unk0x108;
	status = FUN_00411495(203);
	value = FUN_00411495(24);
	if (value < loop)
		FUN_004114b7(24, loop);
	if (status < n)
		FUN_004114b7(203, n);
}

// FUNCTION: ISLAND2 0x005d37e0
void FUN_005d37e0()
{
	struct sUnk00425a90* actor;
	float angle;

	g_unk0x05d4d840->unk0x4c = 0;
	g_unk0x05d4d840->unk0x3c = 0;
	g_unk0x05d4d840->unk0x40 = 0.0f;
	g_unk0x05d4d840->unk0x60.x = 40.0f;
	g_unk0x05d4d840->unk0x60.y = 13.0f;
	g_unk0x05d4d840->unk0x60.z = -85.0f;
	g_unk0x05d4d840->unk0x6c.x = 0.0f;
	g_unk0x05d4d840->unk0x6c.y = 1.57f;
	g_unk0x05d4d840->unk0x6c.z = 0.0f;
	g_unk0x05d4d840->unk0x78.x = 204.0f;
	g_unk0x05d4d840->unk0x78.y = 13.0f;
	g_unk0x05d4d840->unk0x78.z = -79.0f;
	g_unk0x05d4d840->unk0x84.x = 0.0f;
	g_unk0x05d4d840->unk0x84.y = -1.57f;
	g_unk0x05d4d840->unk0x84.z = 0.0f;
	actor = FUN_00425a90(g_unk0x00975e78[2].unk0x08, 4);
	FUN_004258d0(g_unk0x00975e44[11].unk0x04, actor, 14, 7);
	actor = FUN_00425a90(g_unk0x00975e78[2].unk0x08, 6);
	FUN_004258d0(g_unk0x00975e44[11].unk0x04, actor, 16, 9);
	FUN_005f2be6(g_unk0x05d4da1c, 0);
	FUN_005f2be6(g_unk0x05d4da20, 0);
	FUN_005f2cf8(&angle, g_unk0x05d4da1c, 0.0f, 1);
	FUN_005f2cf8(&angle, g_unk0x05d4da20, 0.0f, 1);
	FUN_005f1d59();
	g_unk0x05d4d840->unk0x51 = 1;
	g_unk0x05d4d840->unk0xc0 = 0.5f;
	g_unk0x05d4d840->unk0xc4 = 0.5f;
	g_unk0x05d4d840->unk0xc8 = 0.0f;
	g_unk0x05d4d840->unk0xd0 = 0;
	g_unk0x05d4d840->unk0xd4 = 1.0f;
	g_unk0x05d4d840->unk0xd8 = 0.2f;
	g_unk0x05d4d840->unk0xe4 = 0;
	g_unk0x05d4d840->unk0xe8 = 0;
	g_unk0x05d4d840->unk0xec = 0.0f;
	g_unk0x05d4d840->unk0xf0 = 0.0f;
	g_unk0x05d4d840->unk0x100 = 0;
	g_unk0x05d4d638 = 0;
	g_unk0x05d4d840->unk0x54 = 0;
	g_unk0x05d4d840->unk0x50 = 0;
}

// FUNCTION: ISLAND2 0x005d3a5d
void FUN_005d3a5d()
{
	struct sUnk008deec0* from;
	struct sUnk008deec0* to;
	int nLoop;

	from = g_unk0x008deec0;
	to = g_unk0x05d4d928;
	for (nLoop = 0; nLoop < 8; nLoop++) {
		*to = *from;
		from++;
		to++;
	}
}
