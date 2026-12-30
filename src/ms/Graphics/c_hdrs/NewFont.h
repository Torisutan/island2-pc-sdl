#ifndef NEWFONT_H
#define NEWFONT_H

#include "compiler.h"

#define NUM_FONTS 2
#define NUM_COLOURS 11

// A letter of a font.
struct sUnk0040e990Letter {
	float unk0x00;			// u of its left side
	float unk0x04;			// v of its top
	float unk0x08;			// u of its right side
	float unk0x0c;			// v of its bottom
	int unk0x10;			// width
	int unk0x14;			// height
	int unk0x18;			// distance from the left
	int unk0x1c;			// distance from the top
};

// A font, as FUN_0040e990 reads it from its file.
struct sUnk0040e990 {
	int unk0x00;			// its number in g_unk0x008954c8
	int unk0x04;
	int unk0x08;
	int unk0x0c;			// the number of letters
	unsigned char* unk0x10;			// a value for every pair of letters
	unsigned char unk0x14[256];	// the letter of every character
	struct sUnk0040e990Letter unk0x114[1];
};

// The colours of the corners of a letter.
struct sUnk0097a208 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
	int unk0x0c;
};

// GLOBAL: ISLAND2 0x00895418
extern struct sUnk0097a208 g_unk0x00895418[NUM_COLOURS];
// The names of the fonts.
// GLOBAL: ISLAND2 0x008954c8
extern const char* g_unk0x008954c8[NUM_FONTS];
// GLOBAL: ISLAND2 0x008954d0
extern float g_unk0x008954d0;
// GLOBAL: ISLAND2 0x008954d4
extern float g_unk0x008954d4;
// GLOBAL: ISLAND2 0x008954d8
extern float g_unk0x008954d8;
// The colours and the font of the text, set by FUN_0040ed70.
// GLOBAL: ISLAND2 0x0097a208
extern struct sUnk0097a208 g_unk0x0097a208;
// GLOBAL: ISLAND2 0x0097a218
extern int g_unk0x0097a218;
// GLOBAL: ISLAND2 0x0097a22c
extern float g_unk0x0097a22c;
// GLOBAL: ISLAND2 0x0097a234
extern struct sUnk0040e990* g_unk0x0097a234;
// GLOBAL: ISLAND2 0x0097a238
extern int g_unk0x0097a238;
// GLOBAL: ISLAND2 0x0097a21c
extern int g_unk0x0097a21c;
// GLOBAL: ISLAND2 0x0097a220
extern int g_unk0x0097a220[NUM_FONTS];
// The fonts are loaded.
// GLOBAL: ISLAND2 0x0097a23c
extern int g_unk0x0097a23c;
// The fonts, and how many there are.
// GLOBAL: ISLAND2 0x0097a244
extern int g_unk0x0097a244;
// GLOBAL: ISLAND2 0x0097a248
extern struct sUnk0040e990** g_unk0x0097a248;

char FUN_0040e8c0();
struct sUnk0040e990* FUN_0040e990(const char* a);
int FUN_0040eb40(const char* a);
int FUN_0040ebc0(const char* a);
void FUN_0040ed70(unsigned int a, float b, int c);
int FUN_0040ee10(int a, int b, const char* c, ...) LIKE_PRINTF(3, 4);
void FUN_0040f5e0(int* a, int* b, int c, const char* d, ...) LIKE_PRINTF(4, 5);
int FUN_0040f6d0(int a);

// Only in the German program (0x40f340): the large font is smaller there, and its lines hold more letters.
extern float g_fontScale[NUM_FONTS];	// 0x895654
extern float g_lineScale;				// 0x89565c
void MakeLargeFontSmaller(void);
void FUN_0040f720();

#endif
