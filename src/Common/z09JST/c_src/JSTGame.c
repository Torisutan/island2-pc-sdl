#include <math.h>
#include <stdio.h>
#include <string.h>

#include "Common/z09JST/c_hdrs/Drkk.h"
#include "Common/z09JST/c_hdrs/JSTGame.h"
#include "Common/z09JST/c_hdrs/mfigman.h"
#include "Common/z09JST/c_hdrs/unk005ccae0.h"
#include "Common/z09JST/c_hdrs/unk005d1430.h"
#include "Common/z09JST/c_hdrs/unk005d2eb0.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z09JST\\c_src\\JSTGame.c"

float g_unk0x008dea98 = 0.0075f;
int g_unk0x05d4d634;
int g_unk0x05d4d638;
struct Matrix4 g_unk0x05d4d640;
struct Matrix4 g_unk0x05d4d680;
struct Matrix4 g_unk0x05d4d6c0;
struct Matrix4 g_unk0x05d4d700;
struct Matrix4 g_unk0x05d4d740;
struct Matrix4 g_unk0x05d4d780;
struct Matrix4 g_unk0x05d4d7c0;
struct Matrix4 g_unk0x05d4d800;
struct sUnk005cd486* g_unk0x05d4d840;
struct sUnk00401b8e* g_unk0x05d4d9dc[8];
struct sUnk00401b8e* g_unk0x05d4d9fc[8];
struct sUnk005f2a10* g_unk0x05d4da1c;
struct sUnk005f2a10* g_unk0x05d4da20;
struct sUnk0041af55 g_unk0x008dea80 = {FUN_005cd486, FUN_005d0df5, FUN_005d13be, FUN_005d0e0f, FUN_005d0ea8, FUN_005d0e83};

// FUNCTION: ISLAND2 0x005cd320
void FUN_005cd320(struct sUnk00401b8e* a, struct Vector3 b)
{
	float fAngle;
	struct Vector3 pos;
	struct Vector3 dir;

	COPY_POSITION(pos, a);
	dir.x = pos.x - b.x;
	dir.y = pos.y - b.y;
	dir.z = pos.z - b.z;
	fAngle = (float) atan2(dir.x, dir.z);
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, PI + fAngle, a->unk0x54, pos.x, pos.y, pos.z);
}

// FUNCTION: ISLAND2 0x005cd3d4
void FUN_005cd3d4(struct Vector3 a, struct Vector3 b)
{
	int loop;

	loop = (int) FUN_004209ae(500.0f);
	if (loop > 497)
		FUN_00429ff0(g_unk0x05d4d8c8, &a.x);
	else if (loop < 3)
		FUN_00429ff0(g_unk0x05d4d8d4, &a.x);
	else if (loop > 188 && loop < 191)
		FUN_00429ff0(g_unk0x05d4d914, &b.x);
	else if (loop > 359 && loop < 362)
		FUN_00429ff0(g_unk0x05d4d918, &b.x);
}

// Unused space: 24 bytes, here dir and ahead.
// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x005cd486
int FUN_005cd486(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk005cd486* pThis = (struct sUnk005cd486*) b;
	int n;
	int bEnd;
	struct Vector3 dir;
	float wobble;
	struct Vector3 vPos;
	int rnd;
	float frame;
	int i;
	struct Vector3 ahead;
	int stick;
	int x;
	int moveY;
	struct sUnk008deec0* pPlace;
	float savedRange;
	struct Vector3 diff;
	float time;
	int line;
	int input;
	float scale;
	int result;

	input = g_unk0x00975e7c;
	stick = g_unk0x00975e88.unk0x00;
	x = g_unk0x00975e88.unk0x04;
	moveY = g_unk0x00975e88.unk0x08;
	rnd = (int) FUN_004209ae(200.0f);
	if (rnd >= 199)
		FUN_0042a1a0(g_unk0x05d4d864);
	else if (rnd <= 1)
		FUN_0042a1a0(g_unk0x05d4d868);
	FUN_0042a1a0(g_unk0x05d4d894);
	switch (g_unk0x05d4d840->unk0x4c) {
	case 0:
		g_unk0x05d4d840->unk0x4c = 1;
		break;
	case 1:
		FUN_005cd3d4(pThis->unk0x60, pThis->unk0x78);
		if (g_unk0x00975e7c) {
			pThis->unk0x4c = 2;
			pThis->unk0xc8 = 0.0f;
			pThis->unk0x50 = 0;
			g_unk0x05d4d840->unk0x51 = 1;
		}
		break;
	case 2:
		time = (int) FUN_0042333f(g_unk0x00975e44[23].unk0x08);
		bEnd = FUN_0042336a(g_unk0x00975e44[23].unk0x08, 1.0f);
		bEnd = FUN_0042336a(g_unk0x00975e44[24].unk0x08, 1.0f);
		if (time >= 40.0f && time <= 50.0f)
			FUN_0042a1a0(g_unk0x05d4d84c);
		FUN_005cd3d4(pThis->unk0x60, pThis->unk0x78);
		if (bEnd) {
			pThis->unk0x4c = 3;
			FUN_0042a1b0(g_unk0x05d4d84c);
			FUN_005f2be6(g_unk0x05d4da1c, 6);
			FUN_005f2be6(g_unk0x05d4da20, 2);
			pThis->unk0xd0 = !!(g_unk0x00975e7c & 1);
		}
		break;
	case 3:
		if (g_unk0x05d4d840->unk0xc8 == 0.0f)
			FUN_005cd3d4(pThis->unk0x60, pThis->unk0x78);
		g_unk0x05d4d840->unk0xec = 0.0f;
		g_unk0x05d4d840->unk0xf0 = 0.0f;
		g_unk0x05d4d840->unk0x3c = 0;
		FUN_005d1702(g_unk0x05d4d8b0);
		FUN_0042a1a0(g_unk0x05d4d8b0);
		if (g_unk0x00975e80 & 0x80) {
			FUN_0042a1b0(g_unk0x05d4d8b0);
			if (g_unk0x05d4d840->unk0x50) {
				g_unk0x05d4d840->unk0x4c = 8;
				FUN_005f2be6(g_unk0x05d4da20, 4);
				FUN_005f2be6(g_unk0x05d4da1c, 8);
			}
			else
				{
				g_unk0x05d4d840->unk0x4c = 4;
				g_unk0x05d4d840->unk0x118 = g_unk0x05d4d840->unk0x4c;
			}
		}
		else {
			if (g_unk0x05d4d840->unk0xd0) {
				if (g_unk0x00975e80 & 1) {
					g_unk0x05d4d840->unk0xd0 = 0;
					g_unk0x05d4d840->unk0xc8 += g_unk0x05d4d840->unk0xd4;
				}
			}
			else if (g_unk0x00975e80 & 2) {
				g_unk0x05d4d840->unk0xd0 = 1;
				g_unk0x05d4d840->unk0xc8 += g_unk0x05d4d840->unk0xd4;
			}
			g_unk0x05d4d840->unk0xd8 = SCALED(g_unk0x05d4d840->unk0xc8, g_unk0x008dea98);
			g_unk0x05d4d840->unk0xc8 -= PER_FRAME(g_unk0x05d4d840->unk0xd8);
			if (g_unk0x05d4d840->unk0xc8 < 0.0f)
				g_unk0x05d4d840->unk0xc8 = 0.0f;
			if (g_unk0x05d4d840->unk0xc8 > 60.0f)
				g_unk0x05d4d840->unk0xc8 = 60.0f;
			g_unk0x05d3fde0.unk0x3a8.unk0x80 = g_unk0x05d4d840->unk0xc8;
			FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc4, 0);
			g_unk0x05d4d840->unk0xc4 = g_unk0x05d4d840->unk0xc8 * 0.03125f;
			FUN_005d0c9c(g_unk0x05d4d840);
		}
		break;
	case 4:
		g_unk0x05d4d840->unk0x51 = 0;
		FUN_005f2cf8(&frame, g_unk0x05d4da1c, -g_unk0x05d4d840->unk0xc4, 0);
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = frame;
		if (frame <= 0.0f) {
			FUN_005f2e9b(&frame, g_unk0x05d4da1c, 0.0f);
			FUN_004232a3(g_unk0x00975e44[11].unk0x08, 94, 0.0f);
			FUN_00425910(g_unk0x00975e44[11].unk0x04, 7);
			FUN_00425910(g_unk0x00975e44[11].unk0x04, 9);
			g_unk0x05d3fde0.unk0x3a8.unk0x80 = 0.0f;
			g_unk0x05d4d840->unk0x4c = 5;
		}
		break;
	case 5:
		COPY_VECTOR(vPos, g_unk0x00975e44[11].unk0x0c);
		COPY_VECTOR(diff, g_unk0x00975e44[12].unk0x0c);
		vPos.x -= PER_FRAME(1.0f);
		COPY_VECTOR(g_unk0x00975e44[11].unk0x0c, vPos);
		FUN_005d0a36(&g_unk0x00975e44[11]);
		if (diff.x + 3.7f < vPos.x)
			bEnd = FUN_0042336a(g_unk0x00975e44[11].unk0x08, 1.0f);
		else {
			vPos.x = diff.x + 3.7f;
			vPos.z = diff.z + 3.75f;
			FUN_004232a3(g_unk0x00975e44[11].unk0x08, 190, 0.0f);
			FUN_005f2be6(g_unk0x05d4da1c, 10);
			g_unk0x05d4d840->unk0x4c = 6;
		}
		break;
	case 6:
		COPY_VECTOR(vPos, g_unk0x00975e44[11].unk0x0c);
		COPY_VECTOR(diff, g_unk0x00975e44[12].unk0x0c);
		bEnd = FUN_0042336a(g_unk0x00975e44[11].unk0x08, 1.0f);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da1c, 1.0f, 0) == 2) {
			FUN_0042324d(g_unk0x05d4da1c->unk0x50[3]->unk0x08, FUN_00423353(g_unk0x05d4da1c->unk0x50[3]->unk0x08) - 1.0f);
			FUN_00433730(pThis->unk0x18, 1, 1, 1);
			g_unk0x05d4d840->unk0x4c = 7;
			FUN_0042a1a0(g_unk0x05d4d880);
		}
		if (frame > 5.0f && frame < 20.0f) {
			diff.z += 3.75f;
			if (vPos.z > diff.z)
				vPos.z -= PER_FRAME(0.12f);
			else
				vPos.z = diff.z;
			COPY_VECTOR(g_unk0x00975e44[11].unk0x0c, vPos);
		}
		if ((int) frame == 27)
			FUN_0042a1a0(g_unk0x05d4d8a4);
		if ((int) frame == 70)
			FUN_0042a1a0(g_unk0x05d4d874);
		if (frame > 70.0f) {
			COPY_VECTOR(g_unk0x05d4d840->unk0xb4, g_unk0x00975e44[11].unk0x0c);
			g_unk0x05d4d840->unk0xb4.x += (frame - 70.0f) * 1.0f;
			g_unk0x05d4d840->unk0xb4.z += -(frame - 70.0f) * 3.0f;
		}
		break;
	case 7:
		frame = 109.0f;
		COPY_VECTOR(g_unk0x05d4d840->unk0xb4, g_unk0x00975e44[11].unk0x0c);
		g_unk0x05d4d840->unk0xb4.x += (frame - 70.0f) * 1.0f;
		g_unk0x05d4d840->unk0xb4.z += -(frame - 70.0f) * 3.0f;
		g_unk0x05d4d840->unk0x4c = 31;
		break;
	case 8:
		FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc0, 0);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 0) == 2) {
			FUN_005f2be6(g_unk0x05d4da1c, 4);
			FUN_005f2be6(g_unk0x05d4da20, 4);
			g_unk0x05d4d840->unk0x4c = 9;
			FUN_00429ff0(g_unk0x05d4d884, &pThis->unk0x60.x);
			FUN_00429ff0(g_unk0x05d4d8a8, &pThis->unk0x78.x);
			FUN_00433730(pThis->unk0x1c, 2, 1, 1);
			FUN_00433730(pThis->unk0x20, 2, 1, 1);
			FUN_00433730(pThis->unk0x24, 2, 1, 1);
			FUN_00433730(pThis->unk0x28, 2, 1, 1);
			FUN_00433730(pThis->unk0x2c, 2, 1, 1);
			FUN_00433730(pThis->unk0x30, 2, 1, 1);
			FUN_00433730(pThis->unk0x34, 2, 1, 1);
			FUN_00433730(pThis->unk0x38, 2, 1, 1);
			g_unk0x05d4d840->unk0xcc = g_unk0x05d4d840->unk0xc8 * 0.02f;
		}
		break;
	case 9: {
		float random;

		FUN_0042a1a0(g_unk0x05d4d88c);
		pThis->unk0x100 = 1;
		wobble = PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.0625f) + 1.0f;
		savedRange = wobble;
		wobble /= 1.4;
		random = wobble - FUN_004209ae(wobble * 2.0f);
		if (random > 0.0f && g_unk0x05d4d840->unk0xec > 20.0f)
			random -= (float) (g_unk0x05d4d840->unk0xec / 10.0);
		if (random < 0.0f && g_unk0x05d4d840->unk0xec < 20.0f)
			random -= (float) (g_unk0x05d4d840->unk0xec / 10.0);
		g_unk0x05d4d840->unk0xec += random;
		random = wobble - FUN_004209ae(wobble * 2.0f);
		if (random > 0.0f && g_unk0x05d4d840->unk0xf0 > 20.0f)
			random -= (float) (g_unk0x05d4d840->unk0xf0 / 10.0);
		if (random < 0.0f && g_unk0x05d4d840->unk0xf0 < 20.0f)
			random -= (float) (g_unk0x05d4d840->unk0xf0 / 10.0);
		g_unk0x05d4d840->unk0xf0 += random;
		wobble = savedRange;
		if (input) {
			if (input & 4) {
				g_unk0x05d4d840->unk0x3c = 1;
				g_unk0x05d4d840->unk0xf0 -= PER_FRAME(g_unk0x05d4d840->unk0x114);
			}
			if (input & 8) {
				g_unk0x05d4d840->unk0x3c = 1;
				g_unk0x05d4d840->unk0xf0 += PER_FRAME(g_unk0x05d4d840->unk0x114);
			}
			if (input & 1) {
				g_unk0x05d4d840->unk0x3c = 1;
				g_unk0x05d4d840->unk0xec -= PER_FRAME(g_unk0x05d4d840->unk0x114);
			}
			if (input & 2) {
				g_unk0x05d4d840->unk0x3c = 1;
				g_unk0x05d4d840->unk0xec += PER_FRAME(g_unk0x05d4d840->unk0x114);
			}
		}
		else {
			if (x < -20)
				g_unk0x05d4d840->unk0xec += x / 128.0f * pThis->unk0x114;
			else if (x > 20)
				g_unk0x05d4d840->unk0xec += x / 128.0f * pThis->unk0x114;
			if (moveY < -20)
				g_unk0x05d4d840->unk0xf0 += moveY / 128.0f * pThis->unk0x114;
			else if (moveY > 20)
				g_unk0x05d4d840->unk0xf0 += moveY / 128.0f * pThis->unk0x114;
		}
		if (!g_unk0x05d4d840->unk0x3c) {
			g_unk0x05d4d840->unk0xec += PER_FRAME(g_unk0x05d4d840->unk0x114);
			g_unk0x05d4d840->unk0xf0 -= PER_FRAME(g_unk0x05d4d840->unk0x114);
		}
		result = FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc0, 0);
		FUN_005d0ac1(pThis, (int) frame);
		i = FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc4, 0);
		g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xcc);
		g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xcc);
		if (g_unk0x05d4d840->unk0x60.x - g_unk0x05d4d840->unk0x78.x > -8.0f) {
			float angle;

			FUN_0042a1b0(g_unk0x05d4d88c);
			g_unk0x05d4d840->unk0x51 = 0;
			angle = SQUARE(g_unk0x05d4d840->unk0xec);
			g_unk0x05d4d840->unk0xf4 = angle;
			angle = SQUARE(g_unk0x05d4d840->unk0xf0);
			g_unk0x05d4d840->unk0xf4 += angle;
			if (g_unk0x05d4d840->unk0xf4 < 40.0f)
				g_unk0x05d4d840->unk0x4c = 11;
			else if (g_unk0x05d4d840->unk0xf4 > 60.0f)
				g_unk0x05d4d840->unk0x4c = 12;
			else
				g_unk0x05d4d840->unk0x4c = 14;
			g_unk0x05d4d840->unk0x48 = (int) FUN_004209ae(FUN_0041df61()) & 3;
			g_unk0x05d4d840->unk0x118 = g_unk0x05d4d840->unk0x4c;
		}
		break;
	}
	case 11:
		g_unk0x05d4d840->unk0x44 = 1;
		FUN_0042a1a0(g_unk0x05d4d870);
		FUN_00429ff0(g_unk0x05d4d888, &pThis->unk0x78.x);
		FUN_00429ff0(g_unk0x05d4d8a8, &pThis->unk0x78.x);
		FUN_004232a3(g_unk0x00975e44[25].unk0x08, 159, 2.0f);
		FUN_004232a3(g_unk0x00975e44[28].unk0x08, 159, 7.0f);
		FUN_004232a3(g_unk0x00975e44[19].unk0x08, 159, 6.0f);
		FUN_004232a3(g_unk0x00975e44[20].unk0x08, 159, 3.0f);
		FUN_004232a3(g_unk0x00975e44[21].unk0x08, 217, 11.0f);
		FUN_004232a3(g_unk0x00975e44[22].unk0x08, 217, 1.0f);
		FUN_004232a3(g_unk0x00975e44[26].unk0x08, 217, 7.0f);
		FUN_004232a3(g_unk0x00975e44[27].unk0x08, 217, 14.0f);
		g_unk0x05d4d840->unk0x58++;
		g_unk0x05d4d840->unk0xc4 = 1.0f;
		FUN_005f2cea(g_unk0x05d4da20, 0);
		pThis->unk0xf8 = (int) (g_unk0x05d4d840->unk0xc8 * 2.0f);
		pThis->unk0xfc = (int) (40.0f - g_unk0x05d4d840->unk0xf4);
		if (pThis->unk0xfc < 0)
			pThis->unk0xfc = 0;
		if (!pThis->unk0xfc)
			pThis->unk0xfc = 1;
		pThis->unk0x10c = pThis->unk0xf8 * pThis->unk0xfc;
		pThis->unk0x108 += pThis->unk0x10c;
		switch (g_unk0x05d4d840->unk0x48) {
		case 0:
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO11", &line);
			FUN_0041dd01(line, -1);
			pThis->unk0x100 = 9;
			g_unk0x00975e44[11].unk0x0c.x -= 4.3f;
			g_unk0x00975e44[11].unk0x0c.y += 0.3f;
			g_unk0x00975e44[11].unk0x0c.z -= 2.5f;
			FUN_005f2be6(g_unk0x05d4da1c, 4);
			FUN_005f2be6(g_unk0x05d4da20, 15);
			g_unk0x05d4d840->unk0x4c = 15;
			break;
		case 1:
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO11", &line);
			FUN_0041dd01(line, -1);
			pThis->unk0x100 = 10;
			FUN_005f2be6(g_unk0x05d4da20, 12);
			FUN_005f2be6(g_unk0x05d4da1c, 4);
			g_unk0x05d4d840->unk0x4c = 17;
			break;
		case 2:
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO10", &line);
			FUN_0041dd01(line, -1);
			pThis->unk0x100 = 11;
			FUN_005f2be6(g_unk0x05d4da20, 13);
			FUN_005f2be6(g_unk0x05d4da1c, 4);
			g_unk0x05d4d840->unk0x4c = 18;
			break;
		case 3:
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO12", &line);
			FUN_0041dd01(line, -1);
			pThis->unk0x100 = 12;
			FUN_005f2be6(g_unk0x05d4da20, 5);
			FUN_005f2be6(g_unk0x05d4da1c, 4);
			g_unk0x05d4d840->unk0x4c = 19;
			break;
		}
		FUN_00429ff0(g_unk0x05d4d890, &g_unk0x00975e44[11].unk0x0c.x);
		break;
	case 12:
		g_unk0x05d4d840->unk0x44 = 2;
		FUN_004232a3(g_unk0x00975e44[25].unk0x08, 217, 9.0f);
		FUN_004232a3(g_unk0x00975e44[28].unk0x08, 217, 3.0f);
		FUN_004232a3(g_unk0x00975e44[19].unk0x08, 217, 16.0f);
		FUN_004232a3(g_unk0x00975e44[20].unk0x08, 217, 5.0f);
		FUN_004232a3(g_unk0x00975e44[21].unk0x08, 159, 6.0f);
		FUN_004232a3(g_unk0x00975e44[22].unk0x08, 159, 1.0f);
		FUN_004232a3(g_unk0x00975e44[26].unk0x08, 159, 3.0f);
		FUN_004232a3(g_unk0x00975e44[27].unk0x08, 159, 0.0f);
		g_unk0x05d4d840->unk0x5c++;
		FUN_005f2cea(g_unk0x05d4da1c, 0);
		FUN_0042a1a0(g_unk0x05d4d878);
		FUN_00429ff0(g_unk0x05d4d898, &pThis->unk0x60.x);
		FUN_00429ff0(g_unk0x05d4d884, &pThis->unk0x60.x);
		pThis->unk0xf8 = 0;
		pThis->unk0xfc = 0;
		pThis->unk0x10c = 0;
		switch (g_unk0x05d4d840->unk0x48) {
		case 0:
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO07", &line);
			FUN_0041dd01(line, -1);
			g_unk0x05d4d840->unk0xc0 = 1.0f;
			pThis->unk0x100 = 3;
			g_unk0x00975e44[15].unk0x0c.x += 3.8f;
			g_unk0x00975e44[15].unk0x0c.y -= 1.3f;
			g_unk0x00975e44[15].unk0x0c.z += 3.0f;
			FUN_005f2be6(g_unk0x05d4da1c, 11);
			FUN_005f2be6(g_unk0x05d4da20, 4);
			g_unk0x05d4d840->unk0x4c = 22;
			break;
		case 1:
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO07", &line);
			FUN_0041dd01(line, -1);
			pThis->unk0x100 = 5;
			FUN_005f2be6(g_unk0x05d4da1c, 12);
			FUN_005f2be6(g_unk0x05d4da20, 4);
			g_unk0x05d4d840->unk0x4c = 24;
			break;
		case 2:
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO08", &line);
			FUN_0041dd01(line, -1);
			pThis->unk0x100 = 6;
			FUN_005f2be6(g_unk0x05d4da1c, 13);
			FUN_005f2be6(g_unk0x05d4da20, 4);
			g_unk0x05d4d840->unk0x4c = 25;
			break;
		case 3:
			FUN_00421c4d(g_unk0x05d4d62c, "CASGJO07", &line);
			FUN_0041dd01(line, -1);
			pThis->unk0x100 = 7;
			FUN_005f2be6(g_unk0x05d4da1c, 5);
			FUN_005f2be6(g_unk0x05d4da20, 4);
			g_unk0x05d4d840->unk0x4c = 26;
			break;
		}
		FUN_00429ff0(g_unk0x05d4d898, &g_unk0x00975e44[15].unk0x0c.x);
		break;
	case 13:
		FUN_00421c4d(g_unk0x05d4d62c, "CASGJO09", &line);
		FUN_0041dd01(line, -1);
		FUN_005f2be6(g_unk0x05d4da1c, 4);
		FUN_005f2be6(g_unk0x05d4da20, 4);
		g_unk0x05d4d840->unk0xc0 = 1.0f;
		FUN_005f2cea(g_unk0x05d4da1c, 1);
		g_unk0x05d4d840->unk0xc4 = 1.0f;
		FUN_005f2cea(g_unk0x05d4da20, 1);
		g_unk0x05d4d840->unk0x4c = 32;
		pThis->unk0x100 = 15;
		break;
	case 14:
		FUN_00421c4d(g_unk0x05d4d62c, "CASGJO09", &line);
		FUN_0041dd01(line, -1);
		FUN_00429ff0(g_unk0x05d4d898, &pThis->unk0x60.x);
		FUN_00429ff0(g_unk0x05d4d888, &pThis->unk0x78.x);
		FUN_00429ff0(g_unk0x05d4d884, &pThis->unk0x60.x);
		FUN_00429ff0(g_unk0x05d4d8a8, &pThis->unk0x78.x);
		FUN_0042a1a0(g_unk0x05d4d878);
		g_unk0x05d4d840->unk0x44 = 3;
		FUN_004232a3(g_unk0x00975e44[19].unk0x08, 72, 4.0f);
		FUN_004232a3(g_unk0x00975e44[20].unk0x08, 72, 5.0f);
		FUN_004232a3(g_unk0x00975e44[21].unk0x08, 72, 1.0f);
		FUN_004232a3(g_unk0x00975e44[22].unk0x08, 72, 6.0f);
		FUN_004232a3(g_unk0x00975e44[26].unk0x08, 72, 8.0f);
		FUN_004232a3(g_unk0x00975e44[27].unk0x08, 72, 3.0f);
		FUN_004232a3(g_unk0x00975e44[25].unk0x08, 72, 0.0f);
		FUN_004232a3(g_unk0x00975e44[28].unk0x08, 72, 6.0f);
		FUN_005f2be6(g_unk0x05d4da1c, 5);
		FUN_005f2be6(g_unk0x05d4da20, 5);
		g_unk0x05d4d840->unk0xc0 = 1.0f;
		g_unk0x05d4d840->unk0xc4 = 1.0f;
		FUN_005f2cea(g_unk0x05d4da1c, 0);
		FUN_005f2cea(g_unk0x05d4da20, 0);
		g_unk0x05d4d840->unk0x4c = 32;
		pThis->unk0x100 = 15;
		break;
	case 15:
		FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 0);
		if ((int) frame == 10)
			FUN_0042a1a0(g_unk0x05d4d8f0);
		scale = frame + 8.0f;
		if (scale >= 12.0f)
			scale -= 12.0f;
		FUN_005f2e9b(&frame, g_unk0x05d4da20, scale);
		if (g_unk0x05d4d840->unk0x60.x > 224.0f) {
			FUN_00429ff0(g_unk0x05d4d884, &pThis->unk0x60.x);
			FUN_005f2be6(g_unk0x05d4da1c, 2);
			FUN_005f2be6(g_unk0x05d4da20, 16);
			g_unk0x05d4d840->unk0x4c = 16;
		}
		g_unk0x00975e44[11].unk0x0c.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		break;
	case 16: {
		int loop;

		if (FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc0, 1) == 2)
			FUN_0042324d(g_unk0x05d4da20->unk0x50[2]->unk0x08, FUN_00423353(g_unk0x05d4da20->unk0x50[2]->unk0x08) - 1.0f);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 1) == 2)
			g_unk0x05d4d840->unk0x4c = 31;
		loop = (int) FUN_0042333f(g_unk0x00975e44[11].unk0x08);
		if (loop == 10)
			FUN_0042a1a0(g_unk0x05d4d86c);
		break;
	}
	case 17:
		FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 0);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc4, 1) == 2) {
			FUN_0042324d(g_unk0x05d4da20->unk0x50[2]->unk0x08, FUN_00423353(g_unk0x05d4da20->unk0x50[2]->unk0x08) - 1.0f);
			g_unk0x05d4d840->unk0x4c = 31;
		}
		n = (int) FUN_0042333f(g_unk0x00975e44[11].unk0x08);
		if (n == 64)
			FUN_00429ff0(g_unk0x05d4d8bc, &g_unk0x05d4d840->unk0x78.x);
		if (g_unk0x05d4d840->unk0x60.x < 224.0f) {
			g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
			g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		}
		break;
	case 18:
		FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 0);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc4, 1) == 2)
			FUN_0042324d(g_unk0x05d4da20->unk0x50[2]->unk0x08, FUN_00423353(g_unk0x05d4da20->unk0x50[2]->unk0x08) - 1.0f);
		if (g_unk0x05d4d840->unk0x60.x > 224.0f)
			g_unk0x05d4d840->unk0x4c = 31;
		g_unk0x00975e44[11].unk0x0c.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		break;
	case 19:
		FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 0);
		n = (int) FUN_0042333f(g_unk0x00975e44[11].unk0x08);
		if (n == 20)
			FUN_00429ff0(g_unk0x05d4d8bc, &g_unk0x05d4d840->unk0x78.x);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc4, 1) == 2) {
			FUN_0042324d(g_unk0x05d4da20->unk0x50[2]->unk0x08, FUN_00423353(g_unk0x05d4da20->unk0x50[2]->unk0x08) - 1.0f);
			g_unk0x00975e44[11].unk0x0c.x += 30.0f;
			FUN_005f2be6(g_unk0x05d4da20, 14);
			pThis->unk0x100 = 13;
			g_unk0x05d4d840->unk0x4c = 20;
		}
		if (g_unk0x05d4d840->unk0x60.x < 224.0f) {
			g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
			g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		}
		break;
	case 20:
		FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc0 + 1.0f, 1);
		if (g_unk0x00975e44[11].unk0x0c.x > 70.0f)
			g_unk0x00975e44[11].unk0x0c.x -= PER_FRAME(0.5f);
		else
			g_unk0x05d4d840->unk0x4c = 31;
		break;
	case 21:
		if (FUN_0042336a(g_unk0x00975e44[11].unk0x08, 1.0f))
			g_unk0x05d4d840->unk0x4c = 31;
		break;
	case 22:
		FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc4, 0);
		if ((int) frame == 10)
			FUN_0042a1a0(g_unk0x05d4d8f0);
		scale = frame + 8.0f;
		if (scale >= 12.0f)
			scale -= 12.0f;
		FUN_005f2e9b(&frame, g_unk0x05d4da1c, scale);
		if (g_unk0x05d4d840->unk0x60.x > 224.0f) {
			FUN_005f2be6(g_unk0x05d4da1c, 16);
			FUN_005f2be6(g_unk0x05d4da20, 2);
			FUN_00429ff0(g_unk0x05d4d8a8, &pThis->unk0x78.x);
			g_unk0x05d4d840->unk0x4c = 23;
		}
		g_unk0x00975e44[15].unk0x0c.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		break;
	case 23: {
		int j;

		if (FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc0, 1) == 2)
			FUN_0042324d(g_unk0x05d4da1c->unk0x50[3]->unk0x08, FUN_00423353(g_unk0x05d4da1c->unk0x50[3]->unk0x08) - 1.0f);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc0, 1) == 2)
			g_unk0x05d4d840->unk0x4c = 31;
		j = (int) FUN_0042333f(g_unk0x00975e44[15].unk0x08);
		if (j == 10)
			FUN_0042a1a0(g_unk0x05d4d86c);
		break;
	}
	case 24:
		FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc4, 0);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 1) == 2) {
			FUN_0042324d(g_unk0x05d4da1c->unk0x50[3]->unk0x08, FUN_00423353(g_unk0x05d4da1c->unk0x50[3]->unk0x08) - 1.0f);
			g_unk0x05d4d840->unk0x4c = 31;
		}
		n = (int) FUN_0042333f(g_unk0x00975e44[15].unk0x08);
		if (n == 64)
			FUN_00429ff0(g_unk0x05d4d8a0, &g_unk0x05d4d840->unk0x60.x);
		if (g_unk0x05d4d840->unk0x60.x < 224.0f) {
			g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
			g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		}
		break;
	case 25:
		FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc4, 0);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 1) == 2)
			FUN_0042324d(g_unk0x05d4da1c->unk0x50[3]->unk0x08, FUN_00423353(g_unk0x05d4da1c->unk0x50[3]->unk0x08) - 1.0f);
		if (g_unk0x05d4d840->unk0x60.x > 224.0f)
			g_unk0x05d4d840->unk0x4c = 31;
		g_unk0x00975e44[15].unk0x0c.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		break;
	case 26:
		FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc4, 0);
		n = (int) FUN_0042333f(g_unk0x00975e44[15].unk0x08);
		if (n == 20)
			FUN_00429ff0(g_unk0x05d4d8a0, &g_unk0x05d4d840->unk0x60.x);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 1) == 2) {
			FUN_0042324d(g_unk0x05d4da1c->unk0x50[3]->unk0x08, FUN_00423353(g_unk0x05d4da1c->unk0x50[3]->unk0x08) - 1.0f);
			g_unk0x00975e44[15].unk0x0c.x -= 30.0f;
			FUN_005f2be6(g_unk0x05d4da1c, 14);
			pThis->unk0x100 = 8;
			g_unk0x05d4d840->unk0x4c = 27;
		}
		if (g_unk0x05d4d840->unk0x60.x < 224.0f) {
			g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
			g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		}
		break;
	case 27:
		FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc0 + 1.0f, 1);
		if (g_unk0x00975e44[15].unk0x0c.x < 180.0f)
			g_unk0x00975e44[15].unk0x0c.x += PER_FRAME(0.5f);
		else
			g_unk0x05d4d840->unk0x4c = 31;
		break;
	case 28:
		if (FUN_0042336a(g_unk0x00975e44[15].unk0x08, 1.0f))
			g_unk0x05d4d840->unk0x4c = 31;
		break;
	case 29:
		g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc0, 0);
		n = (int) FUN_0042333f(g_unk0x00975e44[15].unk0x08);
		if (n == 20)
			FUN_00429ff0(g_unk0x05d4d8bc, &g_unk0x05d4d840->unk0x78.x);
		if (FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc0, 0) == 2)
			g_unk0x05d4d840->unk0x4c = 32;
		break;
	case 32:
		g_unk0x05d4d840->unk0x60.x += PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		g_unk0x05d4d840->unk0x78.x -= PER_FRAME(g_unk0x05d4d840->unk0xc8 * 0.03125f);
		FUN_005f2cf8(&frame, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc0, 0);
		FUN_005f2cf8(&frame, g_unk0x05d4da20, g_unk0x05d4d840->unk0xc0, 0);
		if (g_unk0x05d4d840->unk0x60.x > 190.0f)
			g_unk0x05d4d840->unk0x4c = 31;
		break;
	case 31:
		FUN_00433730(pThis->unk0x1c, 1, 1, 1);
		FUN_00433730(pThis->unk0x20, 1, 1, 1);
		FUN_00433730(pThis->unk0x24, 1, 1, 1);
		FUN_00433730(pThis->unk0x28, 1, 1, 1);
		FUN_00433730(pThis->unk0x2c, 1, 1, 1);
		FUN_00433730(pThis->unk0x30, 1, 1, 1);
		FUN_00433730(pThis->unk0x34, 1, 1, 1);
		FUN_00433730(pThis->unk0x38, 1, 1, 1);
		FUN_005d0d9b(pThis);
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = 0.0f;
		g_unk0x05d4d840->unk0x4c = 33;
		break;
	case 33:
		FUN_005d2ff0();
		if (g_unk0x00975e80)
			g_unk0x05d4d840->unk0x4c = 34;
		break;
	case 34:
		if (pThis->unk0x58 > 2) {
			g_unk0x05d4d634 = 1;
			FUN_005d3618();
			g_unk0x05d4d840->unk0x40 = DEGREES(90);
			g_unk0x05d4d840->unk0x4c = 35;
			FUN_0042a1a0(g_unk0x05d4d87c);
			FUN_0042a1a0(g_unk0x05d4d924);
			FUN_005f2cea(g_unk0x05d4da1c, 0);
			FUN_005f2cea(g_unk0x05d4da20, 0);
			FUN_005f2be6(g_unk0x05d4da1c, 17);
			FUN_005f2be6(g_unk0x05d4da20, 18);
			pThis->unk0x100 = 14;
			pPlace = &g_unk0x05d4d928[3];
			g_unk0x05d4d840->unk0x78 = pPlace->unk0x00;
			g_unk0x05d4d840->unk0x84.x = 0.0f;
			g_unk0x05d4d840->unk0x84.y = pPlace->unk0x0c;
			g_unk0x05d4d840->unk0x84.z = 0.0f;
			pPlace = &g_unk0x05d4d928[2];
			FUN_004221e4(&g_unk0x00975e44[11].unk0x0c, 0.0f, pPlace->unk0x0c, 0.0f, pPlace->unk0x00.x, pPlace->unk0x00.y, pPlace->unk0x00.z);
			pPlace = &g_unk0x05d4d928[1];
			g_unk0x05d4d840->unk0x60 = pPlace->unk0x00;
			g_unk0x05d4d840->unk0x6c.x = 0.0f;
			g_unk0x05d4d840->unk0x6c.y = pPlace->unk0x0c;
			g_unk0x05d4d840->unk0x6c.z = 0.0f;
			pPlace = g_unk0x05d4d928;
			FUN_004221e4(&g_unk0x00975e44[15].unk0x0c, 0.0f, pPlace->unk0x0c, 0.0f, pPlace->unk0x00.x, pPlace->unk0x00.y, pPlace->unk0x00.z);
			FUN_00425910(g_unk0x00975e44[11].unk0x04, 7);
			FUN_00425910(g_unk0x00975e44[11].unk0x04, 9);
		}
		else if (pThis->unk0x5c > 2) {
			g_unk0x05d4d634 = 2;
			FUN_005d3618();
			g_unk0x05d4d840->unk0x40 = 5.7f;
			g_unk0x05d4d840->unk0x4c = 35;
			FUN_0042a1a0(g_unk0x05d4d850);
			pThis->unk0x100 = 14;
			FUN_005f2cea(g_unk0x05d4da1c, 0);
			FUN_005f2cea(g_unk0x05d4da20, 0);
			FUN_005f2be6(g_unk0x05d4da1c, 18);
			FUN_005f2be6(g_unk0x05d4da20, 17);
			pPlace = &g_unk0x05d4d928[7];
			g_unk0x05d4d840->unk0x78 = pPlace->unk0x00;
			g_unk0x05d4d840->unk0x84.x = 0.0f;
			g_unk0x05d4d840->unk0x84.y = pPlace->unk0x0c;
			g_unk0x05d4d840->unk0x84.z = 0.0f;
			pPlace = &g_unk0x05d4d928[6];
			FUN_004221e4(&g_unk0x00975e44[11].unk0x0c, 0.0f, pPlace->unk0x0c, 0.0f, pPlace->unk0x00.x, pPlace->unk0x00.y, pPlace->unk0x00.z);
			pPlace = &g_unk0x05d4d928[5];
			g_unk0x05d4d840->unk0x60 = pPlace->unk0x00;
			g_unk0x05d4d840->unk0x6c.x = 0.0f;
			g_unk0x05d4d840->unk0x6c.y = pPlace->unk0x0c;
			g_unk0x05d4d840->unk0x6c.z = 0.0f;
			pPlace = &g_unk0x05d4d928[4];
			FUN_004221e4(&g_unk0x00975e44[15].unk0x0c, 0.0f, pPlace->unk0x0c, 0.0f, pPlace->unk0x00.x, pPlace->unk0x00.y, pPlace->unk0x00.z);
			FUN_00425910(g_unk0x00975e44[15].unk0x04, 7);
			FUN_00425910(g_unk0x00975e44[15].unk0x04, 9);
		}
		else {
			FUN_005f2cea(g_unk0x05d4da20, 1);
			FUN_005f2cea(g_unk0x05d4da1c, 1);
			FUN_005f2be6(g_unk0x05d4da1c, 0);
			FUN_005f2be6(g_unk0x05d4da20, 0);
			g_unk0x05d4d840->unk0x44 = 0;
			FUN_004232a3(g_unk0x00975e44[23].unk0x08, 134, 0.0f);
			FUN_004232a3(g_unk0x00975e44[24].unk0x08, 134, 0.0f);
			FUN_004232a3(g_unk0x00975e44[19].unk0x08, 67, 0.0f);
			FUN_004232a3(g_unk0x00975e44[20].unk0x08, 67, 0.0f);
			FUN_004232a3(g_unk0x00975e44[21].unk0x08, 58, 0.0f);
			FUN_004232a3(g_unk0x00975e44[22].unk0x08, 58, 0.0f);
			FUN_004232a3(g_unk0x00975e44[26].unk0x08, 58, 0.0f);
			FUN_004232a3(g_unk0x00975e44[27].unk0x08, 58, 0.0f);
			FUN_004232a3(g_unk0x00975e44[25].unk0x08, 58, 0.0f);
			FUN_004232a3(g_unk0x00975e44[28].unk0x08, 58, 0.0f);
			FUN_005d37e0();
		}
		break;
	case 35:
		FUN_005d33e7();
		g_unk0x05d4d638 = 1;
		g_unk0x05d4d840->unk0x40 += PER_FRAME(0.009f);
		FUN_005f2cf8(&frame, g_unk0x05d4da1c, 1.0f, 1);
		FUN_005f2cf8(&frame, g_unk0x05d4da20, 1.0f, 1);
		break;
	}
	COPY_VECTOR(diff, g_unk0x00975e44[15].unk0x0c);
	FUN_005cd320(&g_unk0x00975e44[19], diff);
	FUN_005cd320(&g_unk0x00975e44[20], diff);
	FUN_005cd320(&g_unk0x00975e44[25], diff);
	FUN_005cd320(&g_unk0x00975e44[28], diff);
	COPY_VECTOR(diff, g_unk0x00975e44[11].unk0x0c);
	FUN_005cd320(&g_unk0x00975e44[21], diff);
	FUN_005cd320(&g_unk0x00975e44[22], diff);
	FUN_005cd320(&g_unk0x00975e44[26], diff);
	FUN_005cd320(&g_unk0x00975e44[27], diff);
	FUN_004225e5(&g_unk0x05d4d640, &g_unk0x00975e44[12].unk0x0c, FUN_00423858(g_unk0x00975e44[12].unk0x08, 23));
	FUN_004299a0(pThis->unk0x1c, &g_unk0x05d4d640);
	FUN_004225e5(&g_unk0x05d4d680, &g_unk0x00975e44[12].unk0x0c, FUN_00423858(g_unk0x00975e44[12].unk0x08, 27));
	FUN_004299a0(pThis->unk0x20, &g_unk0x05d4d680);
	FUN_004225e5(&g_unk0x05d4d6c0, &g_unk0x00975e44[12].unk0x0c, FUN_00423858(g_unk0x00975e44[12].unk0x08, 11));
	FUN_004299a0(pThis->unk0x24, &g_unk0x05d4d6c0);
	FUN_004225e5(&g_unk0x05d4d700, &g_unk0x00975e44[12].unk0x0c, FUN_00423858(g_unk0x00975e44[12].unk0x08, 14));
	FUN_004299a0(pThis->unk0x28, &g_unk0x05d4d700);
	FUN_004225e5(&g_unk0x05d4d740, &g_unk0x00975e44[29].unk0x0c, FUN_00423858(g_unk0x00975e44[29].unk0x08, 23));
	FUN_004299a0(pThis->unk0x2c, &g_unk0x05d4d740);
	FUN_004225e5(&g_unk0x05d4d780, &g_unk0x00975e44[29].unk0x0c, FUN_00423858(g_unk0x00975e44[29].unk0x08, 27));
	FUN_004299a0(pThis->unk0x30, &g_unk0x05d4d780);
	FUN_004225e5(&g_unk0x05d4d7c0, &g_unk0x00975e44[29].unk0x0c, FUN_00423858(g_unk0x00975e44[29].unk0x08, 11));
	FUN_004299a0(pThis->unk0x34, &g_unk0x05d4d7c0);
	FUN_004225e5(&g_unk0x05d4d800, &g_unk0x00975e44[29].unk0x0c, FUN_00423858(g_unk0x00975e44[29].unk0x08, 14));
	FUN_004299a0(pThis->unk0x38, &g_unk0x05d4d800);
	FUN_005f1e8b(pThis->unk0x100);
	return 1;
}

// FUNCTION: ISLAND2 0x005d0a36
void FUN_005d0a36(struct sUnk00401b8e* a)
{
	int loop;
	int anim;

	anim = FUN_0042332b(a->unk0x08);
	loop = (int) FUN_0042333f(a->unk0x08);
	if (anim == 94) {
		if (loop == 5)
			FUN_00429ff0(g_unk0x05d4d91c, &a->unk0x0c.x);
		else if (loop == 15)
			FUN_00429ff0(g_unk0x05d4d920, &a->unk0x0c.x);
	}
}

// FUNCTION: ISLAND2 0x005d0ac1
void FUN_005d0ac1(struct sUnk005cd486* a, int b)
{
	if (a->unk0xc8 > 40.0f) {
		if (b >= 12)
			FUN_00429ff0(g_unk0x05d4d908, &g_unk0x05d4d840->unk0x60.x);
		else if (b >= 11)
			FUN_00429ff0(g_unk0x05d4d904, &g_unk0x05d4d840->unk0x60.x);
		else if (b >= 10)
			FUN_00429ff0(g_unk0x05d4d910, &g_unk0x05d4d840->unk0x60.x);
		else if (b >= 4 && b <= 6)
			FUN_00429ff0(g_unk0x05d4d90c, &g_unk0x05d4d840->unk0x60.x);
	}
	else if (a->unk0xc8 > 30.0f) {
		if (b >= 12)
			FUN_00429ff0(g_unk0x05d4d8f8, &g_unk0x05d4d840->unk0x60.x);
		else if (b >= 11)
			FUN_00429ff0(g_unk0x05d4d8f4, &g_unk0x05d4d840->unk0x60.x);
		else if (b >= 10)
			FUN_00429ff0(g_unk0x05d4d900, &g_unk0x05d4d840->unk0x60.x);
		else if (b >= 4 && b <= 6)
			FUN_00429ff0(g_unk0x05d4d8fc, &g_unk0x05d4d840->unk0x60.x);
	}
	else if (b >= 12)
		FUN_00429ff0(g_unk0x05d4d8ec, &g_unk0x05d4d840->unk0x60.x);
	else if (b >= 11)
		FUN_00429ff0(g_unk0x05d4d8e4, &g_unk0x05d4d840->unk0x60.x);
	else if (b >= 10)
		FUN_00429ff0(g_unk0x05d4d8e0, &g_unk0x05d4d840->unk0x60.x);
	else if (b >= 4 && b <= 6)
		FUN_00429ff0(g_unk0x05d4d8e8, &g_unk0x05d4d840->unk0x60.x);
}

// FUNCTION: ISLAND2 0x005d0c9c
void FUN_005d0c9c(struct sUnk005cd486* a)
{
	float angle;

	if (g_unk0x05d4d840->unk0xc8 > 18.0f) {
		g_unk0x05d4d840->unk0x50 = 1;
		if (g_unk0x05d4da1c->unk0x30[0] == 4)
			FUN_005f2be6(g_unk0x05d4da1c, 7);
		else
			FUN_005f2cf8(&angle, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 0);
	}
	else {
		g_unk0x05d4d840->unk0x50 = 0;
		if (g_unk0x05d4da1c->unk0x30[0] == 13) {
			if (FUN_005f2cf8(&angle, g_unk0x05d4da1c, g_unk0x05d4d840->unk0xc4, 0) == 2) {
				FUN_005f2be6(g_unk0x05d4da1c, 6);
				FUN_005f2e9b(&angle, g_unk0x05d4da1c, g_unk0x05d3fde0.unk0x3a8.unk0x80);
			}
		}
		else
			FUN_005f2e9b(&angle, g_unk0x05d4da1c, g_unk0x05d3fde0.unk0x3a8.unk0x80);
	}
}

// FUNCTION: ISLAND2 0x005d0d9b
void FUN_005d0d9b(struct sUnk005cd486* a)
{
	sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%d", a->unk0x108);
	sprintf(g_unk0x05d3fde0.unk0x0c.unk0x04, "%d", a->unk0x5c);
	sprintf(g_unk0x05d3fde0.unk0x30.unk0x04, "%d", a->unk0x58);
}

// FUNCTION: ISLAND2 0x005d0df5
int FUN_005d0df5(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005cd486* pThis = (struct sUnk005cd486*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005d0e0f
int FUN_005d0e0f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk005cd486* pThis = (struct sUnk005cd486*) b;

	g_unk0x00975e44[15].unk0x60 |= 1;
	g_unk0x00975e44[12].unk0x60 |= 1;
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x005d0e83
int FUN_005d0e83(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005cd486* pThis = (struct sUnk005cd486*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk005cd486, unk0x18);
}

// FUNCTION: ISLAND2 0x005d0ea8
int FUN_005d0ea8(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005cd486* pThis = (struct sUnk005cd486*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk005cd486, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x005d0ee4
struct sUnk0041abfe* FUN_005d0ee4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk005cd486* pThis;

	if (!c) {
		pThis = (struct sUnk005cd486*) FUN_0041c028(sizeof(struct sUnk005cd486), 1, FILE_NAME, 1669);
		pThis->unk0x00.unk0x04 = &g_unk0x008dea80;
		g_unk0x05d4d840 = pThis;
		g_unk0x05d4d9fc[0] = &g_unk0x00975e44[12];
		g_unk0x05d4d9fc[1] = &g_unk0x00975e44[17];
		g_unk0x05d4d9fc[2] = &g_unk0x00975e44[14];
		g_unk0x05d4d9fc[3] = &g_unk0x00975e44[15];
		g_unk0x05d4d9fc[4] = &g_unk0x00975e44[12];
		g_unk0x05d4d9fc[5] = &g_unk0x00975e44[17];
		g_unk0x05d4d9fc[6] = &g_unk0x00975e44[14];
		g_unk0x05d4d9dc[0] = &g_unk0x00975e44[29];
		g_unk0x05d4d9dc[1] = &g_unk0x00975e44[16];
		g_unk0x05d4d9dc[2] = &g_unk0x00975e44[11];
		g_unk0x05d4da1c = FUN_005f2a10(g_unk0x008e4c04, &g_unk0x05d4d840->unk0x60, &g_unk0x05d4d840->unk0x6c);
		g_unk0x05d4da20 = FUN_005f2a10(g_unk0x008e4d34, &g_unk0x05d4d840->unk0x78, &g_unk0x05d4d840->unk0x84);
		pThis->unk0x18 = FUN_00429980("botexpl01.par", 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x1c = FUN_00429900("orsemud1.par", &g_unk0x00975e44[12].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x20 = FUN_00429900("orsemud1.par", &g_unk0x00975e44[12].unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 1, 1);
		pThis->unk0x24 = FUN_00429900("orsemud1.par", &g_unk0x00975e44[12].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x28 = FUN_00429900("orsemud1.par", &g_unk0x00975e44[12].unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x2c = FUN_00429900("orsemud1.par", &g_unk0x00975e44[29].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x30 = FUN_00429900("orsemud1.par", &g_unk0x00975e44[29].unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x34 = FUN_00429900("orsemud1.par", &g_unk0x00975e44[29].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x38 = FUN_00429900("orsemud1.par", &g_unk0x00975e44[29].unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	}
	else {
		pThis = (struct sUnk005cd486*) c;
		FUN_0042a1b0(g_unk0x05d4d894);
		FUN_0042a1b0(g_unk0x05d4d8b0);
		FUN_005f2a6f(g_unk0x05d4da1c, g_unk0x008e4c04, &g_unk0x05d4d840->unk0x60, &g_unk0x05d4d840->unk0x6c);
		FUN_005f2a6f(g_unk0x05d4da20, g_unk0x008e4d34, &g_unk0x05d4d840->unk0x78, &g_unk0x05d4d840->unk0x84);
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	g_unk0x05d4d840->unk0x58 = 0;
	g_unk0x05d4d840->unk0x5c = 0;
	g_unk0x05d4d840->unk0x114 = 1.0f;
	g_unk0x05d4d840->unk0x108 = 0;
	FUN_00433730(pThis->unk0x1c, 1, 1, 1);
	FUN_00433730(pThis->unk0x20, 1, 1, 1);
	FUN_00433730(pThis->unk0x24, 1, 1, 1);
	FUN_00433730(pThis->unk0x28, 1, 1, 1);
	FUN_00433730(pThis->unk0x2c, 1, 1, 1);
	FUN_00433730(pThis->unk0x30, 1, 1, 1);
	FUN_00433730(pThis->unk0x34, 1, 1, 1);
	FUN_00433730(pThis->unk0x38, 1, 1, 1);
	g_unk0x05d4d4a0 = 0;
	FUN_005d0d9b(g_unk0x05d4d840);
	FUN_005f2ae1(g_unk0x05d4da1c, 4, g_unk0x05d4d9fc, 4);
	FUN_005f2ae1(g_unk0x05d4da20, 3, g_unk0x05d4d9dc, 4);
	FUN_005d37e0();
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005d13be
int FUN_005d13be(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005cd486* pThis = (struct sUnk005cd486*) b;

	FUN_005f2aa5(g_unk0x05d4da1c);
	FUN_005f2aa5(g_unk0x05d4da20);
	FUN_0042a1b0(g_unk0x05d4d894);
	FUN_0042a1b0(g_unk0x05d4d8b0);
	FUN_0041c050(b);
	return 1;
}
