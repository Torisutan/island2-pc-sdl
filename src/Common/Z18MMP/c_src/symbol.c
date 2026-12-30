#include <math.h>
#include <string.h>

#include "Common/Z18MMP/c_hdrs/GameLoop.h"
#include "Common/Z18MMP/c_hdrs/symbol.h"
#include "Common/Z18MMP/c_hdrs/unk00654a00.h"
#include "Common/Z18MMP/c_hdrs/unk0065c2b0.h"
#include "FileLayout.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z18MMP\\c_src\\symbol.c"

float g_unk0x05d4dca8;
struct sUnk05d4dcb0 g_unk0x05d4dcb0[12] = {
	{&g_unk0x00975e44[134], 0, 0},
	{&g_unk0x00975e44[135], 0, 0},
	{&g_unk0x00975e44[136], 0, 0},
	{&g_unk0x00975e44[126], 0, 0},
	{&g_unk0x00975e44[127], 0, 0},
	{&g_unk0x00975e44[128], 0, 0},
	{&g_unk0x00975e44[129], 0, 0},
	{&g_unk0x00975e44[130], 0, 0},
	{&g_unk0x00975e44[131], 0, 0},
	{&g_unk0x00975e44[132], 0, 0},
	{&g_unk0x00975e44[133], 0, 0},
	{&g_unk0x00975e44[122], 0, 0},
};
struct sUnk0041af55 g_unk0x008f65e8 = {FUN_0065ad96, FUN_0065bd80, FUN_0065c276, FUN_0065be36, FUN_0065beae, FUN_0065be89};

// SYNTHETIC: ISLAND2 0x0065ab80
// $E2
// SYNTHETIC: ISLAND2 0x0065ab91
// $E1

// FUNCTION: ISLAND2 0x0065ad0a
void FUN_0065ad0a(float* a)
{
	if (FUN_00429fc0(g_unk0x05d4dbf0))
		FUN_00429ff0(g_unk0x05d4dbec, a);
	else
		FUN_00429ff0(g_unk0x05d4dbf0, a);
}

// FUNCTION: ISLAND2 0x0065ad50
void FUN_0065ad50(float* a)
{
	if (!FUN_00429fc0(g_unk0x05d4dbc4))
		FUN_00429ff0(g_unk0x05d4dbc0, a);
	else
		FUN_00429ff0(g_unk0x05d4dbc4, a);
}

// FUNCTION: ISLAND2 0x0065ad96
int FUN_0065ad96(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0065ad96* pThis = (struct sUnk0065ad96*) b;
	struct Vector3 left;
	int now;
	struct Vector3 point;
	int index;
	int num;
	struct Vector3 vPos;
	struct Vector3 from;
	int i;
	int over;
	struct Vector3 move;
	struct Vector3 rear;
	struct Vector3 right;

	left.x = 1.5f;
	left.y = 4.35f;
	left.z = 72.0f;
	right.x = -1.5f;
	right.y = 4.35f;
	right.z = 72.0f;
	rear.x = 0.0f;
	rear.y = 4.35f;
	rear.z = -72.0f;
	COPY_POSITION(vPos, a);
	pThis->unk0x24 = FUN_0086d38e(a);
	if (pThis->unk0x24 < 8.0f)
		FUN_0041153b(252, pThis->unk0x18);
	else
		FUN_0041158c(252, pThis->unk0x18);
	if (!pThis->unk0x22) {
		if (FUN_00411495(254) & pThis->unk0x18) {
			int value = FUN_00411495(251) & 0xfff;

			if (value) {
				pThis->unk0x1c = value;
				FUN_004114b7(251, 0);
			}
			else {
				pThis->unk0x1c = 0;
				FUN_004114b7(251, pThis->unk0x18);
			}
			pThis->unk0x22 = 1;
			pThis->unk0x21 = 12;
			a->unk0x60 |= 2;
			COPY_POSITION(from, FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20)));
			FUN_0065ad50(&from.x);
			g_unk0x05d4dcb0[pThis->unk0x20].unk0x00->unk0x60 |= 2;
			g_unk0x05d4dcb0[pThis->unk0x20].unk0x04 = 1;
		}
	}
	else if (pThis->unk0x22 == 1) {
		if (g_unk0x05d4db10) {
			FUN_00429ee0(g_unk0x05d4db8c);
			g_unk0x05d4db10 = 0;
		}
		COPY_POSITION(from, FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20)));
		FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x50 -= DEGREES(10.0f);
		FUN_004221e4(&FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x0c, 0.0f, FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x50, 0.0f, from.x, from.y, from.z);
		FUN_0065ad0a(&from.x);
		vPos.y += PER_FRAME(0.32f);
		pThis->unk0x21--;
		if (!pThis->unk0x21) {
			FUN_0041153b(255, pThis->unk0x18);
			pThis->unk0x22 = 3;
			g_unk0x05d4dcb0[pThis->unk0x20].unk0x04 = 1;
		}
	}
	else if (pThis->unk0x22 == 3) {
		int other = pThis->unk0x1c;

		if (pThis->unk0x1c) {
			if (FUN_00411495(255) & pThis->unk0x1c) {
				int wanted;
				int type = *(int*) a->unk0x00;

				wanted = *(int*) FUN_0065c639(pThis->unk0x1c)->unk0x00;
				if (type == wanted) {
					switch (type) {
					case 'OCRA':
						FUN_00429ff0(g_unk0x05d4dc70, &a->unk0x0c.x);
						break;
					case 'OXES':
						FUN_00429ff0(g_unk0x05d4dc74, &a->unk0x0c.x);
						break;
					case 'OMAC':
						FUN_00429ff0(g_unk0x05d4dc5c, &a->unk0x0c.x);
						break;
					case 'OPUC':
						FUN_00429ff0(g_unk0x05d4dc64, &a->unk0x0c.x);
						break;
					case 'OAET':
						FUN_00429ff0(g_unk0x05d4dc68, &a->unk0x0c.x);
						break;
					case 'ONIB':
						FUN_00429ff0(g_unk0x05d4dc6c, &a->unk0x0c.x);
						break;
					}
					FUN_0042a1a0(g_unk0x05d4dc7c);
					pThis->unk0x22 = 7;
					FUN_0041153b(253, pThis->unk0x18);
					FUN_0041153b(253, pThis->unk0x1c);
				}
				else {
					pThis->unk0x21 = 20;
					pThis->unk0x22 = 5;
					FUN_0042a1a0(g_unk0x05d4dc50);
				}
				FUN_0041158c(255, pThis->unk0x18);
				FUN_0041158c(255, pThis->unk0x1c);
			}
		}
		else if (FUN_00411495(253) & pThis->unk0x18) {
			FUN_0042a1a0(g_unk0x05d4dc7c);
			pThis->unk0x22 = 7;
		}
		else if (!(FUN_00411495(255) & pThis->unk0x18)) {
			pThis->unk0x21 = 20;
			pThis->unk0x22 = 5;
		}
	}
	else if (pThis->unk0x22 == 5) {
		pThis->unk0x21--;
		if (!pThis->unk0x21) {
			pThis->unk0x21 = 12;
			pThis->unk0x22 = 6;
			COPY_POSITION(from, FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20)));
			FUN_00429ff0(g_unk0x05d4dbe4, &from.x);
			FUN_004232a3(g_unk0x05d4dcb0[pThis->unk0x20].unk0x00->unk0x08, 88, 0.0f);
			g_unk0x05d4dcb0[pThis->unk0x20].unk0x04 = 3;
		}
	}
	else if (pThis->unk0x22 == 6) {
		struct Vector3 place;

		COPY_POSITION(place, FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20)));
		FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x50 += DEGREES(10.0f);
		FUN_004221e4(&FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x0c, 0.0f, FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x50, 0.0f, place.x, place.y, place.z);
		vPos.y -= PER_FRAME(0.32f);
		pThis->unk0x21--;
		if (!pThis->unk0x21) {
			FUN_0041158c(254, pThis->unk0x18);
			pThis->unk0x22 = 0;
			vPos.y = 9.688f;
			g_unk0x05d4dcb0[pThis->unk0x20].unk0x00->unk0x60 &= ~2;
			FUN_0042a0b0(g_unk0x05d4dbf0);
			FUN_0042a0b0(g_unk0x05d4dbec);
		}
	}
	else if (pThis->unk0x22 == 7) {
		unsigned char count;
		struct Vector3 position;

		count = 0;
		COPY_VECTOR(position, g_unk0x00975e44[11].unk0x0c);
		if (vPos.z - position.z > 0.4f)
			vPos.z -= PER_FRAME(0.4f);
		else if (vPos.z - position.z < -0.4f)
			vPos.z += PER_FRAME(0.4f);
		else
			count++;
		if (vPos.x - position.x > 0.4f)
			vPos.x -= PER_FRAME(0.4f);
		else if (vPos.x - position.x < -0.4f)
			vPos.x += PER_FRAME(0.4f);
		else
			count++;
		if (pThis->unk0x1c) {
			if (count == 2 && FUN_00411495(255) & pThis->unk0x1c) {
				pThis->unk0x22 = 0;
				FUN_004232a3(g_unk0x05d4dcb0[pThis->unk0x20].unk0x00->unk0x08, 83, 0.0f);
				g_unk0x05d4dcb0[pThis->unk0x20].unk0x04 = 4;
				FUN_0041158c(254, pThis->unk0x18);
				FUN_0041158c(254, pThis->unk0x1c);
				FUN_0041153b(251, 0x1000);
				FUN_0042a0b0(g_unk0x05d4dbf0);
				FUN_0042a0b0(g_unk0x05d4dbec);
				FUN_0042a1a0(g_unk0x05d4dc78);
			}
		}
		else if (!(FUN_00411495(254) & pThis->unk0x18)) {
			FUN_004232a3(g_unk0x05d4dcb0[pThis->unk0x20].unk0x00->unk0x08, 83, 0.0f);
			g_unk0x05d4dcb0[pThis->unk0x20].unk0x04 = 4;
			pThis->unk0x22 = 0;
		}
		else if (count == 2)
			FUN_0041153b(255, pThis->unk0x18);
		else
			FUN_0041158c(255, pThis->unk0x18);
	}
	a->unk0x50 += PER_FRAME(DEGREES(5.0f));
	if (pThis->unk0x22 > 0)
		FUN_00433730(pThis->unk0x34, 2, 1, 1);
	else
		FUN_00433730(pThis->unk0x34, 1, 1, 1);
	FUN_004299a0(pThis->unk0x34, &a->unk0x0c);
	for (i = 0; i < 12; i++) {
		switch (g_unk0x05d4dcb0[i].unk0x04) {
		case 1:
			over = FUN_0042336a(g_unk0x05d4dcb0[i].unk0x00->unk0x08, 0.1f);
			if (over) {
				FUN_004232a3(g_unk0x05d4dcb0[i].unk0x00->unk0x08, 86, 0.0f);
				g_unk0x05d4dcb0[i].unk0x04 = 2;
			}
			break;
		case 2:
			over = FUN_0042336a(g_unk0x05d4dcb0[i].unk0x00->unk0x08, 0.1f);
			break;
		case 3:
			over = FUN_0042336a(g_unk0x05d4dcb0[i].unk0x00->unk0x08, 0.1f);
			if (over) {
				FUN_004232a3(g_unk0x05d4dcb0[i].unk0x00->unk0x08, 89, 0.0f);
				g_unk0x05d4dcb0[i].unk0x04 = 0;
				g_unk0x05d4dcb0[i].unk0x00->unk0x60 &= ~2;
			}
			break;
		case 4:
			over = FUN_0042336a(g_unk0x05d4dcb0[i].unk0x00->unk0x08, 0.1f);
			now = (int) FUN_0042333f(g_unk0x05d4dcb0[i].unk0x00->unk0x08);
			COPY_VECTOR(point, g_unk0x05d4dcb0[i].unk0x00->unk0x0c);
			COPY_ROW(move, g_unk0x05d4dcb0[i].unk0x00->unk0x0c, 2);
			move.x *= PER_FRAME(0.04f);
			move.y *= PER_FRAME(0.04f);
			move.z *= PER_FRAME(0.04f);
			point.x += move.x;
			point.y += move.y;
			point.z += move.z;
			COPY_VECTOR(g_unk0x05d4dcb0[i].unk0x00->unk0x0c, point);
			if (over || now > 30) {
				FUN_004232a3(g_unk0x05d4dcb0[i].unk0x00->unk0x08, 90, 0.0f);
				FUN_00433730(pThis->unk0x34, 2, 1, 1);
				FUN_00433730(pThis->unk0x38[0], 2, 1, 1);
				FUN_00433730(pThis->unk0x38[1], 2, 1, 1);
				g_unk0x05d4dca8 = 90.0f;
				g_unk0x05d4dcb0[i].unk0x04 = 5;
				FUN_00429ff0(g_unk0x05d4dc2c, &g_unk0x05d4dcb0[i].unk0x00->unk0x0c.x);
			}
			break;
		case 5:
			num = 0;
			for (index = 0; index < 12; index++) {
				if (g_unk0x05d4dcb0[index].unk0x04 == 5) {
					g_unk0x05d4dcb0[index].unk0x00->unk0x60 &= ~2;
					FUN_004299a0(pThis->unk0x38[num], &g_unk0x05d4dcb0[index].unk0x00->unk0x0c);
					FUN_004299a0(pThis->unk0x38[num++], &g_unk0x05d4dcb0[index].unk0x00->unk0x0c);
					g_unk0x05d4dca8 -= PER_FRAME(1.0f);
					if (g_unk0x05d4dca8 < 45.0f)
						g_unk0x05d4dcb0[index].unk0x00->unk0x60 &= ~2;
					if (g_unk0x05d4dca8 < 0.0f) {
						g_unk0x05d4dcb0[index].unk0x04 = 6;
						FUN_00433730(pThis->unk0x38[0], 1, 1, 1);
						FUN_00433730(pThis->unk0x38[1], 1, 1, 1);
					}
					if (num == 2)
						index = 12;
				}
			}
			break;
		}
	}
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, vPos.x, vPos.y, vPos.z);
	return 1;
}

// FUNCTION: ISLAND2 0x0065bd80
int FUN_0065bd80(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0065ad96* pThis = (struct sUnk0065ad96*) b;

	if (pThis->unk0x20 != 69) {
		if (pThis->unk0x24 < 8.0f) {
			FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x62 += 63;
		}
		else {
			FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x62 += 31;
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0065be36
int FUN_0065be36(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0065ad96* pThis = (struct sUnk0065ad96*) b;

	if (FUN_00411495(254) & pThis->unk0x18)
		FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved0065ad96[] = {
	FILE_PART(0x18, struct sUnk0065ad96, unk0x18),
	FILE_POINTER(0x28, struct sUnk0065ad96, unk0x28)
};

// FUNCTION: ISLAND2 0x0065be89
int FUN_0065be89(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0065ad96* pThis = (struct sUnk0065ad96*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x40, saved0065ad96, PART_COUNT(saved0065ad96));
}

// FUNCTION: ISLAND2 0x0065beae
int FUN_0065beae(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0065ad96* pThis = (struct sUnk0065ad96*) a;

	LoadLayout(pThis, b, 0x40, saved0065ad96, PART_COUNT(saved0065ad96));
	return 1;
}

// FUNCTION: ISLAND2 0x0065bee7
struct sUnk0041abfe* FUN_0065bee7(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0065bee7* pData = (struct sUnk0065bee7*) b;
	struct sUnk0065ad96* pThis;

	if (!c) {
		pThis = (struct sUnk0065ad96*) FUN_0041c028(sizeof(struct sUnk0065ad96), 1, FILE_NAME, 837);
		pThis->unk0x00.unk0x04 = &g_unk0x008f65e8;
		pThis->unk0x34 = FUN_00429900("symtwin.par", &a->unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x38[0] = FUN_00429900("mummy02", &a->unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x38[1] = FUN_00429900("mummy02", &a->unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
		FUN_004299f0(pThis->unk0x38[0], &g_unk0x00975e44[117]);
		FUN_004299f0(pThis->unk0x38[1], &g_unk0x00975e44[117]);
	}
	else
		pThis = (struct sUnk0065ad96*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x20 = pData->unk0x00;
	if (pThis->unk0x20 < 12) {
		struct Vector3 dir;

		COPY_ROW(dir, FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x0c, 2);
		FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x4c = 0.0f;
		FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x50 = (float) atan2(dir.x, dir.z);
		FUN_0065c35b(FUN_0065c2b0(pThis->unk0x20))->unk0x54 = 0.0f;
	}
	pThis->unk0x18 = pData->unk0x04;
	pThis->unk0x1c = 0;
	pThis->unk0x28 = pData->unk0x08;
	pThis->unk0x22 = 0;
	pThis->unk0x21 = 0;
	FUN_00433730(pThis->unk0x34, 1, 1, 1);
	FUN_00433730(pThis->unk0x38[0], 1, 1, 1);
	FUN_00433730(pThis->unk0x38[1], 1, 1, 1);
	pThis->unk0x2c = 0;
	g_unk0x05d4dcb0[0].unk0x00 = &g_unk0x00975e44[134];
	g_unk0x05d4dcb0[1].unk0x00 = &g_unk0x00975e44[135];
	g_unk0x05d4dcb0[2].unk0x00 = &g_unk0x00975e44[136];
	g_unk0x05d4dcb0[3].unk0x00 = &g_unk0x00975e44[126];
	g_unk0x05d4dcb0[4].unk0x00 = &g_unk0x00975e44[127];
	g_unk0x05d4dcb0[5].unk0x00 = &g_unk0x00975e44[128];
	g_unk0x05d4dcb0[6].unk0x00 = &g_unk0x00975e44[129];
	g_unk0x05d4dcb0[7].unk0x00 = &g_unk0x00975e44[130];
	g_unk0x05d4dcb0[8].unk0x00 = &g_unk0x00975e44[131];
	g_unk0x05d4dcb0[9].unk0x00 = &g_unk0x00975e44[132];
	g_unk0x05d4dcb0[10].unk0x00 = &g_unk0x00975e44[133];
	g_unk0x05d4dcb0[11].unk0x00 = &g_unk0x00975e44[122];
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0065c276
int FUN_0065c276(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0065ad96* pThis = (struct sUnk0065ad96*) b;

	FUN_0041c050(b);
	return 1;
}
