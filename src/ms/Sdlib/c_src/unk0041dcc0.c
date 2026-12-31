// No assert names this file.
#include "Restored.h"
#include "PCDBG_File.h"
#include "SoundClass.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"

// For FUN_0041ddd0: nobody stops the speech, it is at its end. The original always gives 0.
#define SPEECH_OVER 1

class cUnk85b523* g_unk0x009ccc30;
class cUnk85b523* g_unk0x009ccc34;
// GLOBAL: ISLAND2 0x009ccc38
int g_unk0x009ccc38;

// FUNCTION: ISLAND2 0x0041dcc0
void FUN_0041dcc0()
{
}

// FUNCTION: ISLAND2 0x0041dcc5
void FUN_0041dcc5()
{
	FUN_008580c4();
}

// FUNCTION: ISLAND2 0x0041dccf
void FUN_0041dccf(int a)
{
}

// FUNCTION: ISLAND2 0x0041dcd4
void FUN_0041dcd4()
{
	g_unk0x009d0d50.FUN_008588a1();
}

// FUNCTION: ISLAND2 0x0041dce3
void FUN_0041dce3()
{
	g_unk0x009d0d50.FUN_00858a83();
}

// FUNCTION: ISLAND2 0x0041dcf2
void FUN_0041dcf2()
{
}

// FUNCTION: ISLAND2 0x0041dcf7
int FUN_0041dcf7(const char* a, const char* b, const char* c)
{
	return 1;
}

// FUNCTION: ISLAND2 0x0041dd01
int FUN_0041dd01(int a, int b)
{
	// Speech of the original comes before that of Restored.h.
	if (RestoredSpeaks())
		FUN_0041ddd0(0);
	if (!g_unk0x009ccc30 && !g_unk0x009ccc34) {
		g_unk0x009ccc30 = FUN_0042a230(a);
		if (b != -1)
			g_unk0x009ccc34 = FUN_0042a230(b);
		else
			g_unk0x009ccc34 = 0;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0041dd4e
void FUN_0041dd4e()
{
	// Only in the German program (0x42ff8e): the first speech after the start waits for six frames.
	static float waited;

	if ((g_unk0x009ccc30 || g_unk0x009ccc34) && !IsEnglishEdition() && waited <= 5.0f)
		waited += 1.0f;
	else if (g_unk0x009ccc30 || g_unk0x009ccc34) {
		g_unk0x009ccc38 = FUN_0042a2d0(g_unk0x009ccc30, g_unk0x009ccc34);
		if (!g_unk0x009ccc38)
			FUN_0041ddd0(SPEECH_OVER);
	}
	RestoredStep();
	g_unk0x009d0d50.FUN_00859306();
}

// FUNCTION: ISLAND2 0x0041dd9c
int FUN_0041dd9c()
{
	switch (g_unk0x009ccc38) {
	case 0:
		return 1;
	case 1:
	case 2:
		return 0;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0041ddd0
void FUN_0041ddd0(int a)
{
	if (a != SPEECH_OVER)
		RestoredStop();
	if (g_unk0x009ccc30) {
		FUN_0042a270(g_unk0x009ccc30);
		g_unk0x009ccc30 = 0;
	}
	if (g_unk0x009ccc34) {
		FUN_0042a270(g_unk0x009ccc34);
		g_unk0x009ccc34 = 0;
	}
	g_unk0x009ccc38 = 0;
}

// FUNCTION: ISLAND2 0x0041de22
void FUN_0041de22(const char* a)
{
}

// FUNCTION: ISLAND2 0x0041de27
void FUN_0041de27()
{
}

// FUNCTION: ISLAND2 0x0041de2c
void FUN_0041de2c()
{
}

// FUNCTION: ISLAND2 0x0041de31
void FUN_0041de31()
{
}

// FUNCTION: ISLAND2 0x0041de36
void FUN_0041de36()
{
}

// FUNCTION: ISLAND2 0x0041de3b
void FUN_0041de3b()
{
}

// FUNCTION: ISLAND2 0x0041de40
void FUN_0041de40()
{
}

// FUNCTION: ISLAND2 0x0041de45
void FUN_0041de45()
{
}

// FUNCTION: ISLAND2 0x0041de4a
int FUN_0041de4a()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041de51
void FUN_0041de51()
{
}

// FUNCTION: ISLAND2 0x0041de56
void FUN_0041de56()
{
}

// FUNCTION: ISLAND2 0x0041de5b
void FUN_0041de5b()
{
}

// FUNCTION: ISLAND2 0x0041de60
void FUN_0041de60()
{
}

// FUNCTION: ISLAND2 0x0041de65
void FUN_0041de65()
{
}

// FUNCTION: ISLAND2 0x0041de6a
int FUN_0041de6a()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041de71
void FUN_0041de71()
{
}

// FUNCTION: ISLAND2 0x0041de76
void FUN_0041de76()
{
}

// FUNCTION: ISLAND2 0x0041de7b
void FUN_0041de7b()
{
}

// FUNCTION: ISLAND2 0x0041de80
int FUN_0041de80()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041de87
int FUN_0041de87()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041de8e
int FUN_0041de8e()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041de95
void FUN_0041de95()
{
}

// FUNCTION: ISLAND2 0x0041de9a
int FUN_0041de9a()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041dea1
void FUN_0041dea1()
{
}

// FUNCTION: ISLAND2 0x0041dea6
void FUN_0041dea6()
{
}

// FUNCTION: ISLAND2 0x0041deab
unsigned char FUN_0041deab()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041deb2
void FUN_0041deb2()
{
}

// FUNCTION: ISLAND2 0x0041deb7
void FUN_0041deb7()
{
}

// FUNCTION: ISLAND2 0x0041debc
void FUN_0041debc()
{
}

// FUNCTION: ISLAND2 0x0041dec1
void FUN_0041dec1()
{
}

// FUNCTION: ISLAND2 0x0041dec6
void FUN_0041dec6()
{
}

// FUNCTION: ISLAND2 0x0041decb
void FUN_0041decb()
{
}

// FUNCTION: ISLAND2 0x0041ded0
void FUN_0041ded0()
{
}

// FUNCTION: ISLAND2 0x0041ded5
void FUN_0041ded5()
{
}

// FUNCTION: ISLAND2 0x0041deda
void FUN_0041deda()
{
}

// FUNCTION: ISLAND2 0x0041dedf
void FUN_0041dedf()
{
}

// FUNCTION: ISLAND2 0x0041dee4
void FUN_0041dee4()
{
}

// FUNCTION: ISLAND2 0x0041dee9
void FUN_0041dee9()
{
}

// FUNCTION: ISLAND2 0x0041deee
void FUN_0041deee()
{
}

// FUNCTION: ISLAND2 0x0041def3
void FUN_0041def3()
{
}

// FUNCTION: ISLAND2 0x0041def8
int FUN_0041def8()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041deff
int FUN_0041deff()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041df06
void FUN_0041df06()
{
}

// FUNCTION: ISLAND2 0x0041df0b
int FUN_0041df0b()
{
	return 0;
}
