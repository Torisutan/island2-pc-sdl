#include <string.h>

#include "Common/Z02LGI/c_hdrs/Music.h"
#include "compiler.h"
#include "PCDBG_File.h"
#include "Platform.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "SoundClass.h"
#include "unk00403e10.h"
#include "unk00411490.h"
#include "unk004296d0.h"
#include "unk00440fe0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\Music.c"

struct sUnk0041af55 g_unk0x008a8e60 = {FUN_00453a08, FUN_00453bb9, FUN_00454086, FUN_00453bd3, FUN_00453c0f, FUN_00453bea};

unsigned char g_unk0x05d4a308;
unsigned char g_unk0x05d4a309;

// As the original turns floats into unsigned ints: the low half of a 64-bit number. Actors that are not there are 1.0e38 or a number below 0 away.
static unsigned int Distance(struct sUnk00401b8e* a)
{
	float distance = FUN_0086d3ca(a);

	if (!(distance > -9.0e18f && distance < 9.0e18f))
		return 0;
	return (unsigned int) (long long) distance;
}

// FUNCTION: ISLAND2 0x004535f0
void FUN_004535f0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, int c)
{
	struct sUnk004535f0* pThis = (struct sUnk004535f0*) b;
	unsigned int infoDist = Distance(&g_unk0x00975e44[124]);
	unsigned int toLaura = Distance(&g_unk0x00975e44[120]);
	unsigned int papa = Distance(&g_unk0x00975e44[123]);
	unsigned int distMama = Distance(&g_unk0x00975e44[126]);
	unsigned int dNick = Distance(&g_unk0x00975e44[121]);
	int volume;
	int frame;

	if (infoDist <= pThis->unk0x14) {
		if (pThis->unk0x4c != 1) {
			FUN_00429ee0(pThis->unk0x28);
			pThis->unk0x4c = 1;
			pThis->unk0x54 = 0;
		}
	}
	else if (toLaura <= pThis->unk0x14) {
		if (pThis->unk0x4c != 2) {
			FUN_00429ee0(pThis->unk0x20);
			pThis->unk0x4c = 2;
			pThis->unk0x54 = 0;
		}
	}
	else if (papa <= pThis->unk0x14) {
		if (pThis->unk0x4c != 3) {
			FUN_00429ee0(pThis->unk0x18);
			pThis->unk0x4c = 3;
			pThis->unk0x54 = 0;
		}
	}
	else if (distMama <= pThis->unk0x14) {
		if (pThis->unk0x4c != 4) {
			FUN_00429ee0(pThis->unk0x1c);
			pThis->unk0x4c = 4;
			pThis->unk0x54 = 0;
		}
	}
	else if (dNick <= pThis->unk0x14) {
		if (pThis->unk0x4c != 5) {
			FUN_00429ee0(pThis->unk0x24);
			pThis->unk0x4c = 5;
			pThis->unk0x54 = 0;
		}
	}
	else if (pThis->unk0x4c != 0) {
		if (!pThis->unk0x6c) {
			FUN_00429ee0(pThis->unk0x30);
			pThis->unk0x54 = 0;
			FUN_00429f30(0);
		}
		else {
			FUN_00429ee0(pThis->unk0x38);
			pThis->unk0x54 = 1;
			pThis->unk0x5c = 10;
		}
		pThis->unk0x4c = 0;
	}
	if (pThis->unk0x54) {
		switch (c & 0xfff) {
		case 1:
			frame = FUN_0042332b(a->unk0x08);
			if (FUN_0042332b(a->unk0x08) == 36 || FUN_0042332b(a->unk0x08) == 63 || FUN_0042332b(a->unk0x08) == 64)
				pThis->unk0x58 = 2;
			else
				pThis->unk0x58 = 1;
			break;
		case 4:
		case 8:
		case 64:
			pThis->unk0x58 = 3;
			break;
		default:
			pThis->unk0x58 = 1;
		}
		if (pThis->unk0x58 != pThis->unk0x5c) {
			volume = pThis->unk0x58 - 3;
			FUN_00429f30(volume);
			pThis->unk0x5c = pThis->unk0x58;
		}
	}
	else {
		pThis->unk0x58 = 1;
		pThis->unk0x5c = 1;
	}
}

// FUNCTION: ISLAND2 0x00453987
void FUN_00453987(unsigned char a)
{
	// Empty in the German program.
	if (!IsEnglishEdition())
		return;
	if (g_unk0x05d4a308 && !a) {
		FUN_00429ea0();
		FUN_00429e30("LGIBirds", "none");
		g_unk0x05d4a308 = 0;
	}
	else if (!g_unk0x05d4a308 && a) {
		FUN_00429ea0();
		FUN_00429e30("LGIGulls", "none");
		g_unk0x05d4a308 = 1;
	}
	else
		FUN_00429e70();
}

// FUNCTION: ISLAND2 0x00453a08
int FUN_00453a08(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004535f0* pThis = (struct sUnk004535f0*) b;
	int status;

	FUN_00429e70();
	pThis->unk0x60 = FUN_00411495(88);
	switch (pThis->unk0x48) {
	case 2:
		status = FUN_00429f90();
		if (status != pThis->unk0x68 && pThis->unk0x74 <= 0) {
			pThis->unk0x70 = status != 0;
			pThis->unk0x68 = status;
			pThis->unk0x74 = 120;
		}
		else {
			pThis->unk0x70 = 0;
			pThis->unk0x74 -= PER_FRAME(1.0f);
		}
		switch (pThis->unk0x6c) {
		case 0:
			if (pThis->unk0x70) {
				pThis->unk0x6c = 1;
				pThis->unk0x5c = 10;
				pThis->unk0x54 = 1;
				pThis->unk0x4c = 100;
			}
			else
				FUN_004535f0(a, b, d);
			break;
		case 1:
			if (pThis->unk0x70 && pThis->unk0x54) {
				// Every other time the town band plays its bridge, which goes on from the theme and ends with it. The original loads it, but never plays it.
				static int bridge;

				bridge = PlatformRestores() && !bridge;
				FUN_00429ee0(bridge ? pThis->unk0x34 : pThis->unk0x30);
				pThis->unk0x6c = 0;
				pThis->unk0x54 = 0;
				FUN_00429f30(0);
			}
			else
				FUN_004535f0(a, b, d);
			break;
		}
		FALLTHROUGH;
	case 0:
		if (pThis->unk0x60 == 56 && !FUN_00441102()) {
			FUN_00429ee0(pThis->unk0x40);
			pThis->unk0x48 = 1;
		}
	}
	return 2;
}

// FUNCTION: ISLAND2 0x00453bb9
int FUN_00453bb9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004535f0* pThis = (struct sUnk004535f0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00453bd3
int FUN_00453bd3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004535f0* pThis = (struct sUnk004535f0*) b;

	return 0;
}

// FUNCTION: ISLAND2 0x00453bea
int FUN_00453bea(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004535f0* pThis = (struct sUnk004535f0*) a;

	*b = &pThis->unk0x44;
	return SAVED_TO(0x78, 0x44);
}

// FUNCTION: ISLAND2 0x00453c0f
int FUN_00453c0f(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004535f0* pThis = (struct sUnk004535f0*) a;

	memcpy(&pThis->unk0x44, b, SAVED_TO(0x78, 0x44));
	return 1;
}

// Unused space: 4 bytes, here count.
// FUNCTION: ISLAND2 0x00453c48
struct sUnk0041abfe* FUN_00453c48(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk004535f0* pThis;
	int* settings;
	unsigned char bPlaying = 0;
	int count;
	int vol;

	if (!c) {
		pThis = (struct sUnk004535f0*) FUN_0041c028(sizeof(struct sUnk004535f0), 1, FILE_NAME, 500);
		pThis->unk0x00.unk0x04 = &g_unk0x008a8e60;
	}
	else
		pThis = (struct sUnk004535f0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x48 = 0;
	pThis->unk0x4c = 100;
	pThis->unk0x44 = 0;
	pThis->unk0x50 = 0;
	pThis->unk0x54 = 0;
	pThis->unk0x58 = 1;
	pThis->unk0x5c = 10;
	pThis->unk0x14 = 1600;
	pThis->unk0x64 = 0;
	FUN_00857f50(0);
	pThis->unk0x60 = FUN_00411495(88);
	settings = FUN_004040cc(0);
	vol = *settings;
	FUN_00429f70(vol);
	if (pThis->unk0x60 <= 6) {
		pThis->unk0x38 = FUN_00429eb0("Z02LGIM");
		pThis->unk0x30 = FUN_00429eb0("Z02LGIT");
		pThis->unk0x34 = FUN_00429eb0("Z02LGIB");
		pThis->unk0x18 = FUN_00429eb0("Z02Papa");
		pThis->unk0x1c = FUN_00429eb0("Z02Mama");
		pThis->unk0x20 = FUN_00429eb0("Z02Laura");
		pThis->unk0x24 = FUN_00429eb0("Z02Nick");
		pThis->unk0x28 = FUN_00429eb0("Z02Info");
		pThis->unk0x2c = FUN_00429eb0("Z02Trom");
		pThis->unk0x48 = 2;
		pThis->unk0x6c = 0;
		pThis->unk0x54 = 0;
	}
	else if (pThis->unk0x60 <= 30) {
		pThis->unk0x3c = FUN_00429eb0("bbotsM");
		pThis->unk0x48 = 0;
		FUN_00429ee0(pThis->unk0x3c);
		pThis->unk0x6c = 0;
		pThis->unk0x54 = 0;
	}
	else if (pThis->unk0x60 <= 55) {
		pThis->unk0x3c = FUN_00429eb0("bbotsM");
		pThis->unk0x40 = FUN_00429eb0("radio");
		pThis->unk0x48 = 0;
		FUN_00429ee0(pThis->unk0x3c);
		pThis->unk0x6c = 0;
		pThis->unk0x54 = 0;
	}
	else if (pThis->unk0x60 <= 58) {
		pThis->unk0x40 = FUN_00429eb0("radio");
		FUN_00429ee0(pThis->unk0x40);
		pThis->unk0x6c = 0;
		pThis->unk0x54 = 0;
		pThis->unk0x48 = 1;
	}
	else if (pThis->unk0x60 <= 61) {
		pThis->unk0x3c = FUN_00429eb0("bbotsM");
		pThis->unk0x48 = 0;
		FUN_00429ee0(pThis->unk0x3c);
		pThis->unk0x6c = 0;
		pThis->unk0x54 = 0;
	}
	else {
		pThis->unk0x38 = FUN_00429eb0("Z02LGIM");
		pThis->unk0x30 = FUN_00429eb0("Z02LGIT");
		pThis->unk0x34 = FUN_00429eb0("Z02LGIB");
		pThis->unk0x18 = FUN_00429eb0("Z02Papa");
		pThis->unk0x1c = FUN_00429eb0("Z02Mama");
		pThis->unk0x20 = FUN_00429eb0("Z02Laura");
		pThis->unk0x24 = FUN_00429eb0("Z02Nick");
		pThis->unk0x28 = FUN_00429eb0("Z02Info");
		pThis->unk0x2c = FUN_00429eb0("Z02Trom");
		pThis->unk0x48 = 2;
		pThis->unk0x6c = 0;
		pThis->unk0x54 = 0;
	}
	FUN_00429e30("LGIBirds", "");
	FUN_00429f30(0);
	g_unk0x05d4a308 = 0;
	g_unk0x05d4a309 = 0;
	pThis->unk0x68 = FUN_00429f90();
	pThis->unk0x70 = 1;
	pThis->unk0x74 = 120;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00454086
int FUN_00454086(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004535f0* pThis = (struct sUnk004535f0*) b;

	FUN_00429ea0();
	FUN_00857f50(0);
	FUN_00429f20();
	FUN_0041c050(b);
	return 1;
}
