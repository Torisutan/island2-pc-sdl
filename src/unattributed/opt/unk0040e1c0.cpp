// Lies next to ms\Graphics\c_src\TextureManager.cpp or ms\Graphics\c_src\NewFont.c. Can hold parts of that, or files without a name.
#include "Platform.h"
#include "unk0040e1c0.h"

#include "SDMode.h"
#include "SDText.h"
#include "TextureManager.h"
#include "unk00404d20.h"
#include "unk00404fb0.h"

#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The place of the three colours in a pixel, and how to make 8 bits of each.
struct sUnk0040e2d0 {
	int unk0x00[3];			// the bits below the colour
	int unk0x0c[3];			// 8 minus the bits of the colour
	DWORD unk0x18[3];		// the bits of the colour
};

// FUNCTION: ISLAND2 0x0040e1c0
int FUN_0040e1c0(int a, int* b)
{
	return g_unk0x0097a0f8.FUN_0040dc30(a, b);
}

// FUNCTION: ISLAND2 0x0040e1e0
int FUN_0040e1e0(int a, struct sUnk00411420* b)
{
	return g_unk0x0097a0f8.FUN_0040dce0(a, b);
}

// FUNCTION: ISLAND2 0x0040e200
void FUN_0040e200(int a, char** b, char* c)
{
	g_unk0x0097a0f8.FUN_0040db10(a, b, c);
}

// FUNCTION: ISLAND2 0x0040e220
void FUN_0040e220()
{
	g_unk0x0097a0f8.FUN_0040d420();
}

// FUNCTION: ISLAND2 0x0040e230
void FUN_0040e230(int a, int b, int c, int d)
{
	g_unk0x0097a0f8.FUN_0040d460(a, b, c, d);
}

// FUNCTION: ISLAND2 0x0040e250
int FUN_0040e250()
{
	return g_unk0x0097a0f8.unk0x10;
}

// FUNCTION: ISLAND2 0x0040e260
void FUN_0040e260(int a)
{
	g_unk0x0097a0f8.FUN_0040dd70(a);
}

// FUNCTION: ISLAND2 0x0040e270
void FUN_0040e270(int a)
{
	g_unk0x0097a0f8.FUN_0040def0(0, a);
}

// FUNCTION: ISLAND2 0x0040e290
void FUN_0040e290(int a, int b, int c)
{
	g_unk0x0097a0f8.FUN_0040dd80(a, b, c);
}

// FUNCTION: ISLAND2 0x0040e2b0
void FUN_0040e2b0()
{
	g_unk0x0097a0f8.FUN_0040da40();
}

// FUNCTION: ISLAND2 0x0040e2c0
void FUN_0040e2c0()
{
	FUN_0040e2d0();
}

// The second value and the size of the memset are exchanged in the original.
// Writes what is on the screen to the first free file Lego0000.bmp, Lego0001.bmp and so on.
// FUNCTION: ISLAND2 0x0040e2d0
void FUN_0040e2d0()
{
	char name[MAX_PATH];
	DDSURFACEDESC2 surface;
	BITMAPINFOHEADER info;
	BITMAPFILEHEADER header;
	struct sUnk0040e2d0 format;
	FILE* fp;
	char* line;
	char* pixels;
	char* source;
	char* target;
	char r, g, b;
	int total;
	int last;
	int size;
	int stride;
	char* row;
	unsigned int x, i;
	DWORD mask;

	sprintf(name, "%s\\Lego0000.bmp", FUN_00421888(g_unk0x00976054, "PHOTOS"));
	last = strlen(name) - 5;
	while (PlatformExists(name)) {
		name[last]++;
		if (name[last] > '9') {
			name[last] = '0';
			name[last - 1]++;
			if (name[last - 1] > '9') {
				name[last - 1] = '0';
				name[last - 2]++;
				if (name[last - 2] > '9') {
					name[last - 2] = '0';
					name[last - 3]++;
					if (name[last - 3] > '9')
						return;
				}
			}
		}
	}
	fp = PlatformOpen(name, "wb");
	if (!fp)
		return;
	memset(&surface, 0, sizeof(surface));
	surface.dwSize = sizeof(surface);
	if (g_unk0x0089285c)
		FUN_0040a8f0(g_unk0x0097607c->Lock(NULL, &surface, DDLOCK_WAIT, NULL));
	else
		FUN_0040a8f0(g_unk0x00976080->Lock(NULL, &surface, DDLOCK_WAIT, NULL));
	memset(&format, 0, sizeof(format));
	format.unk0x18[0] = surface.ddpfPixelFormat.dwRBitMask;
	mask = format.unk0x18[0];
	while (!(mask & 1)) {
		mask >>= 1;
		format.unk0x00[0]++;
	}
	while (mask) {
		mask >>= 1;
		format.unk0x0c[0]++;
	}
	format.unk0x0c[0] = 8 - format.unk0x0c[0];
	format.unk0x18[1] = surface.ddpfPixelFormat.dwGBitMask;
	mask = format.unk0x18[1];
	while (!(mask & 1)) {
		mask >>= 1;
		format.unk0x00[1]++;
	}
	while (mask) {
		mask >>= 1;
		format.unk0x0c[1]++;
	}
	format.unk0x0c[1] = 8 - format.unk0x0c[1];
	format.unk0x18[2] = surface.ddpfPixelFormat.dwBBitMask;
	mask = format.unk0x18[2];
	while (!(mask & 1)) {
		mask >>= 1;
		format.unk0x00[2]++;
	}
	while (mask) {
		mask >>= 1;
		format.unk0x0c[2]++;
	}
	format.unk0x0c[2] = 8 - format.unk0x0c[2];
	line = (char*) malloc(surface.dwWidth * 4);
	memset(line, surface.dwWidth * 4, 0);
	size = surface.dwWidth * surface.ddpfPixelFormat.dwRGBBitCount / 8;
	total = surface.lPitch * surface.dwHeight * surface.ddpfPixelFormat.dwRGBBitCount / 8;
	pixels = (char*) malloc(total);
	source = (char*) surface.lpSurface;
	target = pixels;
	for (i = 0; i < surface.dwHeight; i++) {
		memcpy(target, source, size);
		target += surface.lPitch;
		source += surface.lPitch;
	}
	if (g_unk0x0089285c)
		FUN_0040a8f0(g_unk0x0097607c->Unlock(NULL));
	else
		FUN_0040a8f0(g_unk0x00976080->Unlock(NULL));
	header.bfType = 0x4d42;
	header.bfReserved1 = 0;
	header.bfReserved2 = 0;
	header.bfOffBits = 0x36;
	stride = surface.dwWidth * 3;
	if (stride & 3)
		stride += (~stride & 3) + 1;
	header.bfSize = stride * surface.dwHeight + 0x36;
	fwrite(&header.bfType, sizeof(header.bfType), 1, fp);
	fwrite(&header.bfSize, sizeof(header.bfSize), 1, fp);
	fwrite(&header.bfReserved1, sizeof(header.bfReserved1), 1, fp);
	fwrite(&header.bfReserved2, sizeof(header.bfReserved2), 1, fp);
	fwrite(&header.bfOffBits, sizeof(header.bfOffBits), 1, fp);
	info.biSize = sizeof(info);
	info.biWidth = surface.dwWidth;
	info.biHeight = surface.dwHeight;
	info.biPlanes = 1;
	info.biBitCount = 24;
	info.biCompression = BI_RGB;
	info.biSizeImage = 0;
	info.biXPelsPerMeter = 2000;
	info.biYPelsPerMeter = 2000;
	info.biClrUsed = 0;
	info.biClrImportant = 0;
	fwrite(&info, sizeof(info), 1, fp);
	row = pixels + (surface.dwHeight - 1) * surface.lPitch;
	if (surface.ddpfPixelFormat.dwRGBBitCount == 16) {
		for (unsigned int y = 0; y < surface.dwHeight; y++) {
			unsigned short* in = (unsigned short*) row;
			char* out;

			out = line;
			for (x = 0; x < surface.dwWidth; x++) {
				r = (char) ((*in & format.unk0x18[0]) >> format.unk0x00[0]) << format.unk0x0c[0];
				g = (char) ((*in & format.unk0x18[1]) >> format.unk0x00[1]) << format.unk0x0c[1];
				b = (char) ((*in & format.unk0x18[2]) >> format.unk0x00[2]) << format.unk0x0c[2];
				*out++ = b;
				*out++ = g;
				*out++ = r;
				in++;
			}
			fwrite(line, 1, stride, fp);
			row -= surface.lPitch;
		}
	}
	else {
		for (unsigned int y = 0; y < surface.dwHeight; y++) {
			unsigned int* in = (unsigned int*) row;
			char* out;

			out = line;
			for (x = 0; x < surface.dwWidth; x++) {
				r = (char) ((*in & format.unk0x18[0]) >> format.unk0x00[0]);
				g = (char) ((*in & format.unk0x18[1]) >> format.unk0x00[1]);
				b = (char) ((*in & format.unk0x18[2]) >> format.unk0x00[2]);
				*out++ = b;
				*out++ = g;
				*out++ = r;
				in++;
			}
			fwrite(line, 1, stride, fp);
			row -= surface.lPitch;
		}
	}
	fclose(fp);
	free(line);
	free(pixels);
}

// Unproven: the calling convention. It removes two parameters, and nothing calls it.
// FUNCTION: ISLAND2 0x0040e8b0
void __stdcall FUN_0040e8b0(int a, int b)
{
}
