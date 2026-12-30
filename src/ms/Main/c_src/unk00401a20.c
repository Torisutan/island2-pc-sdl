// No assert names this file.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Platform.h"
#include "unk00401a20.h"
#include "unk00404210.h"
#include "unk00404d20.h"
#include "vector.h"
#include "unset.h"

// A dialog that shows and moves the actors while the game runs.

#define CLIP_FILE "c:\\windows\\temp\\h2d2h.clp"

// The selected actor, or -1.
// GLOBAL: ISLAND2 0x0088f110
int g_unk0x0088f110 = -1;
// GLOBAL: ISLAND2 0x009754c0
HWND g_unk0x009754c0;
// The copied position.
// GLOBAL: ISLAND2 0x009754c8
struct Vector3 g_unk0x009754c8;

int g_unk0x00975e40;
struct sUnk00401b8e* g_unk0x00975e44;

unsigned int g_unk0x00975e38 = 0;
void** g_unk0x00975e3c = 0;
unsigned int g_unk0x00975e48 = 0;
struct sUnk00425a90* g_unk0x00975e4c = 0;
unsigned int g_unk0x00975e50 = 0;
void** g_unk0x00975e54 = 0;
unsigned int g_unk0x00975e58 = 0;
int* g_unk0x00975e5c = 0;
unsigned int g_unk0x00975e60 = 0;
int* g_unk0x00975e64 = 0;
unsigned int g_unk0x00975e68 = 0;
intptr_t* g_unk0x00975e6c = 0;
unsigned int g_unk0x00975e74 = 0;
struct sUnk00975e78* g_unk0x00975e78 = 0;
int g_unk0x00975e7c = 0;

int g_unk0x00975e70 = 0;

// FUNCTION: ISLAND2 0x00401a20
void FUN_00401a20()
{
	FILE* fp;

	fp = PlatformOpen(CLIP_FILE, "wt");
	if (!fp)
		return;
	fprintf(fp, "%f\n%f\n%f\n", g_unk0x009754c8.x, g_unk0x009754c8.y, g_unk0x009754c8.z);
	fclose(fp);
}

// FUNCTION: ISLAND2 0x00401a97
void FUN_00401a97()
{
	FILE* fp;

	fp = PlatformOpen(CLIP_FILE, "rt");
	if (!fp)
		return;
	fscanf(fp, "%f\n%f\n%f\n", &g_unk0x009754c8.x, &g_unk0x009754c8.y, &g_unk0x009754c8.z);
	fclose(fp);
}

// FUNCTION: ISLAND2 0x00401af9
int FUN_00401af9(HWND hList)
{
	char* end;
	int item;
	char buf[100] = "00000";
	int len;

	item = SendMessage(hList, LB_GETCURSEL, 0, 0);
	SendMessage(hList, LB_GETTEXT, item, (LPARAM) buf);
	len = strlen(buf);
	end = &buf[len - 5];
	g_unk0x0088f110 = atoi(end);
	return g_unk0x0088f110;
}

// FUNCTION: ISLAND2 0x00401b8e
void FUN_00401b8e(HWND dialog)
{
	HWND hList;
	HWND hX;
	HWND hY;
	HWND hZ;
	int index;
	char buf[98];
	struct sUnk00401b8e* pActor;
	struct Vector3 vec;

	hList = GetDlgItem(dialog, 1057);
	hX = GetDlgItem(dialog, 1058);
	hY = GetDlgItem(dialog, 1059);
	hZ = GetDlgItem(dialog, 1060);
	index = FUN_00401af9(hList);
	if (index < 0 || index >= g_unk0x00975e40) {
		SetWindowText(hX, "");
		SetWindowText(hY, "");
		SetWindowText(hZ, "");
		return;
	}
	pActor = &g_unk0x00975e44[index];
	sprintf(buf, "%6.2f", pActor->unk0x0c.x);
	SetWindowText(hX, buf);
	sprintf(buf, "%6.2f", pActor->unk0x0c.y);
	SetWindowText(hY, buf);
	sprintf(buf, "%6.2f", pActor->unk0x0c.z);
	SetWindowText(hZ, buf);
	hX = GetDlgItem(dialog, 1064);
	hY = GetDlgItem(dialog, 1065);
	hZ = GetDlgItem(dialog, 1066);
	COPY_ROW(vec, pActor->unk0x0c, 2);
	sprintf(buf, "%6.2f", vec.x);
	SetWindowText(hX, buf);
	sprintf(buf, "%6.2f", vec.y);
	SetWindowText(hY, buf);
	sprintf(buf, "%6.2f", vec.z);
	SetWindowText(hZ, buf);
}

// FUNCTION: ISLAND2 0x00401e61
void FUN_00401e61(HWND dialog)
{
	HWND hList;
	HWND hX;
	HWND hY;
	HWND hZ;
	int index;
	char buf[98];
	struct sUnk00401b8e* pActor;

	hList = GetDlgItem(dialog, 1057);
	hX = GetDlgItem(dialog, 1058);
	hY = GetDlgItem(dialog, 1059);
	hZ = GetDlgItem(dialog, 1060);
	index = FUN_00401af9(hList);
	if (index < 0 || index >= g_unk0x00975e40)
		return;
	pActor = &g_unk0x00975e44[index];
	GetWindowText(hX, buf, sizeof(buf));
	pActor->unk0x0c.x = atof(buf);
	GetWindowText(hY, buf, sizeof(buf));
	pActor->unk0x0c.y = atof(buf);
	GetWindowText(hZ, buf, sizeof(buf));
	pActor->unk0x0c.z = atof(buf);
}

// FUNCTION: ISLAND2 0x00401fab
void FUN_00401fab(HWND dialog)
{
	HWND hList;
	HWND hX;
	HWND hY;
	HWND hZ;
	int index;
	HWND hStep;
	char buf[98];
	struct sUnk00401b8e* pActor;
	struct Vector3 speed;
	float amount;

	hList = GetDlgItem(dialog, 1057);
	hX = GetDlgItem(dialog, 1064);
	hY = GetDlgItem(dialog, 1065);
	hZ = GetDlgItem(dialog, 1066);
	hStep = GetDlgItem(dialog, 1068);
	index = FUN_00401af9(hList);
	if (index < 0 || index >= g_unk0x00975e40)
		return;
	pActor = &g_unk0x00975e44[index];
	GetWindowText(hX, buf, sizeof(buf));
	speed.x = atof(buf);
	GetWindowText(hY, buf, sizeof(buf));
	speed.y = atof(buf);
	GetWindowText(hZ, buf, sizeof(buf));
	speed.z = atof(buf);
	GetWindowText(hStep, buf, sizeof(buf));
	amount = atof(buf);
	pActor->unk0x0c.x += speed.x * amount;
	pActor->unk0x0c.y += speed.y * amount;
	pActor->unk0x0c.z += speed.z * amount;
}

// FUNCTION: ISLAND2 0x0040218c
void FUN_0040218c(HWND dialog)
{
	HWND hX;
	HWND hY;
	HWND hZ;
	char buf[98];

	hX = GetDlgItem(dialog, 1064);
	hY = GetDlgItem(dialog, 1065);
	hZ = GetDlgItem(dialog, 1066);
	GetWindowText(hX, buf, sizeof(buf));
	g_unk0x009754c8.x = atof(buf);
	GetWindowText(hY, buf, sizeof(buf));
	g_unk0x009754c8.y = atof(buf);
	GetWindowText(hZ, buf, sizeof(buf));
	g_unk0x009754c8.z = atof(buf);
	FUN_00401a20();
}

// FUNCTION: ISLAND2 0x0040228a
void FUN_0040228a(HWND dialog)
{
	HWND hX;
	HWND hY;
	HWND hZ;
	char buf[98];

	hX = GetDlgItem(dialog, 1058);
	hY = GetDlgItem(dialog, 1059);
	hZ = GetDlgItem(dialog, 1060);
	GetWindowText(hX, buf, sizeof(buf));
	g_unk0x009754c8.x = atof(buf);
	GetWindowText(hY, buf, sizeof(buf));
	g_unk0x009754c8.y = atof(buf);
	GetWindowText(hZ, buf, sizeof(buf));
	g_unk0x009754c8.z = atof(buf);
	FUN_00401a20();
}

// FUNCTION: ISLAND2 0x00402388
void FUN_00402388(HWND dialog)
{
	HWND hX;
	HWND hY;
	HWND hZ;
	char buf[98];

	FUN_00401a97();
	hX = GetDlgItem(dialog, 1058);
	hY = GetDlgItem(dialog, 1059);
	hZ = GetDlgItem(dialog, 1060);
	sprintf(buf, "%6.2f", g_unk0x009754c8.x);
	SetWindowText(hX, buf);
	sprintf(buf, "%6.2f", g_unk0x009754c8.y);
	SetWindowText(hY, buf);
	sprintf(buf, "%6.2f", g_unk0x009754c8.z);
	SetWindowText(hZ, buf);
}

// FUNCTION: ISLAND2 0x004024a1
void FUN_004024a1(HWND dialog)
{
	HWND hList;
	UINT i;
	int wanted;
	int pepIndex = UNSET_INT;
	const char* ai_text;
	const char* visible;
	struct sUnk00401b8e* pActor;
	char buf[98];
	char num[10];
	char* endp;
	int len;

	hList = GetDlgItem(dialog, 1057);
	wanted = g_unk0x0088f110;
	SendMessage(hList, LB_RESETCONTENT, 0, 0);
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		pActor = &g_unk0x00975e44[i];
		if (pActor->unk0x60 & 2)
			visible = "Yes";
		else
			visible = "No";
		if (pActor->unk0x5c)
			ai_text = "Yes";
		else
			ai_text = "No";
		sprintf(buf, "%c%c%c%c @ %5.1f, %5.1f, %5.2f. V:%s, AI:%s  (%4d)", pActor->unk0x00[0], pActor->unk0x00[1], pActor->unk0x00[2],
			pActor->unk0x00[3], pActor->unk0x0c.x, pActor->unk0x0c.y, pActor->unk0x0c.z, visible, ai_text, i);
		SendMessage(hList, LB_ADDSTRING, 0, (LPARAM) buf);
		if (!strnicmp(pActor->unk0x00, "PEPP", 4))
			pepIndex = i;
	}
	if (wanted < 0)
		wanted = pepIndex;
	sprintf(num, "%4d)", wanted);
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		SendMessage(hList, LB_GETTEXT, i, (LPARAM) buf);
		len = strlen(buf);
		endp = &buf[len - 5];
		if (!strcmp(endp, num)) {
			SendMessage(hList, LB_SETCURSEL, i, 0);
			break;
		}
	}
	FUN_00401b8e(dialog);
}

// FUNCTION: ISLAND2 0x004026ed
BOOL CALLBACK FUN_004026ed(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam)
{
	HWND hStep;

	switch (message) {
	case WM_INITDIALOG:
		g_unk0x009754c0 = dialog;
		FUN_004024a1(dialog);
		hStep = GetDlgItem(dialog, 1068);
		SetWindowText(hStep, "1.00000");
		return FALSE;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case 1057:
			if (HIWORD(wParam) == LBN_SELCHANGE)
				FUN_00401b8e(dialog);
			break;
		case 1063:
			FUN_00402388(dialog);
			break;
		case 1062:
			FUN_0040228a(dialog);
			break;
		case 1069:
			FUN_0040218c(dialog);
			break;
		case 1061:
			FUN_00401e61(dialog);
			break;
		case 1067:
			FUN_00401fab(dialog);
			break;
		case IDCANCEL:
		case 1007:
			g_unk0x009754c0 = 0;
			FUN_00404f49(0);
			EndDialog(dialog, 0);
			break;
		}
		break;
	}
	return FALSE;
}

// FUNCTION: ISLAND2 0x00402898
void FUN_00402898()
{
	RECT rect;

	g_unk0x0088f110 = -1;
	if (!g_unk0x009754c0)
		CreateDialog(g_unk0x00975b98, MAKEINTRESOURCE(114), NULL, (DLGPROC) FUN_004026ed);
	GetWindowRect(g_unk0x00975b90, &rect);
	SetWindowPos(g_unk0x009754c0, HWND_TOP, rect.right, rect.top + 30, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}
