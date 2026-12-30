// Lies next to ms\Graphics\c_src\Material2.cpp. Can hold parts of that, or files without a name.
#include "unk00404fb0.h"

#include "Material2.h"
#include "SDMode.h"
#include "TextureManager.h"
#include "unk004080a0.h"
#include "unk00404210.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char* g_unk0x0088fb6c = "GInfo.bin";
int g_unk0x0088fb70 = 640;
int g_unk0x0088fb74 = 480;
int g_unk0x0088fb78 = 16;

struct sUnk004050f0 g_unk0x00976058;
int g_unk0x00976060;
int g_unk0x00976064;
int g_unk0x00976068;
int g_unk0x0097606c;
LPDIRECTDRAW7 g_unk0x00976070;
LPDIRECT3D7 g_unk0x00976074;
LPDIRECTDRAWSURFACE7 g_unk0x0097607c;
LPDIRECTDRAWSURFACE7 g_unk0x00976080;
LPDIRECTDRAWSURFACE7 g_unk0x00976084;
LPDIRECTDRAWSURFACE7 g_unk0x0097608c;
D3DRECT g_unk0x00976090;
D3DDEVICEDESC7 g_unk0x009760a0;
DDCAPS g_unk0x0097618c;
int g_unk0x00976308;
int g_unk0x0097630c;
int g_unk0x00976310;
struct sUnk00405420 g_unk0x00976318;
int g_unk0x00976320;
int g_unk0x00976324;
int g_unk0x00976328;
int g_unk0x00976330;

// FUNCTION: ISLAND2 0x00404fb0
HRESULT CALLBACK FUN_00404fb0(LPSTR description, LPSTR name, LPD3DDEVICEDESC7 desc, LPVOID context)
{
	struct sUnk00404fb0* devices = (struct sUnk00404fb0*) context;

	if (desc->dwDeviceRenderBitDepth == DDBD_8)
		return D3DENUMRET_OK;
	if ((desc->dwDevCaps & D3DDEVCAPS_HWRASTERIZATION) && desc->dwMaxTextureHeight && desc->dwMaxTextureWidth) {
		devices->unk0x04 = (struct sUnk00405fd0*) realloc(devices->unk0x04, (devices->unk0x00 + 1) * sizeof(struct sUnk00405fd0));
		memset(&devices->unk0x04[devices->unk0x00], 0, sizeof(struct sUnk00405fd0));
		memcpy(&devices->unk0x04[devices->unk0x00].unk0x11c, desc, sizeof(D3DDEVICEDESC7));
		strcpy(devices->unk0x04[devices->unk0x00].unk0x1c, name);
		strcpy(devices->unk0x04[devices->unk0x00].unk0x9c, description);
		devices->unk0x04[devices->unk0x00].unk0x04 = desc->deviceGUID;
		devices->unk0x00++;
	}
	return D3DENUMRET_OK;
}

// FUNCTION: ISLAND2 0x004050f0
BOOL CALLBACK FUN_004050f0(GUID* guid, LPSTR description, LPSTR name, LPVOID context, HMONITOR monitor)
{
	struct sUnk004050f0* drivers = (struct sUnk004050f0*) context;

	drivers->unk0x04 = (struct sUnk00405300*) realloc(drivers->unk0x04, (drivers->unk0x00 + 1) * sizeof(struct sUnk00405300));
	memset(&drivers->unk0x04[drivers->unk0x00], 0, sizeof(struct sUnk00405300));
	if (!strcmp(name, "\\\\.\\Display1\\U0") || !strcmp(name, "\\\\.\\Display1\\U1"))
		return DDENUMRET_OK;
	strcpy(drivers->unk0x04[drivers->unk0x00].unk0x14, name);
	strcpy(drivers->unk0x04[drivers->unk0x00].unk0x94, description);
	if (guid)
		drivers->unk0x04[drivers->unk0x00].unk0x04 = *guid;
	else
		drivers->unk0x04[drivers->unk0x00].unk0x00 = 1;
	drivers->unk0x00++;
	return DDENUMRET_OK;
}

// FUNCTION: ISLAND2 0x00405270
int FUN_00405270(LPDDSURFACEDESC2 desc)
{
	if (desc->ddpfPixelFormat.dwRGBBitCount != (unsigned int) g_unk0x00976060)
		return 0;
	if (desc->dwWidth < (unsigned int) g_unk0x0088fb70)
		return 0;
	if (desc->dwHeight < (unsigned int) g_unk0x0088fb74)
		return 0;
	if (desc->dwWidth == 640 && desc->dwHeight == 480)
		return 1;
	if (desc->dwWidth == 800 && desc->dwHeight == 600)
		return 1;
	if (desc->dwWidth == 1024 && desc->dwHeight == 768)
		return 1;
	if (desc->dwWidth == 1280 && desc->dwHeight == 1024)
		return 1;
	return 0;
}

// FUNCTION: ISLAND2 0x00405300
HRESULT CALLBACK FUN_00405300(LPDDSURFACEDESC2 desc, LPVOID context)
{
	struct sUnk00405270* modes = &((struct sUnk00405300*) context)->unk0x114;

	if (FUN_00405270(desc)) {
		modes->unk0x04 = (struct sUnk004060b0*) realloc(modes->unk0x04, (modes->unk0x00 + 1) * sizeof(struct sUnk004060b0));
		modes->unk0x04[modes->unk0x00].unk0x00 = desc->dwWidth;
		modes->unk0x04[modes->unk0x00].unk0x04 = desc->dwHeight;
		modes->unk0x04[modes->unk0x00].unk0x0c = desc->dwRefreshRate;
		modes->unk0x04[modes->unk0x00].unk0x08 = desc->ddpfPixelFormat.dwRGBBitCount;
		modes->unk0x04[modes->unk0x00].unk0x14 = 0;
		modes->unk0x04[modes->unk0x00].unk0x10 = 0;
		modes->unk0x00++;
	}
	return DDENUMRET_OK;
}

// FUNCTION: ISLAND2 0x004053d0
HRESULT CALLBACK FUN_004053d0(LPDDPIXELFORMAT format, LPVOID context)
{
	struct sUnk004053d0* formats = (struct sUnk004053d0*) context;

	if (format->dwFlags & DDPF_ZBUFFER) {
		formats->unk0x04 = (DDPIXELFORMAT*) realloc(formats->unk0x04, (formats->unk0x00 + 1) * sizeof(DDPIXELFORMAT));
		formats->unk0x04[formats->unk0x00] = *format;
		formats->unk0x00++;
	}
	return D3DENUMRET_OK;
}

// FUNCTION: ISLAND2 0x00405420
HRESULT CALLBACK FUN_00405420(LPDDPIXELFORMAT format, LPVOID context)
{
	struct sUnk00405420* formats = (struct sUnk00405420*) context;
	DWORD mask;

	if (format->dwRGBBitCount == 8 || !format->dwRBitMask || !format->dwGBitMask || !format->dwBBitMask)
		return D3DENUMRET_OK;

	formats->unk0x04 = (struct sUnk0040b460*) realloc(formats->unk0x04, (formats->unk0x00 + 1) * sizeof(struct sUnk0040b460));
	formats->unk0x04[formats->unk0x00].unk0x24 = *format;
	formats->unk0x04[formats->unk0x00].unk0x04 = 0;
	formats->unk0x04[formats->unk0x00].unk0x0c = 0;
	formats->unk0x04[formats->unk0x00].unk0x14 = 0;
	formats->unk0x04[formats->unk0x00].unk0x1c = 0;
	formats->unk0x04[formats->unk0x00].unk0x08 = 0;
	formats->unk0x04[formats->unk0x00].unk0x10 = 0;
	formats->unk0x04[formats->unk0x00].unk0x18 = 0;
	formats->unk0x04[formats->unk0x00].unk0x20 = 0;

	mask = format->dwRBitMask;
	while (!(mask & 1)) {
		mask >>= 1;
		formats->unk0x04[formats->unk0x00].unk0x04++;
	}
	while (mask & 1) {
		mask >>= 1;
		formats->unk0x04[formats->unk0x00].unk0x08++;
	}
	mask = format->dwGBitMask;
	while (!(mask & 1)) {
		mask >>= 1;
		formats->unk0x04[formats->unk0x00].unk0x0c++;
	}
	while (mask & 1) {
		mask >>= 1;
		formats->unk0x04[formats->unk0x00].unk0x10++;
	}
	mask = format->dwBBitMask;
	while (!(mask & 1)) {
		mask >>= 1;
		formats->unk0x04[formats->unk0x00].unk0x14++;
	}
	while (mask & 1) {
		mask >>= 1;
		formats->unk0x04[formats->unk0x00].unk0x18++;
	}
	mask = format->dwRGBAlphaBitMask;
	if (mask) {
		while (!(mask & 1)) {
			mask >>= 1;
			formats->unk0x04[formats->unk0x00].unk0x1c++;
		}
		while (mask & 1) {
			mask >>= 1;
			formats->unk0x04[formats->unk0x00].unk0x20++;
		}
	}
	formats->unk0x04[formats->unk0x00].unk0x00 = format->dwRGBBitCount;
	formats->unk0x00++;
	return D3DENUMRET_OK;
}

// FUNCTION: ISLAND2 0x00405630
void FUN_00405630()
{
	FUN_004081d0();
}

// FUNCTION: ISLAND2 0x00405640
void FUN_00405640(int a, int b)
{
	HDC dc;
	int i, j, k;
	int found;

	dc = GetDC(g_unk0x00975b90);
	g_unk0x0097630c = GetDeviceCaps(dc, BITSPIXEL);
	ReleaseDC(g_unk0x00975b90, dc);

	if (!FUN_00406710(&g_unk0x00976058)) {
		memset(&g_unk0x00976058, 0, sizeof(g_unk0x00976058));
		DirectDrawEnumerateEx(FUN_004050f0, &g_unk0x00976058, DDENUM_ATTACHEDSECONDARYDEVICES | DDENUM_DETACHEDSECONDARYDEVICES | DDENUM_NONDISPLAYDEVICES);
		for (i = 0; i < g_unk0x00976058.unk0x00; i++) {
			if (!g_unk0x00976058.unk0x04[i].unk0x00)
				FUN_0040a8f0(DirectDrawCreateEx(&g_unk0x00976058.unk0x04[i].unk0x04, (void**) &g_unk0x00976070, IID_IDirectDraw7, NULL));
			else
				FUN_0040a8f0(DirectDrawCreateEx(NULL, (void**) &g_unk0x00976070, IID_IDirectDraw7, NULL));
			FUN_0040a8f0(g_unk0x00976070->QueryInterface(IID_IDirect3D7, (void**) &g_unk0x00976074));
			FUN_0040a8f0(g_unk0x00976074->EnumDevices(FUN_00404fb0, &g_unk0x00976058.unk0x04[i].unk0x11c));
			for (j = 0; j < g_unk0x00976058.unk0x04[i].unk0x11c.unk0x00; j++)
				FUN_0040a8f0(g_unk0x00976074->EnumZBufferFormats(g_unk0x00976058.unk0x04[i].unk0x11c.unk0x04[j].unk0x04, FUN_004053d0, &g_unk0x00976058.unk0x04[i].unk0x11c.unk0x04[j].unk0x14));
			g_unk0x00976060 = 32;
			FUN_0040a8f0(g_unk0x00976070->EnumDisplayModes(0, NULL, &g_unk0x00976058.unk0x04[i], FUN_00405300));
			g_unk0x00976060 = 24;
			FUN_0040a8f0(g_unk0x00976070->EnumDisplayModes(0, NULL, &g_unk0x00976058.unk0x04[i], FUN_00405300));
			g_unk0x00976060 = 16;
			FUN_0040a8f0(g_unk0x00976070->EnumDisplayModes(0, NULL, &g_unk0x00976058.unk0x04[i], FUN_00405300));
			SAFE_RELEASE(g_unk0x00976074);
			SAFE_RELEASE(g_unk0x00976070);
		}
		for (i = 0; i < g_unk0x00976058.unk0x00; i++) {
			if (!g_unk0x00976058.unk0x04[i].unk0x11c.unk0x00) {
				for (j = i; j < g_unk0x00976058.unk0x00 - 1; j++) {
					g_unk0x00976058.unk0x04[j] = g_unk0x00976058.unk0x04[j + 1];
					g_unk0x00976058.unk0x00--;
				}
			}
		}
		for (i = 0; i < g_unk0x00976058.unk0x00; i++) {
			g_unk0x00976710.unk0x00 = i;
			for (j = 0; j < g_unk0x00976058.unk0x04[i].unk0x11c.unk0x00; j++) {
				g_unk0x00976710.unk0x04 = j;
				if (g_unk0x00976058.unk0x04[i].unk0x11c.unk0x04->unk0x14.unk0x00) {
					for (k = 0; k < g_unk0x00976058.unk0x04[i].unk0x114.unk0x00; k++) {
						g_unk0x00976710.unk0x08 = k;
						g_unk0x00976058.unk0x04[i].unk0x114.unk0x04[k].unk0x10 = g_unk0x00976058.unk0x04[i].unk0x11c.unk0x04->unk0x14.unk0x04->dwZBufferBitDepth;
					}
				}
			}
		}
		found = 0;
		for (i = 0; i < g_unk0x00976058.unk0x00 && !found; i++) {
			g_unk0x00976710.unk0x00 = i;
			for (j = 0; j < g_unk0x00976058.unk0x04[i].unk0x11c.unk0x00 && !found; j++) {
				g_unk0x00976710.unk0x04 = j;
				for (k = 0; k < g_unk0x00976058.unk0x04[i].unk0x114.unk0x00 && !found; k++) {
					g_unk0x00976710.unk0x08 = k;
					found = g_unk0x00976058.unk0x04[i].unk0x114.unk0x04[k].unk0x10 != 0;
				}
			}
		}
	}

	if (a) {
		found = 0;
		g_unk0x00976710.unk0x0c = 0;
		for (i = 0; i < g_unk0x00976058.unk0x00 && !found; i++) {
			g_unk0x00976710.unk0x00 = i;
			for (j = 0; j < g_unk0x00976058.unk0x04[i].unk0x11c.unk0x00 && !found; j++) {
				g_unk0x00976710.unk0x04 = j;
				for (k = 0; k < g_unk0x00976058.unk0x04[i].unk0x114.unk0x00 && !found; k++) {
					g_unk0x00976710.unk0x08 = k;
					if (g_unk0x00976058.unk0x04[i].unk0x114.unk0x04[k].unk0x10 && g_unk0x00976058.unk0x04[i].unk0x114.unk0x04[k].unk0x08 == g_unk0x0097630c)
						found = 1;
				}
			}
		}
		SetFocus(g_unk0x00975b90);
		FUN_004088c0(g_unk0x00975b90);
	}
	else {
		g_unk0x00976710.unk0x0c = 1;
		SetFocus(g_unk0x00975b90);
		if (!FUN_00408ef0(g_unk0x00975b90)) {
			found = 0;
			for (i = 0; i < g_unk0x00976058.unk0x00 && !found; i++) {
				g_unk0x00976710.unk0x00 = i;
				for (j = 0; j < g_unk0x00976058.unk0x04[i].unk0x11c.unk0x00 && !found; j++) {
					g_unk0x00976710.unk0x04 = j;
					for (k = 0; k < g_unk0x00976058.unk0x04[i].unk0x114.unk0x00 && !found; k++) {
						g_unk0x00976710.unk0x08 = k;
						if (g_unk0x00976058.unk0x04[i].unk0x114.unk0x04[k].unk0x08 == 16 && g_unk0x00976058.unk0x04[i].unk0x114.unk0x04[k].unk0x04 == 480 && g_unk0x00976058.unk0x04[i].unk0x114.unk0x04[k].unk0x00 == 640)
							found = 1;
					}
				}
			}
			if (!FUN_00408ef0(g_unk0x00975b90))
				exit(-1);
		}
	}
	if ((int) g_unk0x0097618c.dwVidMemFree < 0x3e8000)
		FUN_0040a870(0);
	g_unk0x00979ca0 = g_unk0x00976308 == 16;
	if (g_unk0x00979ca0) {
		g_unk0x008929c8 = 12.0f;
		g_unk0x008929cc = 400.0f;
	}
	else {
		g_unk0x008929c8 = 4.0f;
		g_unk0x008929cc = 600.0f;
	}
}

// FUNCTION: ISLAND2 0x00405c20
void FUN_00405c20()
{
	if (g_unk0x00976310) {
		FUN_0040a510();
		g_unk0x0097606c = 1;
	}
	FUN_00408100();
}

// FUNCTION: ISLAND2 0x00405c40
void FUN_00405c40()
{
	if (g_unk0x0097606c)
		FUN_0040a3a0(0);
}

// FUNCTION: ISLAND2 0x00405c60
void FUN_00405c60(HWND* a, int b, int c, int d)
{
	char text[128];
	int i;

	g_unk0x0088fb70 = c;
	g_unk0x0088fb74 = b;
	g_unk0x0088fb78 = d;
	for (i = 0; i < g_unk0x00976058.unk0x00; i++)
		SendMessage(a[0], CB_ADDSTRING, 0, (LPARAM) g_unk0x00976058.unk0x04[i].unk0x94);
	SendMessage(a[0], CB_SETCURSEL, 0, 0);
	for (i = 0; i < g_unk0x00976058.unk0x04->unk0x114.unk0x00; i++) {
		sprintf(text, "Mode %dx%dx%d", g_unk0x00976058.unk0x04->unk0x114.unk0x04[i].unk0x00, g_unk0x00976058.unk0x04->unk0x114.unk0x04[i].unk0x04, g_unk0x00976058.unk0x04->unk0x114.unk0x04[i].unk0x08);
		SendMessage(a[2], CB_ADDSTRING, 0, (LPARAM) text);
	}
	SendMessage(a[2], CB_SETCURSEL, 0, 0);
	for (i = 0; i < g_unk0x00976058.unk0x04->unk0x11c.unk0x00; i++)
		SendMessage(a[1], CB_ADDSTRING, 0, (LPARAM) g_unk0x00976058.unk0x04->unk0x11c.unk0x04[i].unk0x1c);
	SendMessage(a[1], CB_SETCURSEL, 0, 0);
}

// FUNCTION: ISLAND2 0x00405da0
void FUN_00405da0(HWND* a)
{
	char text[128];
	int i;
	int driver;
	int device;

	driver = SendMessage(a[0], CB_GETCURSEL, 0, 0);
	if (driver != g_unk0x00976324) {
		g_unk0x00976324 = driver;
		g_unk0x00976328 = 0;
		SendMessage(a[1], CB_RESETCONTENT, 0, 0);
		SendMessage(a[2], CB_RESETCONTENT, 0, 0);
		for (i = 0; i < g_unk0x00976058.unk0x04[driver].unk0x11c.unk0x00; i++)
			SendMessage(a[1], CB_ADDSTRING, 0, (LPARAM) g_unk0x00976058.unk0x04[driver].unk0x11c.unk0x04[i].unk0x1c);
		SendMessage(a[1], CB_SETCURSEL, 0, 0);
		for (i = 0; i < g_unk0x00976058.unk0x04[g_unk0x00976324].unk0x114.unk0x00; i++) {
			sprintf(text, "Mode %dx%dx%d", g_unk0x00976058.unk0x04[driver].unk0x114.unk0x04[i].unk0x00, g_unk0x00976058.unk0x04[driver].unk0x114.unk0x04[i].unk0x04, g_unk0x00976058.unk0x04[driver].unk0x114.unk0x04[i].unk0x08);
			SendMessage(a[2], CB_ADDSTRING, 0, (LPARAM) text);
		}
		SendMessage(a[2], CB_SETCURSEL, 0, 0);
	}
	device = SendMessage(a[1], CB_GETCURSEL, 0, 0);
	if (device != g_unk0x00976328) {
		SendMessage(a[2], CB_RESETCONTENT, 0, 0);
		g_unk0x00976328 = device;
		for (i = 0; i < g_unk0x00976058.unk0x04[g_unk0x00976324].unk0x114.unk0x00; i++) {
			sprintf(text, "Mode %dx%dx%d", g_unk0x00976058.unk0x04[driver].unk0x114.unk0x04[i].unk0x00, g_unk0x00976058.unk0x04[driver].unk0x114.unk0x04[i].unk0x04, g_unk0x00976058.unk0x04[driver].unk0x114.unk0x04[i].unk0x08);
			SendMessage(a[2], CB_ADDSTRING, 0, (LPARAM) text);
		}
		SendMessage(a[2], CB_SETCURSEL, 0, 0);
	}
}
