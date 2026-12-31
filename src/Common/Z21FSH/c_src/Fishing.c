#include <math.h>
#include <stdio.h>
#include <string.h>

#include "Platform.h"
#include "Restored.h"
#include "Common/Z21FSH/c_hdrs/Bertha.h"
#include "Common/Z21FSH/c_hdrs/FSwitch.h"
#include "Common/Z21FSH/c_hdrs/Fishing.h"
#include "Common/Z21FSH/c_hdrs/GameLoop.h"
#include "Common/Z21FSH/c_hdrs/Init.h"
#include "Common/Z21FSH/c_hdrs/Shoal.h"
#include "Common/Z21FSH/c_hdrs/Splash.h"
#include "DrawHUD.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "maths.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00401a20.h"
#include "unk00404d20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"
#include "unk00444330.h"
#include "unk00881810.h"
#include "unk008819f0.h"
#include "vectormaths.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z21FSH\\c_src\\Fishing.c"

float g_unk0x00949c80 = 0.01f;
struct Matrix4 g_unk0x00949c88 = {
	{{{1.0f, 0.0f, 0.0f, 0.0f},
	{0.0f, 1.0f, 0.0f, 0.0f},
	{0.0f, 0.0f, 1.0f, 0.0f},
	{0.0f, 0.0f, 0.0f, 1.0f}}}
};
struct sUnk0041af55 g_unk0x00949cc8 = {FUN_0080c95b, FUN_0080e8d3, FUN_0080eb82, FUN_0080e8ed, FUN_0080e94e, FUN_0080e929};
struct Vector3 g_unk0x05d515f0;
struct Matrix4 g_unk0x05d51600;
float g_unk0x05d51640;

// Draws a column of blocks that shows how strong the pull on the line is.
// FUNCTION: ISLAND2 0x0080bff0
void FUN_0080bff0(struct sUnk0080e98a* a)
{
	struct sUnk00424245 blocks;
	int i;
	int area;
	struct sUnk0040e260 offset;
	int color;

	offset.unk0x00 = 0;
	offset.unk0x04 = 0;
	area = (int) a->unk0x30;
	blocks.unk0x00 = 50;
	blocks.unk0x08 = 60;
	for (i = 0; i < area; i++) {
		blocks.unk0x0c = 420 - i * 6;
		blocks.unk0x04 = blocks.unk0x0c - 4;
		if (i < 40)
			color = 0xff0000ff;
		else if (i < 50)
			color = 0xffffff00;
		else
			color = 0xffff0000;
		FUN_00423e67(&blocks, color, &offset);
	}
}

// Draws a column of blocks that shows how far the throw goes.
// FUNCTION: ISLAND2 0x0080c0bc
void FUN_0080c0bc(struct sUnk0080e98a* a)
{
	struct sUnk00424245 blocks;
	int i;
	int area;
	struct sUnk0040e260 offset;
	int color;

	offset.unk0x00 = 0;
	offset.unk0x04 = 0;
	area = (int) a->unk0xb0;
	blocks.unk0x00 = 30;
	blocks.unk0x08 = 40;
	for (i = 0; i < area; i++) {
		blocks.unk0x0c = 420 - i * 6;
		blocks.unk0x04 = blocks.unk0x0c - 4;
		if (i < 40)
			color = 0xff0000ff;
		else if (i < 50)
			color = 0xffffff00;
		else
			color = 0xffff0000;
		FUN_00423e67(&blocks, color, &offset);
	}
}

// Draws the hook, or the fish that is on it.
// Unproven: the parentheses around unk0xb4.
// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x0080c18b
void FUN_0080c18b(struct sUnk0080e98a* a, struct sUnk00401b8e* b)
{
	struct Matrix4 top = {
		{{{0.5f, 0.0f, 0.0f, 0.0f},
		{0.0f, 0.5f, 0.0f, 0.0f},
		{0.0f, 0.0f, 0.5f, 0.0f},
		{0.0f, 0.0f, 0.0f, 1.0f}}}
	};
	struct Matrix4 relMat = {
		{{{0.5f, 0.0f, 0.0f, 0.0f},
		{0.0f, 0.5f, 0.0f, 0.0f},
		{0.0f, 0.0f, 0.5f, 0.0f},
		{0.0f, 0.0f, 0.0f, 1.0f}}}
	};
	struct Vector3 pos;
	struct Vector3 start;
	struct Vector3 up;
	struct Matrix4 matrix;
	struct Vector3 local;
	float wave;
	struct Vector3 sway;

	wave = SCALED_SIN(a->unk0xb8);
	local.x = 0.0f;
	local.y = 1.0f;
	local.z = 0.0f;
	if (a->unk0x84 == 11) {
		start.x = local.y * a->unk0xe8->unk0x3c.z - local.z * a->unk0xe8->unk0x3c.y;
		start.y = local.z * a->unk0xe8->unk0x3c.x - local.x * a->unk0xe8->unk0x3c.z;
		start.z = local.x * a->unk0xe8->unk0x3c.y - local.y * a->unk0xe8->unk0x3c.x;
		FUN_00881810(&start);
		local = a->unk0xe8->unk0x3c;
		up.x = local.y * start.z - local.z * start.y;
		up.y = local.z * start.x - local.x * start.z;
		up.z = local.x * start.y - local.y * start.x;
		FUN_00881810(&up);
		matrix.m[2][0] = up.x;
		matrix.m[2][1] = up.y;
		matrix.m[2][2] = up.z;
		matrix.m[0][0] = start.x;
		matrix.m[0][1] = start.y;
		matrix.m[0][2] = start.z;
		matrix.m[1][0] = local.x;
		matrix.m[1][1] = local.y;
		matrix.m[1][2] = local.z;
		FUN_004225e5(&top, &relMat, &matrix);
		COPY_VECTOR(top, a->unk0x60);
	}
	else if (a->unk0x34 > 0.0) {
		COPY_ROW(up, b->unk0x0c, 2);
		up.x *= -1.0f;
		up.y *= -1.0f;
		up.z *= -1.0f;
		sway.x = a->unk0x34 * 1.0f * up.x;
		sway.y = a->unk0x34 * 1.0f * up.y;
		sway.z = a->unk0x34 * 1.0f * up.z;
		local.x += sway.x;
		local.y += sway.y;
		local.z += sway.z;
		FUN_00881810(&local);
		start.x = local.y * up.z - local.z * up.y;
		start.y = local.z * up.x - local.x * up.z;
		start.z = local.x * up.y - local.y * up.x;
		FUN_00881810(&start);
		up.x = start.y * local.z - start.z * local.y;
		up.y = start.z * local.x - start.x * local.z;
		up.z = start.x * local.y - start.y * local.x;
		FUN_00881810(&up);
		matrix.m[2][0] = up.x;
		matrix.m[2][1] = up.y;
		matrix.m[2][2] = up.z;
		matrix.m[0][0] = start.x;
		matrix.m[0][1] = start.y;
		matrix.m[0][2] = start.z;
		matrix.m[1][0] = local.x;
		matrix.m[1][1] = local.y;
		matrix.m[1][2] = local.z;
		FUN_004225e5(&top, &relMat, &matrix);
		COPY_VECTOR(top, a->unk0x60);
	}
	else if (a->unk0x84 == 7) {
		COPY_VECTOR(top, a->unk0x60);
	}
	else {
		a->unk0xb8 += PER_FRAME(0.2f);
		if (a->unk0xb4 > 0.0f)
			a->unk0xb4 -= PER_FRAME(0.02f);
		else
			a->unk0xb4 = 0.0f;
		wave *= (a->unk0xb4);
		pos = a->unk0x60;
		pos.y = wave;
		COPY_VECTOR(top, pos);
	}
	if (g_unk0x05d51570->unk0x84 >= 8 || (g_unk0x05d51570->unk0x84 == 7 && a->unk0x94 == 4)) {
		g_unk0x00949c88.x = a->unk0x60.x;
		g_unk0x00949c88.y = g_unk0x00949c80 + a->unk0x60.y;
		g_unk0x00949c88.z = a->unk0x60.z;
		g_unk0x05d51644 = 1;
	}
	FUN_00426140(a->unk0xc8, &top, a->unk0xcc, 0);
}

// Shows the name of the game while it runs.
// FUNCTION: ISLAND2 0x0080c7c2
void FUN_0080c7c2(struct sUnk0080e98a* a)
{
	g_unk0x05d3fde0.unk0x4c.unk0x00 = g_unk0x05d50fd8;
	if (a->unk0x84 <= 13)
		g_unk0x05d3fde0.unk0x4c.unk0x04[0] = 0;
	else
		strcpy(g_unk0x05d3fde0.unk0x4c.unk0x04, "FSHSCR");
}

// FUNCTION: ISLAND2 0x0080c7ff
void FUN_0080c7ff()
{
}

// FUNCTION: ISLAND2 0x0080c804
void FUN_0080c804()
{
}

// Puts the camera where it shows the fish on the line.
// FUNCTION: ISLAND2 0x0080c809
void FUN_0080c809()
{
	g_unk0x05d515f0.x = 0.0f;
	if (g_unk0x00979ca0) {
		g_unk0x05d515f0.y = 14.4f;
		g_unk0x05d515f0.z = -12.8f;
	}
	else {
		g_unk0x05d515f0.y = 8.0f;
		g_unk0x05d515f0.z = -8.0f;
	}
	g_unk0x05d51640 = 6.0f;
}

// Puts the camera behind the player.
// FUNCTION: ISLAND2 0x0080c855
void FUN_0080c855()
{
	g_unk0x05d515f0.x = 0.0f;
	if (g_unk0x00979ca0) {
		g_unk0x05d515f0.y = 14.4f;
		g_unk0x05d515f0.z = -12.8f;
	}
	else {
		g_unk0x05d515f0.y = 7.2f;
		g_unk0x05d515f0.z = -12.0f;
	}
	g_unk0x05d51640 = 5.6f;
}

// Moves the camera to its place, a quarter of the way in each frame.
// FUNCTION: ISLAND2 0x0080c8a1
void FUN_0080c8a1(struct Matrix4* a)
{
	struct Vector3 pos;
	struct sUnk00424c9c* cam;
	float speed;

	speed = 0.25f;
	cam = &g_unk0x009ccb18;
	cam->unk0x0c.x = a->x;
	cam->unk0x0c.y = a->y + g_unk0x05d51640;
	cam->unk0x0c.z = a->z;
	FUN_00422772(&pos, a, &g_unk0x05d515f0);
	cam->unk0x00.x += (pos.x - cam->unk0x00.x) * speed;
	cam->unk0x00.z += (pos.z - cam->unk0x00.z) * speed;
	cam->unk0x00.y += (pos.y - cam->unk0x00.y) * speed;
}

static int throws;
static const char* const waiting[] = {"ADSGFI05"};
static const char* const again[] = {"ADSGFI06"};

// Fishes: it walks to the place, throws the hook, waits for a bite and brings the fish in.
// Unused space: 16 bytes, here start and unused.
// FUNCTION: ISLAND2 0x0080c95b
int FUN_0080c95b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	float bed;
	float bottom;
	struct sUnk0080e98a* pThis = (struct sUnk0080e98a*) b;
	struct Vector3 dir;
	struct Vector3 start;
	char msg[12];
	int sound;
	unsigned int rnd;
	int k;
	int soundId;
	struct Vector3 delta;
	int choice;
	struct Vector3 local;
	int temp;
	struct Vector3 here;
	float accel;
	float drag;
	int unused;
	float depth;
	char str[32];
	int voice;

	pThis->unk0xf4 += PER_FRAME(1.0f);
	if (pThis->unk0x84 != 7)
		temp = FUN_0042336a(a->unk0x08, 1.0f);
	switch (pThis->unk0x84) {
	case 2:
		FUN_004221e4(&a->unk0x0c, 0.0f, pThis->unk0x1c, 0.0f, pThis->unk0x3c.x, pThis->unk0x3c.y, pThis->unk0x3c.z);
		pThis->unk0x1c += PER_FRAME(pThis->unk0x24);
		pThis->unk0xac -= PER_FRAME(1.0f);
		if (pThis->unk0xac <= 0.0f) {
			if (pThis->unk0x88)
				pThis->unk0x84 = 3;
			else
				pThis->unk0x84 = 4;
		}
		break;
	case 3:
		delta.x = PER_FRAME(1.0f) * pThis->unk0x54.x;
		delta.y = PER_FRAME(1.0f) * pThis->unk0x54.y;
		delta.z = PER_FRAME(1.0f) * pThis->unk0x54.z;
		pThis->unk0x3c.x += delta.x;
		pThis->unk0x3c.y += delta.y;
		pThis->unk0x3c.z += delta.z;
		depth = FUN_00881a12(&pThis->unk0x3c, 10.0f);
		if (depth != -1e38f)
			pThis->unk0x3c.y = depth;
		FUN_004221e4(&a->unk0x0c, 0.0f, pThis->unk0x1c, 0.0f, pThis->unk0x3c.x, pThis->unk0x3c.y, pThis->unk0x3c.z);
		pThis->unk0xa8 -= PER_FRAME(1.0f);
		if (pThis->unk0xa8 <= 0.0f) {
			pThis->unk0x84 = 4;
			COPY_ROW(dir, a->unk0x0c, 2);
			COPY_POSITION(here, a);
			local.x = g_unk0x05d50fe0.x - here.x;
			local.y = g_unk0x05d50fe0.y - here.y;
			local.z = g_unk0x05d50fe0.z - here.z;
			pThis->unk0x20 = (float) atan2(local.x, local.z);
			pThis->unk0x1c = (float) atan2(dir.x, dir.z);
			if (pThis->unk0x20 < pThis->unk0x1c)
				pThis->unk0x20 += PI * 2.0f;
			pThis->unk0x24 = pThis->unk0x20 - pThis->unk0x1c;
			if (pThis->unk0x24 > PI)
				pThis->unk0x24 = -(PI * 2.0f - pThis->unk0x24);
			pThis->unk0xac = FABS(pThis->unk0x24 / 0.1f);
			pThis->unk0x24 = pThis->unk0x24 / pThis->unk0xac;
		}
		break;
	case 4:
		FUN_004221e4(&a->unk0x0c, 0.0f, pThis->unk0x1c, 0.0f, pThis->unk0x3c.x, pThis->unk0x3c.y, pThis->unk0x3c.z);
		pThis->unk0x1c += PER_FRAME(pThis->unk0x24);
		pThis->unk0xac -= PER_FRAME(1.0f);
		if (pThis->unk0xac <= 0.0f) {
			pThis->unk0x24 = 0.0f;
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 67, 0.0f);
			pThis->unk0x84 = 5;
		}
		break;
	case 5:
		FUN_0042a1b0(g_unk0x05d51588);
		FUN_0042a0b0(g_unk0x05d515d0);
		if (pThis->unk0xe4 <= 0)
			g_unk0x05d50ee0 = 2;
		pThis->unk0x84 = 6;
		break;
	case 6:
		if (g_unk0x00975e7c & 2) {
			if (pThis->unk0x24 < 0.6f)
				pThis->unk0x24 += 0.04f;
		}
		else if (g_unk0x00975e7c & 1) {
			if (pThis->unk0x24 > -0.6f)
				pThis->unk0x24 -= 0.04f;
		}
		else if (g_unk0x00975e7c & 16) {
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 129, 0.0f);
			pThis->unk0x84 = 7;
			pThis->unk0x28 = 20.0f;
			pThis->unk0x8c = 1;
			pThis->unk0x90 = 0;
			pThis->unk0x2c = 1.0f;
			pThis->unk0x94 = 0;
		}
		FUN_004221e4(&a->unk0x0c, 0.0f, pThis->unk0x1c + pThis->unk0x24, 0.0f, pThis->unk0x3c.x, pThis->unk0x3c.y, pThis->unk0x3c.z);
		break;
	case 7:
		switch (pThis->unk0x94) {
		case 0:
			choice = FUN_0042336a(a->unk0x08, pThis->unk0x2c);
			if (FUN_0042333f(a->unk0x08) >= 56.0f) {
				pThis->unk0x94 = 1;
				FUN_0042a1a0(g_unk0x05d51594);
				pThis->unk0xb0 = 0.0f;
			}
			break;
		case 1:
			pThis->unk0xb0 += PER_FRAME(1.0f);
			if (pThis->unk0xb0 > 60.0f || g_unk0x00975e80 & 16) {
				FUN_0042a1b0(g_unk0x05d51594);
				pThis->unk0x94 = 2;
				k = (int) FUN_004209ae(FUN_0041df61()) % 5;
				if (k < 3)
					FUN_0042a1a0(g_unk0x05d51580);
				else
					FUN_0042a1a0(g_unk0x05d51584);
				pThis->unk0xe4--;
			}
			break;
		case 2:
			choice = FUN_0042336a(a->unk0x08, pThis->unk0x2c);
			if (choice == 2) {
				FUN_0042324d(a->unk0x08, FUN_00423353(a->unk0x08) - 1.0f);
				if (pThis->unk0xb0 > 60.0f) {
					FUN_0080a3f9("FSH1", 6, 5, 2, 300, 440);
					pThis->unk0x84 = 5;
					FUN_004232a3(g_unk0x00975e44[6].unk0x08, 67, 0.0f);
				}
				else if (pThis->unk0xb0 < 10.0f) {
					FUN_0080a3f9("FSH2", 6, 5, 2, 300, 440);
					pThis->unk0x84 = 5;
					FUN_004232a3(g_unk0x00975e44[6].unk0x08, 67, 0.0f);
				}
				else {
					if (throws++ % 5 == 1)
						RestoredSay(g_unk0x05d50fd8, waiting, 1);
					FUN_0080a3f9("FSH3", 5, 5, 2, 300, 440);
					pThis->unk0x94 = 3;
					COPY_ROW(dir, a->unk0x0c, 2);
					COPY_POSITION(here, a);
					pThis->unk0x60 = here;
					pThis->unk0x60.y += 6.0f;
					SCALE_VECTOR(dir, pThis->unk0xb0);
					pThis->unk0x6c.x = here.x + dir.x;
					pThis->unk0x6c.y = here.y + dir.y;
					pThis->unk0x6c.z = here.z + dir.z;
					pThis->unk0x6c.y = 0.0f;
					dir.x = pThis->unk0x6c.x - pThis->unk0x60.x;
					dir.y = pThis->unk0x6c.y - pThis->unk0x60.y;
					dir.z = pThis->unk0x6c.z - pThis->unk0x60.z;
					pThis->unk0x78.x = dir.x * 0.015625f;
					pThis->unk0x78.y = dir.y * 0.015625f;
					pThis->unk0x78.z = dir.z * 0.015625f;
					pThis->unk0x78.y += 1.0f;
					pThis->unk0x38 = 64.0f;
				}
			}
			break;
		case 3:
			FUN_0042a1a0(g_unk0x05d515c0);
			FUN_0080c18b(pThis, a);
			pThis->unk0x60.x += PER_FRAME(pThis->unk0x78.x);
			pThis->unk0x60.y += PER_FRAME(pThis->unk0x78.y);
			pThis->unk0x60.z += PER_FRAME(pThis->unk0x78.z);
			pThis->unk0x78.y -= PER_FRAME(0.03125f);
			pThis->unk0x38 -= PER_FRAME(1.0f);
			if (pThis->unk0x38 < 0.0f) {
				bed = FUN_00881a12(&pThis->unk0x60, 10.0f);
				if (bed != -1e38f) {
					FUN_004232a3(g_unk0x00975e44[6].unk0x08, 130, 0.0f);
					pThis->unk0x84 = 10;
					break;
				}
				pThis->unk0x8c = 0;
				pThis->unk0x94 = 4;
				FUN_004232a3(g_unk0x00975e44[6].unk0x08, 130, 0.0f);
				pThis->unk0x98 = 0;
				pThis->unk0xb4 = 0.8f;
				pThis->unk0xb8 = 0.0f;
				pThis->unk0x60.y = pThis->unk0x6c.y;
				FUN_004221e4(&g_unk0x05d51600, 0.0f, 0.0f, 0.0f, pThis->unk0x60.x, pThis->unk0x60.y, pThis->unk0x60.z);
				FUN_004299a0(pThis->unk0xec, &g_unk0x05d51600);
				FUN_004299c0(pThis->unk0xec, 2, 1, 1);
				rnd = (int) FUN_004209ae(10.0f);
				if (rnd >= 5)
					FUN_00429ff0(g_unk0x05d515d4, &g_unk0x05d51600.x);
				else
					FUN_00429ff0(g_unk0x05d515d8, &g_unk0x05d51600.x);
			}
			break;
		case 4:
			FUN_0080c18b(pThis, a);
			choice = FUN_0042336a(a->unk0x08, 1.0f);
			if (choice == 2) {
				FUN_0042a1b0(g_unk0x05d51588);
				FUN_0042a0b0(g_unk0x05d515d0);
				FUN_004232a3(g_unk0x00975e44[6].unk0x08, 131, 0.0f);
				pThis->unk0x84 = 8;
				pThis->unk0x94 = 0;
			}
			break;
		}
		break;
	case 10:
		FUN_0042a1a0(g_unk0x05d51588);
		FUN_0080c18b(pThis, a);
		choice = FUN_0042336a(a->unk0x08, 1.0f);
		pThis->unk0x34 = 0.9f;
		COPY_ROW(dir, a->unk0x0c, 2);
		accel = PER_FRAME(0.4f);
		COPY_POSITION(here, a);
		SCALE_VECTOR(dir, accel);
		pThis->unk0x60.x -= dir.x;
		pThis->unk0x60.y -= dir.y;
		pThis->unk0x60.z -= dir.z;
		delta.x = pThis->unk0x60.x - here.x;
		delta.y = pThis->unk0x60.y - here.y;
		delta.z = pThis->unk0x60.z - here.z;
		if (FSQRT(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) < 8.0f) {
			FUN_0042a1b0(g_unk0x05d51588);
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 67, 0.0f);
			pThis->unk0x84 = 5;
			if (pThis->unk0x98 == 0)
				pThis->unk0xe4++;
		}
		break;
	case 8:
		if (pThis->unk0xf4 >= 150) {
			rnd = (int) FUN_004209ae(2.0f);
			if (rnd >= 1)
				FUN_00429ff0(g_unk0x05d515c8, &a->unk0x0c.x);
			else
				FUN_00429ff0(g_unk0x05d515c4, &a->unk0x0c.x);
			pThis->unk0xf4 = 0;
		}
		FUN_0080c18b(pThis, a);
		if (pThis->unk0x98 == 2) {
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 130, 0.0f);
			pThis->unk0x84 = 10;
		}
		if (g_unk0x00975e80 & 4 && pThis->unk0x98 == 1) {
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 132, 0.0f);
			pThis->unk0x84 = 11;
			FUN_00429ff0(g_unk0x05d51578, &a->unk0x0c.x);
			pThis->unk0x30 = 30.0f;
			FUN_0080c809();
		}
		if (g_unk0x00975e7c & 8) {
			FUN_0042a1a0(g_unk0x05d51588);
			pThis->unk0x84 = 9;
			FUN_004299c0(pThis->unk0xec, 1, 1, 1);
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 130, 0.0f);
		}
		else {
			FUN_0042a1b0(g_unk0x05d51588);
			if (pThis->unk0x34 > 0.0f)
				pThis->unk0x34 -= PER_FRAME(0.1f);
		}
		break;
	case 9:
		if (pThis->unk0xf4 >= 150) {
			rnd = (int) FUN_004209ae(10.0f);
			if (rnd >= 5)
				FUN_00429ff0(g_unk0x05d515c8, &a->unk0x0c.x);
			else
				FUN_00429ff0(g_unk0x05d515c4, &a->unk0x0c.x);
			pThis->unk0xf4 = 0;
		}
		FUN_0080c18b(pThis, a);
		pThis->unk0x34 = 0.9f;
		pThis->unk0xb4 = 0.8f;
		pThis->unk0xb8 = PI;
		COPY_ROW(dir, a->unk0x0c, 2);
		accel = PER_FRAME(0.4f);
		COPY_POSITION(here, a);
		SCALE_VECTOR(dir, accel);
		pThis->unk0x60.x -= dir.x;
		pThis->unk0x60.y -= dir.y;
		pThis->unk0x60.z -= dir.z;
		delta.x = pThis->unk0x60.x - here.x;
		delta.y = pThis->unk0x60.y - here.y;
		delta.z = pThis->unk0x60.z - here.z;
		if (FSQRT(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) < 8.0f) {
			FUN_0042a1b0(g_unk0x05d51588);
			FUN_0042a0b0(g_unk0x05d515d0);
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 67, 0.0f);
			pThis->unk0x84 = 5;
			if (pThis->unk0x98 == 0)
				pThis->unk0xe4++;
		}
		if (!(g_unk0x00975e7c & 8)) {
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 131, 0.0f);
			pThis->unk0x84 = 8;
		}
		break;
	case 11:
		pThis->unk0x34 = 4.0f;
		bottom = FUN_00881a12(&pThis->unk0xe8->unk0x00, 10.0f);
		if (bottom != -1e38f || pThis->unk0xe8->unk0x70 < 12.0f) {
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 128, 0.0f);
			pThis->unk0x84 = 12;
			pThis->unk0xe8->unk0xb4 = 0;
			pThis->unk0xe8->unk0x00.y = -2.0f;
			pThis->unk0xe8->unk0x98 = pThis->unk0xe8->unk0x9c;
			FUN_0080c855();
			FUN_0042a0b0(g_unk0x05d515d0);
			FUN_0042a1a0(g_unk0x05d51590);
		}
		if (pThis->unk0x30 < 10.0f || pThis->unk0x30 > 60.0f) {
			pThis->unk0x98 = 2;
			if (pThis->unk0x30 < 10.0f) {
				pThis->unk0xe8->unk0x84 = 0;
				RestoredTalk(g_unk0x05d50fd8, again, 1);
				FUN_0080a3f9("FSH7", 5, 10, 2, 300, 440);
				FUN_0042a0b0(g_unk0x05d515d0);
				FUN_0042a1a0(g_unk0x05d515cc);
			}
			else {
				pThis->unk0xe8->unk0x84 = 0;
				RestoredTalk(g_unk0x05d50fd8, again, 1);
				FUN_0080a3f9("FSH6", 5, 10, 2, 300, 440);
				FUN_0042a0b0(g_unk0x05d515d0);
				FUN_0042a1a0(g_unk0x05d5157c);
			}
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 67, 0.0f);
			pThis->unk0x84 = 5;
			pThis->unk0xe8->unk0x00.y = -2.0f;
			FUN_0080c855();
		}
		else if (g_unk0x00975e7c & 8) {
			rnd = (int) FUN_004209ae(10.0f);
			if (rnd >= 4)
				FUN_0042a1a0(g_unk0x05d515e0);
			else
				FUN_0042a1a0(g_unk0x05d5158c);
			pThis->unk0x30 += PER_FRAME(4.0f);
			rnd = (int) FUN_004209ae(400.0f);
			if (rnd >= 390)
				FUN_0042a1a0(g_unk0x05d515b0);
			else if (rnd >= 380)
				FUN_0042a1a0(g_unk0x05d515b8);
			else if (rnd >= 370)
				FUN_0042a1a0(g_unk0x05d515b4);
			else if (rnd >= 360)
				FUN_0042a1a0(g_unk0x05d515bc);
		}
		drag = 20.0f - pThis->unk0xe8->unk0x98;
		drag *= 0.04f;
		pThis->unk0x30 -= PER_FRAME(drag);
		FUN_00429ff0(g_unk0x05d515d0, &a->unk0x0c.x);
		rnd = (int) FUN_004209ae(100.0f);
		if (rnd >= 99)
			FUN_0042a1a0(g_unk0x05d515a8);
		else if (rnd >= 98)
			FUN_0042a1a0(g_unk0x05d515a4);
		else if (rnd >= 97)
			FUN_0042a1a0(g_unk0x05d515ac);
		break;
	case 12:
		FUN_0042a0b0(g_unk0x05d515d0);
		pThis->unk0xa4++;
		pThis->unk0xa0 += 78.0f * pThis->unk0xe8->unk0x9c;
		sprintf(str, "%2.0flbs = %2.0fpts", pThis->unk0xe8->unk0x9c, pThis->unk0xe8->unk0x9c * 78.0f);
		FUN_0080a3f9(str, 5, 10, 2, 300, 440);
		if (PlatformRestores())
			FUN_0080a3f9("FSH5", 5, 10, 2, 300, 400);
		if (pThis->unk0xe8->unk0xbc) {
			pThis->unk0x84 = 13;
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 127, 0.0f);
			FUN_0042a1a0(g_unk0x05d515a0);
			if (pThis->unk0xa0 > 7000) {
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI01", &soundId);
				FUN_0041dd01(soundId, -1);
			}
			else if (pThis->unk0xa0 > 4000) {
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI02", &soundId);
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI03", &sound);
				FUN_0041dd01(soundId, sound);
			}
			else {
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI04", &soundId);
				FUN_0041dd01(soundId, -1);
			}
		}
		else {
			FUN_0042a1a0(g_unk0x05d515dc);
			pThis->unk0x84 = 6;
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 67, 0.0f);
			voice = (int) FUN_004209ae(FUN_0041df61()) % 7;
			switch (voice) {
			case 0:
				FUN_00421c4d(g_unk0x05d50fd8, "FSHMA", &soundId);
				FUN_0041dd01(soundId, -1);
				break;
			case 1:
				FUN_00421c4d(g_unk0x05d50fd8, "FSHMC", &soundId);
				FUN_0041dd01(soundId, -1);
				break;
			case 2:
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI09", &soundId);
				FUN_0041dd01(soundId, -1);
				break;
			case 3:
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI10", &soundId);
				FUN_0041dd01(soundId, -1);
				break;
			case 4:
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI11", &soundId);
				FUN_0041dd01(soundId, -1);
				break;
			case 5:
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI12", &soundId);
				FUN_0041dd01(soundId, -1);
				break;
			default:
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI13", &soundId);
				FUN_0041dd01(soundId, -1);
				break;
			}
		}
		break;
	case 13:
		FUN_00445342();
		FUN_0080a3c0();
		FUN_0044472d(22, 20, 0);
		sprintf(msg, "%5d", pThis->unk0xa0);
		FUN_00421cc4(0, g_unk0x05d50ef0, msg, 1, 0, 320, 100, 30);
		if (pThis->unk0xa0 > 7000) {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d50ef0, "SGGOLD", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d50fd8, g_unk0x05d50ef0, "ADSGFI01", 1, 0, 320, 200, 30);
		}
		else if (pThis->unk0xa0 > 4000) {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d50ef0, "SGSILVER", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d50fd8, g_unk0x05d50ef0, "ADSGFI02", 1, 0, 320, 200, 30);
			FUN_00421cc4(g_unk0x05d50fd8, g_unk0x05d50ef0, "ADSGFI03", 1, 0, 320, 320, 30);
		}
		else {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d50ef0, "SGBRONZE", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d50fd8, g_unk0x05d50ef0, "ADSGFI04", 1, 0, 320, 200, 30);
		}
		if (g_unk0x00975e80) {
			if ((unsigned int) FUN_00411495(56) < pThis->unk0xa0) {
				FUN_004114b7(56, pThis->unk0xa0);
				if (pThis->unk0xa0 >= 7000)
					FUN_004114b7(136, 3);
				else if (pThis->unk0xa0 >= 4000)
					FUN_004114b7(136, 2);
				else
					FUN_004114b7(136, 1);
			}
			pThis->unk0x84 = 14;
		}
		break;
	case 14:
		pThis->unk0xd8 -= PER_FRAME(1.0f);
		if (pThis->unk0xd8 <= 0) {
			pThis->unk0x84 = 0;
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 58, 0.0f);
			if (g_unk0x009747d8)
				FUN_004410dc(1);
			FUN_004114b7(83, 1);
		}
		break;
	case 0:
		if (!FUN_00441102())
			g_unk0x05d50ee0 = 1;
		break;
	}
	if (pThis->unk0x84 == 11) {
		if (!pThis->unk0xf0) {
			FUN_00429ee0(g_unk0x05d50eec);
			pThis->unk0xf0 = 1;
		}
	}
	else if (pThis->unk0xf0) {
		FUN_00429ee0(g_unk0x05d50ee8);
		pThis->unk0xf0 = 0;
	}
	FUN_0080c8a1(&a->unk0x0c);
	return 1;
}

// FUNCTION: ISLAND2 0x0080e8d3
int FUN_0080e8d3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080e98a* pThis = (struct sUnk0080e98a*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0080e8ed
int FUN_0080e8ed(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0080e98a* pThis = (struct sUnk0080e98a*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved0080e98a[] = {
	FILE_PART(0x18, struct sUnk0080e98a, unk0x18),
	FILE_POINTER(0xbc, struct sUnk0080e98a, unk0xbc),
	FILE_POINTER(0xc4, struct sUnk0080e98a, unk0xc4),
	FILE_POINTER(0xc8, struct sUnk0080e98a, unk0xc8),
	FILE_POINTER(0xcc, struct sUnk0080e98a, unk0xcc),
	FILE_POINTER(0xd0, struct sUnk0080e98a, unk0xd0),
	FILE_POINTER(0xd4, struct sUnk0080e98a, unk0xd4),
	FILE_POINTER(0xe8, struct sUnk0080e98a, unk0xe8)
};

// FUNCTION: ISLAND2 0x0080e929
int FUN_0080e929(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0080e98a* pThis = (struct sUnk0080e98a*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0xf8, saved0080e98a, PART_COUNT(saved0080e98a));
}

// FUNCTION: ISLAND2 0x0080e94e
int FUN_0080e94e(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0080e98a* pThis = (struct sUnk0080e98a*) a;

	LoadLayout(pThis, b, 0xf8, saved0080e98a, PART_COUNT(saved0080e98a));
	return 1;
}

// FUNCTION: ISLAND2 0x0080e98a
struct sUnk0041abfe* FUN_0080e98a(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0080e98aB* pData = (struct sUnk0080e98aB*) b;
	struct sUnk0080e98a* pThis;

	if (!c) {
		pThis = (struct sUnk0080e98a*) FUN_0041c028(sizeof(struct sUnk0080e98a), 1, FILE_NAME, 986);
		pThis->unk0x00.unk0x04 = &g_unk0x00949cc8;
		pThis->unk0xec = FUN_00429900("splash01.par", &g_unk0x00975e44[4].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
	}
	else
		pThis = (struct sUnk0080e98a*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0xa0 = 0;
	pThis->unk0x9c = 0;
	pThis->unk0x8c = 0;
	pThis->unk0xbc = &g_unk0x00975e44[5];
	pThis->unk0xe4 = 20;
	pThis->unk0xc4 = a;
	pThis->unk0x98 = 0;
	pThis->unk0xa4 = 0;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x84 = 1;
	pThis->unk0xcc = FUN_00426120(pData->unk0x00->unk0x04, 0);
	pThis->unk0xc8 = FUN_00426100(pData->unk0x00->unk0x04, 0);
	pData->unk0x00->unk0x60 = 0;
	pThis->unk0xd8 = 90;
	pThis->unk0xf0 = 0;
	pThis->unk0xdc = 0;
	pThis->unk0xf4 = 0;
	pThis->unk0xd0 = FUN_00426100(g_unk0x00975e44[11].unk0x04, 0);
	pThis->unk0xd4 = FUN_00426120(g_unk0x00975e44[11].unk0x04, 0);
	g_unk0x05d51570 = pThis;
	FUN_0080c855();
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0080eb82
int FUN_0080eb82(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080e98a* pThis = (struct sUnk0080e98a*) b;

	FUN_0041c050(b);
	return 1;
}
