#include "NewFont.h"

#include "Material2.h"
#include "PCDBG_File.h"
#include "Platform.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "TextureManager.h"
#include "debugbreak.h"
#include "unk00404fb0.h"
#include "unk0040e1c0.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Graphics\\c_src\\NewFont.c"

struct sUnk0097a208 g_unk0x00895418[NUM_COLOURS] = {
	{ (int) 0xffffff00, (int) 0xffffff00, (int) 0xffffff00, (int) 0xffffff00 },
	{ (int) 0xffffffff, (int) 0xffffffff, (int) 0xffffffff, (int) 0xffffffff },
	{ (int) 0xff0000ff, (int) 0xff0000ff, (int) 0xff0000ff, (int) 0xff0000ff },
	{ (int) 0xff00ff00, (int) 0xff00ff00, (int) 0xff00ff00, (int) 0xff00ff00 },
	{ (int) 0xffff0000, (int) 0xffff0000, (int) 0xffff0000, (int) 0xffff0000 },
	{ (int) 0xffff0000, (int) 0xff00ff00, (int) 0xff0000ff, (int) 0xffffffff },
	{ (int) 0xffff0000, (int) 0xffff0000, (int) 0xffff0000, (int) 0xffffffff },
	{ (int) 0xffff0000, (int) 0xffff0000, (int) 0xff220000, (int) 0xff220000 },
	{ (int) 0xff000000, (int) 0xff000000, (int) 0xff000000, (int) 0xff000000 },
	{ (int) 0xff3f3f3f, (int) 0xff3f3f3f, (int) 0xff3f3f3f, (int) 0xff3f3f3f },
	{ 0x3f000000, 0x3f000000, 0x3f000000, 0x3f000000 },
};
const char* g_unk0x008954c8[NUM_FONTS] = {"_data\\fonts\\Balloon12", "_data\\fonts\\Balloon24"};
// Nothing uses it. The value is 1.5 * 2^19.
float g_unk0x008954d0 = 786432.0f;
// The size of the letters.
float g_unk0x008954d4 = 1.0f;
float g_unk0x008954d8 = 1.0f;

float g_fontScale[NUM_FONTS] = {1.0f, 1.0f};
float g_lineScale = 1.0f;

void MakeLargeFontSmaller(void)
{
	g_fontScale[1] = 0.9f;
	g_lineScale = 1.1111112f;
}

// The German program sets the size of the letters for the font, wherever it chooses one.
static void SetLetterSize(int font)
{
	g_unk0x008954d4 = g_unk0x00976738 * g_fontScale[font] * (1.0f / 640.0f);
	g_unk0x008954d8 = g_unk0x0097673c * g_fontScale[font] * (1.0f / 480.0f);
}

struct sUnk0097a208 g_unk0x0097a208;
int g_unk0x0097a218;
int g_unk0x0097a21c;
int g_unk0x0097a220[NUM_FONTS];
float g_unk0x0097a22c;
struct sUnk0040e990* g_unk0x0097a234;
int g_unk0x0097a238;
int g_unk0x0097a23c;
int g_unk0x0097a244;
struct sUnk0040e990** g_unk0x0097a248;

// FUNCTION: ISLAND2 0x0040e8c0
char FUN_0040e8c0()
{
	char name[128];
	int first;
	int i;

	if (!g_unk0x0097a23c) {
		for (i = 0; i < NUM_FONTS; i++)
			g_unk0x0097a220[i] = i;
		g_unk0x0097a21c = g_unk0x0097a0f8.FUN_0040dc30(NUM_FONTS, g_unk0x0097a220);
		first = g_unk0x0097a0f8.FUN_0040dbb0(NUM_FONTS);
		for (i = 0; i < NUM_FONTS; i++) {
			sprintf(name, "%s.tga", g_unk0x008954c8[i]);
			g_unk0x0097a0f8.FUN_0040ca40(name, &g_unk0x0097a0f8.unk0x14[first + i], (char) 0x80);
			FUN_0040eb40(g_unk0x008954c8[i]);
		}
		g_unk0x0097a23c = 1;
		return 1;	}
	return 0;
}

// FUNCTION: ISLAND2 0x0040e990
struct sUnk0040e990* FUN_0040e990(const char* a)
{
	char name[256];
	FILE* fp;
	struct sUnk0040e990* font;
	int value;
	int height;
	int count;
	int number;
	int i;

	sprintf(name, "%s.fnt", a);
	fp = FUN_0041db33(name, "rb", FILE_NAME, 98);
	if (!fp)
		return NULL;
	FUN_0041d640(&value, sizeof(value), 1, fp);
	FUN_0041d640(&value, sizeof(value), 1, fp);
	FUN_0041d640(&height, sizeof(height), 1, fp);
	FUN_0041d640(&count, sizeof(count), 1, fp);
	font = (struct sUnk0040e990*) FUN_0041c028(count * sizeof(struct sUnk0040e990Letter) + 0x114, 1, FILE_NAME, 108);
	font->unk0x08 = height;
	font->unk0x0c = count;
	FUN_0041d640(&value, sizeof(value), 1, fp);
	if (!value) {
		FUN_0041dbd9(fp, FILE_NAME, 115);
		FUN_0041c050(font);
		return NULL;
	}
	FUN_0041d640(font->unk0x14, 1, sizeof(font->unk0x14), fp);
	FUN_0041d640(font->unk0x114, sizeof(struct sUnk0040e990Letter), count, fp);
	font->unk0x10 = (unsigned char*) FUN_0041c028(count * count, 1, FILE_NAME, 122);
	FUN_0041d640(font->unk0x10, 1, count * count, fp);
	FUN_0041dbd9(fp, FILE_NAME, 125);
	sprintf(name, "%s.tga", a);
	number = -1;
	for (i = 0; i < NUM_FONTS; i++) {
		if (stricmp(g_unk0x008954c8[i], a) == 0)
			number = i;
	}
	if (number == -1)
		DEBUG_BREAK();
	font->unk0x00 = number;
	font->unk0x04 = g_unk0x0097a21c;
	return font;
}

// FUNCTION: ISLAND2 0x0040eb40
int FUN_0040eb40(const char* a)
{
	struct sUnk0040e990** fonts;

	fonts = (struct sUnk0040e990**) FUN_0041c028((g_unk0x0097a244 + 1) * sizeof(struct sUnk0040e990*), 1, FILE_NAME, 149);
	if (g_unk0x0097a248)
		memcpy(fonts, g_unk0x0097a248, g_unk0x0097a244 * sizeof(struct sUnk0040e990*));
	FUN_0041c050(g_unk0x0097a248);
	g_unk0x0097a248 = fonts;
	g_unk0x0097a248[g_unk0x0097a244] = FUN_0040e990(a);
	if (!g_unk0x0097a248[g_unk0x0097a244])
		return 0;
	g_unk0x0097a244++;
	return g_unk0x0097a244 - 1;
}

// FUNCTION: ISLAND2 0x0040ebc0
int FUN_0040ebc0(const char* a)
{
	int i;

	FUN_0040e8c0();
	if (strcmp(&a[strlen(a) - 4], "test") == 0)
		return 0;
	if (strcmp(&a[strlen(a) - 4], "main") == 0)
		return 1;
	if (strcmp(&a[strlen(a) - 4], "bknw") == 0)
		return 1;
	if (strcmp(&a[strlen(a) - 3], "csm") == 0)
		return 0;
	if (strcmp(&a[strlen(a) - 4], "menu") == 0)
		return 0;
	for (i = 0; i < NUM_FONTS; i++) {
		if (stricmp(g_unk0x008954c8[i] + 12, a + 12) == 0)
			return i;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0040ed70
void FUN_0040ed70(unsigned int a, float b, int c)
{
	FUN_0040e8c0();
	if (a < NUM_COLOURS)
		g_unk0x0097a208 = g_unk0x00895418[a];
	else {
		g_unk0x0097a208.unk0x00 = a;
		g_unk0x0097a208.unk0x04 = a;
		g_unk0x0097a208.unk0x08 = a;
		g_unk0x0097a208.unk0x0c = a;
	}
	g_unk0x0097a218 = b != -1.0f;
	g_unk0x0097a22c = b;
	g_unk0x0097a234 = g_unk0x0097a248[c];
	g_unk0x0097a238 = 1;
	if (!IsEnglishEdition())
		SetLetterSize(c);
}

// FUNCTION: ISLAND2 0x0040f2d0
inline void FUN_0040f2d0(struct sUnk0040e990* a, int b, float c, float d, float e, float f)
{
	struct sUnk0040aa70 corners[4];
	struct sUnk0040e990Letter* letter = &a->unk0x114[a->unk0x14[b]];
	float width = (letter->unk0x10 + f * 2) * g_unk0x008954d4;
	float height = (letter->unk0x14 + f * 2) * g_unk0x008954d8;
	float x = (letter->unk0x18 - f) * g_unk0x008954d4 + c;
	float y = (letter->unk0x1c - (float) (unsigned int) a->unk0x08 - f) * g_unk0x008954d8 + d;
	float u0 = letter->unk0x00;
	float v0 = letter->unk0x04;
	float u1 = letter->unk0x08;
	float v1 = letter->unk0x0c;
	int left = (int) x;
	int right = (int) (x + width);
	int top = (int) y;
	int bottom = (int) (y + height);
	// Not in the original: a wide picture goes on at both sides.
	int side = PlatformSide(g_unk0x00976738);
	int end = g_unk0x00976738 + side;

	if (right < -side || bottom < 0 || left >= end || top >= g_unk0x0097673c)
		return;
	if (left < -side) {
		u0 = u0 - (u1 - u0) * (left + side) / width;
		left = -side;
	}
	if (top < 0) {
		v0 = v0 - (v1 - v0) * top / height;
		top = 0;
	}
	if (right >= end) {
		u1 = u1 + (u1 - u0) * (end - right) / width;
		right = end;
	}
	if (bottom >= g_unk0x0097673c) {
		v1 = v1 + (v1 - v0) * (g_unk0x0097673c - bottom) / height;
		bottom = g_unk0x0097673c;
	}
	corners[0].unk0x00 = (float) left;
	corners[0].unk0x04 = (float) top;
	corners[0].unk0x08 = e;
	corners[0].unk0x0c = 1.0f;
	corners[0].unk0x10 = g_unk0x0097a208.unk0x00;
	corners[0].unk0x14 = u0;
	corners[0].unk0x18 = 1.0f - v0;
	corners[1].unk0x00 = (float) right;
	corners[1].unk0x04 = (float) top;
	corners[1].unk0x08 = e;
	corners[1].unk0x0c = 1.0f;
	corners[1].unk0x10 = g_unk0x0097a208.unk0x04;
	corners[1].unk0x14 = u1;
	corners[1].unk0x18 = 1.0f - v0;
	corners[2].unk0x00 = (float) right;
	corners[2].unk0x04 = (float) bottom;
	corners[2].unk0x08 = e;
	corners[2].unk0x0c = 1.0f;
	corners[2].unk0x10 = g_unk0x0097a208.unk0x08;
	corners[2].unk0x14 = u1;
	corners[2].unk0x18 = 1.0f - v1;
	corners[3].unk0x00 = (float) left;
	corners[3].unk0x04 = (float) bottom;
	corners[3].unk0x08 = e;
	corners[3].unk0x0c = 1.0f;
	corners[3].unk0x10 = g_unk0x0097a208.unk0x0c;
	corners[3].unk0x14 = u0;
	corners[3].unk0x18 = 1.0f - v1;
	FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1, corners, 4, 0));
}

// FUNCTION: ISLAND2 0x0040ee10
int FUN_0040ee10(int a, int b, const char* c, ...)
{
	unsigned char text[256];
	unsigned char* p;
	unsigned char letter;
	unsigned char next;
	struct sUnk0040e990* font;
	int old;
	va_list args;

	if (!g_unk0x0097a238)
		FUN_0040ed70(0, -1.0f, 0);
	font = g_unk0x0097a234;
	old = FUN_00407df0();
	if (IsEnglishEdition()) {
		g_unk0x008954d4 = g_unk0x00976738 * (1.0f / 640.0f);
		g_unk0x008954d8 = g_unk0x0097673c * (1.0f / 480.0f);
	}
	if (FUN_00407df0())
		FUN_00407db0(0);
	va_start(args, c);
	vsprintf((char*) text, c, args);
	FUN_0040e260(font->unk0x04);
	FUN_0040e270(font->unk0x00);
	FUN_00407ba0(18);
	letter = text[0];
	if (letter >= 0xe0)
		letter -= 0x20;
	for (p = text; *p; p++) {
		if (letter == 0xa9) {
			FUN_0040f2d0(font, 'O', (float) a, (float) b, 0.0001f, 3.0f);
			FUN_0040f2d0(font, 'c', (float) a, (float) b, 0.0001f, -3.0f);
		} else if (letter == 0x9c && !IsEnglishEdition()) {
			// The German program writes O and E for this letter.
			FUN_0040f2d0(font, 'O', (float) a, (float) b, 0.0001f, 0.0f);
			a = (int) (font->unk0x10[font->unk0x14['O'] * font->unk0x0c + font->unk0x14[letter]] * g_unk0x008954d4 * 0.5f + a);
			letter = 'E';
			FUN_0040f2d0(font, letter, (float) a, (float) b, 0.0001f, 0.0f);
		} else {
			FUN_0040f2d0(font, letter, (float) a, (float) b, 0.0001f, 0.0f);
		}
		next = p[1];
		if (next >= 0xe0)
			next -= 0x20;
		a = (int) (a + font->unk0x10[font->unk0x14[letter] * font->unk0x0c + font->unk0x14[next]] * g_unk0x008954d4);
		letter = next;
	}
	FUN_00407db0(old);
	return a;
}

// FUNCTION: ISLAND2 0x0040f5e0
void FUN_0040f5e0(int* a, int* b, int c, const char* d, ...)
{
	unsigned char text[256];
	struct sUnk0040e990* font;
	int i;
	va_list list;

	if (!IsEnglishEdition())
		SetLetterSize(c);
	if (FUN_0040e8c0())
		font = g_unk0x0097a248[0];
	else
		font = g_unk0x0097a248[c];
	va_start(list, d);
	vsprintf((char*) text, d, list);
	*b = (unsigned int) font->unk0x08 * g_unk0x008954d8;
	*a = 0;
	for (i = 0; i < (int) strlen((char*) text); i++)
		*a += font->unk0x10[font->unk0x14[text[i]] * font->unk0x0c + font->unk0x14[text[i + 1]]] * g_unk0x008954d4;
}

// FUNCTION: ISLAND2 0x0040f6d0
int FUN_0040f6d0(int a)
{
	struct sUnk0040e990* font;

	if (!IsEnglishEdition())
		SetLetterSize(a);
	if (FUN_0040e8c0())
		font = g_unk0x0097a248[0];
	else
		font = g_unk0x0097a248[a];
	return (unsigned int) font->unk0x08 * g_unk0x008954d8;
}

// FUNCTION: ISLAND2 0x0040f720
void FUN_0040f720()
{
	int i;

	for (i = 0; i < g_unk0x0097a244; i++) {
		FUN_0041c050(g_unk0x0097a248[i]->unk0x10);
		FUN_0041c050(g_unk0x0097a248[i]);
	}
	FUN_0041c050(g_unk0x0097a248);
	g_unk0x0097a244 = 0;
	g_unk0x0097a248 = NULL;
	g_unk0x0097a23c = 0;
	g_unk0x0097a238 = 0;
}
