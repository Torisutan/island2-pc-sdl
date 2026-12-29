#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/Brikimal.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "seabed.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042b6c0.h"
#include "unk008819f0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\Brikimal.c"

struct sUnk008a91f8 g_unk0x008a91f8[3][8] = {
	{
		{300.0f, 0.24f, DEGREES(5), 1.6f, DEGREES(3), DEGREES(30), 0xc},
		{300.0f, 0.2f, DEGREES(2), 3.2f, DEGREES(15), DEGREES(10), 0xd},
		{300.0f, 0.1f, DEGREES(1), 4.0f, DEGREES(20), DEGREES(20), 0xd},
		{300.0f, 0.2f, DEGREES(1), 1.2f, DEGREES(7), DEGREES(30), 0xc},
		{300.0f, 0.24f, DEGREES(5), 1.6f, DEGREES(3), DEGREES(30), 0xc},
		{300.0f, 0.2f, DEGREES(2), 3.2f, DEGREES(15), DEGREES(10), 0xd},
		{300.0f, 0.1f, DEGREES(1), 4.0f, DEGREES(20), DEGREES(20), 0xd},
		{300.0f, 0.2f, DEGREES(1), 1.2f, DEGREES(7), DEGREES(30), 0xc},
	},
	{
		{300.0f, 0.0f, DEGREES(1), 0.08f, DEGREES(30), DEGREES(30), 0x2},
		{300.0f, 0.1f, DEGREES(1), 0.4f, DEGREES(10), -DEGREES(90), 0x1c},
		{300.0f, 0.144f, DEGREES(1), 2.8f, DEGREES(10), DEGREES(15), 0xd},
		{300.0f, 0.2f, DEGREES(1), 1.2f, DEGREES(10), DEGREES(30), 0xc},
		{300.0f, 0.0f, DEGREES(1), 0.08f, DEGREES(30), DEGREES(30), 0x2},
		{300.0f, 0.1f, DEGREES(1), 0.4f, DEGREES(10), -DEGREES(90), 0x1c},
		{300.0f, 0.144f, DEGREES(1), 2.8f, DEGREES(10), DEGREES(15), 0xd},
		{300.0f, 0.2f, DEGREES(1), 1.2f, DEGREES(10), DEGREES(30), 0xc},
	},
	{
		{300.0f, 0.0f, DEGREES(1), 0.08f, DEGREES(30), DEGREES(30), 0x2},
		{300.0f, 0.1f, DEGREES(1), 0.4f, DEGREES(10), -DEGREES(90), 0x1c},
		{300.0f, 0.144f, DEGREES(1), 2.8f, DEGREES(10), DEGREES(15), 0xd},
		{300.0f, 0.2f, DEGREES(1), 1.2f, DEGREES(10), DEGREES(30), 0xc},
		{300.0f, 0.0f, DEGREES(1), 0.08f, DEGREES(30), DEGREES(30), 0x2},
		{300.0f, 0.1f, DEGREES(1), 0.4f, DEGREES(10), -DEGREES(90), 0x1c},
		{300.0f, 0.144f, DEGREES(1), 2.8f, DEGREES(10), DEGREES(15), 0xd},
		{300.0f, 0.2f, DEGREES(1), 1.2f, DEGREES(10), DEGREES(30), 0xc},
	},
};
float g_unk0x008a9498 = -0.45f;
struct sUnk0041af55 g_unk0x008a91e0 = {FUN_004572ab, FUN_00457a90, FUN_00457f58, FUN_00457aaa, FUN_00457aff, FUN_00457ada};

// FUNCTION: ISLAND2 0x00457290
struct sUnk008a91f8* FUN_00457290(int a, int b)
{
	return &g_unk0x008a91f8[a][b];
}

// Unused space: 8 bytes, here loop and value.
// FUNCTION: ISLAND2 0x004572ab
int FUN_004572ab(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004572ab* pThis = (struct sUnk004572ab*) b;
	struct Vector3 pos;
	float distSq;
	struct sUnk008a91f8* info;
	int loop;
	struct Vector3 to;
	float angle;
	float fHeight;
	int moved;
	float turn;
	struct Vector3 diff;
	int value;

	info = FUN_00457290(pThis->unk0x24, d);
	moved = 0;
	pThis->unk0x28 += PER_FRAME(1.0f);
	pThis->unk0x34 += PER_FRAME(1.0f);
	if ((pThis->unk0x34 > info->unk0x00 || g_unk0x00975e80 & 0x10000 && c->unk0x18 < 256.0f) && FUN_0042cb40(pThis->unk0x20) == 2) {
		if (d >= 7)
			FUN_004114b7(pThis->unk0x00.unk0x00, 0);
		else
			FUN_004114ea(pThis->unk0x00.unk0x00, 1);
		pThis->unk0x34 = 0.0f;
		FUN_00429ff0(g_unk0x05d49dbc, &a->unk0x0c.x);
	}
	to.x = pThis->unk0x14.x - a->unk0x0c.x;
	to.y = pThis->unk0x14.y - a->unk0x0c.y;
	to.z = pThis->unk0x14.z - a->unk0x0c.z;
	distSq = to.x * to.x + to.y * to.y + to.z * to.z;
	if (c->unk0x18 < 23.04f)
		pThis->unk0x7c = 15.0f;
	else if (pThis->unk0x7c > 0.0f)
		pThis->unk0x7c -= PER_FRAME(1.0f);
	if (pThis->unk0x7c <= 0.0f && info->unk0x18 & 4) {
		if (distSq > 100.0f) {
			turn = atan2(to.x, to.z);
			if (turn < -PI)
				turn += 2 * PI;
			else if (turn > PI)
				turn -= 2 * PI;
			angle = turn - a->unk0x50;
			if (angle < -PI)
				angle += 2 * PI;
			else if (angle > PI)
				angle -= 2 * PI;
			if (-PER_FRAME(info->unk0x08) > angle)
				a->unk0x50 -= PER_FRAME(info->unk0x08);
			else if (PER_FRAME(info->unk0x08) < angle)
				a->unk0x50 += PER_FRAME(info->unk0x08);
			else
				a->unk0x50 = turn;
		}
		moved = 1;
	}
	if (pThis->unk0x30 >= 0.0f || info->unk0x14 < 0.0f)
		pThis->unk0x30 += PER_FRAME(info->unk0x10);
	else
		pThis->unk0x30 += PER_FRAME(info->unk0x14);
	if (info->unk0x18 & 0x18 && pThis->unk0x30 < 0.0f && info->unk0x14 >= 0.0f)
		moved = 0;
	if (info->unk0x14 < 0.0f) {
		if (pThis->unk0x30 > DEGREES(180)) {
			pThis->unk0x30 -= DEGREES(180);
			pThis->unk0x38 = !pThis->unk0x38;
		}
	}
	else if (pThis->unk0x30 < -PI)
		pThis->unk0x30 += 2 * PI;
	else if (pThis->unk0x30 > PI)
		pThis->unk0x30 -= 2 * PI;
	if (pThis->unk0x7c <= 0.0f && moved && pThis->unk0x7c <= 0.0f) {
		COPY_ROW(diff, a->unk0x0c, 2);
		diff.x *= PER_FRAME(info->unk0x04);
		diff.y *= PER_FRAME(info->unk0x04);
		diff.z *= PER_FRAME(info->unk0x04);
		a->unk0x0c.x += diff.x;
		a->unk0x0c.y += diff.y;
		a->unk0x0c.z += diff.z;
	}
	if (info->unk0x18 & 2) {
		a->unk0x4c = DEGREES(2) - FUN_004209ae(DEGREES(4));
		a->unk0x54 = DEGREES(2) - FUN_004209ae(DEGREES(4));
	}
	else {
		a->unk0x4c = 0.0f;
		a->unk0x54 = 0.0f;
	}
	if (pThis->unk0x24 != 2) {
		fHeight = FUN_00881a12(&a->unk0x0c.position, 8.0f);
		if (fHeight > g_unk0x05de1ca0)
			a->unk0x0c.y = fHeight;
	}
	else
		fHeight = g_unk0x05de1ca0;
	if (info->unk0x18 & 1) {
		a->unk0x4c = (float) (sin(pThis->unk0x30) * DEGREES(20));
		a->unk0x0c.y += (float) (fabs(sin(a->unk0x4c)) * 1.6f);
	}
	if (pThis->unk0x30 >= 0.0f || info->unk0x14 < 0.0f)
		a->unk0x0c.y += (float) (sin(pThis->unk0x30) * info->unk0x0c);
	FUN_004220a1(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f);
	FUN_004220a1(&pThis->unk0x3c, a->unk0x4c, a->unk0x50, a->unk0x54);
	COPY_ROW(pos, a->unk0x0c, 0);
	pos.x *= g_unk0x008a9498;
	pos.y *= g_unk0x008a9498;
	pos.z *= g_unk0x008a9498;
	pThis->unk0x3c.x = pos.x + a->unk0x0c.x;
	pThis->unk0x3c.y = pos.y + a->unk0x0c.y;
	pThis->unk0x3c.z = pos.z + a->unk0x0c.z;
	if (info->unk0x18 & 0x10) {
		if (!moved) {
			if (pThis->unk0x39 == pThis->unk0x38)
				pThis->unk0x38 = !pThis->unk0x38;
		}
		else {
			pThis->unk0x39 = pThis->unk0x38;
			if (pThis->unk0x30 > 0.0f) {
				struct Matrix4 old;
				struct Matrix4 tilt;
				float bank;

				if (!pThis->unk0x38)
					bank = (float) (sin(pThis->unk0x30) * DEGREES(10));
				else
					bank = -(float) (sin(pThis->unk0x30) * DEGREES(10));
				FUN_00421f40(&tilt, 0.0f, 0.0f, bank);
				old = pThis->unk0x3c;
				FUN_004225e5(&pThis->unk0x3c, &old, &tilt);
			}
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00457a90
int FUN_00457a90(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004572ab* pThis = (struct sUnk004572ab*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00457aaa
int FUN_00457aaa(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004572ab* pThis = (struct sUnk004572ab*) b;

	FUN_0042c180(a);
	return 1;
}

// FUNCTION: ISLAND2 0x00457ada
int FUN_00457ada(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004572ab* pThis = (struct sUnk004572ab*) a;

	*b = &pThis->unk0x28;
	return SAVED_SIZE(struct sUnk004572ab, unk0x28);
}

// FUNCTION: ISLAND2 0x00457aff
int FUN_00457aff(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004572ab* pThis = (struct sUnk004572ab*) a;

	memcpy(&pThis->unk0x28, b, SAVED_SIZE(struct sUnk004572ab, unk0x28));
	return 1;
}

// FUNCTION: ISLAND2 0x00457b38
struct sUnk0041abfe* FUN_00457b38(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00457b38* pData = (struct sUnk00457b38*) b;
	struct Matrix4 rot;
	struct sUnk0042ca50 block;
	struct sUnk004572ab* pThis;

	if (!c) {
		pThis = (struct sUnk004572ab*) FUN_0041c028(sizeof(struct sUnk004572ab), 1, FILE_NAME, 469);
		pThis->unk0x00.unk0x04 = &g_unk0x008a91e0;
	}
	else
		pThis = (struct sUnk004572ab*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x30 = 0.0f;
	pThis->unk0x2c = 0;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x28 = 0.0f;
	pThis->unk0x38 = 0;
	pThis->unk0x39 = 0;
	COPY_POSITION(pThis->unk0x14, a);
	FUN_00429720(a, 1.6f, 6.0f, 2.6664f);
	a->unk0x60 &= ~2;
	a->unk0x60 |= 0x20;
	pThis->unk0x3c = a->unk0x0c;
	FUN_00422878(&rot);
	block.unk0x04 = 8.0f;
	block.unk0x00 = 0.8f;
	block.unk0x50.x = 0.0f;
	block.unk0x50.y = -1.0f;
	block.unk0x50.z = 0.0f;
	block.unk0x08.x = 0.3f;
	block.unk0x08.y = 0.2f;
	block.unk0x08.z = 0.5f;
	block.unk0x14.x = block.unk0x08.x;
	block.unk0x14.y = block.unk0x08.y;
	block.unk0x14.z = block.unk0x08.z;
	block.unk0x20.x = 0.0f;
	block.unk0x20.y = 0.0f;
	block.unk0x20.z = 0.0f;
	if (a == &g_unk0x00975e44[366]) {
		pThis->unk0x20 = FUN_0042ca00(a, d);
		FUN_0042ca80(pThis->unk0x20, "animal07.txt", &rot);
		FUN_0042ca80(pThis->unk0x20, "animal00.txt", &rot);
		FUN_0042ca80(pThis->unk0x20, "animal06.txt", &rot);
		FUN_0042ca80(pThis->unk0x20, "animal02.txt", &rot);
		pThis->unk0x24 = 0;
	}
	if (a == &g_unk0x00975e44[368]) {
		pThis->unk0x20 = FUN_0042ca00(&g_unk0x00975e44[368], 224);
		FUN_0042ca80(pThis->unk0x20, "animal04.txt", &rot);
		FUN_0042ca80(pThis->unk0x20, "animal01.txt", &rot);
		FUN_0042ca80(pThis->unk0x20, "animal05.txt", &rot);
		FUN_0042ca80(pThis->unk0x20, "animal03.txt", &rot);
		pThis->unk0x24 = 1;
	}
	if (a == &g_unk0x00975e44[367]) {
		pThis->unk0x20 = FUN_0042ca00(&g_unk0x00975e44[368], 224);
		FUN_0042ca80(pThis->unk0x20, "animal04.txt", &rot);
		FUN_0042ca80(pThis->unk0x20, "animal01.txt", &rot);
		FUN_0042ca80(pThis->unk0x20, "animal05.txt", &rot);
		FUN_0042ca80(pThis->unk0x20, "animal03.txt", &rot);
		pThis->unk0x24 = 2;
	}
	FUN_0042ca50(pThis->unk0x20, 0, 10, &block, 2);
	FUN_0042ca50(pThis->unk0x20, 1, 10, &block, 2);
	FUN_0042ca50(pThis->unk0x20, 2, 10, &block, 2);
	FUN_0042ca50(pThis->unk0x20, 3, 10, &block, 2);
	FUN_0042cb70(a, 6);
	FUN_0042cb50(pThis->unk0x20, &pThis->unk0x3c);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00457f58
int FUN_00457f58(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004572ab* pThis = (struct sUnk004572ab*) b;

	FUN_0041c050(b);
	return 1;
}
