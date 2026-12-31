#include <math.h>

#include "Common/Z02LGI/c_hdrs/LGI_FSM.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "compiler.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "maths.h"
#include "Pizza.h"
#include "Platform.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGMFIG.h"
#include "hOLO.h"
#include "unk00411490.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\LGI_FSM.c"

int g_unk0x05d49fc8;
int g_unk0x05d49fcc[32];
int g_unk0x05d4a04c;
int g_unk0x05d4a050;
struct Matrix4 g_unk0x05d4a058;
struct Matrix4 g_unk0x05d4a098;
struct Matrix4 g_unk0x05d4a0d8[6];
struct Matrix4 g_unk0x05d4a258;
int g_unk0x05d4a298[6];
struct Matrix4 g_unk0x05d4a2b0;
struct sUnk0041af55 g_unk0x008a8448 = {FUN_0044f09d, 0, FUN_004502dc, FUN_0045005c, 0, 0};
struct sUnk008a8460 g_unk0x008a8460[34] = {
	{191, 4, 10}, {51, 5, 10}, {219, 6, 10}, {154, 10, 10}, {216, 11, 154},
	{158, 12, 154}, {139, 35, 157}, {48, 14, 10}, {71, 15, 323}, {148, 17, 23},
	{50, 18, 17}, {159, 19, 21}, {28, 20, 23}, {54, 21, 17}, {152, 22, 19},
	{204, 23, 19}, {42, 24, 23}, {208, 25, 370}, {21, 26, 370}, {212, 18, 18},
	{25, 21, 19}, {31, 20, 11}, {33, 23, 17}, {211, 27, 370}, {133, 16, 23},
	{137, 37, 10}, {140, 16, 17}, {53, 16, 18}, {57, 16, 19}, {151, 16, 10},
	{299, 40, 18}, {266, 38, 19}, {271, 39, 155}, {-1, 0, 0}
};
int g_unk0x008a85f8 = 1;
float g_unk0x008a85fc = 0.01f;

// FUNCTION: ISLAND2 0x0044e5a0
int FUN_0044e5a0(int* a, int* b, int c)
{
	struct sUnk0044406e* pOther;
	int result;

	result = 1;
	if (FUN_00441102())
		return result;
	FUN_0087b736();
	FUN_0087dca6();
	if (c < 4) {
		FUN_0087b9b0(0, 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm1.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol1.str");
	}
	else if (c <= 4) {
		if (*b == c - 1)
			FUN_0087dccc();
		FUN_004114b7(179, 100);
		FUN_0041153b(80, 9);
		FUN_0087b9b0(&g_unk0x00975e44[125], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm2.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol2.str");
	}
	else if (c <= 5) {
		FUN_0087b9b0(&g_unk0x00975e44[123], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm3.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol3.str");
	}
	else if (c <= 6) {
		FUN_0087b9b0(&g_unk0x00975e44[122], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm4.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol4.str");
	}
	else if (c <= 7) {
		*a = 31;
		result = 2;
		FUN_0087b8df(&g_unk0x00975e44[69], &g_unk0x00975e44[70], &g_unk0x00975e44[71], &g_unk0x00975e44[72]);
		FUN_0087b720("_DATA/messages/li/English/lifsm5.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol5.str");
	}
	else if (c <= 8) {
		FUN_0087b9b0(0, 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm6.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol6.str");
	}
	else if (c <= 9) {
		if (*b == c - 1)
			FUN_0087dccc();
		g_unk0x00975e44[11].unk0x60 &= ~2;
		FUN_004114b7(98, 16384);
		FUN_0087b9b0(&g_unk0x00975e44[124], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm7.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol7.str");
	}
	else if (c <= 12) {
		FUN_0041158c(98, 16384);
		FUN_0087b9b0(&g_unk0x00975e44[116], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm8.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol8.str");
	}
	else if (c <= 29) {
		FUN_0087b970(&g_unk0x00975e44[162], &g_unk0x00975e44[163], 8.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm8.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol8.str");
	}
	else if (c <= 30) {
		FUN_0087b8df(&g_unk0x00975e44[69], &g_unk0x00975e44[70], &g_unk0x00975e44[71], &g_unk0x00975e44[72]);
		FUN_0087b720("_DATA/messages/li/English/lifsm10.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol5.str");
		g_unk0x00975e44[14].unk0x60 &= ~2;
		g_unk0x00975e44[29].unk0x60 &= ~2;
	}
	else if (c <= 31) {
		if (*b == c - 1)
			FUN_0087dccc();
		FUN_0087b9b0(&g_unk0x00975e44[121], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm10.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol10.str");
		g_unk0x00975e44[14].unk0x60 &= ~2;
		g_unk0x00975e44[29].unk0x60 &= ~2;
	}
	else if (c <= 51) {
		FUN_0087b970(&g_unk0x00975e44[161], &g_unk0x00975e44[165], 8.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm10.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol9.str");
		g_unk0x00975e44[14].unk0x60 &= ~2;
		g_unk0x00975e44[29].unk0x60 &= ~2;
	}
	else if (c <= 52) {
		FUN_0087b8df(&g_unk0x00975e44[69], &g_unk0x00975e44[70], &g_unk0x00975e44[71], &g_unk0x00975e44[72]);
		FUN_0087b720("_DATA/messages/li/English/lifsm13.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol5.str");
	}
	else if (c <= 53) {
		FUN_0087b8df(&g_unk0x00975e44[69], &g_unk0x00975e44[70], &g_unk0x00975e44[71], &g_unk0x00975e44[72]);
		FUN_0087b720("_DATA/messages/li/English/lifsm13.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol5.str");
	}
	else if (c <= 54) {
		g_unk0x00975e44[112].unk0x60 |= 2;
		g_unk0x00975e44[13].unk0x60 &= ~2;
		FUN_00875cf8(g_unk0x00975e44[13].unk0x5c, 0, 0);
		g_unk0x00975e44[12].unk0x60 &= ~2;
		FUN_00875cf8(g_unk0x00975e44[12].unk0x5c, 0, 0);
		if (*b == c - 1) {
			pOther = g_unk0x00975e44[17].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 369, &g_unk0x00975e44[17]);
			pOther = g_unk0x00975e44[18].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 369, &g_unk0x00975e44[18]);
			pOther = g_unk0x00975e44[19].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 26, &g_unk0x00975e44[19]);
			pOther = g_unk0x00975e44[20].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 229, &g_unk0x00975e44[20]);
			pOther = g_unk0x00975e44[21].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 47, &g_unk0x00975e44[21]);
			pOther = g_unk0x00975e44[22].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 119, &g_unk0x00975e44[22]);
			pOther = g_unk0x00975e44[25].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 369, &g_unk0x00975e44[25]);
			pOther = g_unk0x00975e44[24].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 44, &g_unk0x00975e44[24]);
			pOther = g_unk0x00975e44[23].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 113, &g_unk0x00975e44[23]);
			pOther = g_unk0x00975e44[26].unk0x5c;
			FUN_004460cf(pOther->unk0x10, 307, &g_unk0x00975e44[26]);
		}
		FUN_0087b8df(&g_unk0x00975e44[69], &g_unk0x00975e44[70], &g_unk0x00975e44[71], &g_unk0x00975e44[72]);
		g_unk0x00975e44[32].unk0x60 &= ~2;
		FUN_0087b720("_DATA/messages/li/English/lifsm12.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol5.str");
	}
	else if (c <= 55) {
		if (*b == c - 1)
			FUN_0087dccc();
		g_unk0x00975e44[112].unk0x60 |= 2;
		g_unk0x00975e44[32].unk0x60 &= ~2;
		FUN_0087b9b0(&g_unk0x00975e44[120], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm12.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol12.str");
	}
	else if (c <= 56) {
		g_unk0x00975e44[112].unk0x60 |= 2;
		FUN_0087b9b0(0, 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm13.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol13.str");
	}
	else if (c <= 57) {
		g_unk0x00975e44[112].unk0x60 |= 2;
		FUN_0087b9b0(&g_unk0x00975e44[121], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm13.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol13.str");
	}
	else if (c <= 58) {
		g_unk0x00975e44[112].unk0x60 |= 2;
		g_unk0x00975e44[31].unk0x60 &= ~2;
		FUN_0087b9b0(&g_unk0x00975e44[115], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm14.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol14.str");
	}
	else if (c <= 61) {
		g_unk0x00975e44[112].unk0x60 |= 2;
		g_unk0x00975e44[31].unk0x60 &= ~2;
		FUN_0087b9b0(&g_unk0x00975e44[115], 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm14.str");
		FUN_0087dc90("_DATA/messages/li/English/lihol14.str");
	}
	else if (c <= 68) {
		FUN_0087b9f9(421, 16.0f);
		FUN_0087b9b0(0, 16.0f);
		FUN_0087b720("_DATA/messages/li/English/lifsm15.str");
	}
	if (c > 54 && c <= 58)
		g_unk0x00975e44[68].unk0x60 |= 2;
	else
		g_unk0x00975e44[68].unk0x60 &= ~2;
	*b = c;
	return result;
}

// FUNCTION: ISLAND2 0x0044f09d
int FUN_0044f09d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0044f09d* pThis = (struct sUnk0044f09d*) b;
	int started;
	int res;
	int var;
	int state;
	int i;

	state = FUN_00411495(88);
	i = 0;
	while (g_unk0x008a8460[i].unk0x00 > 0) {
		res = FUN_00411495(g_unk0x008a8460[i].unk0x00);
		switch (res) {
		case 1:
			FUN_00429ff0(g_unk0x05d49ee0[g_unk0x008a8460[i].unk0x04], &g_unk0x00975e44[g_unk0x008a8460[i].unk0x08].unk0x0c.x);
			FUN_004114b7(g_unk0x008a8460[i].unk0x00, 2);
			break;
		case 4:
			FUN_00429ff0(g_unk0x05d49ee0[g_unk0x008a8460[i].unk0x04], &g_unk0x00975e44[g_unk0x008a8460[i].unk0x08].unk0x0c.x);
			break;
		case 8:
			FUN_0042a0b0(g_unk0x05d49ee0[g_unk0x008a8460[i].unk0x04]);
			FUN_004114b7(g_unk0x008a8460[i].unk0x00, 2);
			break;
		}
		i++;
	}
	res = FUN_00411495(305);
	if (res) {
		struct Matrix4* pBone;
		float rate;

		rate = (float) res / 10.0f;
		pThis->unk0x18 += PER_FRAME(rate);
		pBone = FUN_00425a00(g_unk0x00975e44[165].unk0x04, 3);
		if (pBone)
			FUN_004221e4(pBone, 0.0f, pThis->unk0x18, 0.0f, pBone->x, pBone->y, pBone->z);
		pBone = FUN_00425a00(g_unk0x00975e44[157].unk0x04, 2);
		if (pBone)
			FUN_004221e4(pBone, 0.0f, pThis->unk0x18, 0.0f, pBone->x, pBone->y, pBone->z);
	}
	res = FUN_00411495(262);
	if (res) {
		switch (res) {
		case -1:
		case 1:
			pThis->unk0x28[0] = 0.0f;
			pThis->unk0x28[1] = 0.0f;
			pThis->unk0x30[0] = (float) res * -0.1f;
			pThis->unk0x30[1] = (float) res * 0.1f;
			FUN_00429ff0(g_unk0x05d49dc0, &g_unk0x00975e44[124].unk0x0c.x);
			FUN_004114b7(262, 2);
			FALLTHROUGH;
		case 2:
			for (i = 0; i < 2; i++) {
				pThis->unk0x28[i] += PER_FRAME(pThis->unk0x30[i]);
				if (fabs(pThis->unk0x28[i]) > 1.8f) {
					pThis->unk0x30[i] *= -0.5f;
					FUN_004114b7(262, 3);
				}
				FUN_004220a1(pThis->unk0x40[i], 0.0f, pThis->unk0x28[i], 0.0f);
			}
			break;
		case 3:
			for (i = 0; i < 2; i++) {
				pThis->unk0x28[i] += PER_FRAME(pThis->unk0x30[i]);
				if (fabs(pThis->unk0x28[i]) < 0.05f) {
					pThis->unk0x30[0] = 0.0f;
					pThis->unk0x30[1] = 0.0f;
					pThis->unk0x28[0] = 0.0f;
					pThis->unk0x28[1] = 0.0f;
					FUN_004114b7(262, 0);
				}
				FUN_004220a1(pThis->unk0x40[i], 0.0f, pThis->unk0x28[i], 0.0f);
			}
		}
	}
	res = FUN_00411495(287);
	if (res & 1) {
		if (pThis->unk0x48 > 0.0f) {
			struct sUnk00401b8e* pActor;

			pActor = &g_unk0x00975e44[78];
			pThis->unk0x48 -= PER_FRAME(g_unk0x008a85fc);
		}
		else
			g_unk0x00975e44[78].unk0x60 &= ~2;
	}
	res = FUN_00411495(272);
	started = 0;
	if (res) {
		if (res == 1)
			FUN_00429ff0(g_unk0x05d49e4c, &g_unk0x00975e44[11].unk0x0c.x);
		if (res & 0x1000) {
			started = 1;
			res &= ~0x1000;
			FUN_004114b7(272, res);
		}
		int n;
		int map[6];

		map[0] = 0;
		map[1] = 0;
		map[2] = 0;
		map[3] = 0;
		map[4] = 0;
		map[5] = 0;
		for (n = 0; n < 8; n++) {
			int index;
			int start;
			int mask;

			index = 0;
			start = 0;
			mask = (int) pow(2.0, n);
			switch (res & mask) {
			case 1:
				index = 11;
				start = 0;
				break;
			case 2:
				index = 23;
				start = 0;
				break;
			case 4:
				index = 17;
				start = 0;
				break;
			case 8:
				index = 18;
				start = 2;
				break;
			case 16:
				index = 22;
				start = 0;
				break;
			case 32:
				index = 10;
				start = 4;
				break;
			}
			if (index) {
				map[start] = index;
				if (res & 0x80) {
					FUN_004299c0(g_unk0x05d4a298[start], 1, 1, 1);
					FUN_004299c0(g_unk0x05d4a298[start + 1], 1, 1, 1);
				}
				else {
					switch (res & 0x7f) {
					case 1:
						FUN_004225e5(&g_unk0x05d4a2b0, &g_unk0x00975e44[11].unk0x0c, FUN_00423858(g_unk0x00975e44[11].unk0x08, 10));
						break;
					default:
						FUN_004225e5(&g_unk0x05d4a0d8[start], &g_unk0x00975e44[index].unk0x0c, FUN_00423858(g_unk0x00975e44[index].unk0x08, 5));
						FUN_004225e5(&g_unk0x05d4a0d8[start + 1], &g_unk0x00975e44[index].unk0x0c, FUN_00423858(g_unk0x00975e44[index].unk0x08, 7));
						if (started) {
							FUN_004299c0(g_unk0x05d4a298[start], 2, 1, 1);
							FUN_004299c0(g_unk0x05d4a298[start + 1], 2, 1, 1);
							FUN_004299a0(g_unk0x05d4a298[start], &g_unk0x05d4a0d8[start]);
							FUN_004299a0(g_unk0x05d4a298[start + 1], &g_unk0x05d4a0d8[start + 1]);
						}
					}
				}
			}
		}
	}
	res = FUN_00411495(254);
	if (res && res > 0 && res < g_unk0x008a85f8) {
		FUN_0042cbd0(g_unk0x05d49fcc[res]);
		FUN_004114b7(254, 0);
	}
	if (state < 7) {
		var = 296;
		res = FUN_00411495(296);
	}
	else if (state >= 61) {
		var = 13;
		res = FUN_00411495(13);
		// The way to the developers' room. In the original only a cheat opens it.
		if (PlatformRestores() && state >= 68 && !res) {
			FUN_004114b7(13, 1);
			res = 1;
		}
	}
	else {
		var = 0;
		res = 0;
	}
	if (res) {
		switch (res) {
		case 1:
			pThis->unk0x48 = 0.0f;
			FUN_004114b7(var, 2);
			break;
		case 2:
			if (pThis->unk0x48 < 1.0f) {
				g_unk0x00975e44[370].unk0x60 |= 2;
				pThis->unk0x48 += PER_FRAME(0.0333f);
				if (pThis->unk0x48 > 1.0f) {
					if (var != 13)
						FUN_004114b7(var, 0);
					else
						FUN_004114b7(var, 5);
				}
				pThis->unk0x48 = AT_MOST(pThis->unk0x48, 1.0f);
				FUN_00422342(&g_unk0x00975e44[370].unk0x0c, g_unk0x00975e44[370].unk0x4c, g_unk0x00975e44[370].unk0x50, -g_unk0x00975e44[370].unk0x54, g_unk0x00975e44[370].unk0x0c.x, g_unk0x00975e44[370].unk0x0c.y, g_unk0x00975e44[370].unk0x0c.z, pThis->unk0x48, pThis->unk0x48, pThis->unk0x48);
			}
			break;
		case 3:
			g_unk0x00975e44[370].unk0x60 &= ~2;
			FUN_004114b7(var, 0);
			break;
		}
	}
	res = FUN_00411495(265);
	if (res) {
		FUN_004225e5(&g_unk0x05d4a058, &g_unk0x00975e44[15].unk0x0c, FUN_00423858(g_unk0x00975e44[15].unk0x08, 14));
		FUN_004225e5(&g_unk0x05d4a098, &g_unk0x00975e44[15].unk0x0c, FUN_00423858(g_unk0x00975e44[15].unk0x08, 16));
		switch (res) {
		case 1:
			FUN_004299c0(g_unk0x05d4a04c, 2, 1, 1);
			FUN_004299c0(g_unk0x05d4a050, 2, 1, 1);
			FUN_004299a0(g_unk0x05d4a04c, &g_unk0x05d4a058);
			FUN_004299a0(g_unk0x05d4a050, &g_unk0x05d4a098);
			FUN_004114b7(265, 2);
			break;
		case 3:
			FUN_004299c0(g_unk0x05d4a04c, 1, 1, 1);
			FUN_004299c0(g_unk0x05d4a050, 1, 1, 1);
			FUN_004114b7(265, 0);
			break;
		}
	}
	res = FUN_00411495(255);
	started = 0;
	if (res) {
		if (res & 1) {
			started = 1;
			res &= ~1;
			FUN_004114b7(255, res);
		}
		if (res & 0x80) {
			FUN_004299c0(g_unk0x05d49fc8, 1, 1, 1);
			res &= ~0x80;
			FUN_004114b7(255, res);
		}
		else {
			int who;

			who = 0;
			switch (res) {
			case 2:
				who = 21;
				break;
			case 4:
				who = 19;
				break;
			case 8:
				who = 22;
				break;
			case 16:
				who = 20;
				break;
			case 32:
				who = 18;
				break;
			case 64:
				who = 17;
				break;
			case 256:
				who = 23;
				break;
			default:
				who = 0;
			}
			if (who && started) {
				g_unk0x05d4a258 = g_unk0x00975e44[who].unk0x0c;
				FUN_004299c0(g_unk0x05d49fc8, 2, 1, 1);
				FUN_004299a0(g_unk0x05d49fc8, &g_unk0x05d4a258);
				FUN_00429ff0(g_unk0x05d49ea4, &g_unk0x05d4a258.x);
			}
		}
	}
	res = FUN_00411495(297);
	switch (res) {
	case 1:
		g_unk0x00975e44[12].unk0x60 |= 0x10;
		g_unk0x00975e44[13].unk0x60 |= 0x10;
		g_unk0x00975e44[17].unk0x60 |= 0x10;
		g_unk0x00975e44[18].unk0x60 |= 0x10;
		break;
	case 2:
		g_unk0x00975e44[12].unk0x60 &= ~0x10;
		g_unk0x00975e44[13].unk0x60 &= ~0x10;
		g_unk0x00975e44[17].unk0x60 &= ~0x10;
		g_unk0x00975e44[18].unk0x60 &= ~0x10;
		break;
	}
	res = FUN_00411495(308);
	if (res) {
		switch (res) {
		case 1:
			pThis->unk0x20 = 0.0f;
			pThis->unk0x24 = 0.1f;
			FUN_004114b7(308, 2);
			FALLTHROUGH;
		case 2:
			pThis->unk0x20 += PER_FRAME(pThis->unk0x24);
			if ((float) fabs(pThis->unk0x20) > 1.8f) {
				pThis->unk0x24 = 0.0f;
				FUN_004114b7(308, 0);
			}
			FUN_004220a1(pThis->unk0x1c, 0.0f, pThis->unk0x20, 0.0f);
		}
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0045005c
int FUN_0045005c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0044f09d* pThis = (struct sUnk0044f09d*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00450098
struct sUnk0041abfe* FUN_00450098(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0044f09d* pThis;
	struct Vector3 dir;

	if (!c) {
		pThis = (struct sUnk0044f09d*) FUN_0041c028(sizeof(struct sUnk0044f09d), 1, FILE_NAME, 933);
		pThis->unk0x00.unk0x04 = &g_unk0x008a8448;
	}
	else
		pThis = (struct sUnk0044f09d*) c;
	pThis->unk0x00.unk0x00 = 2;
	pThis->unk0x00.unk0x0c = 1;
	pThis->unk0x00.unk0x0e = 1;
	pThis->unk0x18 = 0.0f;
	pThis->unk0x40[0] = FUN_00425a00(g_unk0x00975e44[124].unk0x04, 1);
	pThis->unk0x40[1] = FUN_00425a00(g_unk0x00975e44[124].unk0x04, 2);
	if (pThis->unk0x40[0]) {
		COPY_ROW(dir, *pThis->unk0x40[0], 2);
		pThis->unk0x28[0] = atan2(dir.x, dir.z);
	}
	if (pThis->unk0x40[1]) {
		COPY_ROW(dir, *pThis->unk0x40[1], 2);
		pThis->unk0x28[1] = atan2(dir.x, dir.z);
	}
	pThis->unk0x48 = 1.0f;
	g_unk0x00975e44[370].unk0x60 &= ~2;
	FUN_0042b150(&g_unk0x00975e44[370], 255, 2);
	pThis->unk0x1c = FUN_00425a00(g_unk0x00975e44[122].unk0x04, 1);
	COPY_ROW(dir, *pThis->unk0x1c, 2);
	pThis->unk0x20 = atan2(dir.x, dir.z);
	if (pThis->unk0x20 < -PI)
		pThis->unk0x20 += 2 * PI;
	else if (pThis->unk0x20 > PI)
		pThis->unk0x20 -= 2 * PI;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004502dc
int FUN_004502dc(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0044f09d* pThis = (struct sUnk0044f09d*) b;

	FUN_0041c050(b);
	return 1;
}
