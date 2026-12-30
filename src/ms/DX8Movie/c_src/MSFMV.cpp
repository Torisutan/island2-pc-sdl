#include <windows.h>
#include <stdio.h>
#include <dshow.h>
#include "Platform.h"
#include "MSFMV.h"
#include "SDMode.h"
#include "SDPad.h"
#include "unk00404210.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\DX8Movie\\c_src\\MSFMV.cpp"
// What the movie sends to the window when something happens.
#define WM_GRAPHNOTIFY (WM_USER + 13)

struct sUnk0094c0a0 g_unk0x0094c0a0[18] = {
	{VFW_S_AUDIO_NOT_RENDERED, "VFW_S_AUDIO_NOT_RENDERED"},
	{VFW_S_DUPLICATE_NAME, "VFW_S_DUPLICATE_NAME"},
	{VFW_S_PARTIAL_RENDER, "VFW_S_PARTIAL_RENDER"},
	{VFW_S_VIDEO_NOT_RENDERED, "VFW_S_VIDEO_NOT_RENDERED"},
	{E_ABORT, "E_ABORT"},
	{E_FAIL, "E_FAIL"},
	{E_INVALIDARG, "E_INVALIDARG"},
	{E_OUTOFMEMORY, "E_OUTOFMEMORY"},
	{E_POINTER, "E_POINTER"},
	{VFW_E_CANNOT_CONNECT, "VFW_E_CANNOT_CONNECT"},
	{VFW_E_CANNOT_LOAD_SOURCE_FILTER, "VFW_E_CANNOT_LOAD_SOURCE_FILTER"},
	{VFW_E_CANNOT_RENDER, "VFW_E_CANNOT_RENDER"},
	{VFW_E_INVALID_FILE_FORMAT, "VFW_E_INVALID_FILE_FORMAT"},
	{VFW_E_NOT_FOUND, "VFW_E_NOT_FOUND"},
	{VFW_E_NOT_IN_GRAPH, "VFW_E_NOT_IN_GRAPH"},
	{VFW_E_UNKNOWN_FILE_TYPE, "VFW_E_UNKNOWN_FILE_TYPE"},
	{VFW_E_UNSUPPORTED_STREAM, "VFW_E_UNSUPPORTED_STREAM"},
	{-1, NULL},
};

int g_unk0x05d516e8;
HWND g_unk0x05d516ec;
int g_unk0x05d516f0;
IGraphBuilder* g_unk0x05d516f4;
IMediaControl* g_unk0x05d516f8;
IMediaEventEx* g_unk0x05d516fc;
IVideoWindow* g_unk0x05d51700;
IBasicVideo* g_unk0x05d51708;
IMediaSeeking* g_unk0x05d5170c;
int g_unk0x05d51714;
int g_unk0x05d51718;
unsigned char g_unk0x05d5171c;
unsigned char g_unk0x05d5171d;

// Reports an error in the debugger.
// Unproven: the unused local.
inline void FUN_0081d1ce(HRESULT hr, const char* file, int line)
{
	char text[256];
	int i;

	if (hr == S_OK)
		return;
	sprintf(text, "%s(%d):  %s\n", file, line, FUN_0081d180(hr));
	OutputDebugString(text);
}

// Plays the movie with this name from the folder of the game.
// FUNCTION: ISLAND2 0x0081c670
void FUN_0081c670(const char* name)
{
	char path[256];

	sprintf(path, "%s%s", g_unk0x009764d4, name);
	FUN_0081c6d3(path, g_unk0x00975b90, 1);
}

// Plays a movie to its end. A key stops it if a is set.
// Unused space: 12 bytes, here i, j and k.
// FUNCTION: ISLAND2 0x0081c6d3
int FUN_0081c6d3(char* name, HWND window, int a)
{
	int result;
	int quit = 0;
	int count;
	int hr;
	int i;
	int j;
	int k;

	if (g_unk0x05d516e8)
		return 0;
	ShowCursor(FALSE);
	ShowCursor(FALSE);
	g_unk0x05d516e8 = 1;
	g_unk0x05d516f0 = a;
	hr = 0;
	if (!g_unk0x00976710.unk0x04)
		g_unk0x05d516ec = window;
	else
		g_unk0x05d516ec = g_unk0x0097675c;
	hr = FUN_0081c850(name);
	if (hr) {
		g_unk0x05d516e8 = 0;
		return -1;
	}
	FUN_0081cb45();
	result = 0;
	count = 0;
	FUN_0042002b(0);
	while (!FUN_0081cea0() && !quit) {
		if (FUN_00404560())
			quit = 1;
		PlatformSleep(0);
	}
	FUN_0081cd16();
	FUN_0042002b(1);
	ShowWindow(g_unk0x05d516ec, SW_SHOW);
	g_unk0x05d516e8 = 0;
	return result;
}

// Opens a movie.
// FUNCTION: ISLAND2 0x0081c850
int FUN_0081c850(char* name)
{
	WCHAR wFile[MAX_PATH];
	HRESULT hr;

	MultiByteToWideChar(CP_ACP, 0, name, -1, wFile, MAX_PATH);
	FUN_0081d1ce(hr = CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER, IID_IGraphBuilder, (void**) &g_unk0x05d516f4), FILE_NAME, 87);
	if (SUCCEEDED(hr)) {
		// The original waits forever for the end of a movie that is not there. It never lacks one, because it asks for its disc.
		if (FAILED(g_unk0x05d516f4->RenderFile(wFile, NULL))) {
			g_unk0x05d516f4->Release();
			g_unk0x05d516f4 = NULL;
			return 1;
		}
		FUN_0081d1ce(hr = g_unk0x05d516f4->QueryInterface(IID_IMediaControl, (void**) &g_unk0x05d516f8), FILE_NAME, 95);
		FUN_0081d1ce(hr = g_unk0x05d516f4->QueryInterface(IID_IMediaEventEx, (void**) &g_unk0x05d516fc), FILE_NAME, 96);
		FUN_0081d1ce(hr = g_unk0x05d516f4->QueryInterface(IID_IMediaSeeking, (void**) &g_unk0x05d5170c), FILE_NAME, 97);
		FUN_0081d1ce(hr = g_unk0x05d516f4->QueryInterface(IID_IVideoWindow, (void**) &g_unk0x05d51700), FILE_NAME, 100);
		FUN_0081d1ce(hr = g_unk0x05d516f4->QueryInterface(IID_IBasicVideo, (void**) &g_unk0x05d51708), FILE_NAME, 101);
		FUN_0081d019();
		FUN_0081d1ce(hr = g_unk0x05d51700->put_Owner((OAHWND) g_unk0x05d516ec), FILE_NAME, 109);
		FUN_0081d1ce(hr = g_unk0x05d51700->put_WindowStyle(WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN), FILE_NAME, 111);
		hr = g_unk0x05d51700->put_AutoShow(OAFALSE);
		hr = g_unk0x05d51700->put_Visible(OATRUE);
		FUN_0081d1ce(hr = g_unk0x05d516fc->SetNotifyWindow((OAHWND) g_unk0x05d516ec, WM_GRAPHNOTIFY, 0), FILE_NAME, 116);
		g_unk0x05d5171c = TRUE;
		g_unk0x05d5171d = FALSE;
		return 0;
	}
	return 1;
}

// Starts the movie.
// Unused space: 4 bytes, here hr.
// FUNCTION: ISLAND2 0x0081cb45
int FUN_0081cb45()
{
	HRESULT hr;

	if (g_unk0x05d516f8->Run() == S_FALSE) {
		g_unk0x05d516f8->Pause();
		PlatformSleep(100);
		g_unk0x05d516f8->Run();
	}
	g_unk0x05d51718 = 2;
	return 0;
}

// Pauses the movie, or lets it go on.
// FUNCTION: ISLAND2 0x0081cbd0
int FUN_0081cbd0()
{
	HRESULT hr;

	if (!g_unk0x05d516f8)
		return -1;
	if (g_unk0x05d51718 == 1 || g_unk0x05d51718 == 0) {
		hr = g_unk0x05d516f8->Run();
		g_unk0x05d51718 = 2;
	} else {
		hr = g_unk0x05d516f8->Pause();
		g_unk0x05d51718 = 1;
	}
	return 0;
}

// Stops the movie and goes back to its beginning.
// FUNCTION: ISLAND2 0x0081cc5d
int FUN_0081cc5d()
{
	HRESULT hr;

	if (!g_unk0x05d516f8 || !g_unk0x05d5170c)
		return -1;
	if (g_unk0x05d51718 == 1 || g_unk0x05d51718 == 2) {
		LONGLONG pos = 0;
		hr = g_unk0x05d516f8->Stop();
		g_unk0x05d51718 = 0;
		hr = g_unk0x05d5170c->SetPositions(&pos, AM_SEEKING_AbsolutePositioning, NULL, AM_SEEKING_NoPositioning);
		g_unk0x05d5171d = FALSE;
	}
	return 0;
}

// Closes the movie.
// FUNCTION: ISLAND2 0x0081cd16
int FUN_0081cd16()
{
	HRESULT hr;

	if (g_unk0x05d516f8)
		hr = g_unk0x05d516f8->Stop();
	if (g_unk0x05d516fc)
		g_unk0x05d516fc->Release();
	g_unk0x05d516fc = NULL;
	if (g_unk0x05d5170c)
		g_unk0x05d5170c->Release();
	g_unk0x05d5170c = NULL;
	if (g_unk0x05d516f8)
		g_unk0x05d516f8->Release();
	g_unk0x05d516f8 = NULL;
	if (g_unk0x05d51708)
		g_unk0x05d51708->Release();
	g_unk0x05d51708 = NULL;
	if (g_unk0x05d51700)
		g_unk0x05d51700->Release();
	g_unk0x05d51700 = NULL;
	if (g_unk0x05d516f4)
		g_unk0x05d516f4->Release();
	g_unk0x05d516f4 = NULL;
	g_unk0x05d51714 = 0;
	g_unk0x05d51718 = 0;
	g_unk0x05d5171c = FALSE;
	g_unk0x05d5171d = FALSE;
	ShowWindow(g_unk0x05d516ec, SW_SHOWNORMAL);
	return 0;
}

// FUNCTION: ISLAND2 0x0081cea0
int FUN_0081cea0()
{
	return g_unk0x05d5171d != 0;
}

// Takes the messages of the window while a movie is open. Returns whether one is.
// FUNCTION: ISLAND2 0x0081ceb2
int __stdcall FUN_0081ceb2(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
	LONG lEventCode;
	LONG lParam1;
	LONG lParam2;
	HRESULT hr;

	if (g_unk0x05d5171c) {
		switch (message) {
		case WM_KEYDOWN:
			if (g_unk0x05d516f0) {
				hr = g_unk0x05d516f8->Stop();
				g_unk0x05d51718 = 0;
				g_unk0x05d5171d = TRUE;
			}
			break;
		case WM_CLOSE:
			FUN_0081cd16();
			break;
		case WM_GRAPHNOTIFY:
			hr = S_OK;
			while (SUCCEEDED(g_unk0x05d516fc->GetEvent(&lEventCode, &lParam1, &lParam2, 0))) {
				hr = g_unk0x05d516fc->FreeEventParams(lEventCode, lParam1, lParam2);
				if (lEventCode == EC_COMPLETE) {
					hr = g_unk0x05d516f8->Stop();
					g_unk0x05d51718 = 0;
					g_unk0x05d5171d = TRUE;
				}
			}
			break;
		}
	}
	return g_unk0x05d5171c;
}

// FUNCTION: ISLAND2 0x0081cff6
void FUN_0081cff6()
{
	FUN_0081cd16();
}

// FUNCTION: ISLAND2 0x0081d007
int FUN_0081d007()
{
	return g_unk0x05d5171c != 0;
}

// Puts the movie in the middle of the screen.
// Unused space: 8 bytes, here i and count.
// FUNCTION: ISLAND2 0x0081d019
int FUN_0081d019()
{
	HRESULT hr;
	LONG lHeight;
	int i;
	int count;
	LONG lWidth;
	RECT rect;

	FUN_0081d1ce(hr = g_unk0x05d51708->GetVideoSize(&lWidth, &lHeight), FILE_NAME, 378);
	rect.right = GetSystemMetrics(SM_CXSCREEN);
	rect.bottom = GetSystemMetrics(SM_CYSCREEN);
	rect.left = rect.top = 0;
	rect.left = (rect.right - lWidth) / 2;
	rect.top = (rect.bottom - lHeight) / 2;
	FUN_0081d1ce(hr = g_unk0x05d51700->SetWindowPosition(rect.left, rect.top, lWidth, lHeight), FILE_NAME, 395);
	return 0;
}

// Stops the movie.
// FUNCTION: ISLAND2 0x0081d128
void FUN_0081d128()
{
	HRESULT hr;

	hr = g_unk0x05d516f8->Stop();
	g_unk0x05d51718 = 0;
	g_unk0x05d5171d = TRUE;
}
// SYNTHETIC: ISLAND2 0x0081d180 SYMBOL
// ?FUN_0081d180@@YAPADJ@Z
// SYNTHETIC: ISLAND2 0x0081d1ce SYMBOL
// ?FUN_0081d1ce@@YAXJPADH@Z
