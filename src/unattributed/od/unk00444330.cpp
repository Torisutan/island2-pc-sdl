// A separate file in COMMON\CSM\c_src or common\HUD\c_src.
#include <stdio.h>
#include <string.h>

#include "DrawHUD.h"
#include "Manager.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDPad.h"
#include "SDText.h"
#include "SGPauseM.h"
#include "TDict.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk004296d0.h"
#include "unk00440fe0.h"
#include "unk00444330.h"
#include "PCDBG_File.h"

// Two more commands of the cut-scenes, and a window with a frame made of tiles.

// A tile has 24 pixels each way on a screen of 640 by 480; the middle of the screen is at x = 0.

// GLOBAL: ISLAND2 0x008a81c8
int g_unk0x008a81c8 = -1;
// GLOBAL: ISLAND2 0x008a81cc
int g_unk0x008a81cc = -1;
// GLOBAL: ISLAND2 0x05d3fd74
int g_unk0x05d3fd74;
// GLOBAL: ISLAND2 0x05d3fd78
int g_unk0x05d3fd78;
// GLOBAL: ISLAND2 0x05d3fd7c
struct sUnk00421226* g_unk0x05d3fd7c;
// GLOBAL: ISLAND2 0x05d3fd80
int g_unk0x05d3fd80;

// FUNCTION: ISLAND2 0x00444330
int FUN_00444330(struct sUnk0043e267* a)
{
	if (!a->unk0x18) {
		FUN_00440f5e(g_unk0x0097a368, a->unk0x24Switch.unk0x00);
		FUN_004114b7(a->unk0x24Switch.unk0x00, a->unk0x24Switch.unk0x04);
		a->unk0x18 = 1;
	}
	if (g_unk0x00975e80 & 0x40)
		a->unk0x10 = 0.0f;
	a->unk0x10 -= PER_FRAME(0.03333f);
	if (a->unk0x10 <= 0.0f)
		return 2;
	return 1;
}

// FUNCTION: ISLAND2 0x004443c2
int FUN_004443c2(struct sUnk0043e267* a)
{
	struct Vector3 pos;

	if (!a->unk0x18)
		a->unk0x24Sound.unk0x10 = FUN_00429fb0(a->unk0x24Sound.unk0x04);
	if (!a->unk0x24Sound.unk0x08)
		FUN_004478a9(2, a->unk0x24Sound.unk0x0c, &pos);
	return 2;
}

// FUNCTION: ISLAND2 0x00444410
void FUN_00444410(int a, int b, int c, int d, int e, int f)
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = a;
	fill.unk0x04 = b;
	box.unk0x00 = SCREEN_X(c * TILE + 320);
	box.unk0x04 = SCREEN_Y(e + (d - 1) * TILE);
	box.unk0x08 = SCREEN_X((c + 1) * TILE + 320);
	box.unk0x0c = SCREEN_Y(e + d * TILE);
	FUN_00423e67(&box, f, &fill);
}

// FUNCTION: ISLAND2 0x004444b4
void FUN_004444b4(int a, int b, int c, int d, int e, int f)
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = a;
	fill.unk0x04 = b;
	box.unk0x00 = SCREEN_X(c * TILE + 320);
	box.unk0x04 = SCREEN_Y(e + (d - 1) * TILE);
	box.unk0x08 = SCREEN_X((c + 4) * TILE + 320);
	box.unk0x0c = SCREEN_Y(e + d * TILE);
	FUN_00423e67(&box, f, &fill);
}

// FUNCTION: ISLAND2 0x00444558
void FUN_00444558(int a, int b, int c, int d, int e, int f)
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = a;
	fill.unk0x04 = b;
	box.unk0x00 = SCREEN_X(c * TILE + f + 320);
	box.unk0x04 = SCREEN_Y(e + (d - 1) * TILE);
	box.unk0x08 = SCREEN_X((c + 2) * TILE + f + 320);
	box.unk0x0c = SCREEN_Y(e + (d + 1) * TILE);
	FUN_00423e67(&box, -1, &fill);
}

// FUNCTION: ISLAND2 0x00444607
void FUN_00444607(int a, int b, int c, const char* d, int e, int f, int g)
{
	switch (b) {
	case -1:
		FUN_00424bac(a, 0, c, d, SCREEN_X(e * TILE + 320), SCREEN_Y(g + f * TILE + g_unk0x00899748));
		break;
	case 0:
		FUN_004249e1(a, 0, c, d, SCREEN_X(e * TILE + 320), SCREEN_Y(g + f * TILE + g_unk0x00899748));
		break;
	case 1:
		FUN_00424ab7(a, 0, c, d, SCREEN_X(e * TILE + 320), SCREEN_Y(g + f * TILE + g_unk0x00899748));
		break;
	}
}

// FUNCTION: ISLAND2 0x0044472d
void FUN_0044472d(int a, int b, int c)
{
	g_unk0x008a81c8 = 1;
	g_unk0x05d3fd74 = a;
	g_unk0x05d3fd78 = b;
	g_unk0x008a81cc = c;
}

// FUNCTION: ISLAND2 0x00444756
void FUN_00444756(int a, int b, int c)
{
	int i;
	int pic = 0;
	int part = 0;
	int limit = a / 2;
	int ypos = (480 - b * TILE) / 2 + TILE;
	int color = -1;
	struct sUnk0086ce26* menu = &g_unk0x00974450;
	int y = 0;
	const char* msg;
	int n;

	FUN_00444410(menu->unk0x74, pic + 15, -limit - 2, y, ypos, color);
	for (i = -limit - 1; i < limit + 1; i++)
		FUN_00444410(menu->unk0x74, pic + 3, i, y, ypos, color);
	FUN_00444410(menu->unk0x74, pic + 18, limit + 1, y, ypos, color);
	y = 1;
	if (c == 1) {
		msg = FUN_00414d00("!FECONTRL", menu->unk0x70);
		n = FUN_004249ab(msg, menu->unk0x68) / 48 + 1;
		FUN_00444410(menu->unk0x74, pic + 9, -limit - 2, y, ypos, color);
		FUN_00444410(menu->unk0x74, pic + 9, -limit - 2, y + 1, ypos, color);
		for (i = -limit - 1; i < -n - 1; i++) {
			FUN_00444410(menu->unk0x74, 0, i, y, ypos, color);
			FUN_00444410(menu->unk0x74, 0, i, y + 1, ypos, color);
		}
		for (i = -n - 1; i < n + 1; i += 2)
			FUN_00444558(menu->unk0x74, part + 54, i, y, ypos, 0);
		for (i = n + 1; i < limit + 1; i++) {
			FUN_00444410(menu->unk0x74, 0, i, y, ypos, color);
			FUN_00444410(menu->unk0x74, 0, i, y + 1, ypos, color);
		}
		FUN_00444410(menu->unk0x74, pic + 12, i, y, ypos, color);
		FUN_00444410(menu->unk0x74, pic + 12, i, y + 1, ypos, color);
		FUN_004249e1(menu->unk0x68, 0, 1, msg, 320 * g_unk0x0089974c / 640, SCREEN_Y(ypos + g_unk0x00899744 + TILE));
		y = 3;
	}
	for (; y < b - 1; y++) {
		FUN_00444410(menu->unk0x74, pic + 9, -limit - 2, y, ypos, color);
		for (i = -limit - 1; i < limit + 1; i++)
			FUN_00444410(menu->unk0x74, 0, i, y, ypos, color);
		FUN_00444410(menu->unk0x74, pic + 12, i, y, ypos, color);
	}
	FUN_00444607(menu->unk0x6c, 0, 1, FUN_00414d00("!PRESS", menu->unk0x70), 0, y - 1, ypos);
	FUN_00444410(menu->unk0x74, pic + 21, -limit - 2, y, ypos, color);
	for (i = -limit - 1; i < limit + 1; i++)
		FUN_00444410(menu->unk0x74, pic + 6, i, y, ypos, color);
	FUN_00444410(menu->unk0x74, pic + 24, limit + 1, y, ypos, color);
}

// FUNCTION: ISLAND2 0x00444c21
const char* FUN_00444c21(struct sUnk00421226* a, int b, char** c, unsigned char* d)
{
	// Static, because c gets it if there is no such text.
	static char label[16];
	char part[20];
	char* start;
	char* next;
	int key;
	char* out;

	sprintf(label, "CONTROL%i", b);
	start = FUN_004217a0(a, label);
	next = start;
	if (*d) {
		for (next = start; *next != ' ' && *next != '+'; next++) {
			if (!next) {
				*c = start;
				return 0;
			}
		}
		next++;
	}
	*d = 0;
	for (out = part; *next != ' ' && *next != '+'; next++) {
		if (!*next) {
			*c = start;
			return 0;
		}
		*out = *next;
		out++;
	}
	if (*next == '+')
		*d = 1;
	next++;
	*out = 0;
	if (!strcmp(part, "BUTTON_UP"))
		key = 4;
	else if (!strcmp(part, "BUTTON_DOWN"))
		key = 8;
	else if (!strcmp(part, "BUTTON_LEFT"))
		key = 1;
	else if (!strcmp(part, "BUTTON_RIGHT"))
		key = 2;
	else if (!strcmp(part, "BUTTON_2"))
		key = 0x20;
	else if (!strcmp(part, "BUTTON_1"))
		key = 0x10;
	else if (!strcmp(part, "BUTTON_4"))
		key = 0x80;
	else if (!strcmp(part, "BUTTON_3"))
		key = 0x40;
	else {
		*c = start;
		return 0;
	}
	*c = next;
	// Without the "!" that the German program puts before the name. It also takes the first letter of MOUSE and JOY.
	return IsEnglishEdition() ? FUN_004205c1(key) : FUN_004205c1(key) + 1;
}

// FUNCTION: ISLAND2 0x00444e42
void FUN_00444e42(struct sUnk00421226* a, int b)
{
	g_unk0x008a81c8 = 2;
	g_unk0x05d3fd7c = a;
	g_unk0x05d3fd80 = b;
}

// FUNCTION: ISLAND2 0x00444e62
void FUN_00444e62(struct sUnk00421226* a, int b)
{
	struct sUnk0086ce26* menu = &g_unk0x00974450;
	const char* button;
	int smallfont = menu->unk0x6c;
	int offset = (480 - (b + 7) * TILE) / 2;
	unsigned char plus = 0;
	char* rest;
	int i;

	FUN_00444756(22, b + 7, 1);
	for (i = 0; i < b; i++) {
		plus = 0;
		button = FUN_00444c21(a, i, &rest, &plus);
		if (!button) {
			FUN_00444607(smallfont, 0, 1, rest, 0, i + 4, offset);
			return;
		}
		FUN_004444b4(menu->unk0x74, 60, -8, i + 4, offset, -1);
		if (plus) {
			FUN_004444b4(menu->unk0x74, 60, -12, i + 4, offset, -1);
			FUN_00444607(smallfont, 0, 1, FUN_004217a0(menu->unk0x70, button), -10, i + 4, offset);
			FUN_00444607(smallfont, 0, 1, FUN_004217a0(menu->unk0x70, FUN_00444c21(a, i, &rest, &plus)), -6, i + 4, offset);
		}
		else
			FUN_00444607(smallfont, 0, 1, FUN_004217a0(menu->unk0x70, button), -6, i + 4, offset);
		FUN_00444607(smallfont, -1, 1, rest, -3, i + 4, offset);
	}
}

// FUNCTION: ISLAND2 0x00445034
void FUN_00445034()
{
	if (g_unk0x008a81c8 == 2)
		FUN_00444e62(g_unk0x05d3fd7c, g_unk0x05d3fd80);
	if (g_unk0x008a81c8 == 1)
		FUN_00444756(g_unk0x05d3fd74, g_unk0x05d3fd78, g_unk0x008a81cc);
	g_unk0x008a81c8 = -1;
	g_unk0x05d3fd74 = 0;
	g_unk0x05d3fd78 = 0;
	g_unk0x008a81cc = -1;
	g_unk0x05d3fd7c = 0;
	g_unk0x05d3fd80 = 0;
}
