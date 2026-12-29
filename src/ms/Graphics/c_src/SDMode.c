#include "Platform.h"
#include "SDMode.h"

#include "Material2.h"
#include "MSFMV.h"
#include "SDError.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "TextureManager.h"
#include "unk00404210.h"
#include "unk00404fb0.h"
#include "unk004080a0.h"
#include "unk0040a640.h"
#include "unk0040e1c0.h"
#include "unk0040f790.h"
#include "NewFont.h"

#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Graphics\\c_src\\SDMode.c"

#define NUM_DRIVES 26

int g_unk0x008927a8 = 1;
int g_unk0x0089285c = -1;

UINT g_unk0x0097646c[NUM_DRIVES];

char g_unk0x009764d4[128];
char g_unk0x00976554[128];

int g_unk0x009765d4;
int g_unk0x009765d8;

class cUnk40f790* g_unk0x009765e0;
DDSURFACEDESC2 g_unk0x009765e8;

float g_unk0x00976674;
float g_unk0x00976678;
float g_unk0x0097667c;
float g_unk0x00976680;
float g_unk0x00976684;
float g_unk0x00976688;
float g_unk0x0097668c;
float g_unk0x00976690;
float g_unk0x00976694;
int g_unk0x00976698;
int g_unk0x0097669c;
int g_unk0x009766a0;
D3DVIEWPORT2 g_unk0x009766a8;
RECT g_unk0x009766d8;

class cUnk40f790* g_unk0x00976708;
class cUnk40f790* g_unk0x0097670c;

struct sUnk00976710 g_unk0x00976710;
RECT g_unk0x00976720;
HWND g_unk0x00976730;

LPDIRECT3DDEVICE7 g_unk0x00976078;
int g_unk0x00976738;
int g_unk0x0097673c;
int g_unk0x00976740;
int g_unk0x00976744;
class cUnk406760* g_unk0x00976748;
LPDIRECTDRAWCLIPPER g_unk0x0097674c;
int g_unk0x00976754;
HWND g_unk0x0097675c;

struct Vector3 g_unk0x009793b8;
struct Vector3 g_unk0x009793c8;
struct Vector3 g_unk0x00979458;
int g_unk0x00979464;
int g_unk0x00979468;
int g_unk0x00979480;
int g_unk0x00979c84;
int g_unk0x00979c8c;
int g_unk0x00979c98;

// FUNCTION: ISLAND2 0x004081d0
void FUN_004081d0()
{
	if (g_unk0x0089285c == 1 && g_unk0x009765d4) {
		OutputDebugString("SHUTDOWN Message\n");
		g_unk0x009765d4 = 0;
		if (g_unk0x00976070) {
			FUN_0040a8f0(g_unk0x00976070->FlipToGDISurface());
			FUN_0040a8f0(g_unk0x00976070->SetCooperativeLevel(g_unk0x00976730, DDSCL_NORMAL));
		}
		if (g_unk0x00976748) {
			delete g_unk0x00976748;
			g_unk0x00976748 = NULL;
		}
		if (g_unk0x00976318.unk0x04) {
			FUN_0041c050(g_unk0x00976318.unk0x04);
			g_unk0x00976318.unk0x04 = NULL;
		}
		g_unk0x0097a0f8.FUN_0040dff0();
		g_unk0x00979dc0.FUN_0040a9a0();
		FUN_0040f720();
		SAFE_RELEASE(g_unk0x00976078);
		SAFE_RELEASE(g_unk0x00976084);
		SAFE_RELEASE(g_unk0x00976074);
		SAFE_RELEASE(g_unk0x0097607c);
		g_unk0x0097608c = NULL;
		SAFE_RELEASE(g_unk0x00976070);
		ShowWindow(g_unk0x0097675c, SW_MINIMIZE);
	}
}

// FUNCTION: ISLAND2 0x00408310
void FUN_00408310()
{
	if (g_unk0x0089285c == 1 && !g_unk0x009765d4) {
		g_unk0x009765d4 = 1;
		ShowWindow(g_unk0x0097675c, SW_MAXIMIZE);
		OutputDebugString("STARTUP Message\n");
		FUN_00408ef0(g_unk0x00976730);
		g_unk0x0097a0f8.FUN_0040e0b0();
		g_unk0x00979dc0.FUN_0040aa00();
	}
}

// FUNCTION: ISLAND2 0x00408370
void FUN_00408370()
{
	char root[16];
	int i;

	g_unk0x0097646c[1] = DRIVE_REMOVABLE;
	g_unk0x0097646c[0] = DRIVE_REMOVABLE;
	for (i = 2; i < NUM_DRIVES; i++) {
		sprintf(root, "%c:\\", i + 'A');
		g_unk0x0097646c[i] = GetDriveType(root);
	}
}

// Finds the folder of the movies. The original looks for its disc in all drives and waits until it is there; the port needs none.
// FUNCTION: ISLAND2 0x004083d0
int FUN_004083d0()
{
	char path[512];

	if (!g_unk0x008927a8)
		return 6;
	sprintf(g_unk0x009764d4, "%sfmv\\", g_unk0x00975d38);
	sprintf(path, "%sLegoSoftware.mpg", g_unk0x009764d4);
	if (access(path, 0) != 0) {
		// As on the disc: beside the folder _data.
		sprintf(path, "%s..\\Movies\\LegoSoftware.mpg", g_unk0x00975d38);
		if (access(path, 0) == 0)
			sprintf(g_unk0x009764d4, "%s..\\Movies\\", g_unk0x00975d38);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00408530
void FUN_00408530()
{
}

// FUNCTION: ISLAND2 0x00408540
int FUN_00408540()
{
	struct sUnk0041f9c9 pad;

	FUN_0041f6e1();
	if (FUN_0041f9c9(0, &pad) == 0x40000000) {
		FUN_00408120();
		exit(0);
	}
	if (!FUN_004083d0()) {
		if (g_unk0x00979dc0.FUN_0040b090() != 1)
			g_unk0x00979dc0.FUN_0040b0a0(1);
		FUN_0040a3a0(0);
		FUN_00408530();
		FUN_0040a510();
		FUN_00404560();
		g_unk0x009765d8 = 1;
		return 0;
	}
	if (g_unk0x00979dc0.FUN_0040b090() != 2)
		g_unk0x00979dc0.FUN_0040b0a0(2);
	FUN_0040a3a0(0);
	FUN_00408530();
	FUN_0040a510();
	return 1;
}

// FUNCTION: ISLAND2 0x004085f0
void FUN_004085f0()
{
	g_unk0x0097670c = new (FILE_NAME, 35) cUnk40f790(1, 0, D3DFVF_XYZB1);
	g_unk0x00976708 = new (FILE_NAME, 36) cUnk40f790(1, 0, D3DFVF_XYZRHW);
	g_unk0x009765e0 = new (FILE_NAME, 37) cUnk40f790(0x7fff, 0, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX2);
	g_unk0x00976310 = 0;
	g_unk0x00976748 = new cUnk406760;
	FUN_0040a640(1);
	g_unk0x00979458.x = g_unk0x00979458.z = 0.0f;
	g_unk0x00979458.y = 10.0f;
	g_unk0x009793b8.x = 1.0f;
	g_unk0x009793b8.y = 10.0f;
	g_unk0x009793b8.z = 0.0f;
	g_unk0x009793c8.x = 0.0f;
	g_unk0x009793c8.y = 1.0f;
	g_unk0x009793c8.z = 0.0f;
}

// FUNCTION: ISLAND2 0x00408770
void FUN_00408770()
{
	if (g_unk0x00976754)
		FUN_0040a8f0(g_unk0x00976070->SetDisplayMode(g_unk0x00976738, g_unk0x0097673c, g_unk0x00976740, 0, 0));
}

// FUNCTION: ISLAND2 0x004087b0
LRESULT CALLBACK FUN_004087b0(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (FUN_0081ceb2(window, message, wParam, lParam))
		return 1;
	return DefWindowProc(window, message, wParam, lParam);
}

// FUNCTION: ISLAND2 0x004087f0
void FUN_004087f0()
{
	WNDCLASS windowClass;
	HBRUSH brush;

	brush = CreateSolidBrush(0);
	if (!g_unk0x0097675c) {
		windowClass.style = 0;
		windowClass.lpfnWndProc = FUN_004087b0;
		windowClass.cbClsExtra = 0;
		windowClass.cbWndExtra = 0;
		windowClass.hInstance = NULL;
		windowClass.hIcon = NULL;
		windowClass.hCursor = NULL;
		windowClass.hbrBackground = brush;
		windowClass.lpszMenuName = NULL;
		windowClass.lpszClassName = "GRAPHWINDOW";
		RegisterClass(&windowClass);
		g_unk0x0097675c = CreateWindowEx(WS_EX_APPWINDOW, "GRAPHWINDOW", NULL, WS_POPUP, 0, 0, 640, 480, NULL, NULL, NULL, NULL);
		ShowWindow(g_unk0x0097675c, SW_MAXIMIZE);
		SetCursor(NULL);
	}
}

// FUNCTION: ISLAND2 0x00408880
int FUN_00408880()
{
	return g_unk0x00976744;
}

// FUNCTION: ISLAND2 0x00408890
void FUN_00408890(int* a, int* b, int* c, int* d)
{
	*a = g_unk0x00976738;
	*b = g_unk0x0097673c;
	*c = g_unk0x00976740;
	*d = g_unk0x00976754;
}

// FUNCTION: ISLAND2 0x004088c0
void FUN_004088c0(HWND window)
{
	int width;
	int height;
	struct sUnk00405fd0* device;
	DDPIXELFORMAT* formats;
	int count;
	int i;
	D3DVIEWPORT7 viewport;
	RECT rect;

	OutputDebugString("**************STARTING NONEXCLUSIVE SETUP!\n");
	g_unk0x00976730 = window;
	g_unk0x00976754 = 0;
	width = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08].unk0x00;
	g_unk0x00976738 = width;
	height = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08].unk0x04;
	g_unk0x0097673c = height;
	g_unk0x00976740 = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08].unk0x08;
	if (g_unk0x00976740 != g_unk0x0097630c)
		SDERROR_ASSERT(0, FILE_NAME, 0xa1, ("Cant create a %d bpp window on a %d bpp screen!\nTry changing your screen resolution", g_unk0x00976740, g_unk0x0097630c));
	device = &g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x11c.unk0x04[g_unk0x00976710.unk0x04];
	g_unk0x009760a0 = device->unk0x11c;
	if (g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x00)
		FUN_0040a8f0(DirectDrawCreateEx(NULL, (void**) &g_unk0x00976070, IID_IDirectDraw7, NULL));
	else
		FUN_0040a8f0(DirectDrawCreateEx(&g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x04, (void**) &g_unk0x00976070, IID_IDirectDraw7, NULL));
	FUN_0040a8f0(g_unk0x00976070->SetCooperativeLevel(window, DDSCL_NORMAL));
	memset(&g_unk0x009765e8, 0, sizeof(g_unk0x009765e8));
	g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
	g_unk0x009765e8.dwFlags = DDSD_CAPS;
	g_unk0x009765e8.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
	FUN_0040a8f0(g_unk0x00976070->CreateSurface(&g_unk0x009765e8, &g_unk0x0097607c, NULL));
	g_unk0x009765e8.dwWidth = width;
	g_unk0x009765e8.dwHeight = height;
	g_unk0x009765e8.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
	g_unk0x009765e8.ddsCaps.dwCaps = DDSCAPS_3DDEVICE | DDSCAPS_VIDEOMEMORY;
	FUN_0040a8f0(g_unk0x00976070->CreateSurface(&g_unk0x009765e8, &g_unk0x00976080, NULL));
	formats = (DDPIXELFORMAT*) FUN_0041c028(device->unk0x14.unk0x00 * sizeof(DDPIXELFORMAT), 1, FILE_NAME, 0xc5);
	count = 0;
	for (i = 0; i < device->unk0x14.unk0x00; i++) {
		if (device->unk0x14.unk0x04[i].dwZBufferBitDepth == 32)
			memcpy(&formats[count++], &device->unk0x14.unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < device->unk0x14.unk0x00; i++) {
		if (device->unk0x14.unk0x04[i].dwZBufferBitDepth == 24)
			memcpy(&formats[count++], &device->unk0x14.unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < device->unk0x14.unk0x00; i++) {
		if (device->unk0x14.unk0x04[i].dwZBufferBitDepth == 16)
			memcpy(&formats[count++], &device->unk0x14.unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < count; i++) {
		memset(&g_unk0x009765e8, 0, sizeof(g_unk0x009765e8));
		g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
		g_unk0x009765e8.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
		g_unk0x009765e8.ddsCaps.dwCaps = DDSCAPS_ZBUFFER;
		g_unk0x009765e8.dwWidth = width;
		g_unk0x009765e8.dwHeight = height;
		g_unk0x009765e8.ddpfPixelFormat = formats[i];
		g_unk0x009765e8.ddsCaps.dwCaps |= DDSCAPS_VIDEOMEMORY;
		FUN_0040a8f0(g_unk0x00976070->CreateSurface(&g_unk0x009765e8, &g_unk0x00976084, NULL));
		if (g_unk0x00976084) {
			if (g_unk0x00976080->AddAttachedSurface(g_unk0x00976084) == DD_OK) {
				FUN_0040a8f0(g_unk0x00976070->CreateClipper(0, &g_unk0x0097674c, NULL));
				FUN_0040a8f0(g_unk0x0097674c->SetHWnd(0, window));
				FUN_0040a8f0(g_unk0x0097607c->SetClipper(g_unk0x0097674c));
				FUN_0040a8f0(g_unk0x00976070->QueryInterface(IID_IDirect3D7, (void**) &g_unk0x00976074));
				if (g_unk0x00976074->CreateDevice(g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x11c.unk0x04[g_unk0x00976710.unk0x04].unk0x04, g_unk0x00976080, &g_unk0x00976078) == D3D_OK) {
					g_unk0x00976308 = formats[i].dwZBufferBitDepth;
					break;
				}
				SAFE_RELEASE(g_unk0x00976084);
				SAFE_RELEASE(g_unk0x00976074);
			}
			else
				g_unk0x00976084->Release();
		}
	}
	FUN_0041c050(formats);
	viewport.dwX = 0;
	viewport.dwY = 0;
	viewport.dwWidth = width;
	viewport.dwHeight = height;
	viewport.dvMinZ = 0.0f;
	viewport.dvMaxZ = 0.0f;
	g_unk0x00976078->SetViewport(&viewport);
	g_unk0x009766d8.left = 0;
	g_unk0x009766d8.top = 0;
	g_unk0x009766d8.right = width;
	g_unk0x009766d8.bottom = height;
	g_unk0x00976720 = g_unk0x009766d8;
	rect = g_unk0x009766d8;
	g_unk0x00976090.x1 = 0;
	g_unk0x00976090.y1 = 0;
	g_unk0x00976090.x2 = width;
	g_unk0x00976090.y2 = height;
	AdjustWindowRect(&rect, WS_CAPTION, TRUE);
	SetWindowPos(window, NULL, 0, 0, rect.right, rect.bottom, SWP_NOOWNERZORDER);
	ClientToScreen(window, (LPPOINT) &g_unk0x009766d8.left);
	ClientToScreen(window, (LPPOINT) &g_unk0x009766d8.right);
	FUN_0040a8f0(g_unk0x00976078->EnumTextureFormats(FUN_00405420, &g_unk0x00976318));
	g_unk0x00976674 = 0.0f;
	g_unk0x0097667c = 0.0f;
	g_unk0x00976684 = (float) width;
	g_unk0x00976678 = (float) width;
	g_unk0x00976680 = (float) height;
	g_unk0x00976688 = (float) width * 0.5f;
	g_unk0x0097668c = (float) height * 0.5f;
	g_unk0x00976690 = (float) height / (float) width;
	g_unk0x00976694 = 1.0f;
	g_unk0x0097669c = 1;
	g_unk0x009766a0 = 0;
	g_unk0x00976698 = 0;
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR));
	FUN_004085f0();
	memset(&g_unk0x0097618c, 0, sizeof(g_unk0x0097618c));
	g_unk0x0097618c.dwSize = sizeof(g_unk0x0097618c);
	g_unk0x00976070->GetCaps(&g_unk0x0097618c, NULL);
	g_unk0x0089285c = 0;
	g_unk0x009765d4 = 1;
}

// FUNCTION: ISLAND2 0x00408ef0
int FUN_00408ef0(HWND window)
{
	int width;
	int height;
	int bpp;
	struct sUnk00405fd0* device;
	DDPIXELFORMAT* formats;
	int count;
	int i;
	int created = 0;
	GUID guid;
	DDSCAPS2 caps;
	D3DVIEWPORT7 viewport;

	OutputDebugString("**************STARTING EXCLUSIVE SETUP!\n");
	g_unk0x00976730 = window;
	g_unk0x00976754 = 1;
	FUN_004087f0();
	width = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08].unk0x00;
	g_unk0x00976738 = width;
	height = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08].unk0x04;
	g_unk0x0097673c = height;
	bpp = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08].unk0x08;
	g_unk0x00976740 = bpp;
	device = &g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x11c.unk0x04[g_unk0x00976710.unk0x04];
	g_unk0x009760a0 = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x11c.unk0x04[g_unk0x00976710.unk0x04].unk0x11c;
	guid = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x11c.unk0x04[g_unk0x00976710.unk0x04].unk0x04;
	if (g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x00)
		FUN_0040a8f0(DirectDrawCreateEx(NULL, (void**) &g_unk0x00976070, IID_IDirectDraw7, NULL));
	else
		FUN_0040a8f0(DirectDrawCreateEx(&g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x04, (void**) &g_unk0x00976070, IID_IDirectDraw7, NULL));
	FUN_0040a8f0(g_unk0x00976070->SetCooperativeLevel(window, DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT));
	FUN_0040a8f0(g_unk0x00976070->SetDisplayMode(width, height, bpp, 0, 0));
	memset(&g_unk0x009765e8, 0, sizeof(g_unk0x009765e8));
	g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
	g_unk0x009765e8.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
	g_unk0x009765e8.ddsCaps.dwCaps = DDSCAPS_3DDEVICE | DDSCAPS_VIDEOMEMORY | DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;
	g_unk0x009765e8.dwBackBufferCount = 1;
	FUN_0040a8f0(g_unk0x00976070->CreateSurface(&g_unk0x009765e8, &g_unk0x0097607c, NULL));
	if (!g_unk0x0097607c) {
		FUN_0040a8f0(g_unk0x00976070->SetCooperativeLevel(window, DDSCL_NORMAL));
		FUN_0040a8f0(g_unk0x00976070->Release());
		return 0;
	}
	caps.dwCaps = DDSCAPS_BACKBUFFER;
	caps.dwCaps2 = 0;
	caps.dwCaps3 = 0;
	caps.dwCaps4 = 0;
	FUN_0040a8f0(g_unk0x0097607c->GetAttachedSurface(&caps, &g_unk0x0097608c));
	FUN_0040a8f0(g_unk0x00976070->QueryInterface(IID_IDirect3D7, (void**) &g_unk0x00976074));
	g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
	g_unk0x0097608c->GetSurfaceDesc(&g_unk0x009765e8);
	formats = (DDPIXELFORMAT*) FUN_0041c028(device->unk0x14.unk0x00 * sizeof(DDPIXELFORMAT), 1, FILE_NAME, 0x16c);
	count = 0;
	for (i = 0; i < device->unk0x14.unk0x00; i++) {
		if (device->unk0x14.unk0x04[i].dwZBufferBitDepth == 32)
			memcpy(&formats[count++], &device->unk0x14.unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < device->unk0x14.unk0x00; i++) {
		if (device->unk0x14.unk0x04[i].dwZBufferBitDepth == 24)
			memcpy(&formats[count++], &device->unk0x14.unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < device->unk0x14.unk0x00; i++) {
		if (device->unk0x14.unk0x04[i].dwZBufferBitDepth == 16)
			memcpy(&formats[count++], &device->unk0x14.unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < count; i++) {
		memset(&g_unk0x009765e8, 0, sizeof(g_unk0x009765e8));
		g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
		g_unk0x009765e8.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
		g_unk0x009765e8.ddsCaps.dwCaps = DDSCAPS_ZBUFFER;
		g_unk0x009765e8.dwWidth = width;
		g_unk0x009765e8.dwHeight = height;
		g_unk0x009765e8.ddpfPixelFormat = formats[i];
		g_unk0x009765e8.ddsCaps.dwCaps |= DDSCAPS_VIDEOMEMORY;
		FUN_0040a8f0(g_unk0x00976070->CreateSurface(&g_unk0x009765e8, &g_unk0x00976084, NULL));
		if (g_unk0x00976084) {
			if (g_unk0x0097608c->AddAttachedSurface(g_unk0x00976084) == DD_OK) {
				FUN_0040a8f0(g_unk0x00976070->CreateClipper(0, &g_unk0x0097674c, NULL));
				FUN_0040a8f0(g_unk0x0097674c->SetHWnd(0, window));
				FUN_0040a8f0(g_unk0x0097607c->SetClipper(g_unk0x0097674c));
				FUN_0040a8f0(g_unk0x00976070->QueryInterface(IID_IDirect3D7, (void**) &g_unk0x00976074));
				if (g_unk0x00976074->CreateDevice(guid, g_unk0x0097608c, &g_unk0x00976078) == D3D_OK) {
					created = 1;
					g_unk0x00976308 = formats[i].dwZBufferBitDepth;
					break;
				}
				SAFE_RELEASE(g_unk0x00976084);
				SAFE_RELEASE(g_unk0x00976074);
			}
			else
				g_unk0x00976084->Release();
		}
	}
	FUN_0041c050(formats);
	if (!created) {
		FUN_0040a8f0(g_unk0x00976070->SetCooperativeLevel(window, DDSCL_NORMAL));
		FUN_0040a8f0(g_unk0x00976070->Release());
		return 0;
	}
	g_unk0x009766d8.left = 0;
	g_unk0x009766d8.top = 0;
	g_unk0x009766d8.right = width;
	g_unk0x009766d8.bottom = height;
	g_unk0x00976720 = g_unk0x009766d8;
	g_unk0x00976090.x1 = 0;
	g_unk0x00976090.y1 = 0;
	g_unk0x00976090.x2 = width;
	g_unk0x00976090.y2 = height;
	FUN_0040a8f0(g_unk0x00976078->EnumTextureFormats(FUN_00405420, &g_unk0x00976318));
	memset(&g_unk0x009766a8, 0, sizeof(g_unk0x009766a8));
	viewport.dwX = 0;
	viewport.dwY = 0;
	viewport.dwWidth = width;
	viewport.dwHeight = height;
	viewport.dvMinZ = 0.0f;
	viewport.dvMaxZ = 0.0f;
	g_unk0x00976078->SetViewport(&viewport);
	g_unk0x00976674 = 0.0f;
	g_unk0x0097667c = 0.0f;
	g_unk0x00976684 = (float) width;
	g_unk0x00976678 = (float) width - 1.0f;
	g_unk0x00976680 = (float) height - 1.0f;
	g_unk0x00976688 = (float) width * 0.5f;
	g_unk0x0097668c = (float) height * 0.5f;
	g_unk0x00976690 = (float) height / (float) width;
	g_unk0x00976694 = 1.0f;
	g_unk0x0097669c = 1;
	g_unk0x00976698 = 0;
	FUN_0040a640(1);
	OutputDebugString("Finished setup!");
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR));
	memset(&g_unk0x0097618c, 0, sizeof(g_unk0x0097618c));
	g_unk0x0097618c.dwSize = sizeof(g_unk0x0097618c);
	g_unk0x00976070->GetCaps(&g_unk0x0097618c, NULL);
	FUN_004085f0();
	g_unk0x0089285c = 1;
	g_unk0x009765d4 = 1;
	return 1;
}

// FUNCTION: ISLAND2 0x00409570
void FUN_00409570(HWND window)
{
}

// FUNCTION: ISLAND2 0x00409580
int FUN_00409580(HWND window)
{
	PAINTSTRUCT paint;
	HDC dc;
	int bpp;

	dc = BeginPaint(window, &paint);
	bpp = GetDeviceCaps(dc, BITSPIXEL);
	EndPaint(window, &paint);
	return bpp;
}

// FUNCTION: ISLAND2 0x004095c0
struct sUnk004095c0* FUN_004095c0(HWND window)
{
	struct sUnk004095c0* setup;

	setup = (struct sUnk004095c0*) FUN_0041c028(sizeof(struct sUnk004095c0), 1, FILE_NAME, 0x1f6);
	setup->unk0x00 = &g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00];
	setup->unk0x04 = &setup->unk0x00->unk0x11c.unk0x04[g_unk0x00976710.unk0x04];
	setup->unk0x08 = &setup->unk0x04->unk0x14;
	g_unk0x009760a0 = setup->unk0x00->unk0x11c.unk0x04[g_unk0x00976710.unk0x04].unk0x11c;
	setup->unk0x2c = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x11c.unk0x04[g_unk0x00976710.unk0x04].unk0x04;
	if (setup->unk0x00->unk0x00)
		FUN_0040a8f0(DirectDrawCreateEx(NULL, (void**) &g_unk0x00976070, IID_IDirectDraw7, NULL));
	else
		FUN_0040a8f0(DirectDrawCreateEx(&setup->unk0x00->unk0x04, (void**) &g_unk0x00976070, IID_IDirectDraw7, NULL));
	FUN_0040a8f0(g_unk0x00976070->SetCooperativeLevel(window, DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT));
	return setup;
}

// FUNCTION: ISLAND2 0x004096c0
void FUN_004096c0(HWND window, struct sUnk004095c0* setup)
{
	FUN_0040a8f0(g_unk0x00976070->SetCooperativeLevel(window, DDSCL_NORMAL));
	SAFE_RELEASE(g_unk0x00976070);
	FUN_0041c050(setup);
}

// FUNCTION: ISLAND2 0x00409700
int FUN_00409700(HWND window, struct sUnk004095c0* setup)
{
	struct sUnk004060b0* mode;
	int width;
	int height;
	int bpp;
	DDPIXELFORMAT* formats;
	int count;
	int i;
	int depth = 0;
	DDSCAPS2 caps;
	char text[256];

	g_unk0x00976730 = window;
	g_unk0x00976754 = 1;
	mode = &g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08];
	width = mode->unk0x00;
	height = mode->unk0x04;
	bpp = mode->unk0x08;
	sprintf(text, "Testing Mode %dx%dx%d\n", width, height, bpp);
	OutputDebugString(text);
	FUN_0040a8f0(g_unk0x00976070->SetDisplayMode(width, height, bpp, 0, 0));
	memset(&g_unk0x009765e8, 0, sizeof(g_unk0x009765e8));
	g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
	g_unk0x009765e8.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
	g_unk0x009765e8.ddsCaps.dwCaps = DDSCAPS_3DDEVICE | DDSCAPS_VIDEOMEMORY | DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;
	g_unk0x009765e8.dwBackBufferCount = 1;
	FUN_0040a8f0(g_unk0x00976070->CreateSurface(&g_unk0x009765e8, &g_unk0x0097607c, NULL));
	if (!g_unk0x0097607c)
		return 0;
	caps.dwCaps = DDSCAPS_BACKBUFFER;
	caps.dwCaps2 = 0;
	caps.dwCaps3 = 0;
	caps.dwCaps4 = 0;
	FUN_0040a8f0(g_unk0x0097607c->GetAttachedSurface(&caps, &g_unk0x0097608c));
	FUN_0040a8f0(g_unk0x00976070->QueryInterface(IID_IDirect3D7, (void**) &g_unk0x00976074));
	g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
	g_unk0x0097608c->GetSurfaceDesc(&g_unk0x009765e8);
	formats = (DDPIXELFORMAT*) FUN_0041c028(setup->unk0x08->unk0x00 * sizeof(DDPIXELFORMAT), 1, FILE_NAME, 0x235);
	count = 0;
	for (i = 0; i < setup->unk0x08->unk0x00; i++) {
		if (setup->unk0x08->unk0x04[i].dwZBufferBitDepth == 32)
			memcpy(&formats[count++], &setup->unk0x08->unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < setup->unk0x08->unk0x00; i++) {
		if (setup->unk0x08->unk0x04[i].dwZBufferBitDepth == 24)
			memcpy(&formats[count++], &setup->unk0x08->unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < setup->unk0x08->unk0x00; i++) {
		if (setup->unk0x08->unk0x04[i].dwZBufferBitDepth == 16)
			memcpy(&formats[count++], &setup->unk0x08->unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < count; i++) {
		memset(&g_unk0x009765e8, 0, sizeof(g_unk0x009765e8));
		g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
		g_unk0x009765e8.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
		g_unk0x009765e8.ddsCaps.dwCaps = DDSCAPS_ZBUFFER;
		g_unk0x009765e8.dwWidth = width;
		g_unk0x009765e8.dwHeight = height;
		g_unk0x009765e8.ddpfPixelFormat = formats[i];
		g_unk0x009765e8.ddsCaps.dwCaps |= DDSCAPS_VIDEOMEMORY;
		FUN_0040a8f0(g_unk0x00976070->CreateSurface(&g_unk0x009765e8, &g_unk0x00976084, NULL));
		if (g_unk0x00976084) {
			if (g_unk0x0097608c->AddAttachedSurface(g_unk0x00976084) == DD_OK) {
				FUN_0040a8f0(g_unk0x00976070->CreateClipper(0, &g_unk0x0097674c, NULL));
				FUN_0040a8f0(g_unk0x0097674c->SetHWnd(0, window));
				FUN_0040a8f0(g_unk0x0097607c->SetClipper(g_unk0x0097674c));
				FUN_0040a8f0(g_unk0x00976070->QueryInterface(IID_IDirect3D7, (void**) &g_unk0x00976074));
				if (g_unk0x00976074->CreateDevice(setup->unk0x2c, g_unk0x0097608c, &g_unk0x00976078) == D3D_OK) {
					depth = formats[i].dwZBufferBitDepth;
					break;
				}
				SAFE_RELEASE(g_unk0x00976084);
				SAFE_RELEASE(g_unk0x00976074);
			}
			else {
				g_unk0x00976084->Release();
				g_unk0x00976084 = NULL;
			}
		}
	}
	FUN_0041c050(formats);
	SAFE_RELEASE(g_unk0x00976078);
	SAFE_RELEASE(g_unk0x00976084);
	SAFE_RELEASE(g_unk0x00976074);
	SAFE_RELEASE(g_unk0x0097607c);
	g_unk0x0097608c = NULL;
	return depth;
}

// Unproven: the pointers adapter and depths; FUN_004095c0 keeps the same three pointers in its structure.
// FUNCTION: ISLAND2 0x00409ba0
int FUN_00409ba0(HWND window)
{
	int width;
	int height;
	int bpp;
	struct sUnk00405300* adapter;
	struct sUnk00405fd0* device;
	struct sUnk004053d0* depths;
	DDPIXELFORMAT* formats;
	int count;
	int i;
	int created = 0;
	GUID guid;
	DDSCAPS2 caps;
	D3DVIEWPORT7 viewport;
	char text[128];

	OutputDebugString("**************STARTING EXCLUSIVE SETUP!\n");
	g_unk0x00976730 = window;
	g_unk0x00976754 = 1;
	FUN_004087f0();
	width = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08].unk0x00;
	g_unk0x00976738 = width;
	height = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08].unk0x04;
	g_unk0x0097673c = height;
	bpp = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x114.unk0x04[g_unk0x00976710.unk0x08].unk0x08;
	g_unk0x00976740 = bpp;
	adapter = &g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00];
	device = &adapter->unk0x11c.unk0x04[g_unk0x00976710.unk0x04];
	depths = &device->unk0x14;
	g_unk0x009760a0 = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x11c.unk0x04[g_unk0x00976710.unk0x04].unk0x11c;
	guid = g_unk0x00976058.unk0x04[g_unk0x00976710.unk0x00].unk0x11c.unk0x04[g_unk0x00976710.unk0x04].unk0x04;
	sprintf(text, "Setting Mode %dx%dx%d\n", width, height, bpp);
	OutputDebugString(text);
	FUN_0040a8f0(g_unk0x00976070->SetDisplayMode(width, height, bpp, 0, 0));
	UpdateWindow(window);
	memset(&g_unk0x009765e8, 0, sizeof(g_unk0x009765e8));
	g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
	g_unk0x009765e8.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
	g_unk0x009765e8.ddsCaps.dwCaps = DDSCAPS_3DDEVICE | DDSCAPS_VIDEOMEMORY | DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;
	g_unk0x009765e8.dwBackBufferCount = 1;
	if (g_unk0x00976070->CreateSurface(&g_unk0x009765e8, &g_unk0x0097607c, NULL) != DD_OK)
		return 0;
	caps.dwCaps = DDSCAPS_BACKBUFFER;
	caps.dwCaps2 = 0;
	caps.dwCaps3 = 0;
	caps.dwCaps4 = 0;
	FUN_0040a8f0(g_unk0x0097607c->GetAttachedSurface(&caps, &g_unk0x0097608c));
	FUN_0040a8f0(g_unk0x00976070->QueryInterface(IID_IDirect3D7, (void**) &g_unk0x00976074));
	g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
	g_unk0x0097608c->GetSurfaceDesc(&g_unk0x009765e8);
	formats = (DDPIXELFORMAT*) FUN_0041c028(depths->unk0x00 * sizeof(DDPIXELFORMAT), 1, FILE_NAME, 0x2a9);
	count = 0;
	for (i = 0; i < depths->unk0x00; i++) {
		if (depths->unk0x04[i].dwZBufferBitDepth == 32)
			memcpy(&formats[count++], &depths->unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < depths->unk0x00; i++) {
		if (depths->unk0x04[i].dwZBufferBitDepth == 24)
			memcpy(&formats[count++], &depths->unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < depths->unk0x00; i++) {
		if (depths->unk0x04[i].dwZBufferBitDepth == 16)
			memcpy(&formats[count++], &depths->unk0x04[i], sizeof(DDPIXELFORMAT));
	}
	for (i = 0; i < count; i++) {
		memset(&g_unk0x009765e8, 0, sizeof(g_unk0x009765e8));
		g_unk0x009765e8.dwSize = sizeof(g_unk0x009765e8);
		g_unk0x009765e8.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
		g_unk0x009765e8.ddsCaps.dwCaps = DDSCAPS_ZBUFFER;
		g_unk0x009765e8.dwWidth = width;
		g_unk0x009765e8.dwHeight = height;
		g_unk0x009765e8.ddpfPixelFormat = formats[i];
		g_unk0x009765e8.ddsCaps.dwCaps |= DDSCAPS_VIDEOMEMORY;
		FUN_0040a8f0(g_unk0x00976070->CreateSurface(&g_unk0x009765e8, &g_unk0x00976084, NULL));
		if (g_unk0x00976084) {
			if (g_unk0x0097608c->AddAttachedSurface(g_unk0x00976084) == DD_OK) {
				FUN_0040a8f0(g_unk0x00976070->CreateClipper(0, &g_unk0x0097674c, NULL));
				FUN_0040a8f0(g_unk0x0097674c->SetHWnd(0, window));
				FUN_0040a8f0(g_unk0x0097607c->SetClipper(g_unk0x0097674c));
				FUN_0040a8f0(g_unk0x00976070->QueryInterface(IID_IDirect3D7, (void**) &g_unk0x00976074));
				if (g_unk0x00976074->CreateDevice(guid, g_unk0x0097608c, &g_unk0x00976078) == D3D_OK) {
					created = 1;
					g_unk0x00976308 = formats[i].dwZBufferBitDepth;
					break;
				}
				SAFE_RELEASE(g_unk0x00976084);
				SAFE_RELEASE(g_unk0x00976074);
			}
			else
				g_unk0x00976084->Release();
		}
	}
	FUN_0041c050(formats);
	if (!created) {
		sprintf(text, "Deleting Primary %X\n", g_unk0x0097607c);
		OutputDebugString(text);
		SAFE_RELEASE(g_unk0x0097607c);
		return 0;
	}
	g_unk0x009766d8.left = 0;
	g_unk0x009766d8.top = 0;
	g_unk0x009766d8.right = width;
	g_unk0x009766d8.bottom = height;
	g_unk0x00976720 = g_unk0x009766d8;
	g_unk0x00976090.x1 = 0;
	g_unk0x00976090.y1 = 0;
	g_unk0x00976090.x2 = width;
	g_unk0x00976090.y2 = height;
	memset(&g_unk0x009766a8, 0, sizeof(g_unk0x009766a8));
	viewport.dwX = 0;
	viewport.dwY = 0;
	viewport.dwWidth = width;
	viewport.dwHeight = height;
	viewport.dvMinZ = 0.0f;
	viewport.dvMaxZ = 0.0f;
	g_unk0x00976078->SetViewport(&viewport);
	g_unk0x00976674 = 0.0f;
	g_unk0x0097667c = 0.0f;
	g_unk0x00976684 = (float) width;
	g_unk0x00976678 = (float) width - 1.0f;
	g_unk0x00976680 = (float) height - 1.0f;
	g_unk0x00976688 = (float) width * 0.5f;
	g_unk0x0097668c = (float) height * 0.5f;
	g_unk0x00976690 = (float) height / (float) width;
	g_unk0x00976694 = 1.0f;
	g_unk0x0097669c = 1;
	g_unk0x00976698 = 0;
	FUN_0040a640(1);
	OutputDebugString("Finished setup!");
	FUN_004085f0();
	g_unk0x0089285c = 1;
	g_unk0x009765d4 = 1;
	return 1;
}

// Unproven: the members and the size of the object, whose address is not known.
// A global object whose constructor is empty. No code uses the object.
// Evidence: 0x0040a1e0 is in the table of start-up functions and only calls 0x0040a1f0, which only returns.
class cUnk40a1f0 {
public:
	cUnk40a1f0() {}
};

cUnk40a1f0 g_unk40a1f0;
// SYNTHETIC: ISLAND2 0x0040a1e0
// $E2
// SYNTHETIC: ISLAND2 0x0040a1f0
// $E1

// FUNCTION: ISLAND2 0x0040a200
void FUN_0040a200(struct Vector3* a, struct Vector3* b, struct Vector3* c)
{
	g_unk0x00979458 = *a;
	g_unk0x009793b8 = *b;
	g_unk0x009793c8 = *c;
}

// FUNCTION: ISLAND2 0x0040a260
float FUN_0040a260(struct Vector3* a)
{
	float x = a->x - g_unk0x00979458.x;
	float y = a->y - g_unk0x00979458.y;
	float z = a->z - g_unk0x00979458.z;

	return x * x + y * y + z * z;
}

// FUNCTION: ISLAND2 0x0040a2a0
void FUN_0040a2a0(int a)
{
	g_unk0x00979464 = a;
}

// FUNCTION: ISLAND2 0x0040a2b0
void* FUN_0040a2b0()
{
	DDSURFACEDESC2 surface;

	memset(&surface, 0, sizeof(surface));
	surface.dwSize = sizeof(surface);
	FUN_0040a8f0(g_unk0x00976080->Lock(NULL, &surface, DDLOCK_WAIT, NULL));
	return surface.lpSurface;
}

// FUNCTION: ISLAND2 0x0040a300
void FUN_0040a300()
{
	FUN_0040a8f0(g_unk0x00976080->Unlock(NULL));
	if (g_unk0x0089285c) {
		while (g_unk0x0097607c->Flip(NULL, DDFLIP_WAIT) == DDERR_WASSTILLDRAWING)
			;
	}
	else {
		while (g_unk0x0097607c->Blt(&g_unk0x009766d8, g_unk0x00976080, &g_unk0x00976720, DDBLT_WAIT, NULL) == DDERR_WASSTILLDRAWING)
			;
	}
}

// FUNCTION: ISLAND2 0x0040a3a0
void FUN_0040a3a0(int a)
{
	struct Matrix4 view;
	struct Matrix4 projection;
	HRESULT result;
	int depthTest;

	if (!g_unk0x009765d4)
		return;
	depthTest = FUN_0040a6a0();
	FUN_0040a640(1);
	if (g_unk0x00979dc0.unk0x90 == 0.0f)
		result = g_unk0x00976078->Clear(1, &g_unk0x00976090, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
	else
		result = g_unk0x00976078->Clear(1, &g_unk0x00976090, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, g_unk0x00979464, 1.0f, 0);
	FUN_0040a640(depthTest);
	if (result == DDERR_SURFACELOST)
		g_unk0x00976070->RestoreAllSurfaces();
	result = g_unk0x00976078->BeginScene();
	g_unk0x00976310 = 1;
	if (result != DDERR_SURFACELOST) {
		if (result != D3D_OK)
			FUN_0040a8f0(result);
		FUN_004109e0(&view, &g_unk0x00979458, &g_unk0x009793b8, &g_unk0x009793c8);
		FUN_00410eb0(&view);
		FUN_0040fe60(&projection, g_unk0x008929a8, 0.75f, g_unk0x008929ac, g_unk0x008929b0);
		FUN_0040a8f0(g_unk0x00976078->SetTransform(D3DTRANSFORMSTATE_PROJECTION, (LPD3DMATRIX) &projection));
	}
	else {
		g_unk0x00976070->RestoreAllSurfaces();
		g_unk0x00976078->BeginScene();
	}
}

// FUNCTION: ISLAND2 0x0040a4f0
void FUN_0040a4f0()
{
}

// FUNCTION: ISLAND2 0x0040a500
void FUN_0040a500()
{
}

// FUNCTION: ISLAND2 0x0040a510
void FUN_0040a510()
{
	HRESULT result;
	int show;

	if (!g_unk0x009765d4)
		return;
	g_unk0x00979dc0.FUN_0040aa70();
	FUN_0040e220();
	result = g_unk0x00976078->EndScene();
	g_unk0x00976310 = 0;
	show = TestModeFrame();
	if (result != D3D_OK) {
		if (result != DDERR_SURFACELOST)
			FUN_0040a8f0(result);
		else {
			g_unk0x00976070->RestoreAllSurfaces();
			return;
		}
	}
	if (!show)
		;
	else if (g_unk0x0089285c) {
		while (g_unk0x0097607c->Flip(NULL, DDFLIP_WAIT) == DDERR_WASSTILLDRAWING)
			;
	}
	else {
		while (g_unk0x0097607c->Blt(&g_unk0x009766d8, g_unk0x00976080, &g_unk0x00976720, DDBLT_WAIT, NULL) == DDERR_WASSTILLDRAWING)
			;
	}
	if (g_unk0x00979468) {
		FUN_0040e2c0();
		g_unk0x00979468 = 0;
	}
	if (g_unk0x00976330) {
		FUN_004061e0(g_unk0x00976068, g_unk0x00976064);
		g_unk0x00976330 = 0;
	}
	if (g_unk0x00979c84)
		FUN_0040a870(g_unk0x00979480);
}
