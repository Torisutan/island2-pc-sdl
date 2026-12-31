// No assert names this file.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "compiler.h"
#include "SD2d.h"
#include "SDText.h"
#include "SGPauseM.h"
#include "ms/Main/c_hdrs/unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00424c90.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "unk004296d0.h"
#include "vector.h"
#include "PCDBG_File.h"

// The menus. Their tiles are counted from the middle of the screen, x = 0.
#define TILE_X(x) SCREEN_X((x) * TILE + 320)

// The page the menu shows, and the line with a number: from 10 on, tens stand for the visible saved games.
#define PAGE(menu) (menu)->unk0x64[(menu)->unk0x00]
// The width of a text on a screen of 640.
#define TEXT_WIDTH(text, font) (FUN_004249ab(FUN_00414d00(text, a->unk0x70), font) * 640 / g_unk0x0089974c)
#define SAVED_LINE(line) g_unk0x009cc168[(line) / 10 - 1]

int g_unk0x00899744 = 14;
int g_unk0x00899748 = -4;
int g_unk0x0089974c = 640;
int g_unk0x00899750 = 480;
// Which line of a page stands in each row: a normal page, the list of saved games, and a page with a long text.
// -1 is an empty row, -2 the one below the title, -3 the upper arrow of the list and -7 the text.
// GLOBAL: ISLAND2 0x00899754
int g_unk0x00899754[20] = {-5, 0, -2, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, -1, 6, -1, 7, -1, 8, -1};
// GLOBAL: ISLAND2 0x008997a4
int g_unk0x008997a4[20] = {-5, 0, -2, -1, -3, 10, 20, 30, 40, 50, 60, 70, 80, -1, 2, -1, 3, -1, 4, -1};
// GLOBAL: ISLAND2 0x008997f4
int g_unk0x008997f4[20] = {-5, 0, -2, -1, -7, -7, -7, -7, -7, -7, -7, -7, -7, -7, -7, -1, 2, -1, 3, -1};
// GLOBAL: ISLAND2 0x00899844
int g_unk0x00899844[3] = {0, 2, 1};
// The mouse pointer.
// GLOBAL: ISLAND2 0x00899850
int g_unk0x00899850 = 200;
// GLOBAL: ISLAND2 0x00899854
int g_unk0x00899854 = 100;
// Where it was before.
// GLOBAL: ISLAND2 0x00899858
int g_unk0x00899858 = 200;
// GLOBAL: ISLAND2 0x0089985c
int g_unk0x0089985c = 100;

int g_unk0x00975e80 = 0;
int g_unk0x00975e84 = 0;
struct sUnk0041f9c9 g_unk0x00975e88 = {0};

// The visible part of the list of saved games.
// GLOBAL: ISLAND2 0x009cc168
struct sUnk00971600 g_unk0x009cc168[8];
// GLOBAL: ISLAND2 0x009cc3c8
char g_unk0x009cc3c8[256];
// GLOBAL: ISLAND2 0x009cc4c8
int g_unk0x009cc4c8[8];
struct sUnk00421226* g_unk0x009cc4e8;
struct sUnk00421226* g_unk0x009cc4ec;
// GLOBAL: ISLAND2 0x009cc4f0
int g_unk0x009cc4f0;
// GLOBAL: ISLAND2 0x009cc4f4
int g_unk0x009cc4f4;
// GLOBAL: ISLAND2 0x009cc4f8
int g_unk0x009cc4f8;

// The German program has other names for the texts of a switch.
#define ON_TEXT (IsEnglishEdition() ? "!ON" : "!FEON")
#define OFF_TEXT (IsEnglishEdition() ? "!OFF" : "!FEOFF")

// The text a name stands for: "!NAME", or "@prefix!NAME" for a text with something before it. Other texts stay as they are.
// FUNCTION: ISLAND2 0x00414d00
const char* FUN_00414d00(const char* a, struct sUnk00421226* b)
{
	char* text;
	int i;

	if (a[0] == '@') {
		for (i = 1; a[i] != '!'; i++) {
		}
		text = FUN_00421888(b, &a[i + 1]);
		if (!stricmp(text, &a[i + 1]))
			text = FUN_00421888(g_unk0x009cc4e8, &a[i + 1]);
		if (!stricmp(text, &a[i + 1]))
			text = FUN_00421888(g_unk0x009cc4ec, &a[i + 1]);
		sprintf(g_unk0x009cc3c8, "%s%.*s", text, i - 1, &a[1]);
		return g_unk0x009cc3c8;
	}
	if (a[0] == '!') {
		text = FUN_00421888(b, &a[1]);
		if (!stricmp(text, &a[1]))
			text = FUN_00421888(g_unk0x009cc4e8, &a[1]);
		if (!stricmp(text, &a[1]))
			text = FUN_00421888(g_unk0x009cc4ec, &a[1]);
		return text;
	}
	return a;
}

// Draws the mouse pointer with its shadow.
// FUNCTION: ISLAND2 0x00414e86
void FUN_00414e86(struct sUnk0086ce26* a, int b, int c, int d)
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = a->unk0x74;
	fill.unk0x04 = b;
	box.unk0x00 = c + 4;
	box.unk0x04 = d + 4;
	box.unk0x08 = c + 44;
	box.unk0x0c = d + 44;
	FUN_00424245(&box, 0x7f000000, &fill);
	box.unk0x00 = c;
	box.unk0x04 = d;
	box.unk0x08 = c + 40;
	box.unk0x0c = d + 40;
	FUN_00424245(&box, -1, &fill);
}

// Draws one tile.
// FUNCTION: ISLAND2 0x00414f08
void FUN_00414f08(struct sUnk0086ce26* a, int b, int c, int d, int e, int f)
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = a->unk0x74;
	fill.unk0x04 = b;
	box.unk0x00 = TILE_X(c);
	box.unk0x04 = SCREEN_Y(e + (d - 1) * TILE);
	box.unk0x08 = TILE_X(c + 1);
	box.unk0x0c = SCREEN_Y(e + d * TILE);
	FUN_00423e67(&box, f, &fill);
}

// Draws a picture of four tiles by one.
// FUNCTION: ISLAND2 0x00414faf
void FUN_00414faf(struct sUnk0086ce26* a, int b, int c, int d, int e, int f)
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = a->unk0x74;
	fill.unk0x04 = b;
	box.unk0x00 = TILE_X(c);
	box.unk0x04 = SCREEN_Y(e + (d - 1) * TILE);
	box.unk0x08 = TILE_X(c + 4);
	box.unk0x0c = SCREEN_Y(e + d * TILE);
	FUN_00423e67(&box, f, &fill);
}

// Draws a picture of one tile by eight.
// FUNCTION: ISLAND2 0x00415056
void FUN_00415056(struct sUnk0086ce26* a, int b, int c, int d, int e, int f)
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = a->unk0x74;
	fill.unk0x04 = b;
	box.unk0x00 = TILE_X(c);
	box.unk0x04 = SCREEN_Y(e + (d - 1) * TILE);
	box.unk0x08 = TILE_X(c + 1);
	box.unk0x0c = SCREEN_Y(e + (d + 7) * TILE);
	FUN_00423e67(&box, f, &fill);
}

// Draws half a tile, a step of a slider.
// FUNCTION: ISLAND2 0x00415100
void FUN_00415100(struct sUnk0086ce26* a, int b, int c, int d, int e, int f)
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = a->unk0x74;
	fill.unk0x04 = b;
	box.unk0x00 = SCREEN_X(c * (TILE / 2) + 320);
	box.unk0x04 = SCREEN_Y(e + (d - 1) * TILE + 2);
	box.unk0x08 = SCREEN_X((c + 1) * (TILE / 2) + 320);
	box.unk0x0c = SCREEN_Y(e + d * TILE - 2);
	FUN_00423e67(&box, f, &fill);
}

// Draws a picture of two tiles by two.
// FUNCTION: ISLAND2 0x004151ab
void FUN_004151ab(struct sUnk0086ce26* a, int b, int c, int d, int e, int f)
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = a->unk0x74;
	fill.unk0x04 = b;
	box.unk0x00 = SCREEN_X(c * TILE + f + 320);
	box.unk0x04 = SCREEN_Y(e + (d - 1) * TILE);
	box.unk0x08 = SCREEN_X((c + 2) * TILE + f + 320);
	box.unk0x0c = SCREEN_Y(e + (d + 1) * TILE);
	FUN_00423e67(&box, -1, &fill);
}

// Draws a text, or a tile if it is "^" and a number. b is -1 for text that begins at the place, 0 in the middle, 1 for text that ends there.
// FUNCTION: ISLAND2 0x0041525d
void FUN_0041525d(struct sUnk0086ce26* a, int b, int c, const char* d, int e, int f, int g)
{
	if (d[0] == '^')
		FUN_00414f08(a, atoi(d + 1), 0, f, g, -1);
	else {
		switch (b) {
		case -1:
			FUN_00424bac(a->unk0x6c, 0, c, FUN_00414d00(d, a->unk0x70), TILE_X(e), SCREEN_Y(g + f * TILE + g_unk0x00899748));
			break;
		case 0:
			FUN_004249e1(a->unk0x6c, 0, c, FUN_00414d00(d, a->unk0x70), TILE_X(e), SCREEN_Y(g + f * TILE + g_unk0x00899748));
			break;
		case 1:
			FUN_00424ab7(a->unk0x6c, 0, c, FUN_00414d00(d, a->unk0x70), TILE_X(e), SCREEN_Y(g + f * TILE + g_unk0x00899748));
			break;
		}
	}
}

// Draws a long text between the columns d and e, at most ten lines. Its parts are the texts NAME, NAME03, NAME04 and so on.
// FUNCTION: ISLAND2 0x004153f4
void FUN_004153f4(struct sUnk0086ce26* a, int b, char* c, int d, int e, int f)
{
	int tw;
	int n = 2;
	char* str = FUN_00421888(a->unk0x70, c + 1);
	char* space = 0;
	char* last = 0;
	char buffer[16] = "";
	int index;

	// With the ages, see AddAges.
	if (!strcmp(c + strlen(c) - 2, "01"))
		n = 1;
	for (index = 0; index < 10; index++) {
		if (!str) {
			n++;
			strcpy(buffer, strcmp(c, "!IFCINF01") ? c + 1 : "IFCINFO01");
			sprintf(&buffer[strlen(buffer) - 2], "%02d", n);
			str = FUN_00421888(a->unk0x70, buffer);
			if (!strcmp(str, "!end"))
				break;
		}
		if (!str)
			break;
		if (!str[0])
			continue;
		if (!strcmp(str, c + 1))
			break;
		if (!strcmp(str, buffer))
			break;
		tw = FUN_004249ab(str, a->unk0x6c) * 640 / g_unk0x0089974c;
		while (tw > (e - d) * TILE) {
			space = strrchr(str, ' ');
			if (!space)
				break;
			if (last)
				*last = ' ';
			last = space;
			space++;
			*last = 0;
			tw = FUN_004249ab(str, a->unk0x6c) * 640 / g_unk0x0089974c;
		}
		FUN_00424bac(a->unk0x6c, 0, b, str, TILE_X(d), SCREEN_Y(f + index * 6 + (index + 5) * TILE + g_unk0x00899748));
		str = space;
		space = 0;
		if (last)
			*last = ' ';
		last = 0;
	}
}

// Draws a page with a long text and the figure it is about. Returns half the width of the page.
// FUNCTION: ISLAND2 0x0041563c
int FUN_0041563c(struct sUnk0086ce26* a, int b)
{
	struct Matrix4 rot;
	struct sUnk00401b8e* object;
	int title;
	int nLines;
	struct sUnk00971600* sLine;
	struct sUnk009741f8* page;
	int limit;
	int j;
	int from;
	int i;
	int font;
	int knob;
	int w;
	int skin;
	int color;
	int picBase;
	int yTop;
	int idx;

	color = -1;
	font = 1;
	skin = 0;
	picBase = 0;
	page = &PAGE(a);
	from = 1;
	knob = 0;
	skin = page->unk0x10;
	picBase = g_unk0x00899844[page->unk0x10];
	if (page->unk0x08->unk0x00[0] == '^') {
		w = 4 * TILE;
		title = 2;
	} else {
		w = TEXT_WIDTH(page->unk0x08->unk0x00, a->unk0x68);
		title = w / (2 * TILE) + 1;
	}
	limit = 10;
	nLines = page->unk0x04 * 2 + 12;
	yTop = 240 - (nLines - 1) * TILE / 2;
	for (i = 0; i < nLines; i++) {
		color = -1;
		font = 1;
		idx = g_unk0x008997f4[i];
		if (i == nLines - 1)
			idx = -6;
		switch (idx) {
		case -5:
			FUN_00414f08(a, picBase + 15, -limit - 2, i, yTop, color);
			for (j = -limit - 1; j < limit + 1; j++)
				FUN_00414f08(a, picBase + 3, j, i, yTop, color);
			FUN_00414f08(a, picBase + 18, limit + 1, i, yTop, color);
			break;
		case 0:
			FUN_00414f08(a, picBase + 9, -limit - 2, i, yTop, color);
			FUN_00414f08(a, picBase + 9, -limit - 2, i + 1, yTop, color);
			for (j = -limit - 1; j < -title - 1; j++) {
				FUN_00414f08(a, 0, j, i, yTop, color);
				FUN_00414f08(a, 0, j, i + 1, yTop, color);
			}
			for (j = -title - 1; j < title + 1; j += 2)
				FUN_004151ab(a, skin + 54, j, i, yTop, 0);
			for (j = title + 1; j < limit + 1; j++) {
				FUN_00414f08(a, 0, j, i, yTop, color);
				FUN_00414f08(a, 0, j, i + 1, yTop, color);
			}
			FUN_00414f08(a, picBase + 12, j, i, yTop, color);
			FUN_00414f08(a, picBase + 12, j, i + 1, yTop, color);
			if (page->unk0x08->unk0x00[0] == '^')
				FUN_004151ab(a, atoi(&page->unk0x08->unk0x00[1]), -1, i, yTop, 0);
			else
				FUN_004249e1(a->unk0x68, 0, 1, FUN_00414d00(page->unk0x08->unk0x00, a->unk0x70), SCREEN_X(320), SCREEN_Y(yTop + g_unk0x00899744 + TILE));
			break;
		case -2:
			break;
		case -1:
			FUN_00414f08(a, picBase + 9, -limit - 2, i, yTop, color);
			for (j = -limit - 1; j < limit + 1; j++)
				FUN_00414f08(a, 0, j, i, yTop, color);
			FUN_00414f08(a, picBase + 12, j, i, yTop, color);
			break;
		case -7:
			FUN_00414f08(a, picBase + 9, -limit - 2, i, yTop, color);
			for (j = -limit + 7; j < limit + 1; j++)
				FUN_00414f08(a, 0, j, i, yTop, color);
			FUN_00414f08(a, picBase + 12, j, i, yTop, color);
			break;
		case -6:
			FUN_00414f08(a, picBase + 21, -limit - 2, i, yTop, color);
			for (j = -limit - 1; j < limit + 1; j++)
				FUN_00414f08(a, picBase + 6, j, i, yTop, color);
			FUN_00414f08(a, picBase + 24, limit + 1, i, yTop, color);
			if (page->unk0x00 == 1) {
				if (a->unk0x0c > 0 && a->unk0x10 == 3)
					FUN_004151ab(a, 65, limit - 1, 13, yTop, -TILE / 2);
				else
					FUN_004151ab(a, 64, limit - 1, 13, yTop, -TILE / 2);
			}
			break;
		default:
			sLine = &page->unk0x08[idx];
			if (sLine->unk0x40 != 7 && (sLine->unk0x48 & b)) {
				color = 0xff7f7f7f;
				font = 9;
			}
			FUN_00414f08(a, picBase + 9, -limit - 2, i, yTop, -1);
			FUN_00414f08(a, 0, -limit - 1, i, yTop, -1);
			limit -= 2;
			FUN_00414f08(a, 0, -limit - 2, i, yTop, -1);
			if (idx == a->unk0x04) {
				if (a->unk0x0c > 0 && a->unk0x10 == 0)
					FUN_00414f08(a, skin + 42, -limit - 1, i, yTop, -1);
				else
					FUN_00414f08(a, skin + 39, -limit - 1, i, yTop, -1);
			} else
				FUN_00414f08(a, skin + 36, -limit - 1, i, yTop, -1);
			FUN_00414f08(a, skin + 30, -limit, i, yTop, color);
			for (j = -limit + 1; j < limit - 1; j++)
				FUN_00414f08(a, skin + 27, j, i, yTop, color);
			FUN_00414f08(a, skin + 33, j, i, yTop, color);
			if (idx == a->unk0x04) {
				if (a->unk0x0c > 0 && a->unk0x10 == 0)
					FUN_00414f08(a, skin + 51, limit, i, yTop, -1);
				else
					FUN_00414f08(a, skin + 48, limit, i, yTop, -1);
			} else
				FUN_00414f08(a, skin + 45, limit, i, yTop, -1);
			FUN_00414f08(a, 0, limit + 1, i, yTop, -1);
			switch (sLine->unk0x40) {
			case 5:
				FUN_0041525d(a, -1, font, sLine->unk0x00, -limit + 1, i, yTop);
				FUN_0041525d(a, 1, font, (sLine->unk0x44 ? ON_TEXT : OFF_TEXT), limit - 1, i, yTop);
				break;
			case 6:
				FUN_0041525d(a, -1, font, sLine->unk0x00, -limit - 1, i, yTop);
				for (j = 0; j < 10; j++) {
					if (j * 10 >= sLine->unk0x44)
						FUN_00415100(a, 58, limit * 2 - 11 + j, i, yTop, color);
					else
						FUN_00415100(a, 57, limit * 2 - 11 + j, i, yTop, color);
				}
				break;
			default:
				FUN_0041525d(a, 0, font, sLine->unk0x00, 0, i, yTop);
				break;
			}
			limit += 2;
			FUN_00414f08(a, 0, limit, i, yTop, -1);
			FUN_00414f08(a, picBase + 12, limit + 1, i, yTop, -1);
			break;
		}
	}
	FUN_004153f4(a, font, page->unk0x08[1].unk0x00, -limit + 8, limit + 2, yTop);
	if (page->unk0x08->unk0x44) {
		object = (struct sUnk00401b8e*) page->unk0x08->unk0x44;
		object->unk0x60 |= 2;
		object->unk0x0c.m[0][0] = 1.0f;
		object->unk0x0c.m[0][1] = 0.0f;
		object->unk0x0c.m[0][2] = 0.0f;
		object->unk0x0c.m[1][0] = 0.0f;
		object->unk0x0c.m[1][1] = 1.0f;
		object->unk0x0c.m[1][2] = 0.0f;
		object->unk0x0c.m[2][0] = 0.0f;
		object->unk0x0c.m[2][1] = 0.0f;
		object->unk0x0c.m[2][2] = 1.0f;
		FUN_00424c9c(&rot, &g_unk0x009ccb18);
		object->unk0x0c.x = g_unk0x009ccb18.unk0x0c.x - rot.m[0][0] * 2.8f - rot.m[1][0] * 2.16f;
		object->unk0x0c.y = g_unk0x009ccb18.unk0x0c.y - rot.m[0][1] * 2.8f - rot.m[1][1] * 2.16f;
		object->unk0x0c.z = g_unk0x009ccb18.unk0x0c.z - rot.m[0][2] * 2.8f - rot.m[1][2] * 2.16f;
	}
	return limit;
}

// What a line of a page does. FUN_004161f5 asks for eight lines, also of pages that have fewer, and the original then reads the tables behind the page.
// It finds nothing there that matters, except for the eighth line of g_unk0x00974110: that is the 7 of a page with seven lines.
static int KindOfLine(struct sUnk009741f8* page, int line)
{
	if (line < page->unk0x04)
		return page->unk0x08[line].unk0x40;
	return page->unk0x08 == g_unk0x00974110 && line == 7 ? 7 : 0;
}

// Draws the menu. Returns half its width in tiles.
// FUNCTION: ISLAND2 0x004161f5
int FUN_004161f5(struct sUnk0086ce26* a, int b)
{
	int title;
	int nLines;
	struct sUnk00971600* sLine;
	struct sUnk009741f8* page;
	int fog;
	int k;
	int len;
	int limit;
	int j;
	int from;
	int i;
	int font;
	int knob;
	int w;
	int fogColour;
	int skin;
	int color;
	int picBase;
	unsigned int fogEnd;
	int adj;
	int yTop;
	int nearFog;
	int idx;

	color = -1;
	font = 1;
	skin = 0;
	picBase = 0;
	page = &PAGE(a);
	from = 1;
	adj = 0;
	knob = 0;
	FUN_004248a1();
	skin = page->unk0x10;
	picBase = g_unk0x00899844[page->unk0x10];
	if (page->unk0x00 == 2)
		return FUN_0041563c(a, b);
	if (page->unk0x0c)
		page->unk0x0c(a, page->unk0x08, 0, -1);
	if (page->unk0x08->unk0x00[0] == '^') {
		w = 4 * TILE;
		title = 2;
	} else {
		w = TEXT_WIDTH(page->unk0x08->unk0x00, a->unk0x68);
		title = w / (2 * TILE) + 1;
	}
	if (page->unk0x00 == 1) {
		from = 2;
		for (i = 0; i < 8; i++) {
			memcpy(&g_unk0x009cc168[i], &page->unk0x08[1], sizeof(struct sUnk00971600));
			if (page->unk0x0c)
				g_unk0x009cc4c8[i] = page->unk0x0c(a, &g_unk0x009cc168[i], 1, i + a->unk0x18);
			if (g_unk0x009cc4c8[i] < 0) {
				len = 0;
				continue;
			}
			switch (KindOfLine(page, i)) {
			case 7:
				len = 240;
				break;
			case 5:
				len = TEXT_WIDTH(g_unk0x009cc168[i].unk0x00, a->unk0x6c);
				len += 2 * TILE;
				if (g_unk0x009cc168[i].unk0x44)
					len += TEXT_WIDTH(ON_TEXT, a->unk0x6c);
				else
					len += TEXT_WIDTH(OFF_TEXT, a->unk0x6c);
				break;
			case 6:
				len = TEXT_WIDTH(g_unk0x009cc168[i].unk0x00, a->unk0x6c);
				len += 7 * TILE;
				break;
			default:
				len = TEXT_WIDTH(g_unk0x009cc168[i].unk0x00, a->unk0x6c);
				break;
			}
			len += 4 * TILE;
			if (len > w)
				w = len;
		}
	}
	for (i = from; i < page->unk0x04; i++) {
		if (page->unk0x0c)
			page->unk0x0c(a, &page->unk0x08[i], i, -1);
		switch (page->unk0x08[i].unk0x40) {
		case 7:
			len = 240;
			break;
		case 5:
			len = TEXT_WIDTH(page->unk0x08[i].unk0x00, a->unk0x6c);
			len += 2 * TILE;
			if (page->unk0x08[i].unk0x44)
				len += TEXT_WIDTH(ON_TEXT, a->unk0x6c);
			else
				len += TEXT_WIDTH(OFF_TEXT, a->unk0x6c);
			break;
		case 6:
			len = TEXT_WIDTH(page->unk0x08[i].unk0x00, a->unk0x6c);
			len += 7 * TILE;
			break;
		default:
			len = TEXT_WIDTH(page->unk0x08[i].unk0x00, a->unk0x6c);
			break;
		}
		if (len > w)
			w = len;
	}
	limit = w / (2 * TILE) + 1;
	nLines = page->unk0x04 * 2 + 2;
	if (page->unk0x00 == 1)
		nLines += 9;
	yTop = 240 - (nLines - 1) * TILE / 2;
	FUN_00429d00(&fog, &nearFog, &fogEnd, &fogColour);
	FUN_00429cf0(0, nearFog, fogEnd, fogColour);
	for (i = 0; i < nLines; i++) {
		color = -1;
		font = 1;
		if (page->unk0x00 == 1)
			idx = g_unk0x008997a4[i];
		else
			idx = g_unk0x00899754[i];
		if (i == nLines - 1)
			idx = -6;
		switch (idx) {
		case -5:
			FUN_00414f08(a, picBase + 15, -limit - 2, i, yTop, color);
			for (j = -limit - 1; j < limit + 1; j++)
				FUN_00414f08(a, picBase + 3, j, i, yTop, color);
			FUN_00414f08(a, picBase + 18, limit + 1, i, yTop, color);
			break;
		case 0:
			FUN_00414f08(a, picBase + 9, -limit - 2, i, yTop, color);
			FUN_00414f08(a, picBase + 9, -limit - 2, i + 1, yTop, color);
			for (j = -limit - 1; j < -title - 1; j++) {
				FUN_00414f08(a, 0, j, i, yTop, color);
				FUN_00414f08(a, 0, j, i + 1, yTop, color);
			}
			for (j = -title - 1; j < title + 1; j += 2)
				FUN_004151ab(a, skin + 54, j, i, yTop, 0);
			for (j = title + 1; j < limit + 1; j++) {
				FUN_00414f08(a, 0, j, i, yTop, color);
				FUN_00414f08(a, 0, j, i + 1, yTop, color);
			}
			FUN_00414f08(a, picBase + 12, j, i, yTop, color);
			FUN_00414f08(a, picBase + 12, j, i + 1, yTop, color);
			if (page->unk0x08->unk0x00[0] == '^')
				FUN_004151ab(a, atoi(&page->unk0x08->unk0x00[1]), -1, i, yTop, 0);
			else
				FUN_004249e1(a->unk0x68, 0, 1, FUN_00414d00(page->unk0x08->unk0x00, a->unk0x70), SCREEN_X(320), SCREEN_Y(yTop + g_unk0x00899744 + TILE));
			break;
		case -2:
			break;
		case -3:
			for (j = -limit - 2; j < limit + 2; j++) {
				if (j == -limit - 2)
					FUN_00414f08(a, picBase + 9, j, i, yTop, color);
				else if (j == limit + 1)
					FUN_00414f08(a, picBase + 12, j, i, yTop, color);
				else
					FUN_00414f08(a, 0, j, i, yTop, color);
				if (j == limit - 1)
					continue;
				for (k = 1; k < 9; k++) {
					if (g_unk0x009cc4c8[k - 1] >= 0)
						continue;
					if (j == -limit - 2)
						FUN_00414f08(a, picBase + 9, j, i + k, yTop, color);
					else if (j == limit + 1)
						FUN_00414f08(a, picBase + 12, j, i + k, yTop, color);
					else
						FUN_00414f08(a, 0, j, i + k, yTop, color);
				}
			}
			if (a->unk0x0c > 0 && a->unk0x10 == 1)
				FUN_004151ab(a, 63, limit - 1, i - 1, yTop, -TILE / 2);
			else
				FUN_004151ab(a, 62, limit - 1, i - 1, yTop, -TILE / 2);
			FUN_00415056(a, 1, limit - 1, i + 1, yTop, color);
			if (a->unk0x18 + g_unk0x009cc4c8[0] - 7 > 0)
				knob = a->unk0x18 * TILE * 7 / (a->unk0x18 + g_unk0x009cc4c8[0] - 7);
			else
				knob = 0;
			if (a->unk0x0c > 0 && a->unk0x10 != 0)
				FUN_00414f08(a, 67, limit - 1, i + 1, yTop + knob, color);
			else
				FUN_00414f08(a, 66, limit - 1, i + 1, yTop + knob, color);
			break;
		case -1:
			FUN_00414f08(a, picBase + 9, -limit - 2, i, yTop, color);
			for (j = -limit - 1; j < limit + 1; j++)
				FUN_00414f08(a, 0, j, i, yTop, color);
			FUN_00414f08(a, picBase + 12, j, i, yTop, color);
			break;
		case -6:
			FUN_00414f08(a, picBase + 21, -limit - 2, i, yTop, color);
			for (j = -limit - 1; j < limit + 1; j++)
				FUN_00414f08(a, picBase + 6, j, i, yTop, color);
			FUN_00414f08(a, picBase + 24, limit + 1, i, yTop, color);
			if (page->unk0x00 == 1) {
				if (a->unk0x0c > 0 && a->unk0x10 == 3)
					FUN_004151ab(a, 65, limit - 1, 13, yTop, -TILE / 2);
				else
					FUN_004151ab(a, 64, limit - 1, 13, yTop, -TILE / 2);
			}
			break;
		case 10:
			if (SAVED_LINE(idx).unk0x40 == 7) {
				FUN_00414faf(a, 61, -8, i - 2, yTop, color);
				FUN_00414faf(a, 61, -3, i - 2, yTop, color);
				FUN_00414faf(a, 61, 2, i - 2, yTop, color);
				FUN_0041525d(a, 0, font, "!ACTION", -6, i - 2, yTop);
				FUN_0041525d(a, 0, font, "@ 1!SET", -1, i - 2, yTop);
				FUN_0041525d(a, 0, font, "@ 2!SET", 4, i - 2, yTop);
			}
			FALLTHROUGH;
		case 20:
		case 30:
		case 40:
		case 50:
		case 60:
		case 70:
		case 80:
			if (g_unk0x009cc4c8[idx / 10 - 1] < 0)
				break;
			sLine = &SAVED_LINE(idx);
			if (sLine->unk0x40 != 7 && (sLine->unk0x48 & b)) {
				color = 0xff7f7f7f;
				font = 9;
			}
			if (sLine->unk0x40 == 7) {
				FUN_00414f08(a, picBase + 9, -10, i, yTop, -1);
				FUN_00414f08(a, 0, -9, i, yTop, -1);
				FUN_00414faf(a, 61, -8, i, yTop, color);
				FUN_00414f08(a, 0, -4, i, yTop, -1);
				FUN_00414faf(a, 59, -3, i, yTop, color);
				FUN_00414f08(a, 0, 1, i, yTop, -1);
				FUN_00414faf(a, 60, 2, i, yTop, color);
				FUN_00414f08(a, 0, 6, i, yTop, -1);
				FUN_00414f08(a, 0, 8, i, yTop, -1);
				FUN_00414f08(a, picBase + 12, 9, i, yTop, -1);
				if (idx == a->unk0x04) {
					if ((a->unk0x0c > 0 && a->unk0x10 == 0) || a->unk0x14 > 0) {
						FUN_00414f08(a, 67, -4, i, yTop, color);
						FUN_00414f08(a, 67, 1, i, yTop, color);
						FUN_00414f08(a, 67, 6, i, yTop, color);
					} else {
						FUN_00414f08(a, 66, -4, i, yTop, color);
						FUN_00414f08(a, 66, 1, i, yTop, color);
						FUN_00414f08(a, 66, 6, i, yTop, color);
					}
				}
			} else {
				FUN_00414f08(a, picBase + 9, -limit - 2, i, yTop, -1);
				FUN_00414f08(a, 0, -limit - 1, i, yTop, -1);
				if (idx == a->unk0x04) {
					if ((a->unk0x0c > 0 && a->unk0x10 == 0) || a->unk0x14 > 0)
						FUN_00414f08(a, skin + 42, -limit, i, yTop, -1);
					else
						FUN_00414f08(a, skin + 39, -limit, i, yTop, -1);
				} else
					FUN_00414f08(a, skin + 36, -limit, i, yTop, -1);
				FUN_00414f08(a, skin + 30, -limit + 1, i, yTop, color);
				for (j = -limit + 2; j < limit - 4; j++)
					FUN_00414f08(a, skin + 27, j, i, yTop, color);
				FUN_00414f08(a, skin + 33, j, i, yTop, color);
				if (idx == a->unk0x04) {
					if ((a->unk0x0c > 0 && a->unk0x10 == 0) || a->unk0x14 > 0)
						FUN_00414f08(a, skin + 51, limit - 3, i, yTop, -1);
					else
						FUN_00414f08(a, skin + 48, limit - 3, i, yTop, -1);
				} else
					FUN_00414f08(a, skin + 45, limit - 3, i, yTop, -1);
				FUN_00414f08(a, 0, limit - 2, i, yTop, -1);
				FUN_00414f08(a, 0, limit, i, yTop, -1);
				FUN_00414f08(a, picBase + 12, limit + 1, i, yTop, -1);
			}
			switch (sLine->unk0x40) {
			case 7:
				FUN_0041525d(a, 0, font, sLine->unk0x00, -6, i, yTop);
				FUN_0041525d(a, 0, 9, FUN_004204e2(sLine->unk0x48), -1, i, yTop);
				if (idx == a->unk0x04 && a->unk0x14 != 0) {
					if (a->unk0x14 < 0)
						FUN_0041525d(a, 0, font, "_", 4, i, yTop);
				} else
					FUN_0041525d(a, 0, font, FUN_004204e2(sLine->unk0x44), 4, i, yTop);
				break;
			case 5:
				FUN_0041525d(a, -1, font, sLine->unk0x00, -limit + 1, i, yTop);
				FUN_0041525d(a, 1, font, (sLine->unk0x44 ? ON_TEXT : OFF_TEXT), limit - 3, i, yTop);
				break;
			case 6:
				FUN_0041525d(a, -1, font, sLine->unk0x00, -limit + 1, i, yTop);
				for (j = 0; j < 10; j++) {
					if (j * 10 >= sLine->unk0x44)
						FUN_00415100(a, 58, limit * 2 - 14 + j, i, yTop, color);
					else
						FUN_00415100(a, 57, limit * 2 - 14 + j, i, yTop, color);
				}
				break;
			default:
				FUN_0041525d(a, 0, font, sLine->unk0x00, -1, i, yTop);
				break;
			}
			break;
		default:
			sLine = &page->unk0x08[idx];
			if (sLine->unk0x40 != 7 && (sLine->unk0x48 & b)) {
				color = 0xff7f7f7f;
				font = 9;
			}
			if (page->unk0x00 == 1) {
				FUN_00414f08(a, picBase + 9, -limit - 2, i, yTop, -1);
				FUN_00414f08(a, 0, -limit - 1, i, yTop, -1);
				limit -= 2;
				adj = -1;
			} else
				FUN_00414f08(a, picBase + 9, -limit - 2, i, yTop, -1);
			if (idx == a->unk0x04) {
				if (a->unk0x0c > 0 && a->unk0x10 == 0)
					FUN_00414f08(a, skin + 42, -limit + adj - 1, i, yTop, -1);
				else
					FUN_00414f08(a, skin + 39, -limit + adj - 1, i, yTop, -1);
			} else
				FUN_00414f08(a, skin + 36, -limit + adj - 1, i, yTop, -1);
			FUN_00414f08(a, skin + 30, -limit + adj, i, yTop, color);
			for (j = -limit + 1; j < limit - 1; j++)
				FUN_00414f08(a, skin + 27, j + adj, i, yTop, color);
			FUN_00414f08(a, skin + 33, j + adj, i, yTop, color);
			if (idx == a->unk0x04) {
				if (a->unk0x0c > 0 && a->unk0x10 == 0)
					FUN_00414f08(a, skin + 51, limit + adj, i, yTop, -1);
				else
					FUN_00414f08(a, skin + 48, limit + adj, i, yTop, -1);
			} else
				FUN_00414f08(a, skin + 45, limit + adj, i, yTop, -1);
			switch (sLine->unk0x40) {
			case 5:
				FUN_0041525d(a, -1, font, sLine->unk0x00, -limit + adj + 1, i, yTop);
				FUN_0041525d(a, 1, font, (sLine->unk0x44 ? ON_TEXT : OFF_TEXT), limit + adj - 1, i, yTop);
				break;
			case 6:
				FUN_0041525d(a, -1, font, sLine->unk0x00, -limit + adj + 1, i, yTop);
				for (j = 0; j < 10; j++) {
					if (j * 10 >= sLine->unk0x44)
						FUN_00415100(a, 58, limit * 2 - 11 + j + adj, i, yTop, color);
					else
						FUN_00415100(a, 57, limit * 2 - 11 + j + adj, i, yTop, color);
				}
				break;
			default:
				FUN_0041525d(a, 0, font, sLine->unk0x00, adj, i, yTop);
				break;
			}
			if (page->unk0x00 == 1) {
				FUN_00414f08(a, 0, limit + adj + 1, i, yTop, -1);
				limit += 2;
				adj = 0;
				FUN_00414f08(a, 0, limit - 1, i, yTop, -1);
				FUN_00414f08(a, 0, limit, i, yTop, -1);
				FUN_00414f08(a, picBase + 12, limit + 1, i, yTop, -1);
			} else
				FUN_00414f08(a, picBase + 12, limit + 1, i, yTop, -1);
			break;
		}
	}
	FUN_00429cf0(fog, nearFog, fogEnd, fogColour);
	return limit;
}

// FUNCTION: ISLAND2 0x00417c0c
void FUN_00417c0c(int a)
{
}

// Moves the mouse pointer and chooses the line below it. b is half the width of the menu.
// FUNCTION: ISLAND2 0x00417c11
int FUN_00417c11(struct sUnk0086ce26* a, int b, int c)
{
	int item;
	int pad;
	int colNo;
	struct sUnk0041f9c9 mouse;
	int top;
	int rowNo;
	int nLines;
	struct sUnk00971600* sLine;

	nLines = PAGE(a).unk0x04 * 2 + 2;
	if (PAGE(a).unk0x00 == 1)
		nLines += 9;
	if (PAGE(a).unk0x00 == 2)
		nLines += 10;
	top = 240 - nLines * TILE / 2;
	pad = FUN_0041ff75(&mouse);
	g_unk0x00899850 += mouse.unk0x04;
	if (g_unk0x00899850 < 0)
		g_unk0x00899850 = 0;
	if (g_unk0x00899850 > g_unk0x0089974c - 40)
		g_unk0x00899850 = g_unk0x0089974c - 40;
	g_unk0x00899854 -= mouse.unk0x08;
	if (g_unk0x00899854 < 0)
		g_unk0x00899854 = 0;
	if (g_unk0x00899854 > g_unk0x00899750 - 40)
		g_unk0x00899854 = g_unk0x00899750 - 40;
	FUN_00414e86(a, 2, g_unk0x00899850, g_unk0x00899854);
	rowNo = (g_unk0x00899854 * 480 / g_unk0x00899750 - top) / TILE + 1;
	// The original reads the tables first.
	if (rowNo < 0)
		return 0;
	if (rowNo >= nLines)
		return 0;
	if (PAGE(a).unk0x00 == 1)
		item = g_unk0x008997a4[rowNo];
	else if (PAGE(a).unk0x00 == 2)
		item = g_unk0x008997f4[rowNo];
	else
		item = g_unk0x00899754[rowNo];
	colNo = (g_unk0x00899850 * 640 / g_unk0x0089974c - 320) / TILE;
	if (PAGE(a).unk0x00 == 1) {
		if ((rowNo == 3 || rowNo == 4) && colNo == b - 1 && (pad & 0x10)) {
			a->unk0x18--;
			if (a->unk0x18 < 0)
				a->unk0x18 = 0;
			a->unk0x10 = 1;
			a->unk0x0c = 4;
			return 0;
		}
		if (rowNo > 4 && rowNo < 13 && colNo == b - 1 && (pad & 0x10)) {
			rowNo = g_unk0x00899854 * 480 / g_unk0x00899750 - top - 5 * TILE;
			if (rowNo < 0)
				rowNo = 0;
			if (rowNo > 7 * TILE)
				rowNo = 7 * TILE;
			a->unk0x18 = rowNo * (a->unk0x18 + g_unk0x009cc4c8[0] - 7) / (7 * TILE);
			a->unk0x10 = 2;
			a->unk0x0c = 4;
			return 0;
		}
		if ((rowNo == 14 || rowNo == 13) && colNo == b - 1 && (pad & 0x10)) {
			a->unk0x18++;
			if (a->unk0x18 > a->unk0x18 + g_unk0x009cc4c8[0] - 8)
				a->unk0x18 = a->unk0x18 + g_unk0x009cc4c8[0] - 8;
			a->unk0x10 = 3;
			a->unk0x0c = 4;
			return 0;
		}
		if (colNo > b - 1)
			return 0;
		if (colNo < -b)
			return 0;
	} else {
		if (colNo > b)
			return 0;
		if (colNo < -b - 1)
			return 0;
	}
	if (item <= 0)
		return 0;
	if (rowNo == nLines - 1)
		item = -6;
	if (item >= 10)
		sLine = &SAVED_LINE(item);
	else
		sLine = &PAGE(a).unk0x08[item];
	if (sLine->unk0x40 != 7 && (sLine->unk0x48 & c))
		return 0;
	if (abs(g_unk0x00899858 - g_unk0x00899850) > 4 || abs(g_unk0x0089985c - g_unk0x00899854) > 4) {
		FUN_0044aa24();
		g_unk0x00899858 = g_unk0x00899850;
		g_unk0x0089985c = g_unk0x00899854;
		if (PAGE(a).unk0x00 != 2)
			a->unk0x04 = item;
	}
	if (pad & 0x10) {
		a->unk0x10 = 0;
		a->unk0x0c = 4;
	}
	if ((pad & 0x10) && sLine->unk0x40 == 6) {
		colNo = (g_unk0x00899850 * 640 / g_unk0x0089974c - 320) / (TILE / 2) - b * 2 + 12;
		if (colNo < 0)
			colNo = 0;
		if (colNo > 10)
			colNo = 10;
		sLine->unk0x44 = colNo * 10;
	}
	return 0;
}

// Chooses the line before or after. The list holds the lines that can be chosen; -1 and -2 scroll the saved games.
// FUNCTION: ISLAND2 0x00418125
void FUN_00418125(struct sUnk0086ce26* a, int b, int c)
{
	int list[16];
	int i;
	int found;
	int n = 0;

	if (PAGE(a).unk0x00 == 1) {
		if (a->unk0x18)
			list[n++] = -1;
		for (i = 0; i < 8; i++) {
			if (g_unk0x009cc4c8[i] >= 0)
				list[n++] = (i + 1) * 10;
		}
		if (g_unk0x009cc4c8[7] > 0)
			list[n++] = -2;
	} else if (PAGE(a).unk0x04 > 1)
		list[n++] = 1;
	for (i = 2; i < PAGE(a).unk0x04; i++)
		list[n++] = i;
	if (g_unk0x00975e80 & 8) {
		a->unk0x0c = 0;
		found = 0;
		for (i = 0; i < n - 1; i++) {
			if (list[i] == a->unk0x04) {
				a->unk0x04 = list[i + 1];
				found = 1;
				break;
			}
		}
		if (!found) {
			if (a->unk0x04 == list[n - 1])
				a->unk0x04 = list[0];
			else
				a->unk0x04 = list[0];
		}
		if (a->unk0x04 == -1)
			a->unk0x04 = list[1];
		if (a->unk0x04 == -2) {
			a->unk0x10 = 3;
			a->unk0x0c = 4;
			a->unk0x18++;
			a->unk0x04 = list[i];
		}
		FUN_0044aa24();
	}
	if (g_unk0x00975e80 & 4) {
		a->unk0x0c = 0;
		found = 0;
		if (a->unk0x04 == list[0]) {
			a->unk0x04 = list[n - 1];
			found = 1;
		} else {
			for (i = 1; i < n; i++) {
				if (list[i] == a->unk0x04) {
					a->unk0x04 = list[i - 1];
					found = 1;
					break;
				}
			}
		}
		if (!found)
			a->unk0x04 = list[n - 1];
		if (a->unk0x04 == -2)
			a->unk0x04 = list[i - 2];
		if (a->unk0x04 == -1) {
			a->unk0x10 = 1;
			a->unk0x0c = 4;
			a->unk0x18--;
			a->unk0x04 = list[i];
		}
		FUN_0044aa24();
	}
}

// Waits for the new key of a control. unk0x14 counts to make the text blink.
// FUNCTION: ISLAND2 0x004183f6
int FUN_004183f6(struct sUnk0086ce26* a, int b, int c)
{
	int key;

	if (g_unk0x00975e80 & 0x40000000)
		a->unk0x14 = 0;
	key = FUN_00420369();
	if (key) {
		g_unk0x009cc4f4 = key;
		g_unk0x009cc4f0 = 1;
		return 0;
	}
	if (g_unk0x009cc4f0 == 1) {
		a->unk0x14 = 0;
		if (a->unk0x04 >= 10)
			SAVED_LINE(a->unk0x04).unk0x44 = g_unk0x009cc4f4;
		else
			PAGE(a).unk0x08[a->unk0x04].unk0x44 = g_unk0x009cc4f4;
		g_unk0x009cc4f0 = 0;
		return 8;
	}
	g_unk0x009cc4f0 = 0;
	if (a->unk0x14 > 0) {
		a->unk0x14++;
		if (a->unk0x14 > 5)
			a->unk0x14 = -1;
	}
	if (a->unk0x14 < 0) {
		a->unk0x14--;
		if (a->unk0x14 < -5)
			a->unk0x14 = 1;
	}
	return 0;
}

// Reads the buttons. Returns 4 if a line is chosen, 2 to go back and 8 for a new key.
// FUNCTION: ISLAND2 0x00418514
int FUN_00418514(struct sUnk0086ce26* a, int b, int c)
{
	int result = 0;
	struct sUnk00971600* line;

	if (a->unk0x14)
		return FUN_004183f6(a, b, c);
	if (a->unk0x04 >= 10)
		line = &SAVED_LINE(a->unk0x04);
	else
		line = &PAGE(a).unk0x08[a->unk0x04];
	result = FUN_00417c11(a, b, c);
	if (PAGE(a).unk0x00 != 2)
		FUN_00418125(a, b, c);
	if (!(line->unk0x48 & c) && (g_unk0x00975e80 & 1) && line->unk0x40 == 6) {
		a->unk0x0c = 2;
		a->unk0x10 = 0;
		line->unk0x44 -= 10;
		if (line->unk0x44 < 0)
			line->unk0x44 = 0;
	}
	if (!(line->unk0x48 & c) && (g_unk0x00975e80 & 1) && line->unk0x40 == 5) {
		a->unk0x0c = 4;
		a->unk0x10 = 0;
	}
	if (!(line->unk0x48 & c) && (g_unk0x00975e80 & 2) && line->unk0x40 == 6) {
		a->unk0x0c = 2;
		a->unk0x10 = 0;
		line->unk0x44 += 10;
		if (line->unk0x44 > 100)
			line->unk0x44 = 100;
	}
	if (!(line->unk0x48 & c) && (g_unk0x00975e80 & 2) && line->unk0x40 == 5) {
		a->unk0x10 = 0;
		a->unk0x0c = 4;
	}
	if (!(line->unk0x48 & c) || line->unk0x40 == 7) {
		if (g_unk0x00975e80 & 0x40) {
			a->unk0x10 = 0;
			a->unk0x0c = 4;
		}
		if (g_unk0x00975e80 & 0x10000) {
			a->unk0x10 = 0;
			a->unk0x0c = 4;
		}
	}
	if (a->unk0x0c == 1 && a->unk0x10 == 0)
		result = 4;
	if (g_unk0x00975e80 & 0x40000000) {
		if (a->unk0x04 >= 10)
			a->unk0x04 = 2;
		else {
			result = 2;
			a->unk0x0c = 0;
		}
	}
	if (a->unk0x0c > 0)
		a->unk0x0c--;
	if (line->unk0x40 != 7 && (line->unk0x48 & c)) {
		a->unk0x0c = 0;
		return 0;
	}
	return result;
}

// Draws the menu and does what the chosen line says. Gives the value of the line, and the page after going back or -1.
// FUNCTION: ISLAND2 0x004187d5
int FUN_004187d5(struct sUnk0086ce26* a, intptr_t* b, int* c, int d)
{
	int ret;
	int limit;
	struct sUnk00401b8e* actor;

	if (PAGE(a).unk0x00 == 2)
		a->unk0x04 = 2;
	d |= 0x20;
	if (PAGE(a).unk0x00 == 1 && a->unk0x04 == 1) {
		a->unk0x04 = 10;
		a->unk0x18 = 0;
	}
	FUN_0041dd4e();
	limit = FUN_004161f5(a, d);
	ret = FUN_00418514(a, limit, d);
	if (ret == 4) {
		if (a->unk0x04 >= 10) {
			ret = SAVED_LINE(a->unk0x04).unk0x40;
			*b = SAVED_LINE(a->unk0x04).unk0x44;
		} else {
			ret = PAGE(a).unk0x08[a->unk0x04].unk0x40;
			*b = PAGE(a).unk0x08[a->unk0x04].unk0x44;
		}
		FUN_0042a1a0(g_unk0x05d49f8c);
	}
	if (ret == 2) {
		if (a->unk0x04 >= 10)
			*b = SAVED_LINE(a->unk0x04).unk0x44;
		else
			*b = PAGE(a).unk0x08[a->unk0x04].unk0x44;
	}
	switch (ret) {
	case 9:
		if (a->unk0x20 == -1) {
			ret = 4;
			break;
		}
		g_unk0x009cc4f8 = *b;
		*b = a->unk0x20;
		FALLTHROUGH;
	case 1:
		a->unk0x24[a->unk0x08].unk0x00 = a->unk0x00;
		a->unk0x24[a->unk0x08].unk0x04 = a->unk0x04;
		a->unk0x08++;
		a->unk0x00 = *b;
		a->unk0x04 = 1;
		a->unk0x14 = 0;
		break;
	case 10:
		ret = 4;
		*b = g_unk0x009cc4f8;
		FALLTHROUGH;
	case 2:
		FUN_0042a1a0(g_unk0x05d49da4);
		if (PAGE(a).unk0x00 == 2 && PAGE(a).unk0x08->unk0x44) {
			actor = (struct sUnk00401b8e*) PAGE(a).unk0x08->unk0x44;
			actor->unk0x60 &= ~2;
		}
		if (a->unk0x08 == 0)
			*c = -1;
		else {
			*c = a->unk0x00;
			a->unk0x08--;
			a->unk0x00 = a->unk0x24[a->unk0x08].unk0x00;
			a->unk0x04 = a->unk0x24[a->unk0x08].unk0x04;
			a->unk0x14 = 0;
		}
		break;
	case 5:
		FUN_0042a1a0(g_unk0x05d49e38);
		if (*b)
			PAGE(a).unk0x08[a->unk0x04].unk0x44 = 0;
		else
			PAGE(a).unk0x08[a->unk0x04].unk0x44 = 1;
		*b = PAGE(a).unk0x08[a->unk0x04].unk0x44;
		break;
	case 7:
		if (a->unk0x04 >= 10)
			FUN_0042035c(SAVED_LINE(a->unk0x04).unk0x44);
		else
			FUN_0042035c(PAGE(a).unk0x08[a->unk0x04].unk0x44);
		a->unk0x14 = 1;
		break;
	case 8:
		if (a->unk0x04 >= 10)
			*b = SAVED_LINE(a->unk0x04).unk0x44;
		else
			*b = PAGE(a).unk0x08[a->unk0x04].unk0x44;
		break;
	}
	return ret;
}

// FUNCTION: ISLAND2 0x00418c3a
void FUN_00418c3a(struct sUnk0086ce26* a)
{
	int bpp;
	int w;

	a->unk0x1c = -1;
	FUN_0041df20(&g_unk0x0089974c, &g_unk0x00899750, &bpp, &w);
	g_unk0x00899744 = 18;
	g_unk0x00899748 = -2;
}
