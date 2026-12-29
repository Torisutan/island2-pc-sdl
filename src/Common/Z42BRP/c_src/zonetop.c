#include <string.h>

#include "Common/Z42BRP/c_hdrs/brickst.h"
#include "Common/Z42BRP/c_hdrs/peptop.h"
#include "Common/Z42BRP/c_hdrs/zonetop.h"
#include "Manager.h"
#include "Material2.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z42BRP\\c_src\\zonetop.c"

struct sUnk0041af55 g_unk0x0093e040 = {FUN_007d27b0, FUN_007d2dee, FUN_007d3345, FUN_007d2e08, FUN_007d2e6c, FUN_007d2e44};
int g_unk0x05d50d74;

// FUNCTION: ISLAND2 0x007d27b0
int FUN_007d27b0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007d27b0* pThis = (struct sUnk007d27b0*) b;
	int i;
	int loop;

	if (g_unk0x00979ca0)
		g_unk0x008929ac = 5.0f;
	if (g_unk0x05d50d74) {
		g_unk0x05d50d74 = 0;
		for (loop = 0; loop < 5; loop++) {
			for (i = 0; i < 5; i++) {
				if (pThis->unk0x14[loop][i]) {
					memcpy(&pThis->unk0x14[loop][i]->unk0x0c, &pThis->unk0x78[loop][i], sizeof(struct Matrix4));
					pThis->unk0x14[loop][i]->unk0x60 |= 1;
					pThis->unk0x14[loop][i]->unk0x60 |= 2;
				}
			}
		}
		pThis->unk0x71c = 0;
		pThis->unk0x720 = 0.0f;
		pThis->unk0x728 = -1;
		pThis->unk0x724 = -1;
		pThis->unk0x72c = 0.3125f;
		pThis->unk0x718 = 0;
		return 1;
	}
	for (loop = 0; loop < 4; loop++)
		pThis->unk0x708[loop]->unk0x60 = 0;
	if (!g_unk0x05d50d48 && pThis->unk0x71c < 5) {
		pThis->unk0x720 += (float) PER_FRAME(1.0);
		if (pThis->unk0x720 >= pThis->unk0x6b8) {
			for (loop = 0; loop < 5; loop++) {
				if (pThis->unk0x14[pThis->unk0x71c][loop])
					pThis->unk0x14[pThis->unk0x71c][loop]->unk0x62 = 8;
			}
			pThis->unk0x724 = pThis->unk0x71c;
			pThis->unk0x72c = 0.3125f;
			pThis->unk0x71c++;
			if (pThis->unk0x71c == 5)
				pThis->unk0x71c = 0;
			pThis->unk0x720 = 0.0f;
		}
	}
	if (pThis->unk0x724 > -1) {
		if (pThis->unk0x728 < pThis->unk0x6bc) {
			for (loop = 0; loop < 5; loop++) {
				if (pThis->unk0x14[pThis->unk0x724][loop]) {
					pThis->unk0x14[pThis->unk0x724][loop]->unk0x0c.y -= pThis->unk0x72c;
					if (pThis->unk0x14[pThis->unk0x724][loop]->unk0x62 > 0)
						pThis->unk0x14[pThis->unk0x724][loop]->unk0x62--;
				}
			}
			pThis->unk0x72c += pThis->unk0x72c / 10.0f;
			pThis->unk0x728++;
		}
		else {
			for (loop = 0; loop < 5; loop++) {
				if (pThis->unk0x14[pThis->unk0x724][loop])
					pThis->unk0x14[pThis->unk0x724][loop]->unk0x60 = 0;
			}
			pThis->unk0x728 = -1;
			pThis->unk0x724 = -1;
		}
	}
	if (FUN_00441102())
		FUN_004225e5(&g_unk0x05d50d80, &g_unk0x00975e44[91].unk0x0c, FUN_00423858(g_unk0x00975e44[91].unk0x08, 10));
	switch (FUN_00411495(251)) {
	case 2:
		FUN_004299c0(g_unk0x05d50dc0, 1, 1, 1);
		FUN_004299c0(g_unk0x05d50dc4, 1, 1, 1);
		FUN_004299c0(g_unk0x05d50dc8, 2, 1, 1);
		break;
	case 3:
		FUN_004299c0(g_unk0x05d50dc0, 1, 1, 1);
		FUN_004299c0(g_unk0x05d50dc4, 1, 1, 1);
		FUN_004299c0(g_unk0x05d50dc8, 1, 1, 1);
		break;
	}
	if (FUN_00411495(251) == 1) {
		float angle;
		float dist;

		pThis->unk0x730 -= PER_FRAME(1.0f);
		angle = 0.05235988f;
		dist = SCALED(pThis->unk0x730, angle);
		FUN_004221e4(&pThis->unk0x6c4->unk0x0c, 0.0f, dist, 0.0f, pThis->unk0x6c4->unk0x0c.x, pThis->unk0x6c4->unk0x0c.y, pThis->unk0x6c4->unk0x0c.z);
		if (pThis->unk0x730 <= 0.0f) {
			FUN_004114b7(251, 0);
			memcpy(&pThis->unk0x6c4->unk0x0c, &pThis->unk0x6c8, sizeof(struct Matrix4));
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007d2dee
int FUN_007d2dee(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007d27b0* pThis = (struct sUnk007d27b0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007d2e08
int FUN_007d2e08(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007d27b0* pThis = (struct sUnk007d27b0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007d2e44
int FUN_007d2e44(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007d27b0* pThis = (struct sUnk007d27b0*) a;

	*b = &pThis->unk0x718;
	return SAVED_SIZE(struct sUnk007d27b0, unk0x718);
}

// FUNCTION: ISLAND2 0x007d2e6c
int FUN_007d2e6c(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007d27b0* pThis = (struct sUnk007d27b0*) a;

	memcpy(&pThis->unk0x718, b, SAVED_SIZE(struct sUnk007d27b0, unk0x718));
	return 1;
}

// FUNCTION: ISLAND2 0x007d2ea8
struct sUnk0041abfe* FUN_007d2ea8(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007d27b0* pThis;
	int i;
	int loop;

	if (!c) {
		pThis = (struct sUnk007d27b0*) FUN_0041c028(sizeof(struct sUnk007d27b0), 1, FILE_NAME, 461);
		pThis->unk0x00.unk0x04 = &g_unk0x0093e040;
		pThis->unk0x14[0][0] = &g_unk0x00975e44[66];
		pThis->unk0x14[0][1] = &g_unk0x00975e44[62];
		pThis->unk0x14[0][2] = &g_unk0x00975e44[61];
		pThis->unk0x14[0][3] = &g_unk0x00975e44[60];
		pThis->unk0x14[0][4] = &g_unk0x00975e44[59];
		pThis->unk0x14[1][0] = &g_unk0x00975e44[67];
		pThis->unk0x14[1][1] = &g_unk0x00975e44[58];
		pThis->unk0x14[1][2] = &g_unk0x00975e44[57];
		pThis->unk0x14[1][3] = &g_unk0x00975e44[56];
		pThis->unk0x14[1][4] = &g_unk0x00975e44[55];
		pThis->unk0x14[2][0] = &g_unk0x00975e44[68];
		pThis->unk0x14[2][1] = &g_unk0x00975e44[54];
		pThis->unk0x14[2][2] = &g_unk0x00975e44[53];
		pThis->unk0x14[2][3] = &g_unk0x00975e44[52];
		pThis->unk0x14[2][4] = &g_unk0x00975e44[51];
		pThis->unk0x14[3][0] = &g_unk0x00975e44[63];
		pThis->unk0x14[3][1] = &g_unk0x00975e44[50];
		pThis->unk0x14[3][2] = &g_unk0x00975e44[49];
		pThis->unk0x14[3][3] = &g_unk0x00975e44[48];
		pThis->unk0x14[3][4] = &g_unk0x00975e44[47];
		pThis->unk0x14[4][0] = &g_unk0x00975e44[64];
		pThis->unk0x14[4][1] = &g_unk0x00975e44[45];
		pThis->unk0x14[4][2] = &g_unk0x00975e44[44];
		pThis->unk0x14[4][3] = &g_unk0x00975e44[43];
		pThis->unk0x14[4][4] = &g_unk0x00975e44[42];
		for (loop = 0; loop < 5; loop++) {
			for (i = 0; i < 5; i++) {
				if (pThis->unk0x14[loop][i])
					memcpy(&pThis->unk0x78[loop][i], &pThis->unk0x14[loop][i]->unk0x0c, sizeof(struct Matrix4));
			}
		}
		pThis->unk0x6c0 = pThis->unk0x14[0][1]->unk0x0c.y;
		pThis->unk0x6c4 = &g_unk0x00975e44[71];
		memcpy(&pThis->unk0x6c8, &pThis->unk0x6c4->unk0x0c, sizeof(struct Matrix4));
		pThis->unk0x708[0] = &g_unk0x00975e44[10];
		pThis->unk0x708[1] = &g_unk0x00975e44[11];
		pThis->unk0x708[2] = &g_unk0x00975e44[13];
		pThis->unk0x708[3] = &g_unk0x00975e44[12];
	}
	else {
		pThis = (struct sUnk007d27b0*) c;
		for (loop = 0; loop < 5; loop++) {
			for (i = 0; i < 5; i++) {
				if (pThis->unk0x14[loop][i])
					memcpy(&pThis->unk0x14[loop][i]->unk0x0c, &pThis->unk0x78[loop][i], sizeof(struct Matrix4));
			}
		}
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x71c = 0;
	pThis->unk0x720 = 0.0f;
	pThis->unk0x6b8 = 300.0f;
	pThis->unk0x6bc = 60;
	pThis->unk0x728 = -1;
	pThis->unk0x724 = -1;
	pThis->unk0x72c = 0.3125f;
	FUN_004221e4(&pThis->unk0x6c4->unk0x0c, 0.0f, PI / 2, 0.0f, pThis->unk0x6c4->unk0x0c.x, pThis->unk0x6c4->unk0x0c.y, pThis->unk0x6c4->unk0x0c.z);
	pThis->unk0x718 = 0;
	g_unk0x05d50d74 = 0;
	pThis->unk0x730 = 30.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007d3345
int FUN_007d3345(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007d27b0* pThis = (struct sUnk007d27b0*) b;

	FUN_0041c050(b);
	return 1;
}
