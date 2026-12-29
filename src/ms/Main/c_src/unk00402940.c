// No assert names this file.
#include <windows.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Platform.h"
#include "GSMS_MI.h"
#include "MSFMV.h"
#include "Material2.h"
#include "unk00404fb0.h"
#include "PCDBG_File.h"
#include "SDError.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "SDPad.h"
#include "SDSplit.h"
#include "shutdown.h"
#include "unk00401000.h"
#include "unk00402940.h"
#include "unk00403e10.h"
#include "unk00404210.h"
#include "unk00404d20.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "CrashLog.h"
#include "SDText.h"

// Starts the game.

// The packed archives that are open while the game runs.
// GLOBAL: ISLAND2 0x009754e0
int g_unk0x009754e0[9];

// FUNCTION: ISLAND2 0x00402940
void FUN_00402940()
{
	int i;
	for (i = 0; i < 9; i++)
		FUN_0041c84a(g_unk0x009754e0[i]);
	FUN_00405630();
	_fcloseall();
}

// FUNCTION: ISLAND2 0x00402990
void FUN_00402990(char* cmdLine)
{
	unsigned char nomovie = 0;
	unsigned char safe = 0;
	int argc;
	char buf[256];
	char* argv[32];
	int i;
	char movie_name[128];

	strcpy(buf, cmdLine);
	FUN_00420722(buf, argv, &argc);
	for (i = 0; i < argc; i++) {
		if (argv[i][0] == '/' || argv[i][0] == '-') {
			if (!stricmp(argv[i] + 1, "safe"))
				safe = 1;
			// The original has the variable but no option for it.
			if (!stricmp(argv[i] + 1, "nomovies"))
				nomovie = 1;
		}
	}
	g_unk0x00975d28 = 1;
	FUN_00405640(nomovie, safe);
	FUN_0041f24d(1);
	while (!FUN_00408540()) {
	}
	if (!nomovie) {
		FUN_00405c20();
		sprintf(movie_name, "%sLegoSoftware.mpg", g_unk0x009764d4);
		FUN_0081c6d3(movie_name, g_unk0x00975b90, 0);
		FUN_00405c20();
		sprintf(movie_name, "%sSDLogo.mpg", g_unk0x009764d4);
		FUN_0081c6d3(movie_name, g_unk0x00975b90, 1);
		FUN_00405c20();
		sprintf(movie_name, "%sIntroFMV.mpg", g_unk0x009764d4);
		FUN_0081c6d3(movie_name, g_unk0x00975b90, 1);
		FUN_00405c40();
		g_unk0x00975d28 = 0;
		FUN_00425c10(0);
		FUN_0041dfdd();
		FUN_00404560();
		FUN_00425c10(0);
		FUN_00408000();
		FUN_0041dfdd();
	}
	FUN_0041dcd4();
}

// FUNCTION: ISLAND2 0x00402bac
int FUN_00402bac(char* cmdLine)
{
	char* p;

	FUN_00404170();
	FUN_00403e10();
	FUN_004041c5(FUN_00402940);
	p = GetCommandLine();
	if (*p == '"')
		sscanf(p + 1, "%[^\"]", g_unk0x00975d38);
	else
		sscanf(p, "%[^\"]", g_unk0x00975d38);
	p = strrchr(g_unk0x00975d38, '\\');
	if (p) {
		p[1] = 0;
		_chdir(g_unk0x00975d38);
	}
	// The original has the whole path here. It overflows buffers such as fullPath[80] in FUN_0044120a if the game's folder has a long name.
	strcpy(g_unk0x00975d38, "_Data\\");
	FUN_00420a5b();
	FUN_0041c500(0);
	g_unk0x009754e0[0] = FUN_0041c50d("_data\\BrickMorph.bob");
	g_unk0x009754e0[1] = FUN_0041c50d("_data\\Bricks.bob");
	g_unk0x009754e0[2] = FUN_0041c50d("_data\\Fonts.bob");
	g_unk0x009754e0[3] = FUN_0041c50d("_data\\menu.bob");
	g_unk0x009754e0[4] = FUN_0041c50d("_data\\messages.bob");
	g_unk0x009754e0[5] = FUN_0041c50d("_data\\Overlays.bob");
	g_unk0x009754e0[6] = FUN_0041c50d("_data\\Shadow.bob");
	g_unk0x009754e0[7] = FUN_0041c50d("_data\\SwapText.bob");
	g_unk0x009754e0[8] = FUN_0041c50d("_data\\GENERICBITS.bob");
	FUN_0041c500(1);
	// The German program takes the name in the title from its texts.
	if (!IsEnglishEdition()) {
		struct sUnk00421226* texts = FUN_00421226("_data/messages/FE/English/IFC.str");
		char title[260];

		sprintf(title, "%s (c)2001 LEGO Company", FUN_00421888(texts, "LEVLGI"));
		SetWindowText(g_unk0x00975b90, title);
		FUN_004216f7(texts);
	}
	FUN_00402990(cmdLine);
	FUN_00404d43();
	return 1;
}

// Unused space: 48 bytes, here winClass.
// FUNCTION: ISLAND2 0x00402d3b
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	WNDCLASSEX winClass; // not used
	char line[256];
	int argc;
	char* argv[32];
	unsigned char nomutex = 0;
	int i;
	SECURITY_ATTRIBUTES saAttr;

	StartCrashLog();
	StartTestMode(lpCmdLine);
	strcpy(line, lpCmdLine);
	FUN_00420722(line, argv, &argc);
	for (i = 0; i < argc; i++) {
		if (argv[i][0] == '/' || argv[i][0] == '-') {
			if (!stricmp(argv[i] + 1, "nomutex"))
				nomutex = 1;
		}
	}
	if (!nomutex) {
		saAttr.nLength = sizeof(saAttr);
		saAttr.lpSecurityDescriptor = NULL;
		saAttr.bInheritHandle = TRUE;
		CreateMutex(&saAttr, TRUE, "Lego Media 2001");
		if (GetLastError() == ERROR_ALREADY_EXISTS)
			exit(0);
	}
	FUN_00401067();
	FUN_00421118();
	FUN_0041bc0c();
	FUN_0041c1ee(3);
	FUN_004042b3(hInstance, lpCmdLine);
	if (!FUN_00402bac(lpCmdLine))
		return -1;
	FUN_00404d69();
	FUN_0041c1ee(3);
	return 0;
}
