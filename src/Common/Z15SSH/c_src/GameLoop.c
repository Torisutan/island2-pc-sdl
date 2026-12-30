#include <stdio.h>
#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "PCDBG_File.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDError.h"
#include "SDMode.h"
#include "SDPad.h"
#include "SDText.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "unk00401a20.h"
#include "unk00404a40.h"
#include "unk00404d20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00421f40.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00444330.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"
#include "unk008825b0.h"

#include "Common/Z15SSH/c_hdrs/GameLoop.h"
#include "Common/Z15SSH/c_hdrs/Walk.h"
#include "Common/Z15SSH/c_hdrs/unk0075b030.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z15SSH\\c_src\\GameLoop.c"

// FUNCTION: ISLAND2 0x00759eb0
void FUN_00759eb0()
{
}

// FUNCTION: ISLAND2 0x00759eb5
void FUN_00759eb5(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x00759ecd
void FUN_00759ecd()
{
}

// FUNCTION: ISLAND2 0x00759ed2
void FUN_00759ed2(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_00882610(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18, g_unk0x009ccb0c);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: counter and doTrack, which nothing changes, count, which is not used, and the goto. The code jumps back behind the setup
// without a loop of its own.
// FUNCTION: ISLAND2 0x00759f42
int FUN_00759f42(int* a)
{
	int doTrack;
	int menuRes;
	struct Vector3 inVec;
	float fadeTime = 0.0f;
	struct Matrix4* newMat;
	struct Matrix4 camMatrix;
	char strScore[12];
	int sound;
	struct Vector3 outVec;
	int counter;
	int nextLevel;
	unsigned char won = 0;
	struct sUnk0044406e* nodeList;
	int soundId;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	struct Matrix4* pMat;
	int count;
	int zoneState;

	handle = FUN_0041c50d("_data\\z15SSH.bob");
	FUN_0041de22("adv");
	FUN_0041dcf7("racing", "ssh", 0);
	FUN_00417c0c(19);
	FUN_00445342();
	FUN_0075b1dc();
	FUN_0086c0ce();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[22]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	FUN_0041dccf(1);
	exitCode = 1;
	zoneState = 7;
	counter = 120;
	g_unk0x009ccb18.unk0x00.x = -53.1273f;
	g_unk0x009ccb18.unk0x00.y = 104.152f;
	g_unk0x009ccb18.unk0x00.z = -173.621f;
	g_unk0x009ccb18.unk0x0c.x = -52.5251f;
	g_unk0x009ccb18.unk0x0c.y = 92.1516f;
	g_unk0x009ccb18.unk0x0c.z = -205.62f;
	FUN_00422c0b(&g_unk0x00975e44[3].unk0x0c, &g_unk0x00975e44[22].unk0x0c);
	newMat = FUN_00425a00(g_unk0x00975e44[22].unk0x04, 6);
	COPY_VECTOR(inVec, *newMat);
	FUN_00422772(&outVec, &g_unk0x00975e44[22].unk0x0c, &inVec);
	COPY_VECTOR(g_unk0x00975e44[3].unk0x0c, outVec);
	FUN_00422c0b(&g_unk0x00975e44[2].unk0x0c, &g_unk0x00975e44[22].unk0x0c);
	newMat = FUN_00425a00(g_unk0x00975e44[22].unk0x04, 5);
	COPY_VECTOR(inVec, *newMat);
	FUN_00422772(&outVec, &g_unk0x00975e44[22].unk0x0c, &inVec);
	COPY_VECTOR(g_unk0x00975e44[2].unk0x0c, outVec);
	g_unk0x00975e44[4].unk0x60 &= ~1;
	g_unk0x00975e44[5].unk0x60 &= ~1;
	g_unk0x00975e44[6].unk0x60 &= ~1;
	FUN_004232a3(g_unk0x00975e44[3].unk0x08, 1, 7.0f);
	FUN_004232a3(g_unk0x00975e44[2].unk0x08, 3, 0.0f);
	pMat = FUN_00425a00(g_unk0x00975e44[22].unk0x04, 4);
	FUN_004221e4(pMat, 0.0f, 0.0f, 0.0f, pMat->x, pMat->y, pMat->z);
	FUN_00421c4d(g_unk0x05d508a4, "ADSGSS14", &soundId);
	FUN_0041dd01(soundId, -1);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 160, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_00759eb5(&zoneState);
		switch (zoneState) {
		case 0:
			FUN_0044472d(22, 20, 0);
			FUN_00421cc4(g_unk0x05d508a4, g_unk0x05d508a8, "ADSGSS14", 1, 0, 320, 120, 30);
			break;
		case 2:
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			break;
		case 4:
			g_unk0x05d508ac = g_unk0x05d50920;
			if (FUN_00411495(75) < g_unk0x05d508ac)
				FUN_004114b7(75, g_unk0x05d508ac);
			FUN_0044472d(22, 20, 0);
			sprintf(strScore, "%5d", g_unk0x05d508ac);
			FUN_00421cc4(0, g_unk0x05d508a8, strScore, 1, 0, 320, 100, 30);
			if (g_unk0x05d508b4 == 1) {
				FUN_00421cc4(g_unk0x05d508a4, g_unk0x05d508a8, "ADSGSS05", 1, 0, 320, 200, 30);
				FUN_00421cc4(g_unk0x05d508a4, g_unk0x05d508a8, "ADSGSS06", 1, 0, 320, 330, 30);
			}
			if (g_unk0x05d508b4 == 2) {
				FUN_00421cc4(g_unk0x05d508a4, g_unk0x05d508a8, "ADSGSS05", 1, 0, 320, 200, 30);
				FUN_00421cc4(g_unk0x05d508a4, g_unk0x05d508a8, "ADSGSS06", 1, 0, 320, 330, 30);
			}
			if (g_unk0x05d508b4 > 2) {
				if (g_unk0x05d508b4 > 4) {
					FUN_00421cc4(g_unk0x00976054, g_unk0x05d508a8, "SGGOLD", 1, 0, 320, 150, 30);
					FUN_00421cc4(g_unk0x05d508a4, g_unk0x05d508a8, "ADSGSS01", 1, 0, 320, 200, 30);
					if (FUN_00411495(147) < 3)
						FUN_004114b7(147, 3);
				}
				if (g_unk0x05d508b4 == 4) {
					FUN_00421cc4(g_unk0x00976054, g_unk0x05d508a8, "SGSILVER", 1, 0, 320, 150, 30);
					FUN_00421cc4(g_unk0x05d508a4, g_unk0x05d508a8, "ADSGSS02", 1, 0, 320, 200, 30);
					FUN_00421cc4(g_unk0x05d508a4, g_unk0x05d508a8, "ADSGSS03", 1, 0, 320, 330, 30);
					if (FUN_00411495(147) < 2)
						FUN_004114b7(147, 2);
				}
				if (g_unk0x05d508b4 == 3) {
					FUN_00421cc4(g_unk0x00976054, g_unk0x05d508a8, "SGBRONZE", 1, 0, 320, 150, 30);
					FUN_00421cc4(g_unk0x05d508a4, g_unk0x05d508a8, "ADSGSS04", 1, 0, 320, 200, 30);
					if (FUN_00411495(147) < 1)
						FUN_004114b7(147, 1);
				}
			}
			break;
		}
		FUN_00759ed2(&camMatrix);
		switch (zoneState) {
		case 2:
		case 6:
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_0041dd4e();
		doTrack = 0;
		if (doTrack)
			FUN_00882d60();
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_00881aff();
		FUN_004298d0(&camMatrix);
		switch (zoneState) {
		case 0:
			if (g_unk0x00975e80) {
				zoneState = 9;
				FUN_0041ddd0(0);
			}
			else {
				struct Vector3 inPos;
				struct Matrix4* bone;
				struct Vector3 outPos;

				nodeList = g_unk0x00975e44[22].unk0x5c;
				g_unk0x009ccb18.unk0x00.x = -53.1273f;
				g_unk0x009ccb18.unk0x00.y = 104.152f;
				g_unk0x009ccb18.unk0x00.z = -173.621f;
				g_unk0x009ccb18.unk0x0c.x = -52.5251f;
				g_unk0x009ccb18.unk0x0c.y = 92.1516f;
				g_unk0x009ccb18.unk0x0c.z = -205.62f;
				FUN_00422c0b(&g_unk0x00975e44[3].unk0x0c, &g_unk0x00975e44[22].unk0x0c);
				bone = FUN_00425a00(g_unk0x00975e44[22].unk0x04, 6);
				COPY_VECTOR(inPos, *bone);
				FUN_00422772(&outPos, &g_unk0x00975e44[22].unk0x0c, &inPos);
				COPY_VECTOR(g_unk0x00975e44[3].unk0x0c, outPos);
				FUN_00422c0b(&g_unk0x00975e44[2].unk0x0c, &g_unk0x00975e44[22].unk0x0c);
				bone = FUN_00425a00(g_unk0x00975e44[22].unk0x04, 5);
				COPY_VECTOR(inPos, *bone);
				FUN_00422772(&outPos, &g_unk0x00975e44[22].unk0x0c, &inPos);
				COPY_VECTOR(g_unk0x00975e44[2].unk0x0c, outPos);
				nodeList->unk0x00->unk0x04->unk0x0c(&g_unk0x00975e44[1], nodeList->unk0x00, &camMatrix, &g_unk0x009ccb18);
				nodeList->unk0x00->unk0x04->unk0x0c(&g_unk0x00975e44[3], nodeList->unk0x00, &camMatrix, &g_unk0x009ccb18);
				nodeList->unk0x00->unk0x04->unk0x0c(&g_unk0x00975e44[2], nodeList->unk0x00, &camMatrix, &g_unk0x009ccb18);
				nodeList->unk0x00->unk0x04->unk0x0c(&g_unk0x00975e44[22], nodeList->unk0x00, &camMatrix, &g_unk0x009ccb18);
				g_unk0x00975e44[4].unk0x60 &= ~1;
				g_unk0x00975e44[5].unk0x60 &= ~1;
				g_unk0x00975e44[6].unk0x60 &= ~1;
			}
			break;
		case 4:
			if (g_unk0x00975e80) {
				FUN_0086ccff();
				zoneState = 5;
				FUN_0041ddd0(0);
			}
			break;
		case 2:
			FUN_0075c404();
			if (g_unk0x05d508b4 && zoneState != 5) {
				zoneState = 4;
				FUN_0041ddd0(0);
				if (g_unk0x05d508b4 == 1 || g_unk0x05d508b4 == 2) {
					FUN_00421c4d(g_unk0x05d508a4, "ADSGSS05", &soundId);
					FUN_00421c4d(g_unk0x05d508a4, "ADSGSS06", &sound);
					FUN_0041dd01(soundId, sound);
				}
				if (g_unk0x05d508b4 > 2) {
					if (g_unk0x05d508b4 > 4) {
						FUN_00421c4d(g_unk0x05d508a4, "ADSGSS01", &soundId);
						FUN_0041dd01(soundId, -1);
					}
					if (g_unk0x05d508b4 == 4) {
						FUN_00421c4d(g_unk0x05d508a4, "ADSGSS02", &soundId);
						FUN_00421c4d(g_unk0x05d508a4, "ADSGSS03", &sound);
						FUN_0041dd01(soundId, sound);
					}
					if (g_unk0x05d508b4 == 3) {
						FUN_00421c4d(g_unk0x05d508a4, "ADSGSS04", &soundId);
						FUN_0041dd01(soundId, -1);
					}
				}
			}
			break;
		case 3:
			menuRes = FUN_0086c9bc(&zoneState, 0x40, 1);
			switch (menuRes) {
			case -1:
				prevStatus = 0;
				zoneState = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				prevStatus = 4;
				zoneState = 8;
				break;
			case 1:
				zoneState = FUN_008765c2();
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d508b4 > 2 ? 1 : 2);
			switch (menuRes) {
			case -1:
				prevStatus = 0;
				zoneState = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				prevStatus = 4;
				zoneState = 8;
				break;
			case 1:
				exitCode = g_unk0x05d508b4 > 2 ? 2 : 4;
				won = 1;
				prevStatus = exitCode;
				exitCode = 1;
				zoneState = 8;
				break;
			}
			break;
		case 7:
			FUN_00425c20(fadeTime);
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				fadeTime = 1.0f;
				zoneState = 0;
				FUN_00429d30(4.0f, 400.0f, 400.0f, 400.0f, 0xffaaaaff, 1);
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
				zoneState = 2;
				FUN_00429ee0(g_unk0x05d508a0);
				FUN_00421c4d(g_unk0x05d508a4, "ADSGSS07", &soundId);
				FUN_0041dd01(soundId, -1);
			}
			FUN_00444e42(g_unk0x05d508a4, 5);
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
			SDERROR_ASSERT(4, FILE_NAME, 542, ("Windows Shutdown"));
	}
	FUN_0041de76();
	if (exitCode == 3) {
		FUN_0075b3d2();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_00429f20();
	FUN_0086c163();
	FUN_0075b3f7();
	FUN_00445320();
	FUN_0041de71();
	FUN_0041de27();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d508b4 > 2);
	FUN_0041c84a(handle);
	return nextLevel;
}
