#include <stdio.h>
#include <string.h>

#include "BrickFX_Manager.h"
#include "compiler.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00401a20.h"
#include "unk00404d20.h"
#include "unk0040f790.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041dcc0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042b6c0.h"
#include "unk00444330.h"
#include "unk00861e40.h"

#include "Common/z36CNT/c_hdrs/GameLoop.h"
#include "Common/z36CNT/c_hdrs/Init.h"
#include "Common/z36CNT/c_hdrs/TBob.h"
#include "Common/z36CNT/c_hdrs/Walk.h"
#include "Common/z36CNT/c_hdrs/unk006cf530.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z36CNT\\c_src\\Walk.c"

struct sUnk00900618 g_unk0x00900618[9] = {
	{0, 0},
	{0, 9},
	{10, 40},
	{40, 51},
	{51, 67},
	{67, 87},
	{87, 98},
	{98, 98},
	{100, 110},
};
int g_unk0x00900660[5] = {1, 0, 2, 3, 4};
// GLOBAL: ISLAND2 0x00900674
float g_unk0x00900674 = 0.1f;
// GLOBAL: ISLAND2 0x00900678
float g_unk0x00900678 = 0.2f;
// GLOBAL: ISLAND2 0x0090067c
float g_unk0x0090067c = 0.2f;
// GLOBAL: ISLAND2 0x00900680
float g_unk0x00900680 = 0.5f;
// GLOBAL: ISLAND2 0x00900684
float g_unk0x00900684 = 1.0f;
struct sUnk0041af55 g_unk0x00900688 = {FUN_006d0a1e, FUN_006d178c, FUN_006d1dfc, FUN_006d17cb, FUN_006d1dbd, FUN_006d1d95};
int g_unk0x05d4e288;
int g_unk0x05d4e28c;
int g_unk0x05d4e290;
float g_unk0x05d4e294;
int g_unk0x05d4e298;
struct sUnk00401b8e* g_unk0x05d4e29c;
struct Vector3 g_unk0x05d4e2a0[5];

// FUNCTION: ISLAND2 0x006cfc00
void FUN_006cfc00()
{
	FUN_006cfc11();
}

// The corners of the arrow that shows where the machine is.
// FUNCTION: ISLAND2 0x006cfc11
void FUN_006cfc11()
{
	g_unk0x05d4e2a0[0].x = g_unk0x00900680 * 8.0f;
	g_unk0x05d4e2a0[0].y = 0.8f;
	g_unk0x05d4e2a0[0].z = 0.0f;
	g_unk0x05d4e2a0[1].x = g_unk0x0090067c * 8.0f;
	g_unk0x05d4e2a0[1].y = 0.8f;
	g_unk0x05d4e2a0[1].z = g_unk0x00900674 * 8.0f;
	g_unk0x05d4e2a0[2].x = g_unk0x0090067c * 8.0f;
	g_unk0x05d4e2a0[2].y = 0.8f;
	g_unk0x05d4e2a0[2].z = -g_unk0x00900674 * 8.0f;
	g_unk0x05d4e2a0[3].x = g_unk0x00900684 * 8.0f;
	g_unk0x05d4e2a0[3].y = 0.8f;
	g_unk0x05d4e2a0[3].z = -g_unk0x00900678 * 8.0f;
	g_unk0x05d4e2a0[4].x = g_unk0x00900684 * 8.0f;
	g_unk0x05d4e2a0[4].y = 0.8f;
	g_unk0x05d4e2a0[4].z = g_unk0x00900678 * 8.0f;
}

// Starts the next part of an animation, and sets the one after it.
// FUNCTION: ISLAND2 0x006cfcf8
void FUN_006cfcf8(struct sUnk006cfcf8* a, struct sUnk00900618* b, int c)
{
	int part = a->unk0x04;

	a->unk0x00 = part;
	a->unk0x04 = part + c;
	a->unk0x0c = b[part].unk0x00;
	a->unk0x10 = b[part].unk0x04;
	a->unk0x08 = a->unk0x0c;
}

// Goes on by one frame. Returns 1 at the end, where the part starts again.
// FUNCTION: ISLAND2 0x006cfd4f
int FUN_006cfd4f(struct sUnk006cfcf8* a)
{
	int ended = 0;

	a->unk0x08 += PER_FRAME(1.0f);
	if (a->unk0x08 >= a->unk0x10) {
		a->unk0x08 = a->unk0x0c;
		ended = 1;
	}
	return ended;
}

// FUNCTION: ISLAND2 0x006cfda6
int FUN_006cfda6()
{
	FUN_0044472d(22, 20, 0);
	FUN_00421cc4(g_unk0x05d4e27c, g_unk0x05d4e270, "LESGCE01", 1, 0, 320, 120, 30);
	if (!g_unk0x05d4e298) {
		FUN_00421c4d(g_unk0x05d4e27c, "LESGCE01", &g_unk0x05d4e288);
		FUN_0041dd01(g_unk0x05d4e288, -1);
		g_unk0x05d4e298 = 1;
	}
	if (g_unk0x00975e80)
		return 1;
	return 0;
}

// Shows the score and the medal.
// Unproven: the size of text. The frame has room for 9 to 12 bytes.
// FUNCTION: ISLAND2 0x006cfe35
int FUN_006cfe35()
{
	char text[10];

	FUN_0044472d(22, 20, 0);
	sprintf(text, "%5d", g_unk0x05d4e21c);
	FUN_00421cc4(0, g_unk0x05d4e270, text, 1, 0, 320, 100, 30);
	if (!g_unk0x05d4e290)
		FUN_0041ddd0(0);
	if (g_unk0x05d4e264) {
		if (g_unk0x05d4e21c >= 6000) {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d4e270, "SGGOLD", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4e27c, g_unk0x05d4e270, "LESGCE02", 1, 0, 320, 200, 30);
			FUN_00421cc4(g_unk0x05d4e27c, g_unk0x05d4e270, "LESGCE03", 1, 0, 320, 380, 30);
			if (!g_unk0x05d4e290) {
				FUN_00421c4d(g_unk0x05d4e27c, "LESGCE02", &g_unk0x05d4e288);
				FUN_00421c4d(g_unk0x05d4e27c, "LESGCE03", &g_unk0x05d4e28c);
				FUN_0041dd01(g_unk0x05d4e288, g_unk0x05d4e28c);
				g_unk0x05d4e290 = 1;
			}
		}
		else if (g_unk0x05d4e21c >= 4000) {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d4e270, "SGSILVER", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4e27c, g_unk0x05d4e270, "LESGCE04", 1, 0, 320, 200, 30);
			if (!g_unk0x05d4e290) {
				FUN_00421c4d(g_unk0x05d4e27c, "LESGCE04", &g_unk0x05d4e288);
				FUN_0041dd01(g_unk0x05d4e288, -1);
				g_unk0x05d4e290 = 1;
			}
		}
		else {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d4e270, "SGBRONZE", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4e27c, g_unk0x05d4e270, "LESGCE05", 1, 0, 320, 200, 30);
			if (!g_unk0x05d4e290) {
				FUN_00421c4d(g_unk0x05d4e27c, "LESGCE05", &g_unk0x05d4e288);
				FUN_0041dd01(g_unk0x05d4e288, -1);
				g_unk0x05d4e290 = 1;
			}
		}
	}
	else {
		FUN_00421cc4(g_unk0x05d4e27c, g_unk0x05d4e270, "LESGCE06", 1, 0, 320, 200, 30);
		FUN_00421cc4(g_unk0x05d4e27c, g_unk0x05d4e270, "LESGCE07", 1, 0, 320, 320, 30);
		if (!g_unk0x05d4e290) {
			FUN_00421c4d(g_unk0x05d4e27c, "LESGCE06", &g_unk0x05d4e288);
			FUN_00421c4d(g_unk0x05d4e27c, "LESGCE07", &g_unk0x05d4e28c);
			FUN_0041dd01(g_unk0x05d4e288, g_unk0x05d4e28c);
			g_unk0x05d4e290 = 1;
		}
	}
	if (g_unk0x00975e80)
		return 6;
	return 5;
}

// The player has to press a button while the machine passes the lights of its colour.
// FUNCTION: ISLAND2 0x006d01b1
void FUN_006d01b1(struct sUnk00401b8e* a, struct sUnk006d0a1e* b, int c)
{
	float angle = b->unk0x110;
	float window;

	if (angle > PI)
		angle -= 2.0f * PI;
	else if (angle < -PI)
		angle += 2.0f * PI;
	window = SCALED(b->unk0xe4, b->unk0xdc);
	if (c & 3)
		FUN_0042a1a0(g_unk0x05d4e1d8);
	if (angle > PI)
		angle -= 2.0f * PI;
	if (b->unk0x134) {
		FUN_0042a1a0(g_unk0x05d4e200);
		if (angle > window)
			b->unk0x134 = 0;
	}
	else if (-window <= angle && angle <= window) {
		int button = 1;

		g_unk0x00975e44[7].unk0x60 &= ~2;
		g_unk0x00975e44[16].unk0x60 &= ~2;
		g_unk0x00975e44[6].unk0x60 |= 2;
		g_unk0x00975e44[5].unk0x60 &= ~2;
		g_unk0x00975e44[4].unk0x60 |= 2;
		b->unk0x130 = 1;
		if ((c & button) && !b->unk0x104) {
			b->unk0x104 = 1;
			b->unk0x128 = 1;
			FUN_0042a1a0(g_unk0x05d4e208);
			b->unk0x114 += b->unk0xe0;
			b->unk0x12c += b->unk0x11c * 5 + 20;
			if (b->unk0x11c < 20)
				b->unk0x11c++;
			if (b->unk0x10c)
				b->unk0xf4 += 1.0f;
		}
	}
	else if (angle > window && PI - window > angle) {
		int button = 2;

		if (b->unk0x130) {
			g_unk0x00975e44[4].unk0x60 &= ~2;
			if (!b->unk0x128) {
				g_unk0x00975e44[17].unk0x60 |= 2;
				b->unk0x120 = 1;
				FUN_0042a1a0(g_unk0x05d4e1fc);
			}
			else
				g_unk0x00975e44[5].unk0x60 |= 2;
			if (b->unk0x128 && b->unk0x124)
				b->unk0x114 += b->unk0xe0;
			b->unk0x124 = b->unk0x128;
			b->unk0x128 = 0;
			b->unk0x130 = 0;
			b->unk0x104 = 0;
		}
		if (c & button)
			b->unk0x108 = 1;
	}
	else if (PI - window <= angle || -(PI - window) >= angle) {
		int button = 2;

		g_unk0x00975e44[4].unk0x60 &= ~2;
		g_unk0x00975e44[17].unk0x60 &= ~2;
		g_unk0x00975e44[5].unk0x60 |= 2;
		g_unk0x00975e44[6].unk0x60 &= ~2;
		g_unk0x00975e44[7].unk0x60 |= 2;
		b->unk0x130 = 1;
		if ((c & button) && !b->unk0x108) {
			b->unk0x108 = 1;
			b->unk0x128 = 1;
			FUN_0042a1a0(g_unk0x05d4e1d0);
			b->unk0x114 += b->unk0xe0;
			b->unk0x12c += b->unk0x11c * 5 + 20;
			if (b->unk0x11c < 20)
				b->unk0x11c++;
			if (b->unk0x10c)
				b->unk0xf4 += 1.0f;
		}
	}
	else if (-window > angle && -(PI - window) < angle) {
		int button = 1;

		if (b->unk0x130) {
			g_unk0x00975e44[7].unk0x60 &= ~2;
			if (!b->unk0x128) {
				g_unk0x00975e44[16].unk0x60 |= 2;
				b->unk0x120 = 1;
				FUN_0042a1a0(g_unk0x05d4e204);
			}
			else
				g_unk0x00975e44[6].unk0x60 |= 2;
			if (b->unk0x128 && b->unk0x124)
				b->unk0x114 += b->unk0xe0;
			b->unk0x124 = b->unk0x128;
			b->unk0x128 = 0;
			b->unk0x130 = 0;
			b->unk0x108 = 0;
		}
		if (c & button)
			b->unk0x104 = 1;
	}
	if (b->unk0x120) {
		b->unk0x11c = 0;
		g_unk0x05d4e26c = b->unk0x11c;
		b->unk0x120 = 0;
	}
	b->unk0xf0 -= PER_FRAME(1.0f);
	if (b->unk0xf0 <= 0.0f) {
		b->unk0xf0 = 0.0f;
		b->unk0xf8 = 4;
		FUN_006d2210(1);
		b->unk0xfc = 2;
		FUN_004232a3(b->unk0xd4->unk0x08, b->unk0xfc, 0.0f);
		b->unk0x11c = 0;
		g_unk0x05d4e26c = b->unk0x11c;
	}
	if (b->unk0x114 > 0.75f) {
		b->unk0x100 = 1;
		if (b->unk0x114 >= 1.0f) {
			b->unk0x114 = 1.0f;
			if (!b->unk0x10c) {
				b->unk0xfc = 3;
				FUN_004232a3(b->unk0xd4->unk0x08, b->unk0xfc, 0.0f);
				b->unk0x10c = 1;
				b->unk0x12c += 490;
				if (!g_unk0x05d4e1c8) {
					FUN_00421c4d(g_unk0x05d4e27c, "LESGCE08", &g_unk0x05d4e288);
					FUN_0041dd01(g_unk0x05d4e288, -1);
					g_unk0x05d4e1c8 = 1;
				}
			}
		}
	}
}

// Runs the game: Pepper sits down, the machine turns while the time lasts, slows down, and the score is counted.
// FUNCTION: ISLAND2 0x006d0a1e
int FUN_006d0a1e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006d0a1e* info = (struct sUnk006d0a1e*) b;
	float speed;
	char ended;

	FUN_0042a1a0(g_unk0x05d4e1dc);
	switch (info->unk0xf8) {
	case 0:
		g_unk0x05d4e26c = 0;
		g_unk0x05d4e21c = 0;
		g_unk0x05d4e264 = 0;
		info->unk0xf8 = 1;
		break;
	case 1:
		if (g_unk0x00975e80 & 0x40) {
			info->unk0xf8 = 7;
			info->unk0xfc = 15;
			FUN_004232a3(info->unk0xd4->unk0x08, info->unk0xfc, 0.0f);
			FUN_006d2210(1);
		}
		break;
	case 2:
		if (g_unk0x00975e80 & 0x40) {
			info->unk0xf8 = 7;
			info->unk0xfc = 14;
			FUN_004232a3(info->unk0xd4->unk0x08, info->unk0xfc, 0.0f);
			FUN_0042a1a0(g_unk0x05d4e20c);
		}
		break;
	case 3:
		FUN_006d01b1(a, info, g_unk0x00975e80);
		info->unk0x110 += PER_FRAME(SCALED(info->unk0x114, info->unk0xdc - info->unk0xd8) + info->unk0xd8);
		if (info->unk0x110 >= 2.0f * PI)
			info->unk0x110 -= 2.0f * PI;
		g_unk0x05d4e294 = info->unk0x114;
		FUN_006cf6b2();
		FUN_0042a1a0(g_unk0x05d4e1f8);
		if (info->unk0x110 >= 0.5f && !info->unk0x14c) {
			FUN_0042a1a0(g_unk0x05d4e1f4);
			info->unk0x14c = 1;
		}
		else if (info->unk0x110 < 0.5f)
			info->unk0x14c = 0;
		break;
	case 4:
		FUN_006cf6b2();
		FUN_0042a1a0(g_unk0x05d4e1f8);
		FUN_0042a1a0(g_unk0x05d4e1f4);
		if (info->unk0x12c >= 2000)
			g_unk0x05d4e264 = 1;
		info->unk0x114 -= PER_FRAME(0.01f);
		g_unk0x00975e44[5].unk0x60 |= 2;
		g_unk0x00975e44[6].unk0x60 |= 2;
		g_unk0x00975e44[4].unk0x60 &= ~2;
		g_unk0x00975e44[7].unk0x60 &= ~2;
		g_unk0x00975e44[17].unk0x60 &= ~2;
		g_unk0x00975e44[16].unk0x60 &= ~2;
		speed = SCALED(info->unk0x114, info->unk0xdc - info->unk0xd8) + info->unk0xd8;
		info->unk0x110 += PER_FRAME(speed);
		if (info->unk0x110 > 2.0f * PI)
			info->unk0x110 -= 2.0f * PI;
		if (info->unk0x114 <= 0.0f) {
			info->unk0x114 = 0.0f;
			if (info->unk0x110 < speed) {
				info->unk0x110 = 0.0f;
				FUN_0042a1a0(g_unk0x05d4e1e4);
				if (info->unk0x100) {
					info->unk0xfc = 8;
					FUN_004232a3(info->unk0xd4->unk0x08, info->unk0xfc, 0.0f);
					info->unk0xf8 = 7;
					FUN_0042a1a0(g_unk0x05d4e1cc);
				}
				else
					info->unk0xf8 = 5;
			}
		}
		break;
	case 5:
		FUN_0042a1b0(g_unk0x05d4e1f8);
		FUN_0042a1b0(g_unk0x05d4e1f4);
		g_unk0x05d4e21c = info->unk0x12c;
		info->unk0xf8 = 6;
		if (FUN_00411495(155) < g_unk0x05d4e21c) {
			FUN_004114b7(155, g_unk0x05d4e21c);
			if (g_unk0x05d4e264) {
				if (g_unk0x05d4e21c >= 6000)
					FUN_004114b7(134, 3);
				else if (g_unk0x05d4e21c >= 4000)
					FUN_004114b7(134, 2);
				else
					FUN_004114b7(134, 1);
			}
			else
				FUN_004114b7(134, 0);
		}
		FALLTHROUGH;
	case 6:
		if (FUN_00411495(155) >= 2000)
			g_unk0x05d4e268 = 1;
		else
			g_unk0x05d4e268 = 2;
		break;
	}
	if (info->unk0xfc == 12) {
		int frame = (int) FUN_0042333f(info->unk0xd4->unk0x08);

		if (frame >= 27 && frame < 29)
			FUN_0042a1a0(g_unk0x05d4e214);
		if (info->unk0x198 == 1) {
			info->unk0x150 = 0.0f;
			info->unk0x154 = 0.1f;
			info->unk0x198 = 2;
			info->unk0x138.unk0x04 = 8;
			FUN_006cfcf8(&info->unk0x138, g_unk0x00900618, 8);
		}
		else {
			if (frame > 25 && frame < 35) {
				info->unk0x150 += info->unk0x154;
				FUN_004221e4(&info->unk0x158, PER_FRAME(info->unk0x150), 0.0f, 0.0f, 0.003f, 0.728f, 0.037f);
			}
			if (frame >= 35) {
				info->unk0x138.unk0x04 = 0;
				FUN_006cfcf8(&info->unk0x138, g_unk0x00900618, 0);
			}
		}
	}
	FUN_004221e4(&a->unk0x0c, 0.0f, -info->unk0x110, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	if (FUN_006cfd4f(&info->unk0x138)) {
		switch (info->unk0x138.unk0x00) {
		case 1:
		case 3:
		case 5:
			FUN_006cfcf8(&info->unk0x138, g_unk0x00900618, 1);
			break;
		case 0:
		case 2:
		case 4:
		case 6:
			if (info->unk0x114 < 0.125f)
				info->unk0x138.unk0x04 = 0;
			else if (info->unk0x114 < 0.5f)
				info->unk0x138.unk0x04 = 1;
			else if (info->unk0x114 < 0.75f)
				info->unk0x138.unk0x04 = 3;
			else
				info->unk0x138.unk0x04 = 5;
			if (info->unk0x138.unk0x04 + 1 != info->unk0x138.unk0x00)
				FUN_006cfcf8(&info->unk0x138, g_unk0x00900618, 1);
			break;
		}
	}
	if (info->unk0x110 > 0.0f && info->unk0x110 < PI / 2.0f) {
		g_unk0x00975e44[11].unk0x60 &= ~2;
		g_unk0x00975e44[15].unk0x60 |= 2;
		g_unk0x00975e44[12].unk0x60 &= ~2;
		g_unk0x00975e44[8].unk0x60 |= 2;
	}
	else if (info->unk0x110 > PI / 2.0f && info->unk0x110 < PI) {
		g_unk0x00975e44[8].unk0x60 &= ~2;
		g_unk0x00975e44[12].unk0x60 |= 2;
		g_unk0x00975e44[13].unk0x60 &= ~2;
		g_unk0x00975e44[9].unk0x60 |= 2;
	}
	else if (info->unk0x110 > PI && info->unk0x110 < 3.0f * PI / 2.0f) {
		g_unk0x00975e44[9].unk0x60 &= ~2;
		g_unk0x00975e44[13].unk0x60 |= 2;
		g_unk0x00975e44[14].unk0x60 &= ~2;
		g_unk0x00975e44[10].unk0x60 |= 2;
	}
	else if (info->unk0x110 > 3.0f * PI / 2.0f && info->unk0x110 < 2.0f * PI) {
		g_unk0x00975e44[10].unk0x60 &= ~2;
		g_unk0x00975e44[14].unk0x60 |= 2;
		g_unk0x00975e44[15].unk0x60 &= ~2;
		g_unk0x00975e44[11].unk0x60 |= 2;
	}
	g_unk0x05d4e218 = (int) info->unk0x138.unk0x08;
	g_unk0x05d4e260 = info->unk0xf0;
	g_unk0x05d4e274 = info->unk0xf4;
	if (g_unk0x05d4e21c < info->unk0x12c) {
		g_unk0x05d4e21c += 17;
		if (g_unk0x05d4e21c > info->unk0x12c)
			g_unk0x05d4e21c = info->unk0x12c;
	}
	g_unk0x05d4e26c = info->unk0x11c;
	g_unk0x05d4e284 = info->unk0x114;
	FUN_006d1787(a, info, info->unk0x114 * (PI / 2.0f));
	if (info->unk0xfc == 2)
		FUN_0042324d(info->unk0xd4->unk0x08, FUN_00423353(info->unk0xd4->unk0x08) * info->unk0x114);
	else {
		ended = FUN_0042336a(info->unk0xd4->unk0x08, 1.0f);
		if (!ended && info->unk0xfc == 15) {
			int frame = (int) FUN_0042333f(info->unk0xd4->unk0x08);

			if (frame >= 20 && frame < 22) {
				FUN_0042a1a0(g_unk0x05d4e1d4);
				FUN_00421c4d(g_unk0x05d4e27c, "LESGCE09", &g_unk0x05d4e288);
				FUN_0041dd01(g_unk0x05d4e288, -1);
			}
		}
		if (ended) {
			switch (info->unk0xfc) {
			case 15:
				info->unk0xfc = 12;
				break;
			case 12:
				info->unk0xfc = 1;
				info->unk0xf8 = 2;
				break;
			case 14:
				info->unk0xfc = 2;
				info->unk0x114 = 0.0f;
				info->unk0x120 = 0;
				info->unk0x128 = 0;
				info->unk0x124 = 0;
				info->unk0x130 = 0;
				info->unk0xf0 = info->unk0xe8;
				info->unk0xf8 = 3;
				FUN_006d2210(4);
				break;
			case 8:
				info->unk0xfc = 1;
				info->unk0xf8 = 5;
				break;
			}
			FUN_004232a3(info->unk0xd4->unk0x08, info->unk0xfc, 0.0f);
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006d1787
void FUN_006d1787(struct sUnk00401b8e* a, struct sUnk006d0a1e* b, float c)
{
}

// FUNCTION: ISLAND2 0x006d178c
int FUN_006d178c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d0a1e* info = (struct sUnk006d0a1e*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006d17a6
void FUN_006d17a6()
{
	FUN_006d17b7();
}

// FUNCTION: ISLAND2 0x006d17b7
void FUN_006d17b7()
{
	g_unk0x05d4e29c = &g_unk0x00975e44[18];
}

// Draws the machine several times behind itself, fainter each time, and two arrows.
// Unused space: 8 bytes, here timer and radius.
// FUNCTION: ISLAND2 0x006d17cb
int FUN_006d17cb(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006d0a1e* centInfo = (struct sUnk006d0a1e*) b;
	unsigned int iAlpha;
	struct Matrix4* pos;
	int numTrails;
	float timer;
	float blend;
	int n;
	struct Matrix4 blurMat;
	struct Matrix4 localMatrix;
	float step;
	float alphaStep;
	float tilt;
	float radius;
	struct Vector3 points[5];
	float span;
	float y;
	struct Matrix4 local;
	int i;
	float angle;
	struct Matrix4 view;

	numTrails = (int) (5.0f * centInfo->unk0x114) + 1;
	span = 0.2f * centInfo->unk0x114 * numTrails;
	tilt = centInfo->unk0x114 * (PI / 2.0f);
	if (g_unk0x00979ca0)
		numTrails = 1;
	alphaStep = 60.0f / numTrails;
	blurMat = g_unk0x00975e44[18].unk0x0c;
	FUN_00422929(&blurMat, span);
	step = span / numTrails;
	for (n = numTrails - 1; n >= 0; n--) {
		FUN_00422929(&blurMat, -step);
		pos = &centInfo->unk0x54;
		FUN_004221e4(&localMatrix, 0.0f, 0.0f, -tilt, pos->x, pos->y, pos->z);
		FUN_004225e5(&g_unk0x00975e44[2].unk0x0c, &blurMat, &localMatrix);
		pos = &centInfo->unk0x14;
		FUN_004221e4(&localMatrix, 0.0f, 0.0f, tilt, pos->x, pos->y, pos->z);
		FUN_004225e5(&g_unk0x00975e44[1].unk0x0c, &blurMat, &localMatrix);
		FUN_004225e5(&g_unk0x00975e44[19].unk0x0c, &g_unk0x00975e44[1].unk0x0c, &centInfo->unk0x94);
		if (n == 0) {
			iAlpha = 255;
			blend = 255.0f;
		}
		else {
			iAlpha = 70 - (int) (n * alphaStep);
			blend = iAlpha;
		}
		FUN_00425b80(g_unk0x00975e44[18].unk0x04, 3, &blend, 0);
		FUN_00425b80(g_unk0x00975e44[1].unk0x04, 3, &blend, 0);
		FUN_00425b80(g_unk0x00975e44[2].unk0x04, 3, &blend, 0);
		FUN_00425b80(g_unk0x00975e44[19].unk0x04, 3, &blend, 0);
		if (n == 0) {
			FUN_00426140(FUN_00426100(g_unk0x00975e44[18].unk0x04, 0), &blurMat, FUN_00426120(g_unk0x00975e44[18].unk0x04, 0), 1);
			FUN_00426140(FUN_00426100(g_unk0x00975e44[1].unk0x04, 0), &g_unk0x00975e44[1].unk0x0c, FUN_00426120(g_unk0x00975e44[1].unk0x04, 0), 1);
			FUN_00426140(FUN_00426100(g_unk0x00975e44[2].unk0x04, 0), &g_unk0x00975e44[2].unk0x0c, FUN_00426120(g_unk0x00975e44[2].unk0x04, 0), 1);
		}
		else {
			FUN_00426140(FUN_00426100(g_unk0x00975e44[18].unk0x04, 0), &blurMat, FUN_00426120(g_unk0x00975e44[18].unk0x04, 0), 7);
			FUN_00426140(FUN_00426100(g_unk0x00975e44[1].unk0x04, 0), &g_unk0x00975e44[1].unk0x0c, FUN_00426120(g_unk0x00975e44[1].unk0x04, 0), 7);
			FUN_00426140(FUN_00426100(g_unk0x00975e44[2].unk0x04, 0), &g_unk0x00975e44[2].unk0x0c, FUN_00426120(g_unk0x00975e44[2].unk0x04, 0), 7);
		}
	}
	angle = centInfo->unk0x110;
	local = blurMat;
	FUN_00410ff0(&view);
	for (i = 0; i < 2; i++) {
		int j;

		for (j = 0; j < 5; j++)
			FUN_00422772(&points[j], &local, &g_unk0x05d4e2a0[g_unk0x00900660[j]]);
		FUN_00861e40(g_unk0x05ca7964, 2, points, 0);
		FUN_00407ba0(3);
		FUN_00426140(g_unk0x05ca7964, &g_unk0x05ca7820, (void*) (intptr_t) g_unk0x05ca77f8[4], 0);
		FUN_00422929(&local, PI);
	}
	FUN_00410e00(&view);
	return 1;
}

// FUNCTION: ISLAND2 0x006d1d95
int FUN_006d1d95(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006d0a1e* info = (struct sUnk006d0a1e*) a;

	*b = &info->unk0xf0;
	return SAVED_TO(0x19c, 0xf0);
}

// FUNCTION: ISLAND2 0x006d1dbd
int FUN_006d1dbd(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006d0a1e* info = (struct sUnk006d0a1e*) a;

	memcpy(&info->unk0xf0, b, SAVED_TO(0x19c, 0xf0));
	return 1;
}

// FUNCTION: ISLAND2 0x006d1dfc
int FUN_006d1dfc(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d0a1e* info = (struct sUnk006d0a1e*) b;

	FUN_0042a1b0(g_unk0x05d4e1f8);
	FUN_0042a1b0(g_unk0x05d4e1f4);
	FUN_0042a1b0(g_unk0x05d4e1dc);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x006d1e58
struct sUnk0041abfe* FUN_006d1e58(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* data = b;
	struct sUnk006d0a1e* info;
	struct Vector3 offset;

	if (!c) {
		info = (struct sUnk006d0a1e*) FUN_0041c028(sizeof(struct sUnk006d0a1e), 1, FILE_NAME, 1362);
		info->unk0x00.unk0x04 = &g_unk0x00900688;
		offset.x = g_unk0x00975e44[2].unk0x0c.x - g_unk0x00975e44[18].unk0x0c.x;
		offset.y = g_unk0x00975e44[2].unk0x0c.y - g_unk0x00975e44[18].unk0x0c.y;
		offset.z = g_unk0x00975e44[2].unk0x0c.z - g_unk0x00975e44[18].unk0x0c.z;
		FUN_004224bb(&info->unk0x54, offset.x, offset.y, offset.z);
		offset.x = g_unk0x00975e44[1].unk0x0c.x - g_unk0x00975e44[18].unk0x0c.x;
		offset.y = g_unk0x00975e44[1].unk0x0c.y - g_unk0x00975e44[18].unk0x0c.y;
		offset.z = g_unk0x00975e44[1].unk0x0c.z - g_unk0x00975e44[18].unk0x0c.z;
		FUN_004224bb(&info->unk0x14, offset.x, offset.y, offset.z);
		FUN_004224bb(&info->unk0x94, 0.0f, -3.2f, 1.6f);
		info->unk0xd8 = DEGREES(3.0f);
		info->unk0xdc = DEGREES(15.0f);
		info->unk0xe0 = 0.01f;
		info->unk0xe4 = 2.75f;
		info->unk0xec = 90.0f;
		info->unk0xe8 = 1800.0f;
		info->unk0x14c = 0;
		info->unk0xd4 = &g_unk0x00975e44[19];
	}
	else {
		FUN_0042a1b0(g_unk0x05d4e1f8);
		FUN_0042a1b0(g_unk0x05d4e1f4);
		FUN_0042a1b0(g_unk0x05d4e1dc);
		info = (struct sUnk006d0a1e*) c;
	}
	g_unk0x05d4e290 = 0;
	g_unk0x05d4e298 = 0;
	info->unk0x00.unk0x00 = d;
	info->unk0x00.unk0x0c = e;
	info->unk0x00.unk0x0e = f;
	info->unk0x110 = 0.0f;
	info->unk0x114 = 0.0f;
	info->unk0xf8 = 0;
	info->unk0xfc = 1;
	info->unk0x100 = 0;
	FUN_004232a3(info->unk0xd4->unk0x08, info->unk0xfc, 0.0f);
	info->unk0x104 = 0;
	info->unk0x108 = 0;
	info->unk0x10c = 0;
	info->unk0xf0 = info->unk0xe8;
	info->unk0xf4 = 0.0f;
	info->unk0x138.unk0x00 = 0;
	info->unk0x12c = 0;
	info->unk0x120 = 0;
	info->unk0x11c = 0;
	info->unk0x134 = 1;
	info->unk0x138.unk0x04 = 7;
	FUN_006cfcf8(&info->unk0x138, g_unk0x00900618, 7);
	g_unk0x05d4e268 = 0;
	info->unk0x198 = 1;
	FUN_00422878(&info->unk0x158);
	info->unk0x158.x = 0.003f;
	info->unk0x158.y = 0.728f;
	info->unk0x158.z = 0.037f;
	FUN_004258b0(info->unk0xd4->unk0x04, 5, &info->unk0x158);
	FUN_006d1787(a, info, 0.0f);
	return &info->unk0x00;
}
