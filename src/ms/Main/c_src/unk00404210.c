// No assert names this file.
#include <windows.h>
#include <commctrl.h>
#include <objbase.h>
#include <stdio.h>
#include <stdlib.h>

#include "Platform.h"
#include "debugbreak.h"
#include "shutdown.h"
#include "unk00404210.h"
#include "unk00404d20.h"

// The game's window and its messages.

HWND g_unk0x00975b90;
// GLOBAL: ISLAND2 0x00975b94
HBITMAP g_unk0x00975b94;
HINSTANCE g_unk0x00975b98;
// GLOBAL: ISLAND2 0x00975c1c
HDC g_unk0x00975c1c;
int g_unk0x00975d28;
char g_unk0x00975d38[0x100];

// FUNCTION: ISLAND2 0x0040427e
void FUN_0040427e(HWND window)
{
	g_unk0x00975d28 = 1;
	g_unk0x00975d28 = 0;
	UpdateWindow(window);
}

// FUNCTION: ISLAND2 0x004042b3
void FUN_004042b3(HINSTANCE instance, char* cmdLine)
{
	BITMAP bm;
	HDC hdc;

	g_unk0x00975b98 = instance;
	PlatformOpenWindow("Lego Island (c)2001 LEGO Company", 640, 480);
	g_unk0x00975b90 = (HWND) PlatformNativeWindow();
	CoInitialize(NULL);
	g_unk0x00975b94 = (HBITMAP) LoadImage(NULL, "_data\\English.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
	hdc = GetDC(g_unk0x00975b90);
	GetObject(g_unk0x00975b94, sizeof(bm), &bm);
	g_unk0x00975c1c = CreateCompatibleDC(hdc);
	ReleaseDC(g_unk0x00975b90, hdc);
	FUN_0040427e(g_unk0x00975b90);
	FUN_004045e7();
	InitCommonControls();
	FUN_004041c5(FUN_0040465d);
}

// Does what the waiting events of the window ask for. Returns 1 if the game is to end. The original has a copy of this in each zone.
// FUNCTION: ISLAND2 0x00404560
int FUN_00404560()
{
	int event;

	while ((event = PlatformNextEvent()) != PLATFORM_NOTHING) {
		if (event == PLATFORM_QUIT)
			return 1;
		if (g_unk0x00975d28)
			continue;
		FUN_00404f49(event == PLATFORM_INACTIVE);
	}
	return 0;
}

// FUNCTION: ISLAND2 0x004045e7
void FUN_004045e7()
{
	FUN_00404560();
}

// FUNCTION: ISLAND2 0x0040465d
void FUN_0040465d()
{
	CoUninitialize();
}

// FUNCTION: ISLAND2 0x00404855
void FUN_00404855(int stop, const char* message, const char* file, int line)
{
	DWORD err;
	char string[1024];
	LPVOID lpMsgBuf;
	char title[128];

	err = GetLastError();
	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR) &lpMsgBuf, 0, NULL);
	sprintf(string, "Error(0x%x) %s\n%s", (unsigned int) err, (char*) lpMsgBuf, message);
	sprintf(title, "File: %s(%d):", file, line);
	MessageBox(NULL, string, title, MB_OK | MB_ICONINFORMATION);
	LocalFree(lpMsgBuf);
	DEBUG_BREAK();
	if (stop)
		exit(0);
}
