#ifndef TEXTUREMANAGER_H
#define TEXTUREMANAGER_H

#include <windows.h>
#include <d3d.h>
#include <stdio.h>

#include "SDMem2.h"

class cUnk411390;
class cUnk411420;
struct sUnk0040b460;
struct sUnk00411420;

// An error of DirectDraw and its text.
struct sUnk0040a8f0 {
	HRESULT unk0x00;
	const char* unk0x04;
};

// A corner on the screen, as Direct3D reads it: D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1.
struct sUnk0040aa70 {
	float unk0x00;			// x
	float unk0x04;			// y
	float unk0x08;			// z
	float unk0x0c;			// 1 / w
	int unk0x10;			// colour
	float unk0x14;			// u
	float unk0x18;			// v
};

// What FUN_0040c010 writes into every smaller surface of a texture.
struct sUnk0040c010 {
	struct sUnk0040b460* unk0x00;
	int unk0x04;			// width
	int unk0x08;			// height
	char* unk0x0c;			// the palette
	char* unk0x10;			// the pixels
};

// A texture that moves, from a file "wib".
struct sUnk0040d4c0 {
	int unk0x00;			// width
	int unk0x04;			// height
	int unk0x08;			// 0 without an alpha channel, 1 with one bit
	int unk0x0c;			// the number of pictures
	int unk0x10;			// the size of a picture
	char** unk0x14;			// the pictures
	int unk0x18;			// the number of steps
	int* unk0x1c;			// the picture of each step
	float unk0x20;			// the step
	int unk0x24;			// the step that the surface shows
	int unk0x28;			// 0 runs again and again, 1 once, 2 stands
	DDSURFACEDESC2 unk0x2c;
};

// One texture.
struct sUnk0040ca40 {
	int unk0x00;			// loaded
	char unk0x04[128];		// the name of its file
	int unk0x84;			// 1 wraps u, 2 wraps v, 0x80 always has the full size
	int unk0x88;			// how u is wrapped, a D3DTEXTUREADDRESS
	int unk0x8c;			// how v is wrapped
	int unk0x90[4];
	int unk0xa0;			// width
	int unk0xa4;			// height
	int unk0xa8[3];
	int unk0xb4;			// has more than one bit of alpha
	LPDIRECTDRAWSURFACE7 unk0xb8;
	int unk0xbc[5];
	struct sUnk0040b460* unk0xd0;	// its format
	struct sUnk0040d4c0* unk0xd4;
};

// The head of a targa file.
struct sUnk0040c0c0 {
	char unk0x00;			// the length of the text behind it
	char unk0x01;			// has a palette
	char unk0x02;			// 8 if it is packed
	short unk0x04;
	short unk0x06;			// the number of colours in the palette
	char unk0x08;			// the bits of such a colour
	short unk0x0a;
	short unk0x0c;
	short unk0x0e;			// width
	short unk0x10;			// height
	char unk0x12;			// bits per pixel
	char unk0x13;
};

// A targa file.
// VTABLE: ISLAND2 0x00887040
class cUnk887040 {
public:
	cUnk887040() : unk0x18(NULL), unk0x1c(NULL)
	{
	}

	virtual ~cUnk887040()
	{
		if (unk0x18)
			delete[] unk0x18;
		if (unk0x1c)
			delete[] unk0x1c;
	}

	struct sUnk0040c0c0 unk0x04;
	char* unk0x18;			// the pixels
	char* unk0x1c;			// the palette
};

// The backdrop and other pictures of the loading screen.
class cUnk40a960 {
public:
	cUnk40a960();
	~cUnk40a960();

	void FUN_0040a9a0();
	void FUN_0040aa00();
	void FUN_0040aa70();
	int FUN_0040b090();
	void FUN_0040b0a0(int a);

	int unk0x00;
	char unk0x04[128];
	int unk0x84;
	int unk0x88;
	int unk0x8c;
	float unk0x90;			// if it is not 0, Clear sets the colour g_unk0x00979464
	struct sUnk0040ca40 unk0x94[2];	// the two sides of the picture that turns
	int unk0x244;
	float unk0x248;
	float unk0x24c;
	struct sUnk0040ca40 unk0x250;
};

// The textures.
class cUnk40dae0 {
public:
	cUnk40dae0();
	~cUnk40dae0();

	void FUN_0040ca40(const char* a, struct sUnk0040ca40* b, char c);
	void FUN_0040d310(struct sUnk0040ca40* a);
	void FUN_0040d420();
	void FUN_0040d460(int a, int b, int c, int d);
	char FUN_0040d4c0(const char* a, struct sUnk0040ca40* b, char c);
	void FUN_0040da40();
	void FUN_0040db10(int a, char** b, char* c);
	int FUN_0040dbb0(int a);
	void FUN_0040dc20(FILE* a, int b);
	int FUN_0040dc30(int a, int* b);
	int FUN_0040dce0(int a, struct sUnk00411420* b);
	void FUN_0040dd70(int a);
	void FUN_0040dd80(int a, int b, int c);
	void FUN_0040ddb0(int a);
	void FUN_0040dde0(int a);
	void FUN_0040def0(int a, int b);
	void FUN_0040dff0();
	void FUN_0040e0b0();

	int unk0x00;
	int unk0x04;
	int unk0x08;			// how many there are of the next
	class cUnk411420** unk0x0c;
	int unk0x10;			// the number of textures
	struct sUnk0040ca40* unk0x14;
	int unk0x18;			// how many there are of the next
	class cUnk411390** unk0x1c;
};

// If it is not 0 and there are two fonts, FUN_0040dde0 takes the first texture for all but that of the second font.
// GLOBAL: ISLAND2 0x008929b8
extern int g_unk0x008929b8;
// Whether textures keep their full size. If not, all but some are loaded at half of it.
// GLOBAL: ISLAND2 0x008929bc
extern int g_unk0x008929bc;
// GLOBAL: ISLAND2 0x00892a28
extern struct sUnk0040a8f0 g_unk0x00892a28[];
// The texture in use, and its stage.
// GLOBAL: ISLAND2 0x0089528c
extern int g_unk0x0089528c;
// GLOBAL: ISLAND2 0x00895290
extern int g_unk0x00895290;
// GLOBAL: ISLAND2 0x00979c9c
extern int g_unk0x00979c9c;
// The middle of the screen.
// GLOBAL: ISLAND2 0x00979cac
extern int g_unk0x00979cac;
// The two texts of the loading screen.
// GLOBAL: ISLAND2 0x00979cb0
extern char g_unk0x00979cb0[128];
// GLOBAL: ISLAND2 0x00979d30
extern int g_unk0x00979d30;
// GLOBAL: ISLAND2 0x00979d34
extern char g_unk0x00979d34[128];
// The height and the width of the text.
// GLOBAL: ISLAND2 0x00979db4
extern int g_unk0x00979db4;
// GLOBAL: ISLAND2 0x00979db8
extern int g_unk0x00979db8;
// GLOBAL: ISLAND2 0x00979dbc
extern struct sUnk00421226* g_unk0x00979dbc;
// GLOBAL: ISLAND2 0x0097a0e8
extern int g_unk0x0097a0e8;
// A copy of the text that nobody reads. The original has 4 bytes here and writes over the two variables behind it.
// GLOBAL: ISLAND2 0x0097a0ec
extern char g_unk0x0097a0ec[128];
// GLOBAL: ISLAND2 0x0097a0f0
extern int g_unk0x0097a0f0;
// GLOBAL: ISLAND2 0x0097a1fc
extern int g_unk0x0097a1fc;
// GLOBAL: ISLAND2 0x00979dc0
extern class cUnk40a960 g_unk0x00979dc0;
// GLOBAL: ISLAND2 0x0097a0f8
extern class cUnk40dae0 g_unk0x0097a0f8;

void FUN_0040a870(int a);
void FUN_0040dda0(int a);
void FUN_0040a8f0(HRESULT result);
int FUN_0040b460(int a);
void FUN_0040b560(char* a, char* b, int c, int d, int e, int f, int g, struct sUnk0040b460* h, char* i);
HRESULT CALLBACK FUN_0040c010(LPDIRECTDRAWSURFACE7 surface, LPDDSURFACEDESC2 desc, LPVOID context);
void FUN_0040c0c0(struct sUnk0040c0c0* a, char** b, char* c);
int FUN_0040c210(unsigned char* a, int b, int c);
char* FUN_0040c2d0(struct sUnk0040c0c0* a, char* b, int* c);
void FUN_0040c650(struct sUnk0040c0c0* a, char* b, char* c, int d);
char FUN_0040c760(char* a, class cUnk887040* b);

#endif
