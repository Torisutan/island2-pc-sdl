#include <stdio.h>
#include <windows.h>

#include "Restored.h"
#include "Platform.h"
#include "unk00404210.h"
#include "Collision.h"
#include "Common/Z18MMP/c_hdrs/GameLoop.h"
#include "Common/Z18MMP/c_hdrs/unk00653060.h"
#include "Common/Z18MMP/c_hdrs/unk00654a00.h"
#include "Common/Z18MMP/c_hdrs/unk00654f00.h"
#include "Common/Z18MMP/c_hdrs/Walk.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "PCDBG_File.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDError.h"
#include "SDMode.h"
#include "SDPad.h"
#include "SDText.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "unk00404a40.h"
#include "unk00404d20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00444330.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z18MMP\\c_src\\GameLoop.c"

struct sUnk0044406e* g_unk0x05d4db08;
int g_unk0x05d4db0c;
unsigned char g_unk0x05d4db10;
class cUnk860c80* g_unk0x05d4db14;
struct sUnk00421226* g_unk0x05d4db18;
class cUnk860c80* g_unk0x05d4db50;
unsigned int g_unk0x05d4db54;
class cUnk860c80* g_unk0x05d4db8c;
unsigned int g_unk0x05d4db90;
float g_unk0x05d4db94;
class cUnk860c80* g_unk0x05d4db98;

// FUNCTION: ISLAND2 0x00652150
int FUN_00652150()
{
	if (300 - g_unk0x05d4db54 == g_unk0x05d4db90) {
		FUN_0042a1a0(g_unk0x05d4dc4c);
		g_unk0x05d4db90--;
	}
	if (g_unk0x05d4db54 >= 300) {
		FUN_0042a1b0(g_unk0x05d4dc4c);
		FUN_0042a1a0(g_unk0x05d4dba8);
		return 1;
	}
	if (g_unk0x05d4db94 >= 145.0f) {
		FUN_0042a1a0(g_unk0x05d4dba8);
		return 1;
	}
	if (FUN_00411495(252) & 0x4000)
		return 1;
	return 0;
}

// FUNCTION: ISLAND2 0x00652205
int FUN_00652205()
{
	if (FUN_00411495(252) & 0x4000)
		return 1;
	return 0;
}

// FUNCTION: ISLAND2 0x00652230
int FUN_00652230()
{
	int score;

	score = (int) ((g_unk0x05d4db54 - 60) * 33.3);
	score = 10000 - score;
	if (score < 0)
		score = 0;
	if (score > 10000)
		score = 10000;
	if (FUN_00652205())
		return score;
	return 0;
}

// FUNCTION: ISLAND2 0x006522b4
void FUN_006522b4()
{
	FUN_0044472d(22, 20, 0);
	FUN_00421cc4(g_unk0x05d4db18, g_unk0x05d4db0c, "ADSGMM18", 1, 0, 320, 100, 30);
}

// FUNCTION: ISLAND2 0x006522f5
void FUN_006522f5()
{
	char buffer[20];
	int score;

	score = FUN_00652230();
	FUN_0044472d(22, 20, 0);
	sprintf(buffer, "%5d", score);
	FUN_00421cc4(0, g_unk0x05d4db0c, buffer, 1, 0, 320, 50, 30);
	if (FUN_00652205()) {
		if (score > 8000) {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d4db0c, "SGGOLD", 1, 0, 320, 100, 30);
			FUN_00421cc4(g_unk0x05d4db18, g_unk0x05d4db0c, "ADSGMM06", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4db18, g_unk0x05d4db0c, "ADSGMM07", 1, 0, 320, 250, 30);
			if (score > FUN_00411495(20)) {
				FUN_004114b7(20, score);
				FUN_004114b7(72, 3);
			}
		}
		else if (score > 6000) {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d4db0c, "SGSILVER", 1, 0, 320, 100, 30);
			FUN_00421cc4(g_unk0x05d4db18, g_unk0x05d4db0c, "ADSGMM08", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4db18, g_unk0x05d4db0c, "ADSGMM09", 1, 0, 320, 350, 30);
			if (score > FUN_00411495(20)) {
				FUN_004114b7(20, score);
				FUN_004114b7(72, 2);
			}
		}
		else {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d4db0c, "SGBRONZE", 1, 0, 320, 100, 30);
			FUN_00421cc4(g_unk0x05d4db18, g_unk0x05d4db0c, "ADSGMM10", 1, 0, 320, 150, 30);
			if (score > FUN_00411495(20)) {
				FUN_004114b7(20, score);
				FUN_004114b7(72, 1);
			}
		}
	}
	else {
		FUN_00421cc4(g_unk0x05d4db18, g_unk0x05d4db0c, "ADSGMM11", 1, 0, 320, 100, 30);
		FUN_00421cc4(g_unk0x05d4db18, g_unk0x05d4db0c, "ADSGMM12", 1, 0, 320, 350, 30);
		if (score > FUN_00411495(20))
			FUN_004114b7(20, score);
	}
}

// FUNCTION: ISLAND2 0x006525cf
void FUN_006525cf()
{
}

// FUNCTION: ISLAND2 0x006525d4
void FUN_006525d4(int* a)
{
	FUN_008764c0(a);
}

// Unused space: 4 bytes, here loop.
// FUNCTION: ISLAND2 0x006525ec
void FUN_006525ec(struct Matrix4* a)
{
	int loop;

	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
}

static const char* const curse[] = {"ADSGMM16", "ADSGMM17"};

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x00652648
int FUN_00652648(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	int endSound;
	int nextLevel;
	unsigned char won;
	int soundId;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int got;
	int over;
	float frames;
	int time;
	int stage;
	float fader;

	fader = 0.0f;
	fadeTime = 0.0f;
	won = 0;
	frames = 0.0f;
	handle = FUN_0041c50d("_data\\z18MMP.bob");
	FUN_0042a8f0(80.0f);
	FUN_00429d30(4.0f, 100.0f, 150.0f, 50.0f, 0, 1);
	g_unk0x05d4db8c = FUN_00429eb0("Z18MMP");
	g_unk0x05d4db98 = FUN_00429eb0("Z18MMPPre");
	g_unk0x05d4db50 = FUN_00429eb0("Hotep");
	g_unk0x05d4db14 = FUN_00429eb0("Z28HAT");
	FUN_0041de22("adv");
	FUN_0041dcf7("hotep", "mmp", "mmp1");
	FUN_0065483a();
	FUN_00429580(&g_unk0x00975e44[0]);
	FUN_0042c090();
	FUN_0042c710(0);
	FUN_0042c710(92);
	FUN_0042c710(93);
	FUN_00424c9c(&camMatrix, &g_unk0x009ccb18);
	g_unk0x05d4db08 = g_unk0x00975e44[0].unk0x5c;
	if (!g_unk0x05d4db08->unk0x08)
		g_unk0x05d4db08->unk0x00->unk0x04->unk0x0c(&g_unk0x00975e44[0], g_unk0x05d4db08->unk0x00, &camMatrix, &g_unk0x009ccb18);
restart:
	FUN_0041dccf(1);
	over = 0;
	got = 0;
	stage = 7;
	exitCode = 1;
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 388, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_006525d4(&stage);
		if (g_unk0x00979ca0) {
			g_unk0x008929a8 = 0.9f;
			FUN_00407f00(1);
			FUN_00429d30(8.0f, 100.0f, 100.0f, 40.0f, 0, 1);
			FUN_00407f00(0);
		}
		switch (stage) {
		case 2:
			if (g_unk0x05d4db94 >= 0.0f)
				g_unk0x05d4db94 -= PER_FRAME(0.2f);
			if (!g_unk0x05d4dc9c) {
				frames += PER_FRAME(1.0f);
				if (frames > 30.0f) {
					frames -= 30.0f;
					g_unk0x05d4db54++;
				}
			}
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_006525ec(&camMatrix);
		switch (stage) {
		case 2:
			FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_00881aff();
		switch (stage) {
		case 0:
			stage = 1;
			g_unk0x05d4db08 = g_unk0x00975e44[0].unk0x5c;
			if (!g_unk0x05d4db08->unk0x08)
				g_unk0x05d4db08->unk0x00->unk0x04->unk0x0c(&g_unk0x00975e44[0], g_unk0x05d4db08->unk0x00, &camMatrix, &g_unk0x009ccb18);
			FUN_00421c4d(g_unk0x05d4db18, "ADSGMM18", &soundId);
			FUN_0041dd01(soundId, -1);
			break;
		case 1:
			FUN_006522b4();
			if (g_unk0x00975e80) {
				stage = 9;
				g_unk0x05d4db10 = 1;
				FUN_0041ddd0(0);
			}
			else {
				g_unk0x05d4db08 = g_unk0x00975e44[0].unk0x5c;
				if (!g_unk0x05d4db08->unk0x08)
					g_unk0x05d4db08->unk0x00->unk0x04->unk0x0c(&g_unk0x00975e44[0], g_unk0x05d4db08->unk0x00, &camMatrix, &g_unk0x009ccb18);
			}
			break;
		case 2:
			FUN_00654f00();
			over = FUN_00652150();
			got = FUN_00652205();
			if (over) {
				stage = 4;
				FUN_0041ddd0(0);
				time = FUN_00652230();
				if (FUN_00652205()) {
					if (time > 8000) {
						FUN_00421c4d(g_unk0x05d4db18, "ADSGMM06", &soundId);
						FUN_00421c4d(g_unk0x05d4db18, "ADSGMM07", &endSound);
						FUN_0041dd01(soundId, endSound);
					}
					else if (time > 6000) {
						FUN_00421c4d(g_unk0x05d4db18, "ADSGMM08", &soundId);
						FUN_00421c4d(g_unk0x05d4db18, "ADSGMM09", &endSound);
						FUN_0041dd01(soundId, endSound);
					}
					else {
						FUN_00421c4d(g_unk0x05d4db18, "ADSGMM10", &soundId);
						FUN_0041dd01(soundId, -1);
					}
					RestoredTalk(g_unk0x05d4db18, curse, 2);
				}
				else {
					FUN_00421c4d(g_unk0x05d4db18, "ADSGMM11", &soundId);
					FUN_00421c4d(g_unk0x05d4db18, "ADSGMM12", &endSound);
					FUN_0041dd01(soundId, endSound);
				}
			}
			break;
		case 4:
			FUN_006522f5();
			if (g_unk0x00975e80) {
				stage = 5;
				FUN_0086ccff();
				FUN_0041ddd0(0);
			}
			break;
		case 3:
			menuRes = FUN_0086c9bc(&stage, 64, 1);
			switch (menuRes) {
			case -1:
				prevStatus = 0;
				fader = 0.0f;
				stage = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				prevStatus = 4;
				fader = 0.0f;
				stage = 8;
				break;
			case 1:
				fader = 0.0f;
				stage = FUN_008765c2();
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&stage, 0, got ? 1 : 2);
			switch (menuRes) {
			case -1:
				prevStatus = 0;
				fader = 0.0f;
				stage = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				prevStatus = 4;
				fader = 0.0f;
				stage = 8;
				break;
			case 1:
				exitCode = got ? 2 : 4;
				won = 1;
				fader = 0.0f;
				prevStatus = exitCode;
				exitCode = 1;
				stage = 8;
				break;
			}
			break;
		case 7:
			FUN_00425c20(fadeTime);
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				fadeTime = 1.0f;
				stage = 0;
			}
			break;
		case 8:
			FUN_00425c20(fadeTime);
			if (fadeTime > 0.0f)
				fadeTime -= PER_FRAME(0.0625f);
			else {
				fadeTime = 0.0f;
				exitCode = prevStatus;
			}
			break;
		case 9:
			if (g_unk0x00975e80) {
				stage = 2;
				FUN_00429ee0(g_unk0x05d4db50);
			}
			FUN_00444e42(g_unk0x05d4db18, 5);
			break;
		}
		if (FUN_00411495(5) != FUN_00411495(89)) {
			nextLevel = FUN_00411495(5);
			exitCode = 8;
		}
		else if (exitCode == 6)
			nextLevel = FUN_00404b87();
		FUN_0042aa40(g_unk0x009ccafc);
		if (FUN_0086dbcb()) {
			exitCode = 6;
			nextLevel = FUN_00404b87();
		}
		if (exitCode != 1)
			FUN_00445316();
		FUN_0042bab0();
		FUN_004248a1();
		FUN_0042430f();
		FUN_0041dfdd();
		if (FUN_00404560())
			SDERROR_ASSERT(4, FILE_NAME, 736, ("Windows Shutdown"));
	}
	if (exitCode == 3) {
		FUN_0041de76();
		FUN_006549d3();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_006548f7();
	FUN_0041de71();
	FUN_0041de27();
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, got);
	FUN_0041c84a(handle);
	return nextLevel;
}
