#include <math.h>
#include <string.h>

#include "Common/Z41MAP/c_hdrs/citizen.h"
#include "Common/Z41MAP/c_hdrs/GameLoop.h"
#include "Common/Z41MAP/c_hdrs/mama.h"
#include "Common/Z41MAP/c_hdrs/Papa.h"
#include "Common/Z41MAP/c_hdrs/Pepper.h"
#include "Common/Z41MAP/c_hdrs/Topping.h"
#include "Common/Z41MAP/c_hdrs/unk0070ed00.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00412d60.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z41MAP\\c_src\\Topping.c"

struct sUnk0041af55 g_unk0x0090a0c0 = {FUN_00710d76, FUN_00711511, FUN_007116f4, FUN_0071152b, FUN_007115de, FUN_007115b9};
struct Matrix4 g_unk0x0090a0d8 = {{{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.094f, -0.429f, 0.135f, 1.0f}}}};
struct sUnk00710d76* g_unk0x05d50330;
int g_unk0x05d50334;

// FUNCTION: ISLAND2 0x00710bc0
void FUN_00710bc0(struct Vector3* a)
{
	struct Matrix4 matrix;

	FUN_00422878(&matrix);
	COPY_VECTOR(matrix, *a);
	FUN_004299a0(g_unk0x05d50270->unk0x88, &matrix);
	FUN_004299c0(g_unk0x05d50270->unk0x88, 2, 1, 1);
}

// FUNCTION: ISLAND2 0x00710c3e
void FUN_00710c3e(struct sUnk00710c3e* a, struct Vector3* b)
{
	float height;
	float age;
	float toX = UNSET_FLOAT;
	float fraction;
	float endTime;

	age = a->unk0x10;
	age += PER_FRAME(1.0f);
	a->unk0x10 = age;
	endTime = (g_unk0x00975e44[3].unk0x0c.z - a->unk0x5c.z) / 0.264f;
	fraction = age / endTime;
	height = (3.04f - a->unk0x5c.y) * fraction;
	switch (a->unk0x0c) {
	case -1:
		toX = -3.0f;
		break;
	case 0:
		toX = a->unk0x5c.x;
		break;
	case 1:
		toX = 3.0f;
		break;
	}
	b->x = (toX - a->unk0x5c.x) * fraction + a->unk0x5c.x;
	b->y = height + a->unk0x5c.y;
	b->z = age * 0.264f + a->unk0x5c.z;
	FUN_004221e4(&a->unk0x1c, a->unk0x68, 0.0f, 0.0f, b->x, b->y, b->z);
	a->unk0x68 += 0.03f;
}

// Unused space: 68 bytes, here rot and type.
// FUNCTION: ISLAND2 0x00710d76
int FUN_00710d76(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct Matrix4 rot;
	struct sUnk00710d76* pThis = (struct sUnk00710d76*) b;
	struct Matrix4 matrix;
	struct Vector3 from;
	struct sUnk00710c3e* pItem;
	struct Vector3 vec;
	struct Vector3 to;
	int type;
	float number;
	int state;
	unsigned int count;
	float dist;
	struct Matrix4* mat;

	count = 0;
	for (count = 0; count < 10; count++) {
		pItem = &pThis->unk0x1c[count];
		if (pItem->unk0x04) {
			switch (pItem->unk0x00) {
			case 1:
				mat = FUN_00423858(g_unk0x00975e44[1].unk0x08, 14);
				FUN_004225e5(&matrix, mat, &g_unk0x0090a0d8);
				FUN_004225e5(&pItem->unk0x1c, &g_unk0x00975e44[1].unk0x0c, &matrix);
				pItem->unk0x5c.x = pItem->unk0x1c.x;
				pItem->unk0x5c.y = pItem->unk0x1c.y;
				pItem->unk0x5c.z = pItem->unk0x1c.z;
				break;
			case 2:
				FUN_00710c3e(pItem, &vec);
				FUN_00429ff0(g_unk0x05d502ec, &vec.x);
				if (vec.z > -1.0f) {
					FUN_0042a0b0(g_unk0x05d502ec);
					COPY_VECTOR(to, g_unk0x05d50270->unk0x38);
					from.x = to.x - vec.x;
					from.y = to.y - vec.y;
					from.z = to.z - vec.z;
					dist = sqrt(from.x * from.x + from.y * from.y + from.z * from.z);
					if (dist < 1.0f) {
						int i;

						g_unk0x05d50270->unk0x84 |= pItem->unk0x08;
						switch (pItem->unk0x08) {
						case 1:
							FUN_0042a1a0(g_unk0x05d50284);
							break;
						case 2:
							FUN_0042a1a0(g_unk0x05d50300);
							break;
						case 4:
							FUN_0042a1a0(g_unk0x05d502bc);
							break;
						case 8:
							FUN_0042a1a0(g_unk0x05d502f4);
							break;
						}
						i = g_unk0x05d50270->unk0x90;
						g_unk0x05d50270->unk0x98[i].unk0x04 = pItem->unk0x08;
						g_unk0x05d50270->unk0x98[i].unk0x08 = 0;
						if (g_unk0x05d50270->unk0x98[i].unk0x00 == pItem->unk0x08) {
							FUN_0042a1a0(g_unk0x05d50290);
							g_unk0x05d50270->unk0xcc += 250;
						}
						else
							FUN_0042a1a0(g_unk0x05d502a4);
						i++;
						state = i != g_unk0x05d50270->unk0x94;
						g_unk0x05d50270->unk0x90 = i;
						if (!state) {
							g_unk0x05d50270->unk0x18 = 6;
							if (g_unk0x05d5033c->unk0x18 != 4)
								g_unk0x05d5033c->unk0x18 = 1;
							FUN_004232a3(g_unk0x00975e44[1].unk0x08, 4, 0.0f);
							if (g_unk0x05d5033c->unk0x1c) {
								g_unk0x05d5033c->unk0x1c->unk0x04 = 0;
								g_unk0x05d5033c->unk0x1c->unk0x00 = 0;
								g_unk0x05d5033c->unk0x1c = NULL;
							}
							FUN_0042a1a0(g_unk0x05d502c8);
						}
						FUN_00710bc0(&vec);
						pItem->unk0x00 = 4;
						pItem->unk0x6c = 12;
						g_unk0x05d50338->unk0x18 = 2;
						FUN_0042a1a0(g_unk0x05d502f8);
						number = FUN_004209ae(5.0f);
						if (number <= 1.0f) {
							FUN_00421c4d(g_unk0x05d502a0, "OGSGMP07", &g_unk0x05d5025c);
							FUN_0041dd01(g_unk0x05d5025c, -1);
						}
					}
					else if (dist < 1.5f) {
						int j;

						g_unk0x05d50270->unk0x18 = 4;
						FUN_00710bc0(&vec);
						pItem->unk0x00 = 4;
						pItem->unk0x6c = 12;
						g_unk0x05d50338->unk0x18 = 3;
						FUN_0042a1a0(g_unk0x05d50304);
						j = (int) FUN_004209ae(FUN_0041df61()) % 3;
						switch (j) {
						case 0:
							FUN_0042a1a0(g_unk0x05d502c4);
							break;
						case 1:
							FUN_0042a1a0(g_unk0x05d502e8);
							break;
						case 2:
							FUN_0042a1a0(g_unk0x05d5029c);
							break;
						}
					}
					else {
						pItem->unk0x00 = 3;
						g_unk0x05d50338->unk0x18 = 3;
					}
				}
				break;
			case 3:
				FUN_00710c3e(pItem, &vec);
				if (vec.z > 2.5f) {
					number = FUN_004209ae(4.0f);
					if (number <= 1.0f) {
						number = FUN_004209ae(3.0f);
						if (number <= 1.0f)
							FUN_00421c4d(g_unk0x05d502a0, "OGSGMP11", &g_unk0x05d5025c);
						else if (number <= 2.0f)
							FUN_00421c4d(g_unk0x05d502a0, "OGSGMP12", &g_unk0x05d5025c);
						else
							FUN_00421c4d(g_unk0x05d502a0, "OGSGMP13", &g_unk0x05d5025c);
						FUN_0041dd01(g_unk0x05d5025c, -1);
					}
					FUN_00710bc0(&vec);
					pItem->unk0x00 = 4;
					pItem->unk0x6c = 12;
					if (!pItem->unk0x0c && pItem->unk0x08 == 2) {
						if (FUN_0070f603()) {
							if (!pThis->unk0x18) {
								pThis->unk0x18 = 1;
								g_unk0x05d50270->unk0xcc += 500;
							}
							g_unk0x05d50338->unk0x18 = 2;
							FUN_0042a1a0(g_unk0x05d502f8);
							FUN_0042a1a0(g_unk0x05d50288);
						}
						else
							FUN_0042a1a0(g_unk0x05d502c0);
					}
					else
						FUN_0042a1a0(g_unk0x05d502c0);
				}
				break;
			case 4:
				pItem->unk0x6c = (int) (pItem->unk0x6c - PER_FRAME(1.0f));
				if (pItem->unk0x6c <= 0) {
					FUN_004299c0(g_unk0x05d50270->unk0x88, 1, 1, 1);
					pItem->unk0x00 = 0;
					pItem->unk0x04 = 0;
					g_unk0x05d50334--;
				}
				break;
			}
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00711511
int FUN_00711511(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00710d76* pThis = (struct sUnk00710d76*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0071152b
int FUN_0071152b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00710d76* pThis = (struct sUnk00710d76*) b;
	struct sUnk00710c3e* pItem;
	unsigned int i;

	for (i = 0; i < 10; i++) {
		pItem = &pThis->unk0x1c[i];
		if (pItem->unk0x04 && pItem->unk0x00 != 4)
			FUN_00426140(pItem->unk0x14, &pItem->unk0x1c, pItem->unk0x18, 0);
	}
	return 1;
}

static const struct FilePart saved00710d76[] = {
	FILE_PART(0x18, struct sUnk00710d76, unk0x18),
	FILE_POINTER(0x30, struct sUnk00710d76, unk0x1c[0].unk0x14),
	FILE_POINTER(0x34, struct sUnk00710d76, unk0x1c[0].unk0x18),
	FILE_PART(0x8c, struct sUnk00710d76, unk0x1c[1].unk0x00),
	FILE_POINTER(0xa0, struct sUnk00710d76, unk0x1c[1].unk0x14),
	FILE_POINTER(0xa4, struct sUnk00710d76, unk0x1c[1].unk0x18),
	FILE_PART(0xfc, struct sUnk00710d76, unk0x1c[2].unk0x00),
	FILE_POINTER(0x110, struct sUnk00710d76, unk0x1c[2].unk0x14),
	FILE_POINTER(0x114, struct sUnk00710d76, unk0x1c[2].unk0x18),
	FILE_PART(0x16c, struct sUnk00710d76, unk0x1c[3].unk0x00),
	FILE_POINTER(0x180, struct sUnk00710d76, unk0x1c[3].unk0x14),
	FILE_POINTER(0x184, struct sUnk00710d76, unk0x1c[3].unk0x18),
	FILE_PART(0x1dc, struct sUnk00710d76, unk0x1c[4].unk0x00),
	FILE_POINTER(0x1f0, struct sUnk00710d76, unk0x1c[4].unk0x14),
	FILE_POINTER(0x1f4, struct sUnk00710d76, unk0x1c[4].unk0x18),
	FILE_PART(0x24c, struct sUnk00710d76, unk0x1c[5].unk0x00),
	FILE_POINTER(0x260, struct sUnk00710d76, unk0x1c[5].unk0x14),
	FILE_POINTER(0x264, struct sUnk00710d76, unk0x1c[5].unk0x18),
	FILE_PART(0x2bc, struct sUnk00710d76, unk0x1c[6].unk0x00),
	FILE_POINTER(0x2d0, struct sUnk00710d76, unk0x1c[6].unk0x14),
	FILE_POINTER(0x2d4, struct sUnk00710d76, unk0x1c[6].unk0x18),
	FILE_PART(0x32c, struct sUnk00710d76, unk0x1c[7].unk0x00),
	FILE_POINTER(0x340, struct sUnk00710d76, unk0x1c[7].unk0x14),
	FILE_POINTER(0x344, struct sUnk00710d76, unk0x1c[7].unk0x18),
	FILE_PART(0x39c, struct sUnk00710d76, unk0x1c[8].unk0x00),
	FILE_POINTER(0x3b0, struct sUnk00710d76, unk0x1c[8].unk0x14),
	FILE_POINTER(0x3b4, struct sUnk00710d76, unk0x1c[8].unk0x18),
	FILE_PART(0x40c, struct sUnk00710d76, unk0x1c[9].unk0x00),
	FILE_POINTER(0x420, struct sUnk00710d76, unk0x1c[9].unk0x14),
	FILE_POINTER(0x424, struct sUnk00710d76, unk0x1c[9].unk0x18)
};

// FUNCTION: ISLAND2 0x007115b9
int FUN_007115b9(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00710d76* pThis = (struct sUnk00710d76*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x47c, saved00710d76, PART_COUNT(saved00710d76));
}

// FUNCTION: ISLAND2 0x007115de
int FUN_007115de(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00710d76* pThis = (struct sUnk00710d76*) a;

	LoadLayout(pThis, b, 0x47c, saved00710d76, PART_COUNT(saved00710d76));
	return 1;
}

// FUNCTION: ISLAND2 0x0071161a
struct sUnk0041abfe* FUN_0071161a(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00710d76* pThis;
	struct sUnk00710c3e* pItem;
	unsigned int i;

	if (!c) {
		pThis = (struct sUnk00710d76*) FUN_0041c028(sizeof(struct sUnk00710d76), 1, FILE_NAME, 500);
		pThis->unk0x00.unk0x04 = &g_unk0x0090a0c0;
	}
	else
		pThis = (struct sUnk00710d76*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	for (i = 0; i < 10; i++) {
		pItem = &pThis->unk0x1c[i];
		g_unk0x05d50330 = pThis;
		pItem->unk0x00 = 0;
		pItem->unk0x04 = 0;
	}
	g_unk0x05d50334 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007116f4
int FUN_007116f4(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00710d76* pThis = (struct sUnk00710d76*) b;

	FUN_0041c050(b);
	return 1;
}
