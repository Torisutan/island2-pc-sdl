// No assert names this file.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#include "Manager.h"
#include "SDMem2.h"
#include "unk004010d0.h"
#include "unk00401a20.h"
#include "unk00404210.h"
#include "unk00404a40.h"
#include "unk00404d20.h"
#include "unk00411490.h"

// A dialog that shows and changes the values of unk00411490.c while the game runs.

#define TIMER_ID 0x9999

// GLOBAL: ISLAND2 0x0088f0e8
int g_unk0x0088f0e8 = 1;
// GLOBAL: ISLAND2 0x009754bc
HWND g_unk0x009754bc;

// FUNCTION: ISLAND2 0x004010d0
void FUN_004010d0(HWND dialog)
{
	HWND list;
	HWND hEdit;
	HWND hStatic;
	int selected;
	int nValue;
	char buf[100];

	list = GetDlgItem(dialog, 1012);
	hEdit = GetDlgItem(dialog, 1013);
	hStatic = GetDlgItem(dialog, 1015);
	selected = SendMessage(list, LB_GETCURSEL, 0, 0);
	SetWindowText(hStatic, FUN_00411889(selected));
	EnableWindow(hEdit, TRUE);
	nValue = FUN_00411495(selected);
	sprintf(buf, "%d", nValue);
	SetWindowText(hEdit, buf);
}

// FUNCTION: ISLAND2 0x004011d7
void FUN_004011d7(HWND dialog)
{
	HWND list;
	int i;
	int selected;
	int val;
	const char* name;
	int nValue;
	char buf[100];

	list = GetDlgItem(dialog, 1012);
	selected = SendMessage(list, LB_GETCURSEL, 0, 0);
	SendMessage(list, LB_RESETCONTENT, 0, 0);
	for (i = 0; i < 319; i++) {
		val = FUN_00411898(i);
		name = FUN_00411889(i);
		nValue = FUN_00411495(i);
		sprintf(buf, "%d: '%s' = %d", i, name, nValue);
		SendMessage(list, LB_ADDSTRING, 0, (LPARAM) buf);
	}
	if (selected < 0)
		selected = 0;
	SendMessage(list, LB_SETCURSEL, selected, 0);
	FUN_004010d0(dialog);
}

// FUNCTION: ISLAND2 0x00401310
void FUN_00401310(HWND dialog)
{
	HWND list;
	HWND hEdit;
	int selected;
	int nValue;
	char buf[30];

	list = GetDlgItem(dialog, 1012);
	hEdit = GetDlgItem(dialog, 1013);
	selected = SendMessage(list, LB_GETCURSEL, 0, 0);
	GetWindowText(hEdit, buf, sizeof(buf));
	nValue = atoi(buf);
	FUN_004114b7(selected, nValue);
	FUN_004011d7(dialog);
}

// FUNCTION: ISLAND2 0x004013d0
void FUN_004013d0(HWND dialog)
{
	char buf[30];
	HWND hEdit;
	HWND hControl;

	hEdit = GetDlgItem(dialog, 1009);
	sprintf(buf, "%d", FUN_00411495(88));
	SetWindowText(hEdit, buf);
	hControl = GetDlgItem(dialog, 1020);
	sprintf(buf, "%d", FUN_00411495(89));
	SetWindowText(hControl, buf);
	FUN_004011d7(dialog);
	FUN_0043d841(GetDlgItem(dialog, 1054));
}

// FUNCTION: ISLAND2 0x004014c0
void FUN_004014c0(HWND dialog)
{
	char buf[30];
	HWND hEdit;

	hEdit = GetDlgItem(dialog, 1009);
	GetWindowText(hEdit, buf, sizeof(buf));
	FUN_00404ba7(atoi(buf));
	FUN_004011d7(dialog);
}

// FUNCTION: ISLAND2 0x0040154b
void FUN_0040154b(HWND dialog)
{
	char buf[30];
	HWND hControl;

	hControl = GetDlgItem(dialog, 1020);
	GetWindowText(hControl, buf, sizeof(buf));
	FUN_004114b7(5, atoi(buf));
}

// FUNCTION: ISLAND2 0x004015cc
void FUN_004015cc(HWND dialog, int step)
{
	int nValue;

	nValue = FUN_00411495(88);
	nValue += step;
	FUN_00404ba7(nValue);
	FUN_004013d0(dialog);
}

// FUNCTION: ISLAND2 0x00401613
BOOL CALLBACK FUN_00401613(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam)
{
	char buf[30];
	HWND hControl;
	int sel;

	switch (message) {
	case WM_TIMER:
		hControl = GetDlgItem(dialog, 1020);
		sprintf(buf, "%d", g_unk0x0088f0e8);
		SetWindowText(hControl, buf);
		FUN_0040154b(dialog);
		sprintf(buf, "%d", FUN_0041bbe9(0));
		SetWindowText(dialog, buf);
		g_unk0x0088f0e8 ^= 1;
		KillTimer(g_unk0x009754bc, TIMER_ID);
		SetTimer(g_unk0x009754bc, TIMER_ID, 10000, NULL);
		break;
	case WM_INITDIALOG:
		g_unk0x009754bc = dialog;
		FUN_004013d0(dialog);
		return FALSE;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case 1010:
			FUN_004014c0(dialog);
			break;
		case 1018:
			FUN_0040154b(dialog);
			break;
		case 1011:
			FUN_004013d0(dialog);
			break;
		case 1017:
			FUN_004015cc(dialog, -1);
			break;
		case 1016:
			FUN_004015cc(dialog, 1);
			break;
		case 1012:
			if (HIWORD(wParam) == LBN_SELCHANGE)
				FUN_004010d0(dialog);
			break;
		case 1014:
			FUN_00401310(dialog);
			break;
		case 1054:
			if (HIWORD(wParam) == CBN_SELCHANGE) {
				sel = SendMessage(GetDlgItem(dialog, 1054), CB_GETCURSEL, 0, 0);
				if (sel >= 0)
					FUN_0043d8c8(sel);
			}
			break;
		case 1056:
			FUN_00402898();
			break;
		case IDCANCEL:
		case 1007:
			FUN_00404f49(0);
			EndDialog(dialog, 0);
			SetFocus(g_unk0x00975b90);
			KillTimer(g_unk0x009754bc, TIMER_ID);
			g_unk0x009754bc = 0;
			break;
		}
		break;
	}
	return FALSE;
}

// FUNCTION: ISLAND2 0x00401982
void FUN_00401982()
{
	RECT rect;

	if (!g_unk0x009754bc)
		CreateDialog(g_unk0x00975b98, MAKEINTRESOURCE(102), NULL, (DLGPROC) FUN_00401613);
	GetWindowRect(g_unk0x00975b90, &rect);
	SetWindowPos(g_unk0x009754bc, HWND_TOP, rect.right, rect.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}
