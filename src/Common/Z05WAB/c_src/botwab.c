#include <stdio.h>
#include <string.h>

#include "DrawHUD.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00401a20.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"

#include "Common/Z05WAB/c_hdrs/botwab.h"
#include "Common/Z05WAB/c_hdrs/pepwab.h"
#include "Common/Z05WAB/c_hdrs/unk005c36c0.h"
#include "Common/Z05WAB/c_hdrs/unk005c3910.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z05WAB\\c_src\\botwab.c"

struct sUnk0041af55 g_unk0x008dd470 = {FUN_005c3a90, FUN_005c4d58, FUN_005c5621, FUN_005c4d72, FUN_005c4dd6, FUN_005c4dae};
float g_unk0x05d4d488;
float g_unk0x05d4d48c;
int g_unk0x05d4d490;

// Moves the robots up and down in their four holes and counts the hits.
// Unused space: 12 bytes, here left, bottom and score.
// FUNCTION: ISLAND2 0x005c3a90
int FUN_005c3a90(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk005c3a90* pThis = (struct sUnk005c3a90*) b;
	int left;
	int bottom;
	float gameTime;
	int which;
	struct Vector3 pos;
	int now;
	float dt;
	int choice;
	int i;
	char text[16];
	struct sUnk00401b8e* pActor = 0;
	float currentAnim;
	int voiceLine;
	int pick;
	float percent;
	int count;
	int score;
	float addU;
	float addV;

	dt = PER_FRAME(1.0f);
	FUN_005c5660(pThis);
	FUN_0042a1a0(g_unk0x05d4d464);
	if (pThis->unk0x18e >= 0)
		FUN_005c61e5(pThis);
	if (pThis->unk0xec < 480.0f) {
		FUN_005c6431(pThis);
		FUN_0042a1a0(g_unk0x05d4d450);
		FUN_0042a1a0(g_unk0x05d4d44c);
	}
	gameTime = pThis->unk0xf0;
	if (pThis->unk0xec > 0.0f) {
		pThis->unk0xec -= dt;
		pThis->unk0xf0 += dt;
	}
	else {
		for (count = 0; count < 4; count++)
			pThis->unk0xdc[count]->unk0x0c.y = pThis->unk0xc0;
		COPY_POSITION(pos, &g_unk0x00975e44[7]);
		pos.z = 5.729f;
		COPY_VECTOR(g_unk0x00975e44[7].unk0x0c, pos);
		COPY_POSITION(pos, &g_unk0x00975e44[5]);
		pos.z = 5.727f;
		COPY_VECTOR(g_unk0x00975e44[5].unk0x0c, pos);
		COPY_POSITION(pos, &g_unk0x00975e44[6]);
		pos.z = 3.979f;
		COPY_VECTOR(g_unk0x00975e44[6].unk0x0c, pos);
		COPY_POSITION(pos, &g_unk0x00975e44[4]);
		pos.z = 7.508f;
		COPY_VECTOR(g_unk0x00975e44[4].unk0x0c, pos);
		for (count = 0; count < 4; count++)
			FUN_004299c0(pThis->unk0x144[count], 1, 1, 1);
		FUN_004299c0(pThis->unk0x154, 1, 1, 1);
		g_unk0x05d4d490 = 1;
		FUN_005c4d1c(pThis);
		g_unk0x05d4d48c = ((float) pThis->unk0x12e) / ((float) (pThis->unk0x12e + pThis->unk0x12f));
		g_unk0x05d4d48c *= 100.0f;
		FUN_0042a1b0(g_unk0x05d4d450);
		FUN_0042a1b0(g_unk0x05d4d44c);
		if (g_unk0x05d4d48c < 50.0f)
			FUN_004232a3(g_unk0x00975e44[0].unk0x08, 2, 0.0f);
		else
			FUN_004232a3(g_unk0x00975e44[0].unk0x08, 3, 0.0f);
		return 1;
	}
	if (pThis->unk0x12c) {
		float seconds = (int) (pThis->unk0xec / 30.0f);

		sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%02d:%02d", (int) (seconds / 60.0f), (int) seconds % 60);
	}
	else
		sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "");
	sprintf(g_unk0x05d3fde0.unk0x0c.unk0x04, "%0d", pThis->unk0x12e);
	sprintf(g_unk0x05d3fde0.unk0x30.unk0x04, "%0d", pThis->unk0x12f);
	if (pThis->unk0x12e > 0 || pThis->unk0x12f > 0) {
		percent = ((float) pThis->unk0x12e) / ((float) (pThis->unk0x12e + pThis->unk0x12f));
		percent *= 100.0f;
		sprintf(text, "%2d%%%%", (int) percent);
	}
	else
		sprintf(text, "0%%%%");
	FUN_00421cc4(0, g_unk0x05d4d440, text, 1, 0, 320, 400, 30);
	if (pThis->unk0xec < 480.0f) {
		now = pThis->unk0xf0;
		if (now % 5 == 0)
			pThis->unk0x12c = !pThis->unk0x12c;
	}
	if (pThis->unk0xec <= 780.0f && !pThis->unk0x17d)
		pThis->unk0x17d = 1;
	else if (pThis->unk0xec <= 1740.0f && !pThis->unk0x17c)
		pThis->unk0x17c = 1;
	if (pThis->unk0xec < 480.0f) {
		pThis->unk0x138 = 20.0f;
		pThis->unk0x13c = 8.0f;
	}
	else if (pThis->unk0xec < 930.0f) {
		pThis->unk0x138 = 22.0f;
		pThis->unk0x13c = 8.0f;
	}
	else if (pThis->unk0xec < 1830.0f) {
		pThis->unk0x138 = 25.0f;
		pThis->unk0x13c = 10.0f;
	}
	choice = 0;
	for (i = 0; i < 4; i++) {
		if (pThis->unk0xf4[i]) {
			COPY_POSITION(pos, pThis->unk0xdc[i]);
			choice++;
			switch (pThis->unk0xf4[i]) {
			case 1:
				pThis->unk0x10c[i] += PER_FRAME(DIVIDED(pThis->unk0xbc, pThis->unk0x130));
				if (pThis->unk0xc0 + pThis->unk0xbc <= pThis->unk0x10c[i]) {
					pThis->unk0x10c[i] = pThis->unk0xc0 + pThis->unk0xbc;
					pThis->unk0xf4[i] = 2;
					pThis->unk0x11c[i] = gameTime;
				}
				pThis->unk0xdc[i]->unk0x0c.y = pThis->unk0x10c[i];
				break;
			case 3:
				pThis->unk0x10c[i] -= PER_FRAME(DIVIDED(pThis->unk0xbc, pThis->unk0x134) * 2.0f);
				pThis->unk0xdc[i]->unk0x0c.y = pThis->unk0x10c[i];
				if ((pThis->unk0xc0) >= pThis->unk0x10c[i] && pThis->unk0x178 == -1.0f && !pThis->unk0x184) {
					pThis->unk0x178 = 0.0f;
					pThis->unk0x182 = i;
				}
				if (pThis->unk0x10c[i] <= pThis->unk0xc0) {
					pThis->unk0x10c[i] = 0.0f;
					pThis->unk0x10c[i] = pThis->unk0xc0;
					pThis->unk0xdc[i]->unk0x0c.y = pThis->unk0x10c[i];
					pThis->unk0xf4[i] = 0;
					pThis->unk0x188 = pThis->unk0xf0;
					pThis->unk0xdc[i]->unk0x60 = 0;
					if (!pThis->unk0x104[i] && !pThis->unk0xfc[i]) {
						pThis->unk0x12f++;
						pThis->unk0x170 = 0.0f;
						pThis->unk0x17e = 4;
					}
					pThis->unk0xdc[i] = pThis->unk0x14[i];
					pThis->unk0x104[i] = 0;
					pThis->unk0xdc[i]->unk0x60 = 0;
				}
				break;
			case 2:
				if (gameTime - pThis->unk0x11c[i] > pThis->unk0x138) {
					pThis->unk0xf4[i] = 3;
					switch (i) {
					case 0:
						FUN_0042a1a0(g_unk0x05d4d454);
						break;
					case 1:
						FUN_0042a1a0(g_unk0x05d4d45c);
						break;
					case 2:
						FUN_0042a1a0(g_unk0x05d4d46c);
						break;
					case 3:
						FUN_0042a1a0(g_unk0x05d4d468);
						break;
					}
				}
				break;
			}
		}
	}
	if (!choice) {
		for (which = 0; which < 4; which++) {
			pThis->unk0xdc[which]->unk0x60 = 0;
			pThis->unk0xdc[which] = pThis->unk0x14[which];
			FUN_004299c0(pThis->unk0x144[which], 1, 1, 1);
		}
		FUN_004299c0(pThis->unk0x154, 1, 1, 1);
		if (pThis->unk0x188 + pThis->unk0x13c < pThis->unk0xf0) {
			i = (int) FUN_004209ae(FUN_0041df61()) % 4;
			pThis->unk0xf4[i] = 1;
			switch (i) {
			case 0:
				FUN_0042a1a0(g_unk0x05d4d460);
				break;
			case 1:
				FUN_0042a1a0(g_unk0x05d4d470);
				break;
			case 2:
				FUN_0042a1a0(g_unk0x05d4d458);
				break;
			case 3:
				FUN_0042a1a0(g_unk0x05d4d478);
				break;
			}
			pThis->unk0xfc[i] = 0;
			which = (int) FUN_004209ae(FUN_0041df61()) % 8;
			if (which == 0) {
				pActor = pThis->unk0x24;
				memcpy(&pActor->unk0x0c, &pThis->unk0xdc[i]->unk0x0c, sizeof(struct Matrix4));
				pThis->unk0xdc[i] = pActor;
				pThis->unk0x104[i] = 1;
			}
			pThis->unk0xdc[i]->unk0x60 |= 1;
			pThis->unk0xdc[i]->unk0x60 |= 2;
			pThis->unk0x174 = 0.0f;
			pThis->unk0x180 = i;
			pThis->unk0xdc[i]->unk0x0c.y = pThis->unk0x10c[i];
		}
	}
	currentAnim = FUN_0042333f(g_unk0x00975e44[0].unk0x08);
	if (currentAnim >= 12.0f && PER_FRAME(1.0f) + 12.0f > currentAnim && g_unk0x008dd578 != 1) {
		switch (g_unk0x008dd578) {
		case 4:
			choice = 3;
			break;
		case 5:
			choice = 0;
			break;
		case 6:
			choice = 1;
			break;
		case 7:
			choice = 2;
			break;
		default:
			choice = -1;
			break;
		}
		if (choice != -1) {
			if (pThis->unk0xc0 + pThis->unk0xbc <= pThis->unk0x10c[choice]) {
				if (!pThis->unk0xfc[choice]) {
					if (!pThis->unk0x104[choice]) {
						pThis->unk0x12e++;
						pick = (int) FUN_004209ae(FUN_0041df61()) % 8;
						switch (pick) {
						case 0:
							FUN_00421c4d(g_unk0x05d4d444, "LESGWB09", &voiceLine);
							FUN_0041dd01(voiceLine, -1);
							break;
						case 1:
							FUN_00421c4d(g_unk0x05d4d444, "LESGWB10", &voiceLine);
							FUN_0041dd01(voiceLine, -1);
							break;
						}
						pThis->unk0x170 = 0.0f;
						pThis->unk0x17e = choice;
						pThis->unk0x18e = 0;
						pThis->unk0x190 = 0.0f;
						pThis->unk0x18c = 1;
						pThis->unk0x18d = 8;
						FUN_004299c0(pThis->unk0x144[choice], 2, 1, 1);
						FUN_00429ff0(g_unk0x05d4d480, &pos.x);
					}
					else {
						struct Matrix4 mat;

						FUN_00429ff0(g_unk0x05d4d484, &pos.x);
						pick = (int) FUN_004209ae(FUN_0041df61()) % 3;
						switch (pick) {
						case 0:
							FUN_00421c4d(g_unk0x05d4d444, "LESGWB06", &voiceLine);
							FUN_0041dd01(voiceLine, -1);
							break;
						case 1:
							FUN_00421c4d(g_unk0x05d4d444, "LESGWB07", &voiceLine);
							FUN_0041dd01(voiceLine, -1);
							break;
						case 2:
							FUN_00421c4d(g_unk0x05d4d444, "LESGWB08", &voiceLine);
							FUN_0041dd01(voiceLine, -1);
							break;
						}
						g_unk0x05d4d488 = 90.0f;
						pThis->unk0x170 = 0.0f;
						pThis->unk0x17e = 4;
						pThis->unk0x18e = 0;
						pThis->unk0x190 = 0.0f;
						pThis->unk0x18c = 3;
						pThis->unk0x18d = pThis->unk0x18c * 8;
						FUN_00422c0b(&mat, &pThis->unk0x14[choice]->unk0x0c);
						mat.y = 5.5f;
						FUN_004299a0(pThis->unk0x154, &mat);
						FUN_004299c0(pThis->unk0x154, 2, 1, 1);
					}
					pThis->unk0xfc[choice] = 1;
					if (pThis->unk0xf4[choice] == 1 || pThis->unk0xf4[i] == 2) {
						pThis->unk0xf4[choice] = 3;
						switch (choice) {
						case 0:
							FUN_0042a1a0(g_unk0x05d4d454);
							break;
						case 1:
							FUN_0042a1a0(g_unk0x05d4d45c);
							break;
						case 2:
							FUN_0042a1a0(g_unk0x05d4d46c);
							break;
						case 3:
							FUN_0042a1a0(g_unk0x05d4d468);
							break;
						}
					}
				}
			}
			else
				FUN_00429ff0(g_unk0x05d4d47c, &pos.x);
		}
	}
	if (pThis->unk0x18d > 0) {
		int value = pThis->unk0x18c * 24;

		value -= value / (pThis->unk0x18c * 8) * (pThis->unk0x18c * 8 - pThis->unk0x18d);
		pThis->unk0x18d--;
	}
	addU = 23.0f;
	addV = PER_FRAME(0.0003f);
	FUN_00425b80(a->unk0x04, 0x1642, &addU, &addV);
	return 1;
}

// FUNCTION: ISLAND2 0x005c4d1c
void FUN_005c4d1c(struct sUnk005c3a90* a)
{
	int i;

	for (i = 0; i < 4; i++)
		a->unk0xdc[i]->unk0x60 = 0;
}

// FUNCTION: ISLAND2 0x005c4d58
int FUN_005c4d58(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005c3a90* pThis = (struct sUnk005c3a90*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005c4d72
int FUN_005c4d72(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk005c3a90* pThis = (struct sUnk005c3a90*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved005c3a90[] = {
	FILE_POINTER(0xdc, struct sUnk005c3a90, unk0xdc[0]),
	FILE_POINTER(0xe0, struct sUnk005c3a90, unk0xdc[1]),
	FILE_POINTER(0xe4, struct sUnk005c3a90, unk0xdc[2]),
	FILE_POINTER(0xe8, struct sUnk005c3a90, unk0xdc[3])
};

// FUNCTION: ISLAND2 0x005c4dae
int FUN_005c4dae(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005c3a90* pThis = (struct sUnk005c3a90*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x194, saved005c3a90, PART_COUNT(saved005c3a90));
}

// FUNCTION: ISLAND2 0x005c4dd6
int FUN_005c4dd6(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005c3a90* pThis = (struct sUnk005c3a90*) a;

	LoadLayout(pThis, b, 0x194, saved005c3a90, PART_COUNT(saved005c3a90));
	return 1;
}

// FUNCTION: ISLAND2 0x005c4e15
struct sUnk0041abfe* FUN_005c4e15(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk005c3a90* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk005c3a90*) FUN_0041c028(sizeof(struct sUnk005c3a90), 1, FILE_NAME, 1018);
		pThis->unk0x00.unk0x04 = &g_unk0x008dd470;
		pThis->unk0xa8 = 60;
		pThis->unk0xaa = 60;
		pThis->unk0xac = 60;
		pThis->unk0xae = 400;
		pThis->unk0xb0 = 400;
		pThis->unk0xb2 = 400;
		pThis->unk0xb4 = 320;
		pThis->unk0xb6 = 400;
		pThis->unk0xbc = 1.6f;
		pThis->unk0xc0 = -1.44f;
		pThis->unk0x17c = 0;
		pThis->unk0x17d = 0;
		pThis->unk0x14[0] = &g_unk0x00975e44[44];
		pThis->unk0x14[1] = &g_unk0x00975e44[42];
		pThis->unk0x14[2] = &g_unk0x00975e44[41];
		pThis->unk0x14[3] = &g_unk0x00975e44[43];
		pThis->unk0x24 = &g_unk0x00975e44[40];
		pThis->unk0x68[0] = &g_unk0x00975e44[8];
		pThis->unk0x68[1] = &g_unk0x00975e44[9];
		pThis->unk0x68[2] = &g_unk0x00975e44[10];
		pThis->unk0x68[3] = &g_unk0x00975e44[11];
		pThis->unk0x68[4] = &g_unk0x00975e44[12];
		pThis->unk0x68[5] = &g_unk0x00975e44[13];
		pThis->unk0x68[6] = &g_unk0x00975e44[14];
		pThis->unk0x68[7] = &g_unk0x00975e44[15];
		pThis->unk0x68[8] = &g_unk0x00975e44[16];
		pThis->unk0x68[9] = &g_unk0x00975e44[17];
		pThis->unk0x68[10] = &g_unk0x00975e44[18];
		pThis->unk0x68[11] = &g_unk0x00975e44[19];
		pThis->unk0x68[12] = &g_unk0x00975e44[20];
		pThis->unk0x68[13] = &g_unk0x00975e44[21];
		pThis->unk0x68[14] = &g_unk0x00975e44[22];
		pThis->unk0x68[15] = &g_unk0x00975e44[23];
		pThis->unk0x28[0] = &g_unk0x00975e44[24];
		pThis->unk0x28[1] = &g_unk0x00975e44[25];
		pThis->unk0x28[2] = &g_unk0x00975e44[26];
		pThis->unk0x28[3] = &g_unk0x00975e44[27];
		pThis->unk0x28[4] = &g_unk0x00975e44[28];
		pThis->unk0x28[5] = &g_unk0x00975e44[29];
		pThis->unk0x28[6] = &g_unk0x00975e44[30];
		pThis->unk0x28[7] = &g_unk0x00975e44[31];
		pThis->unk0x28[8] = &g_unk0x00975e44[32];
		pThis->unk0x28[9] = &g_unk0x00975e44[33];
		pThis->unk0x28[10] = &g_unk0x00975e44[34];
		pThis->unk0x28[11] = &g_unk0x00975e44[35];
		pThis->unk0x28[12] = &g_unk0x00975e44[36];
		pThis->unk0x28[13] = &g_unk0x00975e44[37];
		pThis->unk0x28[14] = &g_unk0x00975e44[38];
		pThis->unk0x28[15] = &g_unk0x00975e44[39];
		pThis->unk0x154 = FUN_00429940("wabswirl.swl", &pThis->unk0x24->unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x144[0] = FUN_00429900("bolts01.par", &pThis->unk0x14[0]->unk0x0c, 0.0f, 5.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		FUN_004299f0(pThis->unk0x144[0], &g_unk0x00975e44[1]);
		pThis->unk0x144[1] = FUN_00429900("bolts01.par", &pThis->unk0x14[1]->unk0x0c, 0.0f, 5.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		FUN_004299f0(pThis->unk0x144[1], &g_unk0x00975e44[1]);
		pThis->unk0x144[2] = FUN_00429900("bolts01.par", &pThis->unk0x14[2]->unk0x0c, 0.0f, 5.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		FUN_004299f0(pThis->unk0x144[2], &g_unk0x00975e44[1]);
		pThis->unk0x144[3] = FUN_00429900("bolts01.par", &pThis->unk0x14[3]->unk0x0c, 0.0f, 5.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		FUN_004299f0(pThis->unk0x144[3], &g_unk0x00975e44[1]);
	}
	else
		pThis = (struct sUnk005c3a90*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x134 = 13.0f;
	pThis->unk0x138 = 29.0f;
	pThis->unk0x130 = 10.0f;
	pThis->unk0x13c = 12.0f;
	pThis->unk0x188 = -1;
	pThis->unk0x12c = 1;
	pThis->unk0x12d = 0;
	pThis->unk0x158 = 0.0f;
	pThis->unk0x15c = 0.0f;
	pThis->unk0x142 = 0;
	FUN_004299c0(pThis->unk0x144[0], 1, 1, 1);
	FUN_004299c0(pThis->unk0x144[1], 1, 1, 1);
	FUN_004299c0(pThis->unk0x144[2], 1, 1, 1);
	FUN_004299c0(pThis->unk0x144[3], 1, 1, 1);
	FUN_004299c0(pThis->unk0x154, 1, 1, 1);
	pThis->unk0x160 = 0.0f;
	pThis->unk0x164 = 0.0f;
	pThis->unk0x168 = 0.0f;
	FUN_0042b770(g_unk0x00975e44[45].unk0x04, 0, 0, 2, 0);
	pThis->unk0x170 = -1.0f;
	pThis->unk0x174 = -1.0f;
	pThis->unk0x178 = -1.0f;
	pThis->unk0x17e = -1;
	pThis->unk0x180 = -1;
	pThis->unk0x182 = -1;
	pThis->unk0x16c = 1.0f;
	pThis->unk0x18e = -1;
	pThis->unk0x190 = -1.0f;
	pThis->unk0x184 = 1;
	for (i = 0; i < 4; i++)
		pThis->unk0xdc[i] = pThis->unk0x14[i];
	for (i = 0; i < 4; i++) {
		pThis->unk0xf4[i] = 0;
		pThis->unk0xfc[i] = 0;
		pThis->unk0x104[i] = 0;
		pThis->unk0x10c[i] = pThis->unk0xc0;
		pThis->unk0xdc[i]->unk0x0c.y = pThis->unk0x10c[i];
	}
	pThis->unk0x140 = 0;
	pThis->unk0x12e = 0;
	pThis->unk0x12f = 0;
	g_unk0x05d4d490 = 0;
	g_unk0x05d4d488 = 0.0f;
	pThis->unk0x18c = 0;
	pThis->unk0x18d = 0;
	pThis->unk0xec = 2700.0f;
	pThis->unk0xb8 = 2700.0f;
	pThis->unk0xf0 = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005c5621
int FUN_005c5621(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005c3a90* pThis = (struct sUnk005c3a90*) b;

	FUN_0042a1b0(g_unk0x05d4d464);
	FUN_0041c050(b);
	return 1;
}

// Moves the four hammers and the pictures behind them.
// FUNCTION: ISLAND2 0x005c5660
void FUN_005c5660(struct sUnk005c3a90* a)
{
	struct Vector3 position;
	float amount;
	int count;
	struct Vector3 newPos;
	struct sUnk00401b8e* pActor;

	a->unk0x16c -= PER_FRAME(1.0f);
	if (a->unk0x16c <= 0.0f) {
		a->unk0x158 += PER_FRAME(1.0f);
		a->unk0x15c += PER_FRAME(1.0f);
		a->unk0x160 += PER_FRAME(1.0f);
		amount = 0.0f;
		if (a->unk0x12e > 0 || a->unk0x12f > 0) {
			amount = ((float) a->unk0x12e) / ((float) (a->unk0x12e + a->unk0x12f));
			amount *= 100.0f;
		}
		if (FUN_0042332b(g_unk0x00975e44[0].unk0x08) != 2) {
			a->unk0x164 += PER_FRAME(2.25f);
			if (a->unk0x164 > 8.0f)
				a->unk0x164 = 0.0f;
			pActor = &g_unk0x00975e44[2];
			COPY_POSITION(newPos, pActor);
			pActor->unk0x54 += PER_FRAME(0.009f * amount);
			FUN_004221e4(&pActor->unk0x0c, pActor->unk0x4c, pActor->unk0x50, pActor->unk0x54, newPos.x, newPos.y, newPos.z);
			pActor = &g_unk0x00975e44[3];
			COPY_POSITION(newPos, pActor);
			pActor->unk0x54 += PER_FRAME(0.009f * amount);
			FUN_004221e4(&pActor->unk0x0c, pActor->unk0x4c, pActor->unk0x50, pActor->unk0x54, newPos.x, newPos.y, newPos.z);
		}
		FUN_0042b770(g_unk0x00975e44[1].unk0x04, 0, 28, 2, (int) a->unk0x164);
		if (a->unk0x160 > 10.0f)
			a->unk0x160 = 0.0f;
		if (FUN_0042332b(g_unk0x00975e44[0].unk0x08) != 2)
			count = a->unk0x160;
		else
			count = (int) a->unk0x160 % 5 + 10;
		FUN_0042b770(g_unk0x00975e44[1].unk0x04, 0, 27, 2, count);
		if (a->unk0x170 >= 0.0f) {
			switch (a->unk0x17e) {
			case 1:
				FUN_0042b770(g_unk0x00975e44[1].unk0x04, 0, 10, 2, (int) a->unk0x158 % 3 + 12);
				break;
			case 3:
				FUN_0042b770(g_unk0x00975e44[1].unk0x04, 0, 10, 2, (int) a->unk0x158 % 3 + 9);
				break;
			case 0:
				FUN_0042b770(g_unk0x00975e44[1].unk0x04, 0, 10, 2, (int) a->unk0x158 % 3 + 6);
				break;
			case 2:
				FUN_0042b770(g_unk0x00975e44[1].unk0x04, 0, 10, 2, (int) a->unk0x158 % 3 + 15);
				break;
			case 4:
				FUN_0042b770(g_unk0x00975e44[1].unk0x04, 0, 10, 2, (int) a->unk0x158 % 5 + 18);
				break;
			}
			a->unk0x170 += PER_FRAME(1.0f);
			if (a->unk0x170 > 9.0f)
				a->unk0x170 = -1.0f;
		}
		else
			FUN_0042b770(g_unk0x00975e44[1].unk0x04, 0, 10, 2, (int) a->unk0x158 % 6);
		if (a->unk0x174 >= 0.0f) {
			switch (a->unk0x180) {
			case 1:
				pActor = &g_unk0x00975e44[7];
				COPY_POSITION(position, pActor);
				position.x -= PER_FRAME(DIVIDED(a->unk0xbc, a->unk0x130)) * 8.0f;
				if (position.x < 0.0f)
					position.x = 0.0f;
				position.y -= PER_FRAME(0.25f);
				if (position.y < 2.0f)
					position.y = 2.0f;
				COPY_VECTOR(pActor->unk0x0c, position);
				break;
			case 3:
				pActor = &g_unk0x00975e44[4];
				COPY_POSITION(position, pActor);
				position.z -= PER_FRAME(DIVIDED(a->unk0xbc, a->unk0x130)) * 8.0f;
				if (position.z < 5.75f)
					position.z = 5.75f;
				position.y -= PER_FRAME(0.25f);
				if (position.y < 2.0f)
					position.y = 2.0f;
				COPY_VECTOR(pActor->unk0x0c, position);
				break;
			case 0:
				pActor = &g_unk0x00975e44[6];
				COPY_POSITION(position, pActor);
				position.z += PER_FRAME(DIVIDED(a->unk0xbc, a->unk0x130)) * 8.0f;
				if (position.z > 5.888f)
					position.z = 5.888f;
				position.y -= PER_FRAME(0.25f);
				if (position.y < 2.0f)
					position.y = 2.0f;
				COPY_VECTOR(pActor->unk0x0c, position);
				break;
			case 2:
				pActor = &g_unk0x00975e44[5];
				COPY_POSITION(position, pActor);
				position.x += PER_FRAME(DIVIDED(a->unk0xbc, a->unk0x130)) * 8.0f;
				if (position.x > 0.0f)
					position.x = 0.0f;
				position.y -= PER_FRAME(0.25f);
				if (position.y < 2.0f)
					position.y = 2.0f;
				COPY_VECTOR(pActor->unk0x0c, position);
				break;
			}
			a->unk0x174 += PER_FRAME(1.0f);
			if (a->unk0x174 > 2.0f) {
				a->unk0x174 = -1.0f;
				a->unk0x184 = 0;
			}
		}
		if (a->unk0x178 >= 0.0f) {
			count = 3.0f - a->unk0x178;
			switch (a->unk0x182) {
			case 1:
				pActor = &g_unk0x00975e44[7];
				COPY_POSITION(position, pActor);
				position.x += PER_FRAME(DIVIDED(a->unk0xbc, a->unk0x130)) * 8.0f;
				if (position.x > 1.773f)
					position.x = 1.775f;
				position.y += PER_FRAME(0.25f);
				if (position.y > 2.358f)
					position.y = 2.358f;
				COPY_VECTOR(pActor->unk0x0c, position);
				break;
			case 3:
				pActor = &g_unk0x00975e44[4];
				COPY_POSITION(position, pActor);
				position.z += PER_FRAME(DIVIDED(a->unk0xbc, a->unk0x130)) * 8.0f;
				if (position.z > 7.508)
					position.z = 7.508f;
				position.y += PER_FRAME(0.25f);
				if (position.y > 2.358f)
					position.y = 2.358f;
				COPY_VECTOR(pActor->unk0x0c, position);
				break;
			case 0:
				pActor = &g_unk0x00975e44[6];
				COPY_POSITION(position, pActor);
				position.z -= PER_FRAME(DIVIDED(a->unk0xbc, a->unk0x130)) * 8.0f;
				if (position.z < 3.979f)
					position.z = 3.979f;
				position.y += PER_FRAME(0.25f);
				if (position.y > 2.358f)
					position.y = 2.358f;
				COPY_VECTOR(pActor->unk0x0c, position);
				break;
			case 2:
				pActor = &g_unk0x00975e44[5];
				COPY_POSITION(position, pActor);
				position.x -= PER_FRAME(DIVIDED(a->unk0xbc, a->unk0x130)) * 8.0f;
				if (position.x < -1.743f)
					position.x = -1.743f;
				position.y += PER_FRAME(0.25f);
				if (position.y > 2.358f)
					position.y = 2.358f;
				COPY_VECTOR(pActor->unk0x0c, position);
				break;
			}
			a->unk0x178 += PER_FRAME(1.0f);
			if (a->unk0x178 > 2.0f) {
				a->unk0x178 = -1.0f;
				a->unk0x184 = 1;
			}
		}
		a->unk0x16c = 2.0f;
	}
}

// Shows the next picture of the robot that was hit.
// FUNCTION: ISLAND2 0x005c61e5
void FUN_005c61e5(struct sUnk005c3a90* a)
{
	struct sUnk00401b8e* pActor = 0;
	int j = -1;
	int i;

	for (i = 0; i < 4; i++) {
		if (a->unk0xf4[i])
			j = i;
	}
	if (j >= 0) {
		if (a->unk0x104[j]) {
			a->unk0xdc[j]->unk0x60 = 0;
			pActor = a->unk0x28[a->unk0x18e % 16];
			memcpy(&pActor->unk0x0c, &a->unk0xdc[j]->unk0x0c, sizeof(struct Matrix4));
			a->unk0xdc[j] = pActor;
			a->unk0xdc[j]->unk0x60 |= 1;
			a->unk0xdc[j]->unk0x60 |= 2;
		}
		else {
			a->unk0xdc[j]->unk0x60 = 0;
			pActor = a->unk0x68[a->unk0x18e % 16];
			memcpy(&pActor->unk0x0c, &a->unk0xdc[j]->unk0x0c, sizeof(struct Matrix4));
			a->unk0xdc[j] = pActor;
			a->unk0xdc[j]->unk0x60 |= 1;
			a->unk0xdc[j]->unk0x60 |= 2;
		}
	}
	a->unk0x190 += PER_FRAME(1.0f);
	a->unk0x18e = a->unk0x190;
	if (a->unk0x18e > 8) {
		a->unk0x18e = -1;
		a->unk0x190 = -1.0f;
	}
}

// FUNCTION: ISLAND2 0x005c6431
void FUN_005c6431(struct sUnk005c3a90* a)
{
	a->unk0x168 += PER_FRAME(1.0f);
	FUN_0042b770(g_unk0x00975e44[45].unk0x04, 0, 0, 2, (int) a->unk0x168 % 6);
}
