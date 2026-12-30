#ifndef UNK00404FB0_H
#define UNK00404FB0_H

#include <windows.h>
#include <d3d.h>

#define SAFE_RELEASE(p) \
	if (p) { \
		(p)->Release(); \
		(p) = NULL; \
	}

// The formats of the z-buffers of a Direct3D device, filled by FUN_004053d0.
struct sUnk004053d0 {
	int unk0x00;
	DDPIXELFORMAT* unk0x04;
};

// A Direct3D device.
struct sUnk00405fd0 {
	int unk0x00;
	GUID unk0x04;
	struct sUnk004053d0 unk0x14;
	char unk0x1c[128];		// its name
	char unk0x9c[128];		// its description
	D3DDEVICEDESC7 unk0x11c;
};

// The Direct3D devices, filled by FUN_00404fb0.
struct sUnk00404fb0 {
	int unk0x00;
	struct sUnk00405fd0* unk0x04;
};

// A display mode.
struct sUnk004060b0 {
	int unk0x00;			// width
	int unk0x04;			// height
	int unk0x08;			// bits per pixel
	int unk0x0c;			// refresh rate
	int unk0x10;			// can be used
	int unk0x14;
};

// The display modes of a driver.
struct sUnk00405270 {
	int unk0x00;
	struct sUnk004060b0* unk0x04;
};

// A DirectDraw driver.
struct sUnk00405300 {
	int unk0x00;			// the primary one, without a GUID
	GUID unk0x04;
	char unk0x14[128];		// its name
	char unk0x94[128];		// its description
	struct sUnk00405270 unk0x114;
	struct sUnk00404fb0 unk0x11c;
};

// The DirectDraw drivers, filled by FUN_004050f0.
struct sUnk004050f0 {
	int unk0x00;
	struct sUnk00405300* unk0x04;
};

// A format of textures: its number of bits and how far each colour is moved and how many bits it has.
struct sUnk0040b460 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
	int unk0x0c;
	int unk0x10;
	int unk0x14;
	int unk0x18;
	int unk0x1c;
	int unk0x20;
	DDPIXELFORMAT unk0x24;
};

// The formats of textures, filled by FUN_00405420.
struct sUnk00405420 {
	int unk0x00;
	struct sUnk0040b460* unk0x04;
};

// GLOBAL: ISLAND2 0x0088fb6c
extern const char* g_unk0x0088fb6c;
// The smallest mode that is used, and its bits per pixel.
// GLOBAL: ISLAND2 0x0088fb70
extern int g_unk0x0088fb70;
// GLOBAL: ISLAND2 0x0088fb74
extern int g_unk0x0088fb74;
// GLOBAL: ISLAND2 0x0088fb78
extern int g_unk0x0088fb78;

// GLOBAL: ISLAND2 0x00976058
extern struct sUnk004050f0 g_unk0x00976058;
// GLOBAL: ISLAND2 0x00976060
extern int g_unk0x00976060;
// GLOBAL: ISLAND2 0x00976064
extern int g_unk0x00976064;
// GLOBAL: ISLAND2 0x00976068
extern int g_unk0x00976068;
// GLOBAL: ISLAND2 0x0097606c
extern int g_unk0x0097606c;
// GLOBAL: ISLAND2 0x00976070
extern LPDIRECTDRAW7 g_unk0x00976070;
// GLOBAL: ISLAND2 0x00976074
extern LPDIRECT3D7 g_unk0x00976074;
// The front buffer.
// GLOBAL: ISLAND2 0x0097607c
extern LPDIRECTDRAWSURFACE7 g_unk0x0097607c;
// The back buffer in a window.
// GLOBAL: ISLAND2 0x00976080
extern LPDIRECTDRAWSURFACE7 g_unk0x00976080;
// The z-buffer.
// GLOBAL: ISLAND2 0x00976084
extern LPDIRECTDRAWSURFACE7 g_unk0x00976084;
// The back buffer on the full screen.
// GLOBAL: ISLAND2 0x0097608c
extern LPDIRECTDRAWSURFACE7 g_unk0x0097608c;
// GLOBAL: ISLAND2 0x00976090
extern D3DRECT g_unk0x00976090;
// GLOBAL: ISLAND2 0x009760a0
extern D3DDEVICEDESC7 g_unk0x009760a0;
// GLOBAL: ISLAND2 0x0097618c
extern DDCAPS g_unk0x0097618c;
// The bits of the z-buffer.
// GLOBAL: ISLAND2 0x00976308
extern int g_unk0x00976308;
// The bits per pixel of the desktop.
// GLOBAL: ISLAND2 0x0097630c
extern int g_unk0x0097630c;
// Between BeginScene and EndScene.
// GLOBAL: ISLAND2 0x00976310
extern int g_unk0x00976310;
// GLOBAL: ISLAND2 0x00976318
extern struct sUnk00405420 g_unk0x00976318;
// GLOBAL: ISLAND2 0x00976320
extern int g_unk0x00976320;
// GLOBAL: ISLAND2 0x00976324
extern int g_unk0x00976324;
// GLOBAL: ISLAND2 0x00976328
extern int g_unk0x00976328;
// GLOBAL: ISLAND2 0x00976330
extern int g_unk0x00976330;

HRESULT CALLBACK FUN_00405420(LPDDPIXELFORMAT format, LPVOID context);
void FUN_00405630();
void FUN_00405640(int a, int b);
void FUN_00405c20();
void FUN_00405c40();
void FUN_00405c60(HWND* a, int b, int c, int d);
void FUN_00405da0(HWND* a);

#endif
