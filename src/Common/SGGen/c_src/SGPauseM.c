#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "Platform.h"
#include "Material2.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "SGPauseM.h"
#include "GSMS_TXT.h"
#include "MSFMV.h"
#include "SD2d.h"
#include "unk00403e10.h"
#include "unk00404a40.h"
#include "unk00404fb0.h"
#include "unk0040a640.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk00418c80.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk008764c0.h"
#include "Common/CSM/c_hdrs/unk00440fe0.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "PCDBG_File.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\SGPauseM.c"

// The line chosen in a list that scrolls. Evidence: the sum is written out seven times in the code.
#define LINE (g_unk0x00974450.unk0x18 + g_unk0x00974450.unk0x04 / 10 - 1)

// A zone in a menu.
struct sUnk009706b0 {
	char unk0x00[32]; // name of its text
	int unk0x20; // value for variable 5
	int unk0x24; // flags of the line
	int unk0x28; // the variable that says if it can be chosen, or -1
	int unk0x2c; // argument for FUN_00404ba7, or -1
};

struct sUnk00970b28 {
	char unk0x00[32]; // name of its text
	int unk0x20; // value for variable 5
	int unk0x24; // flags of the line
	int unk0x28; // argument for FUN_00404ba7, or -1
};

struct sUnk00970a70 {
	const char* unk0x00; // name of a sound
	const char* unk0x04; // name of its text
};

// GLOBAL: ISLAND2 0x009706a0
int g_unk0x009706a0 = 5;
// GLOBAL: ISLAND2 0x009706a4
int g_unk0x009706a4 = 5;
// GLOBAL: ISLAND2 0x009706a8
int g_unk0x009706a8 = 13;
// GLOBAL: ISLAND2 0x009706b0
struct sUnk009706b0 g_unk0x009706b0[] = {
	{"!LEVBPK", 1, 0, 141, -1},
	{"!LEVIFC", 4, 0, -1, -1},
	{"!LEVWAB", 5, 0, 64, -1},
	{"!LEVBKD", 7, 0, 61, -1},
	{"!LEVJST", 8, 0, 203, -1},
	{"!LEVRGB", 9, 0, 35, -1},
	{"!LEVSSH", 12, 0, 147, -1},
	{"!LEVWAS", 14, 0, 213, -1},
	{"!LEVMMP", 15, 0, 72, -1},
	{"!LEVDSP", 16, 0, 220, -1},
	{"!LEVFSH", 17, 0, 136, -1},
	{"!LEVBIP", 18, 0, 214, -1},
	{"!LEVTRX", 20, 0, 26, -1},
	{"!LEVHAT", 21, 0, 157, -1},
	{"!LEVCNT", 24, 0, 134, -1},
	{"!LEVPAR", 25, 0, 209, -1},
	{"!LEVASB", 26, 0, 68, -1},
	{"!LEVAPO", 30, 0, 67, -1},
	{"!LEVMAP", 28, 0, 63, -1},
	{"!LEVBRP", 29, 0, 207, -1},
};
// GLOBAL: ISLAND2 0x00970a70
struct sUnk00970a70 g_unk0x00970a70[] = {
	{"Z01BPK", "LEVBPK"},
	{"Z02LGIM", "LEVLGI"},
	{"Z05WAB3", "LEVWAB"},
	{"Z07CSI", "LEVCSI"},
	{"Z08BKD2", "LEVBKD"},
	{"Z10RGB", "LEVRGB"},
	{"bbotsM", "LEVLGI"},
	{"ad1T", "LEVPYA"},
	{"Z15SSH", "LEVSSH"},
	{"Z17WAS2", "LEVWAS"},
	{"Z18MMP", "LEVMMP"},
	{"Z21FSH", "LEVFSH"},
	{"carn", "LEVBIP"},
	{"Flying", "LEVTRX"},
	{"Z28HAT", "LEVHAT"},
	{"ad2", "LEVCAI"},
	{"radio", "LEVLGI"},
	{"Z38PAR", "LEVPAR"},
	{"Z41MAP", "LEVMAP"},
	{"ogel", "LEVOGL"},
	{"Z42BRP", "LEVBRP"},
	{"menu", "LEVFRE"},
};
// GLOBAL: ISLAND2 0x00970b20
int g_unk0x00970b20 = 2;
// GLOBAL: ISLAND2 0x00970b24
int g_unk0x00970b24 = 22;
// GLOBAL: ISLAND2 0x00970b28
struct sUnk00970b28 g_unk0x00970b28[] = {
	{"!LEVFRE", 0, 0, -1},
	{"!LEVBPK", 1, 0, -1},
	{"!LEVLGI", 2, 0, 2},
	{"!LEVLGI", 2, 0, 7},
	{"!LEVPPH", 3, 0, -1},
	{"!LEVIFC", 4, 0, -1},
	{"!LEVWAB", 5, 0, 10},
	{"!LEVCSI", 6, 0, 15},
	{"!LEVBKD", 7, 0, 18},
	{"!LEVCSI", 6, 0, 19},
	{"!LEVJST", 8, 0, 23},
	{"!LEVCSI", 6, 0, 24},
	{"!LEVRGB", 9, 0, 26},
	{"!LEVCSI", 6, 0, 28},
	{"!LEVLGI", 2, 0, 30},
	{"!LEVCAI", 10, 2, 33},
	{"!LEVOSD", 11, 0, 34},
	{"!LEVSSH", 12, 0, 35},
	{"!LEVPYA", 13, 0, 36},
	{"!LEVWAS", 14, 0, 37},
	{"!LEVMMP", 15, 0, 39},
	{"!LEVDSP", 16, 0, 41},
	{"!LEVFSH", 17, 0, 42},
	{"!LEVBIP", 18, 0, 46},
	{"!LEVDIP", 19, 2, 47},
	{"!LEVTRX", 20, 0, 48},
	{"!LEVHAT", 21, 0, 49},
	{"!LEVDIP", 19, 2, 50},
	{"!LEVLGI", 2, 0, 52},
	{"!LEVCNT", 24, 0, 59},
	{"!LEVPAR", 25, 0, 60},
	{"!LEVASB", 26, 0, 62},
	{"!LEVAPO", 30, 0, 63},
	{"!LEVOGL", 27, 2, 64},
	{"!LEVMAP", 28, 0, 65},
	{"!LEVBRP", 29, 2, 67},
	{"!LEVLGI", 2, 0, 68},
};
// GLOBAL: ISLAND2 0x00971188
struct sUnk00970b28 g_unk0x00971188[] = {
	{"!LEVPAR", 25, 0, -1},
	{"!LEVLGI", 2, 32, -1},
	{"!LEVPPH", 3, 32, -1},
	{"!LEVBPK", 1, 32, -1},
	{"!LEVIFC", 4, 32, -1},
	{"!LEVWAB", 5, 32, -1},
	{"!LEVCSI", 6, 32, -1},
	{"!LEVBKD", 7, 32, -1},
	{"!LEVJST", 8, 32, -1},
	{"!LEVRGB", 9, 32, -1},
	{"!LEVCAI", 10, 32, -1},
	{"!LEVSSH", 12, 32, -1},
	{"!LEVWAS", 14, 32, -1},
	{"!LEVMMP", 15, 32, -1},
	{"!LEVDSP", 16, 32, -1},
	{"!LEVFSH", 17, 32, -1},
	{"!LEVBIP", 18, 32, -1},
	{"!LEVTRX", 20, 32, -1},
	{"!LEVHAT", 21, 32, -1},
	{"!LEVCNT", 24, 32, -1},
	{"!LEVPAR", 25, 32, -1},
	{"!LEVASB", 26, 32, -1},
	{"!LEVAPO", 30, 32, -1},
	{"!LEVOGL", 27, 32, -1},
	{"!LEVMAP", 28, 32, -1},
	{"!LEVBRP", 29, 32, -1},
};

// GLOBAL: ISLAND2 0x00971600
struct sUnk00971600 g_unk0x00971600[] = {
	{"!Pause", 0, 0, 0},
	{"!PauseM4", 2, 0, 0},
	{"!FELODGAM", 1, 2, 0},
	{"!SAVE", 1, 3, 64},
	{"!OPTIONS", 1, 4, 0},
	{"!LEVPPH", 4, 17, 0},
	{"!FEQUIT", 1, 1, 0},
};
// GLOBAL: ISLAND2 0x00971818
struct sUnk00971600 g_unk0x00971818[] = {
	{"!Pause", 0, 0, 0},
	{"!PauseM4", 2, 0, 0},
	{"!FELODGAM", 1, 2, 0},
	{"!PauseM6", 9, 1, 128},
	{"!PauseM7", 9, 15, 128},
	{"!OPTIONS", 1, 4, 0},
	{"!FEQUIT", 1, 1, 0},
};
// GLOBAL: ISLAND2 0x00971a30
struct sUnk00971600 g_unk0x00971a30[] = {
	{"!Pause", 0, 0, 0},
	{"!PauseM4", 2, 0, 0},
	{"!FELODGAM", 1, 2, 0},
	{"!PauseM6", 9, 1, 128},
	{"!OPTIONS", 1, 4, 0},
	{"!FEQUIT", 1, 1, 0},
};
// GLOBAL: ISLAND2 0x00971bf8
struct sUnk00971600 g_unk0x00971bf8[] = {
	{"!Pause", 0, 0, 0},
	{"!PauseM4", 2, 0, 0},
	{"!PauseM6", 9, 1, 128},
	{"!PauseM7", 9, 15, 128},
	{"!FESOUND", 1, 11, 0},
	{"!FEQUIT", 1, 1, 0},
};
// GLOBAL: ISLAND2 0x00971dc0
struct sUnk00971600 g_unk0x00971dc0[] = {
	{"!FEQUIT", 0, 0, 0},
	{"!KeysM2", 2, 1, 0},
	{"!KeysM1", 3, 0, 0},
};
// GLOBAL: ISLAND2 0x00971ea8
struct sUnk00971600 g_unk0x00971ea8[] = {
	{"!FELODGAM", 0, 0, 0},
	{"!FileM1", 9, 20, 0},
	{"!FileM2", 9, 21, 0},
	{"!FileM2", 9, 22, 0},
	{"!FileM2", 9, 23, 0},
	{"!FileM2", 9, 24, 0},
	{"!FileM2", 9, 25, 0},
	{"!FileM2", 9, 26, 0},
	{"!BACK", 2, 1, 0},
};
// GLOBAL: ISLAND2 0x00972158
struct sUnk00971600 g_unk0x00972158[] = {
	{"!SAVE", 0, 0, 0},
	{"!FileM1", 9, 30, 0},
	{"!FileM2", 9, 31, 0},
	{"!FileM2", 9, 32, 0},
	{"!FileM2", 9, 33, 0},
	{"!FileM2", 9, 34, 0},
	{"!FileM2", 9, 35, 0},
	{"!FileM2", 9, 36, 0},
	{"!BACK", 2, 1, 0},
};
// GLOBAL: ISLAND2 0x00972408
struct sUnk00971600 g_unk0x00972408[] = {
	{"!OPTIONS", 0, 0, 0},
	{"!FECONTRL", 1, 9, 0},
	{"!FEGRAPHC", 1, 10, 0},
	{"!FESOUND", 1, 11, 0},
	{"!FECUTSCE", 1, 12, 0},
	{"!BACK", 2, 0, 0},
};
// GLOBAL: ISLAND2 0x009725d0
struct sUnk00971600 g_unk0x009725d0[] = {
	{"!MAINMENU", 0, 0, 0},
	{"!FESTART", 1, 6, 0},
	{"!OPTIONS", 1, 4, 0},
	{"!CREDITS", 4, 2, 0},
	{"!FEQUIT", 1, 1, 0},
	{"Debug", 1, 17, 0},
};
// GLOBAL: ISLAND2 0x00972798
struct sUnk00971600 g_unk0x00972798[] = {
	{"!MAINMENU", 0, 0, 0},
	{"!FESTART", 1, 26, 0},
	{"!FECREDIT", 4, 2, 0},
	{"!FESOUND", 1, 11, 0},
	{"!FEQUIT", 1, 1, 0},
};
// GLOBAL: ISLAND2 0x00972918
struct sUnk00971600 g_unk0x00972918[] = {
	{"!FESTART", 0, 0, 0},
	{"!FENEWGAM", 4, 3, 0},
	{"!FELODGAM", 1, 2, 0},
	{"!FEERAGAM", 1, 8, 0},
	{"!BACK", 2, 0, 0},
};
// GLOBAL: ISLAND2 0x00972a98
struct sUnk00971600 g_unk0x00972a98[] = {
	{"!FENEWGAM", 0, 0, 0},
	{"!FileM1", 4, 3, 0},
	{"!FileM1", 4, 4, 0},
	{"!FileM1", 4, 5, 0},
	{"!FileM1", 4, 6, 0},
	{"!FileM1", 4, 7, 0},
	{"!FileM1", 4, 8, 0},
	{"!FileM1", 4, 9, 0},
	{"!BACK", 2, 1, 0},
};
// GLOBAL: ISLAND2 0x00972d48
struct sUnk00971600 g_unk0x00972d48[] = {
	{"!FEERAGAM", 0, 0, 0},
	{"!FileM1", 9, 40, 0},
	{"!FileM1", 9, 41, 0},
	{"!FileM1", 9, 42, 0},
	{"!FileM1", 9, 43, 0},
	{"!FileM1", 9, 44, 0},
	{"!FileM1", 9, 45, 0},
	{"!FileM1", 9, 46, 0},
	{"!BACK", 2, 1, 0},
};
// GLOBAL: ISLAND2 0x00972ff8
struct sUnk00971600 g_unk0x00972ff8[] = {
	{"!FECONTRL", 0, 0, 0},
	{"!FEKEYS", 1, 13, 0},
	{"!CtrlM2", 5, 1, 0},
	{"!FEMOUSEN", 6, 50, 0},
	{"!BACK", 2, 1, 0},
};
// GLOBAL: ISLAND2 0x00973178
struct sUnk00971600 g_unk0x00973178[] = {
	{"!FEGRAPHC", 0, 0, 0},
	{"!FOG", 6, 50, 0},
	{"!GraphM1", 5, 1, 0},
	{"!FEGRAPHC", 1, 28, 0},
	{"!FERESOLN", 1, 14, 0},
	{"!BACK", 2, 1, 0},
};
// GLOBAL: ISLAND2 0x00973340
struct sUnk00971600 g_unk0x00973340[] = {
	{"!FESOUND", 0, 0, 0},
	{"!FEMUSVOL", 6, 50, 0},
	{"!FESNDVOL", 6, 50, 0},
	{"!FESPCVOL", 6, 50, 0},
	{"!BACK", 2, 1, 0},
};
// GLOBAL: ISLAND2 0x009734c0
struct sUnk00971600 g_unk0x009734c0[] = {
	{"!FECUTSCE", 0, 0, 0},
	{"!FESPEECH", 5, 1, 0},
	{"!FESUBTLE", 5, 1, 0},
	{"!BACK", 2, 1, 0},
};
// GLOBAL: ISLAND2 0x009735f0
struct sUnk00971600 g_unk0x009735f0[] = {
	{"!FEKEYS", 0, 0, 0},
	{"Key XX", 7, 1, 0},
	{"!KeysM1", 2, 1, 0},
	{"!KeysM2", 2, 0, 0},
};
// GLOBAL: ISLAND2 0x00973720
struct sUnk00971600 g_unk0x00973720[] = {
	{"!FERESOLN", 0, 0, 0},
	{"Mode1", 2, 1, 0},
	{"!BACK", 2, 0, 0},
};
// GLOBAL: ISLAND2 0x00973808
struct sUnk00971600 g_unk0x00973808[] = {
	{"!FEGRAPHC", 0, 0, 0},
	{"Mode1", 2, 1, 0},
	{"!BACK", 2, 0, 0},
};
// GLOBAL: ISLAND2 0x009738f0
struct sUnk00971600 g_unk0x009738f0[] = {
	{"!FEEXIT", 0, 0, 0},
	{"!KeysM1", 4, 16, 0},
	{"!EndGameM2", 4, 15, 0},
};
// GLOBAL: ISLAND2 0x009739d8
struct sUnk00971600 g_unk0x009739d8[] = {
	{"!MCDESCCOMP", 0, 0, 0},
	{"!CONTINUE", 4, 16, 0},
	{"!EndGame2M2", 4, 15, 0},
};
// GLOBAL: ISLAND2 0x00973ac0
struct sUnk00971600 g_unk0x00973ac0[] = {
	{"!PPHSUBGAME", 0, 0, 0},
	{"Test", 4, 0, 0},
	{"!BACK", 2, 0, 0},
};
// GLOBAL: ISLAND2 0x00973ba8
struct sUnk00971600 g_unk0x00973ba8[] = {
	{"!EndGame3M0", 0, 0, 0},
	{"!EndGame3M2", 4, 15, 0},
	{"!EndGame3M1", 4, 1, 0},
};
// GLOBAL: ISLAND2 0x00973c90
struct sUnk00971600 g_unk0x00973c90[] = {
	{"", 0, 0, 0},
	{"!EndGameM2", 2, 0, 0},
	{"!KeysM1", 10, 0, 0},
};
// GLOBAL: ISLAND2 0x00973d78
struct sUnk00971600 g_unk0x00973d78[] = {
	{"!PPHM0", 0, 0, 0},
	{"!PPHSUBGAME", 1, 24, 0},
	{"!PPHSOUND", 1, 23, 0},
	{"!PPHMOVIES", 1, 22, 0},
	{"!BACK", 2, 0, 0},
};
// GLOBAL: ISLAND2 0x00973ef8
struct sUnk00971600 g_unk0x00973ef8[] = {
	{"!PPHMOVIES", 0, 0, 0},
	{"@ 1!PPHMOVIES", 4, 18, 0},
	{"@ 2!PPHMOVIES", 4, 19, 0},
	{"!BACK", 2, 0, 0},
};
// GLOBAL: ISLAND2 0x00974028
struct sUnk00971600 g_unk0x00974028[] = {
	{"!PPHSOUND", 0, 0, 0},
	{"Test", 4, 0, 0},
	{"!BACK", 2, 0, 0},
};
// GLOBAL: ISLAND2 0x00974110
struct sUnk00971600 g_unk0x00974110[] = {
	{"!PPHSUBGAME", 0, 0, 0},
	{"Test", 4, 0, 0},
	{"!BACK", 2, 0, 0},
};

// GLOBAL: ISLAND2 0x009741f8
struct sUnk009741f8 g_unk0x009741f8[] = {
	{0, 5, g_unk0x009725d0, NULL, 0},
	{0, 3, g_unk0x00971dc0, NULL, 2},
	{0, 9, g_unk0x00971ea8, FUN_0086bb2e, 1},
	{0, 9, g_unk0x00972158, FUN_0086bb2e, 1},
	{0, 6, g_unk0x00972408, NULL, 0},
	{0, 7, g_unk0x00971600, FUN_0086bfbd, 0},
	{0, 5, g_unk0x00972918, NULL, 1},
	{0, 9, g_unk0x00972a98, FUN_0086bbb3, 1},
	{0, 9, g_unk0x00972d48, FUN_0086bb2e, 1},
	{0, 5, g_unk0x00972ff8, NULL, 0},
	{0, 6, g_unk0x00973178, FUN_0086bc7c, 0},
	{0, 5, g_unk0x00973340, FUN_0086bf81, 0},
	{0, 4, g_unk0x009734c0, NULL, 0},
	{1, 4, g_unk0x009735f0, FUN_0086bcf7, 0},
	{1, 3, g_unk0x00973720, FUN_0086bc38, 0},
	{0, 3, g_unk0x009738f0, NULL, 2},
	{0, 3, g_unk0x009739d8, NULL, 2},
	{1, 3, g_unk0x00973ac0, FUN_0086bee7, 1},
	{0, 7, g_unk0x00971818, NULL, 0},
	{0, 3, g_unk0x00973ba8, NULL, 2},
	{0, 3, g_unk0x00973c90, FUN_0086baa0, 2},
	{0, 5, g_unk0x00973d78, NULL, 0},
	{0, 4, g_unk0x00973ef8, FUN_0086bd4c, 0},
	{1, 3, g_unk0x00974028, FUN_0086bd92, 0},
	{1, 3, g_unk0x00974110, FUN_0086bded, 0},
	{0, 5, g_unk0x00972798, NULL, 0},
	{1, 3, g_unk0x00973ac0, FUN_0086bf34, 1},
	{0, 6, g_unk0x00971bf8, NULL, 0},
	{1, 3, g_unk0x00973808, FUN_0086bcb8, 0},
	{0, 6, g_unk0x00971a30, NULL, 0},
};
struct sUnk0086ce26 g_unk0x00974450 = {0, 1, 0, 0, 0, 0, 0, -1, 20, {{0, 0}}, g_unk0x009741f8};

// GLOBAL: ISLAND2 0x05de1c78
class cUnk860c80* g_unk0x05de1c78;
// GLOBAL: ISLAND2 0x05de1c88
int g_unk0x05de1c88;

// FUNCTION: ISLAND2 0x0086baa0
int FUN_0086baa0(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	if (c == 0 && a->unk0x08 > 0) {
		sprintf(b->unk0x00, "%s", a->unk0x64[a->unk0x24[a->unk0x08 - 1].unk0x00].unk0x08->unk0x00);
		if (!stricmp(b->unk0x00, "!PAUSE"))
			sprintf(b->unk0x00, "%s", a->unk0x64[a->unk0x24[a->unk0x08 - 1].unk0x00].unk0x08[a->unk0x24[a->unk0x08 - 1].unk0x04].unk0x00);
	}
	return -1;
}

// FUNCTION: ISLAND2 0x0086bb2e
int FUN_0086bb2e(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	if (c <= 0)
		return -1;
	if (c > 7)
		return -1;
	if (FUN_00441102()) {
		sprintf(b->unk0x00, IsEnglishEdition() ? "<Disabled>" : "<-------->");
		b->unk0x40 = 0;
		b->unk0x48 = 32;
	}
	else {
		sprintf(b->unk0x00, "%s", FUN_00414b24(c - 1, a->unk0x70));
		b->unk0x40 = 9;
		b->unk0x48 = 0;
	}
	return -1;
}

// FUNCTION: ISLAND2 0x0086bbb3
int FUN_0086bbb3(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	if (c <= 0)
		return -1;
	if (c > 7)
		return -1;
	if (FUN_00441102()) {
		sprintf(b->unk0x00, IsEnglishEdition() ? "<Disabled>" : "<-------->");
		b->unk0x40 = 0;
		b->unk0x48 = 32;
	}
	else {
		sprintf(b->unk0x00, "%s", FUN_00414b24(c - 1, a->unk0x70));
		b->unk0x40 = 4;
		b->unk0x48 = 0;
	}
	return -1;
}

// FUNCTION: ISLAND2 0x0086bc38
int FUN_0086bc38(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	if (d == -1)
		return -1;
	g_unk0x009706a0 = FUN_004060b0(d, b->unk0x00, g_unk0x05de1c88);
	b->unk0x44 = d + 256;
	return g_unk0x009706a0 - d - 1;
}

// FUNCTION: ISLAND2 0x0086bc7c
int FUN_0086bc7c(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	if (c == 3) {
		if (FUN_00406060(g_unk0x05de1c88, b->unk0x00) == 1)
			b->unk0x48 = 32;
		else
			b->unk0x48 = 0;
	}
	return -1;
}

// FUNCTION: ISLAND2 0x0086bcb8
int FUN_0086bcb8(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	if (d == -1)
		return -1;
	g_unk0x009706a4 = FUN_00406060(d, b->unk0x00);
	b->unk0x44 = d + 512;
	return g_unk0x009706a4 - d - 1;
}

// FUNCTION: ISLAND2 0x0086bcf7
int FUN_0086bcf7(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	struct sUnk0089e190* key;

	if (d == -1)
		return -1;
	key = FUN_00420142(d);
	b->unk0x44 = key->unk0x24;
	b->unk0x48 = key->unk0x20;
	sprintf(b->unk0x00, "%s", key->unk0x00);
	return g_unk0x009706a8 - d - 1;
}

// FUNCTION: ISLAND2 0x0086bd4c
int FUN_0086bd4c(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	if (d != -1)
		return -1;
	if (c == 2) {
		if (FUN_00411495(88) >= 68)
			b->unk0x48 = 0;
		else
			b->unk0x48 = 32;
	}
	return g_unk0x00970b20 - d - 1;
}

// FUNCTION: ISLAND2 0x0086bd92
int FUN_0086bd92(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	char* text;

	if (d == -1)
		return -1;
	text = FUN_004217a0(a->unk0x70, g_unk0x00970a70[d].unk0x04);
	sprintf(b->unk0x00, "%s", text);
	b->unk0x44 = (intptr_t) g_unk0x00970a70[d].unk0x00;
	return g_unk0x00970b24 - d - 1;
}

// FUNCTION: ISLAND2 0x0086bded
int FUN_0086bded(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	int count = sizeof(g_unk0x009706b0) / sizeof(g_unk0x009706b0[0]);

	if (d == -1)
		return -1;
	sprintf(b->unk0x00, "%s", g_unk0x009706b0[d].unk0x00);
	if (g_unk0x009706b0[d].unk0x28 == -1) {
		b->unk0x48 = g_unk0x009706b0[d].unk0x24;
		if (d == 1 && (FUN_00411495(88) < 7 || FUN_00411495(88) > 10))
			b->unk0x48 = 0;
		else
			b->unk0x48 = 32;
	}
	else if (d == 0 && (FUN_00411495(88) < 7 || FUN_00411495(88) > 51))
		b->unk0x48 = 0;
	else if (FUN_00411495(g_unk0x009706b0[d].unk0x28))
		b->unk0x48 = 0;
	else
		b->unk0x48 = 32;
	return count - d - 1;
}

// FUNCTION: ISLAND2 0x0086bee7
int FUN_0086bee7(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	int count = sizeof(g_unk0x00970b28) / sizeof(g_unk0x00970b28[0]);

	if (d == -1)
		return -1;
	sprintf(b->unk0x00, "%s", g_unk0x00970b28[d].unk0x00);
	b->unk0x48 = g_unk0x00970b28[d].unk0x24;
	return count - d - 1;
}

// FUNCTION: ISLAND2 0x0086bf34
int FUN_0086bf34(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	int count = sizeof(g_unk0x00971188) / sizeof(g_unk0x00971188[0]);

	if (d == -1)
		return -1;
	sprintf(b->unk0x00, "%s", g_unk0x00971188[d].unk0x00);
	b->unk0x48 = g_unk0x00971188[d].unk0x24;
	return count - d - 1;
}

// FUNCTION: ISLAND2 0x0086bf81
int FUN_0086bf81(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	int* option;

	if (c == 3) {
		option = FUN_004040cc(2);
		if (*option)
			b->unk0x48 = 0;
		else
			b->unk0x48 = 32;
	}
	return -1;
}

// Unused space: 4 bytes, here unused.
// FUNCTION: ISLAND2 0x0086bfbd
int FUN_0086bfbd(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d)
{
	int unused;

	if (!strcmp(b->unk0x00, "!LEVPPH")) {
		if (FUN_00411495(88) < 4)
			b->unk0x48 = 32;
		else if (FUN_00441102())
			b->unk0x48 = 32;
		else
			b->unk0x48 = 0;
	}
	return -1;
}

// FUNCTION: ISLAND2 0x0086c017
void FUN_0086c017()
{
	g_unk0x009741f8[0].unk0x04 = 6;
}

// FUNCTION: ISLAND2 0x0086c026
int FUN_0086c026(const char* a)
{
	int first = FUN_0042b6c0();
	int list;
	int i;
	int* numbers;
	int num;

	FUN_0042b4d0(a, "Text.opt");
	num = FUN_0042b6c0();
	numbers = (int*) FUN_0041c028((num - first + 1) * sizeof(int), 1, FILE_NAME, 793);
	for (i = 0; i < num - first; i++)
		numbers[i] = i - (num - first);
	list = FUN_0042b490(num - first, numbers);
	FUN_0041c050(numbers);
	return list;
}

// FUNCTION: ISLAND2 0x0086c0ce
void FUN_0086c0ce()
{
	int newWidth;
	int newHeight;

	FUN_0041df20(&g_unk0x0089974c, &g_unk0x00899750, &newWidth, &newHeight);
	g_unk0x00974450.unk0x68 = FUN_00424886("data/fonts/main/main");
	g_unk0x00974450.unk0x6c = FUN_00424886("data/fonts/menu/menu");
	g_unk0x00974450.unk0x70 = FUN_00421226("_data/messages/FE/English/frontend.str");
	g_unk0x009cc4e8 = FUN_00421226("_data/messages/FE/English/pause.str");
	g_unk0x009cc4ec = FUN_00421226("_data/messages/FE/English/ifc.str");
	g_unk0x00974450.unk0x74 = FUN_0086c026("_data/menu/mOverlays/");
	if (PlatformShowsLevels())
		FUN_0086c017();
	FUN_0044a990();
}

// FUNCTION: ISLAND2 0x0086c163
void FUN_0086c163()
{
	FUN_004216f7(g_unk0x00974450.unk0x70);
	FUN_004216f7(g_unk0x009cc4e8);
	FUN_004216f7(g_unk0x009cc4ec);
	g_unk0x009cc4e8 = g_unk0x00974450.unk0x70 = NULL;
}

// Unused space: 4 bytes, here dummy2.
// FUNCTION: ISLAND2 0x0086c1b4
int FUN_0086c1b4(int a, intptr_t b, int c)
{
	int dummy2;
	int newH;
	int newW;
	int height;
	int status;
	int retVal = 0;
	int* option;

	switch (a) {
	case 2:
		if (c == 13) {
			if (b == 1)
				FUN_004040ef();
			else
				FUN_0042023e();
		}
		if (c == 4)
			FUN_004040ef();
		if (b & 512) {
			g_unk0x05de1c88 = b & 511;
			FUN_004061a0(0, g_unk0x05de1c88);
			FUN_0041df20(&g_unk0x0089974c, &g_unk0x00899750, &newW, &height);
		}
		if (b & 256) {
			FUN_004061a0(b & 255, g_unk0x05de1c88);
			FUN_0041df20(&g_unk0x0089974c, &g_unk0x00899750, &newW, &newH);
		}
		break;
	case 4:
		retVal = 1;
		if (b == 1)
			retVal = -3;
		if (b == 17) {
			FUN_004114b7(5, 3);
			FUN_004114b7(11, 0);
		}
		if (b == 15)
			retVal = -2;
		if (b >= 3 && b <= 9) {
			if (FUN_00414819(b - 20))
				retVal = -3;
			FUN_0041178a();
			FUN_004114b7(5, 2);
		}
		if (b >= 20 && b <= 26) {
			status = FUN_00413ad9(b - 20);
			switch (status) {
			case 0:
				retVal = 0;
				break;
			case 2:
				retVal = -3;
				break;
			case 1:
				FUN_0041a64e(-1);
				break;
			}
		}
		if (b >= 30 && b <= 36) {
			if (!FUN_0041484f(b - 30))
				retVal = 0;
		}
		if (b >= 40 && b <= 46) {
			if (!FUN_0041487e(b - 40))
				retVal = 0;
		}
		break;
	case 5:
		if (g_unk0x00974450.unk0x00 == 12) {
			if (g_unk0x00974450.unk0x04 == 1) {
				option = FUN_004040cc(2);
				*option = b;
				option = FUN_004040cc(3);
				if (*option == 0 && b == 0) {
					*option = 1;
					g_unk0x00974450.unk0x64[12].unk0x08[2].unk0x44 = 1;
				}
			}
			if (g_unk0x00974450.unk0x04 == 2) {
				option = FUN_004040cc(3);
				*option = b;
				option = FUN_004040cc(2);
				if (*option == 0 && b == 0) {
					*option = 1;
					g_unk0x00974450.unk0x64[12].unk0x08[1].unk0x44 = 1;
				}
			}
			FUN_004114b7(9, g_unk0x00974450.unk0x64[12].unk0x08[1].unk0x44);
			FUN_004114b7(0, g_unk0x00974450.unk0x64[12].unk0x08[2].unk0x44);
		}
		if (g_unk0x00974450.unk0x00 == 10 && g_unk0x00974450.unk0x04 == 2) {
			option = FUN_004040cc(18);
			*option = b;
			FUN_0040a850(b);
		}
		if (g_unk0x00974450.unk0x00 == 9 && g_unk0x00974450.unk0x04 == 2) {
			option = FUN_004040cc(19);
			*option = b;
			g_unk0x0089e18c = b;
		}
		break;
	case 6:
		switch (g_unk0x00974450.unk0x00) {
		case 11:
			switch (g_unk0x00974450.unk0x04) {
			case 1:
				option = FUN_004040cc(0);
				*option = b;
				FUN_00429f70(b);
				break;
			case 2:
				option = FUN_004040cc(1);
				*option = b;
				FUN_00429e20(b);
				break;
			case 3:
				option = FUN_004040cc(22);
				*option = b;
				FUN_0041dd01(8, -1);
				break;
			}
			break;
		case 9:
			switch (g_unk0x00974450.unk0x04) {
			case 3:
				option = FUN_004040cc(20);
				*option = b;
				break;
			}
			break;
		case 10:
			if (g_unk0x00974450.unk0x04 == 1) {
				option = FUN_004040cc(21);
				*option = b;
				FUN_00407ff0();
			}
			break;
		}
		break;
	case 8:
		FUN_00420152(g_unk0x00974450.unk0x18 + g_unk0x00974450.unk0x04 / 10 - 1, b);
		break;
	case 3:
		retVal = -1;
		break;
	}
	if (retVal == -3)
		FUN_004114b7(11, 0);
	return retVal;
}

// Unused space: 8 bytes, here spare1 and spare3.
// FUNCTION: ISLAND2 0x0086c665
int FUN_0086c665(int a, intptr_t b, int c, int d)
{
	char save;
	char pageNo;
	char top;
	char spare1;
	char state;
	char spare3;
	char line;

	switch (a) {
	case 4:
		switch (g_unk0x00974450.unk0x00) {
		case 22:
			OutputDebugString("Shutdown 1");
			FUN_0041dce3();
			if (b == 18) {
				FUN_00405c20();
				OutputDebugString("Start movie 1");
				FUN_0081c670("IntroFMV.mpg");
				FUN_00405c40();
				FUN_00408000();
			}
			else if (b == 19) {
				FUN_00405c20();
				OutputDebugString("Start movie 2");
				FUN_0081c670("OutroFMV.mpg");
				FUN_00405c40();
				FUN_00408000();
			}
			OutputDebugString("Startup 1");
			FUN_0041dcd4();
			break;
		case 24:
			FUN_004114b7(5, g_unk0x009706b0[LINE].unk0x20);
			if (g_unk0x009706b0[LINE].unk0x2c >= 0) {
				FUN_00404ba7(g_unk0x009706b0[LINE].unk0x2c);
				FUN_004114b7(288, 3);
			}
			FUN_004114b7(11, 1);
			save = 1;
			pageNo = g_unk0x00974450.unk0x00;
			line = g_unk0x00974450.unk0x04;
			top = g_unk0x00974450.unk0x18;
			state = FUN_00411495(163);
			FUN_004114b7(77, (pageNo & 127) | ((save & 1) << 7) | (line << 8) | (top << 16) | (state << 24));
			d = 1;
			return d;
		case 23:
			FUN_00429f20();
			g_unk0x05de1c78 = FUN_00429eb0((char*) b);
			FUN_00429ee0(g_unk0x05de1c78);
			break;
		}
		break;
	}
	return d;
}

// FUNCTION: ISLAND2 0x0086c855
void FUN_0086c855()
{
	int* option;

	option = FUN_004040cc(0);
	g_unk0x00974450.unk0x64[11].unk0x08[1].unk0x44 = *option;
	option = FUN_004040cc(1);
	g_unk0x00974450.unk0x64[11].unk0x08[2].unk0x44 = *option;
	option = FUN_004040cc(22);
	g_unk0x00974450.unk0x64[11].unk0x08[3].unk0x44 = *option;
	option = FUN_004040cc(2);
	*option = FUN_00411495(9);
	g_unk0x00974450.unk0x64[12].unk0x08[1].unk0x44 = *option;
	option = FUN_004040cc(3);
	*option = FUN_00411495(0);
	g_unk0x00974450.unk0x64[12].unk0x08[2].unk0x44 = *option;
	option = FUN_004040cc(18);
	g_unk0x00974450.unk0x64[10].unk0x08[2].unk0x44 = *option;
	option = FUN_004040cc(21);
	g_unk0x00974450.unk0x64[10].unk0x08[1].unk0x44 = *option;
	option = FUN_004040cc(19);
	g_unk0x00974450.unk0x64[9].unk0x08[2].unk0x44 = *option;
	option = FUN_004040cc(20);
	g_unk0x00974450.unk0x64[9].unk0x08[3].unk0x44 = *option;
}

// FUNCTION: ISLAND2 0x0086c9bc
int FUN_0086c9bc(int* a, int b, int c)
{
	int event;
	int sel;
	int retVal = 0;
	intptr_t value;

	if (g_unk0x00974450.unk0x1c == -1) {
		if (c == 0)
			g_unk0x00974450.unk0x00 = 5;
		else if (c == 1)
			g_unk0x00974450.unk0x00 = 18;
		else
			g_unk0x00974450.unk0x00 = 29;
		g_unk0x00974450.unk0x04 = 1;
		g_unk0x00974450.unk0x08 = 0;
		g_unk0x00974450.unk0x0c = 0;
		g_unk0x00974450.unk0x14 = 0;
		g_unk0x00974450.unk0x20 = 20;
		FUN_0086c855();
		FUN_004114b7(10, 1);
		g_unk0x00974450.unk0x1c = 0;
		return 0;
	}
	event = FUN_004187d5(&g_unk0x00974450, &value, &sel, b);
	retVal = FUN_0086c1b4(event, value, sel);
	switch (event) {
	case 2:
		if (sel == -1)
			retVal = 1;
		break;
	}
	if (retVal) {
		FUN_004114b7(10, 0);
		g_unk0x00974450.unk0x1c = -1;
		*a = g_unk0x05de1e0c;
	}
	return retVal;
}

// FUNCTION: ISLAND2 0x0086cacd
int FUN_0086cacd(int* a, int b)
{
	int event;
	int sel;
	int retVal = 0;
	intptr_t value;

	if (g_unk0x00974450.unk0x1c == -1) {
		g_unk0x00974450.unk0x00 = 0;
		g_unk0x00974450.unk0x04 = 1;
		g_unk0x00974450.unk0x08 = 0;
		g_unk0x00974450.unk0x0c = 0;
		g_unk0x00974450.unk0x14 = 0;
		g_unk0x00974450.unk0x20 = 20;
		FUN_0086c855();
		g_unk0x00974450.unk0x1c = 0;
		return 0;
	}
	event = FUN_004187d5(&g_unk0x00974450, &value, &sel, b);
	retVal = FUN_0086c1b4(event, value, sel);
	switch (event) {
	case 4:
		if (value == 2) {
			retVal = -4;
			break;
		}
		switch (g_unk0x00974450.unk0x00) {
		case 17:
			FUN_004114b7(5, g_unk0x00970b28[LINE].unk0x20);
			if (g_unk0x00970b28[LINE].unk0x28 >= 0) {
				FUN_00404ba7(g_unk0x00970b28[LINE].unk0x28);
				FUN_004114b7(288, 3);
			}
			FUN_004114b7(11, 0);
			retVal = 1;
			return retVal;
		case 26:
			FUN_004114b7(5, g_unk0x00971188[LINE].unk0x20);
			if (g_unk0x00971188[LINE].unk0x28 >= 0) {
				FUN_00404ba7(g_unk0x00971188[LINE].unk0x28);
				FUN_004114b7(288, 3);
			}
			FUN_004114b7(11, 1);
			retVal = 1;
			return retVal;
		}
		break;
	}
	if (retVal)
		g_unk0x00974450.unk0x1c = -1;
	return retVal;
}

// FUNCTION: ISLAND2 0x0086ccff
void FUN_0086ccff()
{
	FUN_00418c3a(&g_unk0x00974450);
}

// FUNCTION: ISLAND2 0x0086cd11
int FUN_0086cd11(int* a, int b, int c)
{
	int sel;
	int retVal = 0;
	intptr_t value;

	if (g_unk0x00974450.unk0x1c == -1) {
		if (c == 1)
			g_unk0x00974450.unk0x00 = 16;
		else if (c == 2)
			g_unk0x00974450.unk0x00 = 19;
		else
			g_unk0x00974450.unk0x00 = 15;
		g_unk0x00974450.unk0x04 = 1;
		g_unk0x00974450.unk0x08 = 0;
		g_unk0x00974450.unk0x0c = 0;
		g_unk0x00974450.unk0x14 = 0;
		g_unk0x00974450.unk0x20 = 20;
		g_unk0x00974450.unk0x1c = 0;
		return 0;
	}
	switch (FUN_004187d5(&g_unk0x00974450, &value, &sel, b)) {
	case 2:
		if (sel == -1)
			retVal = -3;
		break;
	case 4:
		if (value == 16)
			retVal = 1;
		if (value == 1)
			retVal = -3;
		if (value == 15)
			retVal = -2;
		break;
	}
	if (retVal) {
		FUN_004114b7(11, 0);
		g_unk0x00974450.unk0x1c = -1;
		*a = g_unk0x05de1e0c;
	}
	return retVal;
}

// FUNCTION: ISLAND2 0x0086ce26
struct sUnk0086ce26* FUN_0086ce26(int a, int b, struct sUnk00421226* c, int d)
{
	struct sUnk0086ce26* menu = (struct sUnk0086ce26*) FUN_0041c028(sizeof(struct sUnk0086ce26), 1, FILE_NAME, 1345);

	if (a)
		menu->unk0x68 = a;
	else
		menu->unk0x68 = g_unk0x00974450.unk0x68;
	if (b)
		menu->unk0x6c = b;
	else
		menu->unk0x6c = g_unk0x00974450.unk0x6c;
	if (c)
		menu->unk0x70 = c;
	else
		menu->unk0x70 = g_unk0x00974450.unk0x70;
	if (d)
		menu->unk0x74 = d;
	else
		menu->unk0x74 = g_unk0x00974450.unk0x74;
	return menu;
}

// FUNCTION: ISLAND2 0x0086cebc
void FUN_0086cebc(struct sUnk0086ce26* a)
{
	if (a->unk0x70 != g_unk0x00974450.unk0x70)
		FUN_004216f7(a->unk0x70);
	FUN_0041c050(a);
}
