#include <windows.h>
#include <math.h>
#include <stdio.h>

#include "Common/Z20DSP/c_hdrs/GameLoop.h"
#include "Common/Z20DSP/c_hdrs/Init.h"
#include "Common/Z20DSP/c_hdrs/unk0066e6a0.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"
#include "Collision.h"
#include "F_CurveMgr.h"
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
#include "unk00881b60.h"
#include "unk008825b0.h"
#include "unset.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z20DSP\\c_src\\GameLoop.c"

int g_unk0x008f97e4 = 1;
struct Vector3 g_unk0x05d4dd18;
float g_unk0x05d4dd24;
struct sUnk00421226* g_unk0x05d4dd28;
float g_unk0x05d4dd2c;
struct Vector3 g_unk0x05d4dd38;
int g_unk0x05d4dd44;
int g_unk0x05d4dd48;
int g_unk0x05d4dd4c;
float g_unk0x05d4dd50;
float g_unk0x05d4dd54;
int g_unk0x05d4dd58;
int g_unk0x05d4dd5c;
char g_unk0x05d4dd60[4];
int g_unk0x05d4de54;

// FUNCTION: ISLAND2 0x0066d280
void FUN_0066d280(struct Vector3* a)
{
}

// FUNCTION: ISLAND2 0x0066d285
void FUN_0066d285()
{
}

// FUNCTION: ISLAND2 0x0066d28a
void FUN_0066d28a(int* a)
{
	FUN_008764c0(a);
}

// The text before the start.
// Unused space: one word that is not used.
// FUNCTION: ISLAND2 0x0066d2a2
void FUN_0066d2a2()
{
	int i;

	sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, g_unk0x05d4dd60);
	FUN_0044472d(22, 20, 0);
	FUN_00421cc4(g_unk0x05d4dd28, g_unk0x05d4dd48, "ADSGDS12", 1, 0, 320, 80, 30);
}

// The medal and the bonus.
// FUNCTION: ISLAND2 0x0066d302
void FUN_0066d302()
{
	int medal;
	char text[20];

	medal = FUN_00411495(0x103);
	FUN_0044472d(22, 20, 0);
	if (medal == 0) {
		FUN_00421cc4(g_unk0x05d4dd28, g_unk0x05d4dd48, "ADSGDS04", 1, 0, 320, 120, 30);
		FUN_00421cc4(g_unk0x05d4dd28, g_unk0x05d4dd48, "ADSGDS05", 1, 0, 320, 300, 30);
	}
	else {
		switch (medal) {
			case 1:
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d4dd48, "SGBRONZE", 1, 0, 320, 100, 30);
				FUN_00421cc4(g_unk0x05d4dd28, g_unk0x05d4dd48, "ADSGDS03", 1, 0, 320, 150, 30);
				break;
			case 2:
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d4dd48, "SGSILVER", 1, 0, 320, 100, 30);
				FUN_00421cc4(g_unk0x05d4dd28, g_unk0x05d4dd48, "ADSGDS02", 1, 0, 320, 150, 30);
				break;
			case 3:
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d4dd48, "SGGOLD", 1, 0, 320, 100, 30);
				FUN_00421cc4(g_unk0x05d4dd28, g_unk0x05d4dd48, "ADSGDS01", 1, 0, 320, 150, 30);
				break;
		}
	}
	sprintf(text, "%d", g_unk0x05d4dd44);
	FUN_004249e1(g_unk0x05d4dd48, 0, 0, text, 320, 50);
}

// The picture that shows what goes on; most of them blink.
// Unused space: one word that is not used.
// FUNCTION: ISLAND2 0x0066d4fd
void FUN_0066d4fd()
{
	int width;
	int picture = -1;
	int state = FUN_00411495(255);

	switch (state) {
		case 2:
			picture = 8;
			break;
		case 3:
			picture = 9;
			break;
		case 4:
			picture = 10;
			FUN_0042a1b0(g_unk0x05d4dd6c);
			break;
	}
	if (FUN_00411495(0x105))
		picture = 7;
	if (FUN_00411495(250))
		picture = 4;
	if (FUN_00411495(254))
		picture = 5;
	if (picture != -1) {
		if (picture != 8 && picture != 9 && picture != 10) {
			g_unk0x05d4dd4c++;
			if (g_unk0x05d4dd4c == 4) {
				g_unk0x008f97e4 ^= 1;
				g_unk0x05d4dd4c = 0;
			}
			if (g_unk0x008f97e4) {
				g_unk0x05d3fde0.unk0x28.unk0x00 = picture;
				g_unk0x05d3fde0.unk0x28.unk0x04 = 0xffffffff;
			}
			else {
				g_unk0x05d3fde0.unk0x28.unk0x00 = -1;
				g_unk0x05d3fde0.unk0x28.unk0x04 = 0xffffffff;
			}
		}
		else {
			g_unk0x05d3fde0.unk0x28.unk0x00 = picture;
			g_unk0x05d3fde0.unk0x28.unk0x04 = 0xffffffff;
		}
	}
	else {
		g_unk0x05d3fde0.unk0x28.unk0x00 = picture;
		g_unk0x05d3fde0.unk0x28.unk0x04 = 0xffffffff;
	}
}

// Unused space: one word that is not used.
// FUNCTION: ISLAND2 0x0066d669
void FUN_0066d669()
{
	int width;
	int state = FUN_00411495(255);

	if (state == 6)
		FUN_0066d302();
}

// FUNCTION: ISLAND2 0x0066d6a6
void FUN_0066d6a6(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_00882610(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18, g_unk0x009ccb0c);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// The camera: around the car at the start, behind it in the race.
// Unused space: five words that are not used.
// FUNCTION: ISLAND2 0x0066d716
void FUN_0066d716()
{
	int n;
	int dx;
	float rotY;
	struct Vector3 point;
	struct sUnk00424c9c* pCamera;
	int frame;
	struct sUnk00401b8e* pActor = &g_unk0x00975e44[38];
	struct Vector3 offset;
	int state;
	struct Matrix4* pWorld = &pActor->unk0x0c;
	int hit;

	pCamera = &g_unk0x009ccb18;
	state = FUN_00411495(255);
	switch (state) {
		case 0:
		case 1: {
			int y;
			struct Matrix4 rotMat;

			g_unk0x05d4dd54 += 1.0f;
			if (g_unk0x05d4dd54 >= 270.0f)
				g_unk0x05d4dd54 = 270.0f;
			pCamera->unk0x0c.x = pWorld->x;
			pCamera->unk0x0c.y = pWorld->y + 6.0f;
			pCamera->unk0x0c.z = pWorld->z;
			offset.x = 0.0f;
			offset.y = 14.0f;
			offset.z = -28.0f;
			rotY = FUN_00881bce(g_unk0x00975e44[38].unk0x64);
			rotY += (1.0f - g_unk0x05d4dd54 / 270.0f) * DEGREES(225);
			FUN_004221e4(&rotMat, 0.0f, rotY, 0.0f, pWorld->x, pWorld->y, pWorld->z);
			FUN_00422772(&point, &rotMat, &offset);
			pCamera->unk0x00.x = point.x;
			pCamera->unk0x00.y = point.y;
			pCamera->unk0x00.z = point.z;
			break;
		}
		case 2:
			g_unk0x05d4dd50 = FUN_00881bce(g_unk0x00975e44[38].unk0x64);
		case 3:
		case 4:
		case 5:
		case 6:
		case 7: {
			struct Vector3 step;
			struct sUnk00428ab0 ray;
			struct Vector3 hitAt;
			struct Vector3 hitDir;
			struct Vector3 from;
			struct Vector3 trackFront;
			float where;
			struct Matrix4 rotMat;
			float yawStep;
			float floorY;
			float ang;
			struct Matrix4 trackMat;

			pCamera->unk0x0c.x = pWorld->x;
			pCamera->unk0x0c.y = pWorld->y + 6.0f;
			pCamera->unk0x0c.z = pWorld->z;
			offset.x = 0.0f;
			offset.y = 14.0f;
			offset.z = -28.0f;
			COPY_POSITION(from, &g_unk0x00975e44[38]);
			where = FUN_00882730(&from);
			FUN_00882160(g_unk0x05d4de4c, where, 0, &trackMat, 1);
			trackFront.x = trackMat.m[2][0];
			trackFront.y = trackMat.m[2][1];
			trackFront.z = trackMat.m[2][2];
			ang = (float) atan2(trackFront.x, trackFront.z);
			yawStep = ang - g_unk0x05d4dd50;
			if (yawStep < -PI)
				yawStep += PI * 2;
			else if (yawStep > PI)
				yawStep -= PI * 2;
			g_unk0x05d4dd50 += 0.0625f * yawStep;
			if (g_unk0x05d4dd50 > PI)
				g_unk0x05d4dd50 -= PI * 2;
			if (g_unk0x05d4dd50 < -PI)
				g_unk0x05d4dd50 += PI * 2;
			FUN_004221e4(&rotMat, 0.0f, g_unk0x05d4dd50, 0.0f, pWorld->x, pWorld->y, pWorld->z);
			FUN_00422772(&point, &rotMat, &offset);
			pCamera->unk0x00.x = point.x;
			pCamera->unk0x00.y = point.y;
			pCamera->unk0x00.z = point.z;
			// Nothing may stand between the camera and either side.
			ray.unk0x10 = 3;
			ray.unk0x18 = 0.01f;
			ray.unk0x14 = 0.01f;
			ray.unk0x0c = &hitAt;
			ray.unk0x08 = &hitDir;
			ray.unk0x00 = &point;
			ray.unk0x04 = &step;
			step.x = trackMat.m[0][0];
			step.y = trackMat.m[0][1];
			step.z = trackMat.m[0][2];
			step.x *= 9.2f;
			step.y *= 9.2f;
			step.z *= 9.2f;
			point.x -= step.x;
			point.y -= step.y;
			point.z -= step.z;
			step.x += step.x;
			step.y += step.y;
			step.z += step.z;
			if (FUN_00428ab0(&g_unk0x00975e44[3], &ray, 1) && hitDir.x * step.x + hitDir.y * step.y + hitDir.z * step.z < 0.0f) {
				pCamera->unk0x00.x -= point.x + step.x - hitAt.x;
				pCamera->unk0x00.y -= point.y + step.y - hitAt.y;
				pCamera->unk0x00.z -= point.z + step.z - hitAt.z;
			}
			point.x += step.x;
			point.y += step.y;
			point.z += step.z;
			step.x = -step.x;
			step.y = -step.y;
			step.z = -step.z;
			if (FUN_00428ab0(&g_unk0x00975e44[3], &ray, 1) && hitDir.x * step.x + hitDir.y * step.y + hitDir.z * step.z < 0.0f) {
				pCamera->unk0x00.x -= point.x + step.x - hitAt.x;
				pCamera->unk0x00.y -= point.y + step.y - hitAt.y;
				pCamera->unk0x00.z -= point.z + step.z - hitAt.z;
			}
			floorY = FUN_00881b65(&pCamera->unk0x00, 84.0f, &g_unk0x009ccb0c);
			if (floorY > -8000.0f && floorY + 12.0f > pCamera->unk0x00.y)
				pCamera->unk0x00.y = floorY + 12.0f;
			break;
		}
	}
}

// The loop of the zone.
// FUNCTION: ISLAND2 0x0066ddd4
int FUN_0066ddd4(int* a)
{
	int choice;
	float fading;
	int said;
	struct Matrix4 cameraMat;
	int place;
	int message2;
	int ret;
	char done;
	int messageIndex;
	int zoneHandle;
	int action = 1;
	int nextExit = UNSET_INT;
	// Unused space: one word that is not used.
	int unused;
	int gameState = 0;

	fading = 0.0f;
	done = 0;
	zoneHandle = FUN_0041c50d("_data\\z20DSP.bob");
	FUN_0041de22("adv");
	FUN_0041dcf7("racing", "dsp", 0);
	FUN_00445342();
	FUN_0066f8c9();
	FUN_0086c0ce();
restart:
	g_unk0x05d4dd54 = 0.0f;
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[38]);
	FUN_0042a9e0(g_unk0x009ccafc);
	action = 1;
	gameState = 7;
	FUN_0041dccf(1);
	FUN_004114b7(255, 0);
	g_unk0x05d4dd2c = 0.0f;
	FUN_0042a1a0(g_unk0x05d4dd6c);
	FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS12", &messageIndex);
	FUN_0041dd01(messageIndex, -1);
	said = 0;
	while (action == 1) {
		if (g_unk0x009765d4 == 0) {
			MSG msg;

			while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) == TRUE) {
				if (msg.message == WM_QUIT)
					SDERROR_ASSERT(4, FILE_NAME, 543, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_0066d28a(&gameState);
		switch (gameState) {
			case 0:
				g_unk0x05d4dd58 = 0;
				FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
				if (g_unk0x00975e80) {
					gameState = 9;
					FUN_0041ddd0(0);
					FUN_004114b7(255, 2);
				}
				break;
			case 2:
				FUN_0066d4fd();
				FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
				break;
			case 9:
				if (g_unk0x00975e80) {
					gameState = 2;
					FUN_00429ee0(g_unk0x05d4de48);
				}
				break;
		}
		FUN_0066d716();
		FUN_0066d6a6(&cameraMat);
		switch (gameState) {
			case 2:
				FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
				FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
				break;
		}
		FUN_0041dd4e();
		FUN_00882630(&g_unk0x05d4de54, &cameraMat, &g_unk0x009ccb18, g_unk0x009ccb0c);
		if (g_unk0x05d4dd5c)
			FUN_00882ad0(&cameraMat, &g_unk0x009ccb18);
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &cameraMat, &g_unk0x009ccb18);
		FUN_004298d0(&cameraMat);
		FUN_00881aff();
		switch (gameState) {
			case 9:
				FUN_00444e42(g_unk0x05d4dd28, 5);
				break;
			case 2:
				if (FUN_00411495(255) == 7) {
					FUN_0066d302();
					if (!said) {
						FUN_0041ddd0(0);
						place = FUN_00411495(0x103);
						if (place == 0) {
							FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS04", &messageIndex);
							FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS05", &message2);
							FUN_0041dd01(messageIndex, message2);
						}
						else if (place == 1) {
							FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS03", &messageIndex);
							FUN_0041dd01(messageIndex, -1);
						}
						else if (place == 2) {
							FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS02", &messageIndex);
							FUN_0041dd01(messageIndex, -1);
						}
						else {
							FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS01", &messageIndex);
							FUN_0041dd01(messageIndex, -1);
						}
						said = 1;
					}
					if (g_unk0x00975e80) {
						FUN_0086ccff();
						gameState = 5;
						g_unk0x05d4dd58 = FUN_00411495(0x103) != 0;
						FUN_0041ddd0(0);
					}
				}
				else
					FUN_00445ecf();
				break;
			case 3:
				choice = FUN_0086c9bc(&gameState, 0x40, 1);
				switch (choice) {
					case -1:
						action = 0;
						break;
					case -2:
						action = 3;
						break;
					case -3:
						action = 4;
						break;
				}
				if (choice)
					gameState = FUN_008765c2();
				switch (action) {
					case 0:
					case 4:
						nextExit = action;
						action = 1;
						gameState = 8;
						break;
				}
				break;
			case 5:
				choice = FUN_0086cd11(&gameState, 0, g_unk0x05d4dd58 == 1 ? 1 : 2);
				switch (choice) {
					case -1:
						action = 0;
						break;
					case -2:
						action = 3;
						break;
					case -3:
						action = 4;
						break;
					case 1:
						action = g_unk0x05d4dd58 == 1 ? 2 : 4;
						break;
				}
				switch (action) {
					case 0:
					case 4:
						nextExit = action;
						action = 1;
						gameState = 8;
						break;
					default:
						break;
					case 2:
						done = 1;
						nextExit = action;
						action = 1;
						gameState = 8;
						break;
				}
				break;
			case 7:
				FUN_00425c20(fading);
				if (fading < 1.0f)
					fading += PER_FRAME(0.0625f);
				else {
					FUN_00429d30(4.0f, 400.0f, 700.0f, 300.0f, 0xffff, 1);
					fading = 1.0f;
					gameState = 0;
				}
				break;
			case 8:
				FUN_00425c20(fading);
				if (fading > 0.0f)
					fading -= PER_FRAME(0.0625f);
				else {
					fading = 0.0f;
					action = nextExit;
				}
				break;
			case 0:
				FUN_0066d2a2();
				break;
		}
		if (FUN_00411495(5) != FUN_00411495(89)) {
			ret = FUN_00411495(5);
			action = 8;
		}
		else if (action == 6)
			ret = FUN_00404b87();
		FUN_0042aa40(g_unk0x009ccafc);
		if (FUN_0086dbcb()) {
			action = 6;
			ret = FUN_00404b87();
		}
		if (action != 1)
			FUN_00445316();
		FUN_0042bab0();
		FUN_004248a1();
		FUN_0042430f();
		FUN_0041dfdd();
		{
			// Unused space: two words that are not used.
			MSG msg;
			int j;
			int i;

			while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) == TRUE) {
				if (msg.message == WM_QUIT)
					SDERROR_ASSERT(4, FILE_NAME, 772, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
	}
	if (action == 3) {
		FUN_00429d30(4.0f, 400.0f, 700.0f, 300.0f, 0, 0);
		FUN_0066f9d0();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_0066f9e6();
	FUN_0086c163();
	FUN_00445320();
	FUN_0041aa0d(0);
	if (action == 0)
		ret = -1;
	else
		FUN_00404cb4(&ret, action == 2, g_unk0x05d4dd58);
	FUN_0041c84a(zoneHandle);
	return ret;
}
