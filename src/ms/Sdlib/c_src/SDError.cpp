#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "Platform.h"
#include "SDError.h"
#include "SDMem2.h"
#include "unk0041df20.h"
#include "ms/Main/c_hdrs/unk00401000.h"
#include "ms/Main/c_hdrs/unk00404210.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sdlib\\c_src\\SDError.cpp"

// One entry per kind of message.
struct sUnk008a0268 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
	char unk0x0c[0x40];
	char unk0x4c[0x40];
	char* (*unk0x8c)(char*);
};

char* FUN_00420d27(char* a);

// GLOBAL: ISLAND2 0x008a0268
struct sUnk008a0268 g_unk0x008a0268[7] = {
	{1, 1, 1, "%s(%d): Error: %s\n", "Error in Game", 0},
	{0, 1, 0, "%s(%d): Warning: %s\n", "", 0},
	{1, 1, 0, "%s(%d): Assert: %s\n", "This Expr is False!", 0},
	{1, 1, 0, "%s(%d): Report: %s\n", "Reporting!", 0},
	{0, 1, 1, "%s(%d): Quit: %s\n", "", 0},
	{1, 1, 0, "%s(%d): Win Error:%s\n", "Error in Windows", FUN_00420d27},
	{0, 1, 0, "%s(%d): %s\n", "", 0},
};
// GLOBAL: ISLAND2 0x008a0658
int g_unk0x008a0658[7] = {1, 0, 1, 1, 0, 1, 1};
// GLOBAL: ISLAND2 0x008a0674
int g_unk0x008a0674[7] = {1, 0, 0, 0, 0, 0, 0};
// GLOBAL: ISLAND2 0x008a0690
int g_unk0x008a0690 = 1;

// GLOBAL: ISLAND2 0x009cd364
const char* g_unk0x009cd364;
// GLOBAL: ISLAND2 0x009cd368
void (*g_unk0x009cd368[64])();
// GLOBAL: ISLAND2 0x009cd468
char g_unk0x009cd468[0x800];
// GLOBAL: ISLAND2 0x009cdc68
int g_unk0x009cdc68;
// GLOBAL: ISLAND2 0x009cdc6c
int g_unk0x009cdc6c;
// GLOBAL: ISLAND2 0x009cdc70
FILE* g_unk0x009cdc70[10];
// GLOBAL: ISLAND2 0x009cdc98
char g_unk0x009cdc98[0x100];
// GLOBAL: ISLAND2 0x009cdd98
char* g_unk0x009cdd98;
// GLOBAL: ISLAND2 0x009cdd9c
int g_unk0x009cdd9c;
// GLOBAL: ISLAND2 0x009cdda0
FILE* g_unk0x009cdda0;

// FUNCTION: ISLAND2 0x00420a80
BOOL CALLBACK FUN_00420a80(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	RECT rect;
	char string[256];
	HWND hItem;
	RECT desktop;

	switch (msg) {
	case WM_INITDIALOG:
		GetWindowRect(hWnd, &rect);
		rect.right = rect.right - rect.left;
		rect.top = rect.top - rect.bottom;
		GetWindowRect(GetDesktopWindow(), &desktop);
		rect.left = (desktop.right - rect.right) / 2;
		rect.top = (desktop.bottom - rect.bottom) / 2;
		SetWindowPos(hWnd, HWND_TOP, rect.left, rect.top, 0, 0, SWP_NOSIZE);
		SetWindowText(GetDlgItem(hWnd, 1002), g_unk0x009cd364);
		sprintf(string, "%d", g_unk0x009cdc6c);
		SetWindowText(GetDlgItem(hWnd, 1003), string);
		SetWindowText(GetDlgItem(hWnd, 1004), g_unk0x009cdd98);
		SetWindowText(hWnd, g_unk0x008a0268[g_unk0x009cdc68].unk0x4c);
		if (g_unk0x009cdc68 == 2)
			SetWindowText(GetDlgItem(hWnd, 1006), "Expr:");
		else
			SetWindowText(GetDlgItem(hWnd, 1006), "Message:");
		hItem = GetDlgItem(hWnd, 1005);
		SetFocus(hItem);
		return FALSE;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case IDCANCEL:
			EndDialog(hWnd, 0);
			break;
		case 1005:
			EndDialog(hWnd, 1);
			break;
		case 1000:
			EndDialog(hWnd, 2);
			break;
		case 1001:
			EndDialog(hWnd, 3);
			break;
		}
		break;
	}
	return FALSE;
}

// FUNCTION: ISLAND2 0x00420ca4
void FUN_00420ca4(int a, char* b)
{
	if (g_unk0x008a0690)
		return;
	if (!g_unk0x009cdda0) {
		g_unk0x009cdda0 = PlatformOpen("Game.log", "w");
		if (!g_unk0x009cdda0) {
			g_unk0x008a0690 = 1;
			return;
		}
	}
	fprintf(g_unk0x009cdda0, "%s", b);
	fflush(g_unk0x009cdda0);
	if (g_unk0x008a0268[a].unk0x04)
		OutputDebugString(b);
}

// FUNCTION: ISLAND2 0x00420d27
char* FUN_00420d27(char* a)
{
	LPVOID lpMsgBuf;
	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, GetLastError(),
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR) &lpMsgBuf, 0, NULL);
	strcpy(g_unk0x009cdc98, (char*) lpMsgBuf);
	LocalFree(lpMsgBuf);
	return g_unk0x009cdc98;
}

// FUNCTION: ISLAND2 0x00420d70
void FUN_00420d70(int a)
{
	LPVOID lpMsgBuf;
	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, GetLastError(),
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR) &lpMsgBuf, 0, NULL);
	LocalFree(lpMsgBuf);
	if (a)
		exit(0);
}

// FUNCTION: ISLAND2 0x00420db0
int FUN_00420db0(int type, const char* file, int line, char* message)
{
	int a, b, c;
	char string[1024];
	int res;
	int mode;

	FUN_0041df20(&a, &b, &c, &mode);
	FUN_0042103c(mode);
	g_unk0x009cdc68 = type;
	g_unk0x009cd364 = file;
	g_unk0x009cdc6c = line;
	if (!g_unk0x008a0268[type].unk0x8c)
		g_unk0x009cdd98 = message;
	else
		g_unk0x009cdd98 = g_unk0x008a0268[type].unk0x8c(message);
	sprintf(string, g_unk0x008a0268[type].unk0x0c, file, line, g_unk0x009cdd98);
	FUN_00420ca4(type, string);
	if (g_unk0x008a0268[type].unk0x00) {
		g_unk0x00975d28 = 1;
		res = DialogBoxParam(g_unk0x00975b98, MAKEINTRESOURCE(101), NULL, (DLGPROC) FUN_00420a80, 0);
		if (g_unk0x008a0268[type].unk0x08 && res == 1)
			res = 3;
		g_unk0x00975d28 = 0;
	}
	else if (g_unk0x008a0268[type].unk0x08)
		res = 0;
	else
		res = 1;
	switch (res) {
	case -1:
		FUN_00420d70(1);
		break;
	case 1:
		return 0;
	case 2:
		return 1;
	}
	if (!g_unk0x008a0268[type].unk0x08 && !res)
		return 0;
	exit(0);
}

// FUNCTION: ISLAND2 0x00420f76
char* FUN_00420f76(const char* format, ...)
{
	va_list args;
	va_start(args, format);
	vsprintf(g_unk0x009cd468, format, args);
	va_end(args);
	return g_unk0x009cd468;
}

// FUNCTION: ISLAND2 0x00420fa5
void FUN_00420fa5(int a, char* format, ...)
{
	va_list args;
	FILE* fp;
	va_start(args, format);
	vsprintf(g_unk0x009cd468, format, args);
	va_end(args);
	g_unk0x009cdc68 = 6;
	g_unk0x009cdd98 = g_unk0x009cd468;
	if (!(a & 0x100))
		FUN_00420ca4(g_unk0x009cdc68, g_unk0x009cdd98);
	fp = g_unk0x009cdc70[a & ~0x100];
	if (fp) {
		fprintf(fp, "%s", g_unk0x009cdd98);
		fflush(fp);
	}
}

// FUNCTION: ISLAND2 0x0042103c
void FUN_0042103c(int a)
{
	int i;
	for (i = 0; i < 7; i++) {
		if (a)
			g_unk0x008a0268[i].unk0x00 = g_unk0x008a0674[i];
		else
			g_unk0x008a0268[i].unk0x00 = g_unk0x008a0658[i];
	}
}

// FUNCTION: ISLAND2 0x00421098
void FUN_00421098()
{
	int i;
	for (i = 0; i < 10; i++) {
		if (g_unk0x009cdc70[i])
			fclose(g_unk0x009cdc70[i]);
	}
}

// FUNCTION: ISLAND2 0x004210da
void FUN_004210da()
{
	while (g_unk0x009cdd9c > 0) {
		g_unk0x009cdd9c--;
		g_unk0x009cd368[g_unk0x009cdd9c]();
	}
	FUN_0041c1ee(5);
	FUN_00421098();
	FUN_0040108d();
}

// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x00421118
void FUN_00421118()
{
	float f = 1.0f;
	int i;
	atexit(FUN_004210da);
}

// FUNCTION: ISLAND2 0x00421136
void FUN_00421136(void (*a)())
{
	if (g_unk0x009cdd9c > 64)
		SDERROR_ASSERT(0, FILE_NAME, 349, ("Too Many Shutdowns"));
	g_unk0x009cd368[g_unk0x009cdd9c] = a;
	g_unk0x009cdd9c++;
}
