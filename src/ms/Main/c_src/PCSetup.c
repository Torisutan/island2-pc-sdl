#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GSMS_MI.h"
#include "MSFMV.h"
#include "Material2.h"
#include "unk00404fb0.h"
#include "PCDBG_File.h"
#include "PCSetup.h"
#include "SDError.h"
#include "SDSplit.h"
#include "unk00404210.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Main\\c_src\\PCSetup.c"

// The setup dialog, and the file that keeps what was chosen in it.

#define SETUP_VERSION 4

struct sUnk00402ee0Video {
	char unk0x000[256]; // driver
	char unk0x100[256]; // device
	char unk0x200[256]; // mode
	int unk0x300;
	unsigned char unk0x304; // exclusive
	unsigned char unk0x305; // fog
};

struct sUnk00402ee0Sound {
	char unk0x000[256];     // driver
	unsigned char unk0x100; // on
};

struct sUnk00402ee0 {
	struct sUnk00402ee0Video* unk0x00;
	struct sUnk00402ee0Sound* unk0x04;
	unsigned char unk0x08; // the file has the right version
};

// Whether to show the dialog.
// GLOBAL: ISLAND2 0x0088f334
unsigned char g_unk0x0088f334 = 1;
// GLOBAL: ISLAND2 0x00975508
HWND g_unk0x00975508;
// GLOBAL: ISLAND2 0x00975510
HWND g_unk0x00975510[4];
// GLOBAL: ISLAND2 0x00975520
char g_unk0x00975520[256];
// GLOBAL: ISLAND2 0x00975620
struct sUnk00402ee0Sound g_unk0x00975620;
// GLOBAL: ISLAND2 0x00975728
struct sUnk00402ee0Video g_unk0x00975728;

// FUNCTION: ISLAND2 0x00402ee0
void FUN_00402ee0(char** args, int argc, void* d)
{
	int i;
	struct sUnk00402ee0* data = (struct sUnk00402ee0*) d;

	if (argc < 2)
		return;
	if (!stricmp(args[0], "version")) {
		if (atoi(args[1]) == SETUP_VERSION)
			data->unk0x08 = 1;
	}
	if (!stricmp(args[0], "dialog")) {
		if (args[1][0] == 't' || args[1][0] == 'T')
			g_unk0x0088f334 = 1;
		else
			g_unk0x0088f334 = 0;
	}
	if (argc < 3)
		return;
	if (!stricmp(args[0], "video")) {
		if (!stricmp(args[1], "driver")) {
			for (i = 3; i < argc; i++)
				args[i][-1] = ' ';
			strcpy(data->unk0x00->unk0x000, args[2]);
		}
		if (!stricmp(args[1], "device")) {
			for (i = 3; i < argc; i++)
				args[i][-1] = ' ';
			strcpy(data->unk0x00->unk0x100, args[2]);
		}
		if (!stricmp(args[1], "mode")) {
			for (i = 3; i < argc; i++)
				args[i][-1] = ' ';
			strcpy(data->unk0x00->unk0x200, args[2]);
		}
		if (!stricmp(args[1], "fog")) {
			if (args[2][0] == 't' || args[2][0] == 'T')
				data->unk0x00->unk0x305 = 1;
			else
				data->unk0x00->unk0x305 = 0;
		}
		if (!stricmp(args[1], "exclusive")) {
			if (args[2][0] == 't' || args[2][0] == 'T')
				data->unk0x00->unk0x304 = 1;
			else
				data->unk0x00->unk0x304 = 0;
		}
	}
	if (!stricmp(args[0], "sound")) {
		if (!stricmp(args[1], "driver")) {
			for (i = 3; i < argc; i++)
				args[i][-1] = ' ';
			strcpy(data->unk0x04->unk0x000, args[2]);
		}
		if (!stricmp(args[1], "on")) {
			if (args[2][0] == 't' || args[2][0] == 'T')
				data->unk0x04->unk0x100 = 1;
			else
				data->unk0x04->unk0x100 = 0;
		}
	}
}

// FUNCTION: ISLAND2 0x00403219
void FUN_00403219(struct sUnk00402ee0Video* video, struct sUnk00402ee0Sound* sound)
{
	char tag[6] = "ASET";
	struct sUnk00402ee0 data;

	data.unk0x00 = video;
	data.unk0x04 = sound;
	data.unk0x08 = 0;
	sprintf(g_unk0x00975520, "%sGameSetup.txt", g_unk0x00975d38);
	FUN_00420810(g_unk0x00975520, tag, FUN_00402ee0, &data);
}

// FUNCTION: ISLAND2 0x00403298
void FUN_00403298(struct sUnk00402ee0Video* video, struct sUnk00402ee0Sound* sound)
{
	FILE* fp;

	sprintf(g_unk0x00975520, "%sGameSetup.txt", g_unk0x00975d38);
	fp = FUN_0041db33(g_unk0x00975520, "w", FILE_NAME, 143);
	if (!fp)
		return;
	fprintf(fp, "ASET\n");
	fprintf(fp, "version %d\n", SETUP_VERSION);
	fprintf(fp, "//set this to t to display the setup dialog again\n");
	fprintf(fp, "dialog %c\n", g_unk0x0088f334 ? 't' : 'f');
	fprintf(fp, "video driver %s\n", video->unk0x000);
	fprintf(fp, "video device %s\n", video->unk0x100);
	fprintf(fp, "video mode %s\n", video->unk0x200);
	fprintf(fp, "video exclusive %c\n", video->unk0x304 ? 't' : 'f');
	fprintf(fp, "video fog %c\n", video->unk0x305 ? 't' : 'f');
	fprintf(fp, "sound driver %s\n", sound->unk0x000);
	fprintf(fp, "sound on %c\n", sound->unk0x100 ? 't' : 'f');
	FUN_0041dbd9(fp, FILE_NAME, 162);
}

// FUNCTION: ISLAND2 0x0040343f
int FUN_0040343f(char* string, int id)
{
	int index;

	index = SendDlgItemMessage(g_unk0x00975508, id, CB_FINDSTRINGEXACT, -1, (LPARAM) string);
	if (index == (int) CB_ERR)
		return 0;
	return index;
}

// FUNCTION: ISLAND2 0x0040348f
void FUN_0040348f()
{
	SendDlgItemMessage(g_unk0x00975508, 2000, CB_RESETCONTENT, 0, 0);
	SendDlgItemMessage(g_unk0x00975508, 2001, CB_RESETCONTENT, 0, 0);
	SendDlgItemMessage(g_unk0x00975508, 2002, CB_RESETCONTENT, 0, 0);
	SendDlgItemMessage(g_unk0x00975508, 2004, CB_RESETCONTENT, 0, 0);
	if (g_unk0x00975728.unk0x304)
		SendDlgItemMessage(g_unk0x00975508, 2003, BM_SETCHECK, BST_CHECKED, 0);
	else
		SendDlgItemMessage(g_unk0x00975508, 2003, BM_SETCHECK, BST_UNCHECKED, 0);
	if (g_unk0x00975728.unk0x305)
		SendDlgItemMessage(g_unk0x00975508, 2005, BM_SETCHECK, BST_CHECKED, 0);
	else
		SendDlgItemMessage(g_unk0x00975508, 2005, BM_SETCHECK, BST_UNCHECKED, 0);
	g_unk0x00975510[0] = GetDlgItem(g_unk0x00975508, 2000);
	g_unk0x00975510[1] = GetDlgItem(g_unk0x00975508, 2001);
	g_unk0x00975510[2] = GetDlgItem(g_unk0x00975508, 2002);
	g_unk0x00975510[3] = GetDlgItem(g_unk0x00975508, 2003);
	FUN_00405c60(g_unk0x00975510, 480, 640, 32);
	SendDlgItemMessage(g_unk0x00975508, 2000, CB_SETCURSEL, FUN_0040343f(g_unk0x00975728.unk0x000, 2000), 0);
	SendDlgItemMessage(g_unk0x00975508, 2001, CB_SETCURSEL, FUN_0040343f(g_unk0x00975728.unk0x100, 2001), 0);
	FUN_00405da0(g_unk0x00975510);
	SendDlgItemMessage(g_unk0x00975508, 2002, CB_SETCURSEL, FUN_0040343f(g_unk0x00975728.unk0x200, 2002), 0);
	SendDlgItemMessage(g_unk0x00975508, 2004, CB_SETCURSEL, FUN_0040343f(g_unk0x00975620.unk0x000, 2004), 0);
	if (g_unk0x00975620.unk0x100)
		SendDlgItemMessage(g_unk0x00975508, 2009, BM_SETCHECK, BST_CHECKED, 0);
	else
		SendDlgItemMessage(g_unk0x00975508, 2009, BM_SETCHECK, BST_UNCHECKED, 0);
}

// FUNCTION: ISLAND2 0x004037a2
BOOL CALLBACK FUN_004037a2(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam)
{
	int index;
	HWND hButton;

	switch (message) {
	case WM_INITDIALOG:
		g_unk0x00975508 = dialog;
		FUN_0040348f();
		index = SendDlgItemMessage(g_unk0x00975508, 2000, CB_GETCURSEL, 0, 0);
		SendDlgItemMessage(g_unk0x00975508, 2000, CB_GETLBTEXT, index, (LPARAM) g_unk0x00975728.unk0x000);
		index = SendDlgItemMessage(g_unk0x00975508, 2001, CB_GETCURSEL, 0, 0);
		SendDlgItemMessage(g_unk0x00975508, 2001, CB_GETLBTEXT, index, (LPARAM) g_unk0x00975728.unk0x100);
		index = SendDlgItemMessage(g_unk0x00975508, 2002, CB_GETCURSEL, 0, 0);
		SendDlgItemMessage(g_unk0x00975508, 2002, CB_GETLBTEXT, index, (LPARAM) g_unk0x00975728.unk0x200);
		if (!g_unk0x0088f334 && !(GetKeyState(VK_SHIFT) & 0x80)) {
			EndDialog(dialog, TRUE);
			FUN_00405fd0(g_unk0x00975510, g_unk0x00975b90, g_unk0x00975728.unk0x305);
		}
		else {
			hButton = GetDlgItem(dialog, IDOK);
			SetFocus(hButton);
		}
		return FALSE;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case IDOK:
			FUN_00403298(&g_unk0x00975728, &g_unk0x00975620);
			EndDialog(dialog, TRUE);
			FUN_00405fd0(g_unk0x00975510, g_unk0x00975b90, g_unk0x00975728.unk0x305);
			break;
		case IDCANCEL:
			SDERROR_ASSERT(4, FILE_NAME, 278, ("Setup Cancelled"));
			EndDialog(dialog, FALSE);
			break;
		case 2000:
			if (HIWORD(wParam) == CBN_SELCHANGE) {
				index = SendDlgItemMessage(g_unk0x00975508, 2000, CB_GETCURSEL, 0, 0);
				SendDlgItemMessage(g_unk0x00975508, 2000, CB_GETLBTEXT, index, (LPARAM) g_unk0x00975728.unk0x000);
				FUN_00405da0(g_unk0x00975510);
			}
			break;
		case 2001:
			if (HIWORD(wParam) == CBN_SELCHANGE) {
				index = SendDlgItemMessage(g_unk0x00975508, 2001, CB_GETCURSEL, 0, 0);
				SendDlgItemMessage(g_unk0x00975508, 2001, CB_GETLBTEXT, index, (LPARAM) g_unk0x00975728.unk0x100);
				FUN_00405da0(g_unk0x00975510);
			}
			break;
		case 2002:
			if (HIWORD(wParam) == CBN_SELCHANGE) {
				index = SendDlgItemMessage(g_unk0x00975508, 2002, CB_GETCURSEL, 0, 0);
				SendDlgItemMessage(g_unk0x00975508, 2002, CB_GETLBTEXT, index, (LPARAM) g_unk0x00975728.unk0x200);
			}
			break;
		case 2003:
			g_unk0x00975728.unk0x304 = SendDlgItemMessage(g_unk0x00975508, 2003, BM_GETCHECK, 0, 0) == BST_CHECKED;
			break;
		case 2005:
			g_unk0x00975728.unk0x305 = SendDlgItemMessage(g_unk0x00975508, 2005, BM_GETCHECK, 0, 0) == BST_CHECKED;
			break;
		case 2004:
			if (HIWORD(wParam) == CBN_SELCHANGE) {
				index = SendDlgItemMessage(dialog, 2004, CB_GETCURSEL, 0, 0);
				SendDlgItemMessage(dialog, 2004, CB_GETLBTEXT, index, (LPARAM) g_unk0x00975620.unk0x000);
			}
			break;
		case 2009:
			g_unk0x00975620.unk0x100 = SendDlgItemMessage(g_unk0x00975508, 2009, BM_GETCHECK, 0, 0) == BST_CHECKED;
			break;
		case 2010:
			g_unk0x0088f334 = SendDlgItemMessage(g_unk0x00975508, 2010, BM_GETCHECK, 0, 0) != BST_CHECKED;
			break;
		}
		break;
	}
	return FALSE;
}

// FUNCTION: ISLAND2 0x00403d3b
void FUN_00403d3b()
{
	g_unk0x00975d28 = 1;
	sprintf(g_unk0x00975520, "%sGameSetup.txt", g_unk0x00975d38);
	g_unk0x00975728.unk0x304 = 1;
	FUN_00403219(&g_unk0x00975728, &g_unk0x00975620);
	DialogBox(g_unk0x00975b98, MAKEINTRESOURCE(201), g_unk0x00975b90, (DLGPROC) FUN_004037a2);
	g_unk0x00975d28 = 0;
	FUN_00425c10(0);
	FUN_0041dfdd();
	FUN_00404560();
	FUN_00425c10(0);
	FUN_00408000();
	FUN_0041dfdd();
	FUN_0041dcd4();
}

// FUNCTION: ISLAND2 0x00403de2
void FUN_00403de2()
{
	FUN_00405c20();
	FUN_0081c670("OutroFMV.mpg");
	FUN_00405c40();
}
