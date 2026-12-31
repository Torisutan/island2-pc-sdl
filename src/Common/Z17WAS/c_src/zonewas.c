#include <stdio.h>
#include <string.h>

#include "Restored.h"
#include "Common/Z17WAS/c_hdrs/pepwas.h"
#include "Common/Z17WAS/c_hdrs/unk007c4fb0.h"
#include "Common/Z17WAS/c_hdrs/zonewas.h"
#include "DrawHUD.h"
#include "FileLayout.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00412d60.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z17WAS\\c_src\\zonewas.c"

int g_unk0x05d50c1c;
int g_unk0x05d50c20;
int g_unk0x05d50c24;
struct sUnk0041af55 g_unk0x0093c550 = {FUN_007c54e0, FUN_007c68da, FUN_007c6fc8, FUN_007c68f4, FUN_007c6958, FUN_007c6930};

// Unused space: 20 bytes, here step, n, iLoop, loop and count.
// FUNCTION: ISLAND2 0x007c54e0
int FUN_007c54e0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007c54e0* pThis = (struct sUnk007c54e0*) b;
	int step;
	int n;
	float now;
	int iLoop;
	int status;
	float distSq;
	int index;
	int k;
	char buffer[16];
	int frame;
	float rate;
	int loop;
	int count;
	struct sUnk00401b8e* pOther;

	distSq = PER_FRAME(1.0f);
	FUN_0042a1a0(g_unk0x05d50bb0);
	now = pThis->unk0xc4;
	if (pThis->unk0xc0 > 0.0f) {
		int time = (int) pThis->unk0xc0 / 30;

		if (time <= pThis->unk0x134) {
			pThis->unk0x134--;
			if (time > 12)
				FUN_0042a1a0(g_unk0x05d50be0);
			else if (time > 8)
				FUN_0042a1a0(g_unk0x05d50bdc);
			else if (time > 0)
				FUN_0042a1a0(g_unk0x05d50bb4);
			else
				FUN_0042a1a0(g_unk0x05d50ba8);
		}
		pThis->unk0xc0 -= distSq;
		pThis->unk0xc4 += distSq;
	}
	else {
		g_unk0x05d50c1c = 1;
		g_unk0x05d50c24 = pThis->unk0x11c;
		g_unk0x05d50c20 = pThis->unk0x110;
		if (g_unk0x05d50c24 > 100)
			FUN_004232a3(g_unk0x00975e44[0].unk0x08, 2, 0.0f);
		else
			FUN_004232a3(g_unk0x00975e44[0].unk0x08, 5, 0.0f);
		for (k = 0; k < 4; k++) {
			pThis->unk0x14[k]->unk0x0c.y = -0.4f;
			FUN_004221e4(&pThis->unk0x24[k]->unk0x0c, 0.0f, 0.0f, 0.0f, pThis->unk0x24[k]->unk0x0c.x, pThis->unk0x80, pThis->unk0x24[k]->unk0x0c.z);
		}
	}
	if (pThis->unk0xf8) {
		int seconds = (int) (pThis->unk0xc0 / 30.0f);

		sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%02d:%02d", seconds / 60, seconds % 60);
	}
	else
		g_unk0x05d3fde0.unk0x4c.unk0x04[0] = 0;
	sprintf(buffer, "%d", pThis->unk0x11c);
	FUN_00421cc4(0, g_unk0x05d50b94, buffer, 1, 0, 320, 400, 28);
	sprintf(g_unk0x05d3fde0.unk0x0c.unk0x04, "%d", pThis->unk0x110);
	sprintf(g_unk0x05d3fde0.unk0x30.unk0x04, "%d", pThis->unk0x114);
	if (pThis->unk0xc0 < 480.0f)
		pThis->unk0x108 = 15.0f;
	else if (pThis->unk0xc0 < 930.0f)
		pThis->unk0x108 = 19.0f;
	else if (pThis->unk0xc0 < 1830.0f)
		pThis->unk0x108 = 24.0f;
	index = 0;
	for (k = 0; k < 4; k++) {
		if (pThis->unk0xc8[k]) {
			index++;
			switch (pThis->unk0xc8[k]) {
			case 1:
				pThis->unk0xe8[k] += PER_FRAME(DIVIDED(pThis->unk0x74, pThis->unk0xfc));
				pThis->unk0x118 = pThis->unk0xc4;
				if (pThis->unk0x78 + pThis->unk0x74 - 0.8f <= pThis->unk0xe8[k]) {
					pThis->unk0xe8[k] = pThis->unk0x78 + pThis->unk0x74 - 0.8f;
					pThis->unk0xc8[k] = 2;
					pThis->unk0xd8[k] = now;
					pThis->unk0x120[k] = now;
					switch (k) {
					case 1:
						FUN_0042a1a0(g_unk0x05d50c0c);
						break;
					case 2:
						FUN_0042a1a0(g_unk0x05d50c08);
						break;
					case 3:
						FUN_0042a1a0(g_unk0x05d50c14);
						break;
					case 0:
						FUN_0042a1a0(g_unk0x05d50c10);
						break;
					}
				}
				pThis->unk0x14[k]->unk0x0c.y = pThis->unk0xe8[k];
				if (pThis->unk0x10c == k) {
					if (pThis->unk0x24[k]->unk0x0c.y < pThis->unk0xe8[k] + pThis->unk0x7c + 0.75f)
						pThis->unk0x24[k]->unk0x0c.y = pThis->unk0xe8[k] + pThis->unk0x7c + 0.75f;
				}
				else if (pThis->unk0x24[k]->unk0x0c.y < pThis->unk0xe8[k] + pThis->unk0x7c)
					pThis->unk0x24[k]->unk0x0c.y = pThis->unk0xe8[k] + pThis->unk0x7c;
				break;
			case 3:
				pThis->unk0xe8[k] -= PER_FRAME(DIVIDED(pThis->unk0x74, pThis->unk0x100));
				pThis->unk0x14[k]->unk0x0c.y = pThis->unk0xe8[k];
				if (pThis->unk0xe8[k] <= pThis->unk0x78) {
					pThis->unk0xe8[k] = -0.4f;
					pThis->unk0xc8[k] = 0;
					pThis->unk0x14[k]->unk0x60 = 0;
					if (pThis->unk0x10c == k) {
						pThis->unk0x60->unk0x60 = 0;
						pThis->unk0x10c = -1;
						if (!pThis->unk0xd0[k]) {
							static const char* const lines[] = {"ADSGWS05"};

							RestoredSay(g_unk0x05d50b98, lines, 1);
							pThis->unk0x11c -= 300;
							if (pThis->unk0x11c < 0)
								pThis->unk0x11c = 0;
						}
					}
					pThis->unk0xd0[k] = 0;
				}
				if (pThis->unk0xe8[k] + pThis->unk0x7c < pThis->unk0x24[k]->unk0x0c.y) {
					pThis->unk0x24[k]->unk0x0c.y = pThis->unk0xe8[k] + pThis->unk0x7c;
					if (pThis->unk0x24[k]->unk0x0c.y < pThis->unk0x80)
						pThis->unk0x24[k]->unk0x0c.y = pThis->unk0x80;
				}
				break;
			case 2:
				if (now - pThis->unk0xd8[k] > pThis->unk0x104 && !pThis->unk0x13c) {
					pThis->unk0xc8[k] = 3;
					pThis->unk0x24[k]->unk0x0c.x = pThis->unk0x14[k]->unk0x0c.x;
					pThis->unk0x24[k]->unk0x0c.z = pThis->unk0x14[k]->unk0x0c.z;
					FUN_004221e4(&pThis->unk0x24[k]->unk0x0c, 0.0f, 0.0f, 0.0f, pThis->unk0x24[k]->unk0x0c.x, pThis->unk0x24[k]->unk0x0c.y, pThis->unk0x24[k]->unk0x0c.z);
				}
				else {
					struct Vector3 pos;
					struct Vector3 dir;
					struct Matrix4* matrix;

					FUN_0042336a(pThis->unk0x14[k]->unk0x08, 1.0f);
					matrix = FUN_00423858(pThis->unk0x14[k]->unk0x08, 10);
					FUN_00422c0b(&pThis->unk0x24[k]->unk0x0c, &pThis->unk0x14[k]->unk0x0c);
					COPY_VECTOR(dir, *matrix);
					FUN_00422772(&pos, &pThis->unk0x24[k]->unk0x0c, &dir);
					if (pThis->unk0x10c == k)
						pos.y += 0.75f;
					COPY_VECTOR(pThis->unk0x24[k]->unk0x0c, pos);
				}
				break;
			}
			if (pThis->unk0x10c != -1) {
				pThis->unk0x60->unk0x0c.x = pThis->unk0x14[pThis->unk0x10c]->unk0x0c.x;
				pThis->unk0x60->unk0x0c.y = pThis->unk0x14[pThis->unk0x10c]->unk0x0c.y + pThis->unk0x7c + 0.1f;
				pThis->unk0x60->unk0x0c.z = pThis->unk0x14[pThis->unk0x10c]->unk0x0c.z;
			}
		}
	}
	if (index < 3 && pThis->unk0x118 + pThis->unk0x108 < pThis->unk0xc4) {
		do {
			k = (int) FUN_004209ae(FUN_0041df61()) % 4;
		} while (pThis->unk0xc8[k]);
		if (pThis->unk0x131) {
			FUN_0042a1a0(g_unk0x05d50bbc);
			pThis->unk0x131 = 0;
		}
		pThis->unk0xc8[k] = 1;
		pThis->unk0xd0[k] = 0;
		pThis->unk0x14[k]->unk0x60 |= 1;
		pThis->unk0x14[k]->unk0x60 |= 2;
		pThis->unk0x14[k]->unk0x0c.y = pThis->unk0xe8[k];
		switch (k) {
		case 1:
			FUN_0042a1a0(g_unk0x05d50bb8);
			break;
		case 2:
			FUN_0042a1a0(g_unk0x05d50bc8);
			break;
		case 3:
			FUN_0042a1a0(g_unk0x05d50bcc);
			break;
		case 0:
			FUN_0042a1a0(g_unk0x05d50bc0);
			break;
		}
		if (pThis->unk0x10c == -1) {
			status = (int) FUN_004209ae(FUN_0041df61()) % 3;
			if (!status) {
				pThis->unk0x10c = k;
				pThis->unk0x60->unk0x60 |= 1;
				pThis->unk0x60->unk0x60 |= 2;
			}
		}
	}
	rate = FUN_0042333f(g_unk0x00975e44[0].unk0x08);
	if (rate >= 2.0f && !pThis->unk0x138 && g_unk0x0093c600 != 1) {
		pThis->unk0x138 = 1;
		switch (g_unk0x0093c600) {
		case 12:
			index = 0;
			break;
		case 11:
			index = 1;
			break;
		case 3:
			index = 2;
			break;
		case 4:
			index = 3;
			break;
		case 9:
			index = 0;
			break;
		case 8:
			index = 1;
			break;
		case 6:
			index = 2;
			break;
		case 7:
			index = 3;
			break;
		default:
			index = -1;
			break;
		}
		if (index != -1 && pThis->unk0xc8[index] && pThis->unk0xc8[index] != 1 && pThis->unk0xc8[index] != 3) {
			switch (index) {
			case 1:
				FUN_0042a1a0(g_unk0x05d50ba4);
				break;
			case 2:
				FUN_0042a1a0(g_unk0x05d50b9c);
				break;
			case 3:
				FUN_0042a1a0(g_unk0x05d50ba0);
				break;
			case 0:
				FUN_0042a1a0(g_unk0x05d50bac);
				break;
			}
			if (pThis->unk0x10c == index) {
				if (g_unk0x0093c600 == 9 || g_unk0x0093c600 == 8 || g_unk0x0093c600 == 6 || g_unk0x0093c600 == 7) {
					pThis->unk0x110++;
					pThis->unk0x114++;
					pThis->unk0x11c += 300;
					pThis->unk0xf9 = 1;
					pThis->unk0x130 = 8;
					if (pThis->unk0x11c > 10000)
						pThis->unk0x11c = 10000;
					RestoredMessage(g_unk0x05d50b98, g_unk0x05d50b94, "WAS3", 360, 20);
					FUN_0042a1a0(g_unk0x05d50be4);
					pThis->unk0xd0[index] = 2;
					pThis->unk0x60->unk0x60 = 0;
				}
			}
			else if (g_unk0x0093c600 == 12 || g_unk0x0093c600 == 11 || g_unk0x0093c600 == 3 || g_unk0x0093c600 == 4) {
				RestoredMessage(g_unk0x05d50b98, g_unk0x05d50b94, "WAS1", 360, 20);
				pThis->unk0x11c += 70;
				if (pThis->unk0x11c > 10000)
					pThis->unk0x11c = 10000;
				pThis->unk0x114++;
				pThis->unk0xd0[index] = 1;
				pThis->unk0xf9 = 1;
				pThis->unk0x130 = 8;
				pThis->unk0x13c = 1;
				FUN_004232a3(pThis->unk0x14[index]->unk0x08, 1, 0.0f);
			}
		}
		else if (index != -1)
			RestoredMessage(g_unk0x05d50b98, g_unk0x05d50b94, "WAS2", 360, 20);
	}
	else if (rate < 2.0f)
		pThis->unk0x138 = 0;
	pOther = 0;
	for (k = 0; k < 4; k++) {
		index = -1;
		if (pThis->unk0xd0[k] == 1) {
			index = k;
			break;
		}
	}
	if (index >= 0) {
		frame = (int) FUN_0042333f(g_unk0x00975e44[0].unk0x08);
		if (FUN_0042332b(g_unk0x00975e44[0].unk0x08) != 10 && FUN_0042332b(g_unk0x00975e44[0].unk0x08) != 1 && frame < 11) {
			FUN_0042324d(pThis->unk0x14[index]->unk0x08, frame - 1);
			if (frame > 1 && frame <= 8) {
				pThis->unk0xb0[index]->unk0x60 = 0;
				pOther = pThis->unk0x44[frame - 2];
				memcpy(&pOther->unk0x0c, &pThis->unk0xb0[index]->unk0x0c, sizeof(struct Matrix4));
				pThis->unk0xb0[index] = pOther;
				pThis->unk0xb0[index]->unk0x60 |= 1;
				pThis->unk0xb0[index]->unk0x60 |= 2;
			}
		}
		else {
			pThis->unk0x13c = 0;
			pThis->unk0xd0[index] = 0;
			pThis->unk0xe8[index] = -0.4f;
			pThis->unk0xc8[index] = 0;
			pThis->unk0x14[index]->unk0x60 = 0;
			pThis->unk0x24[index]->unk0x0c.y = pThis->unk0x80;
			pThis->unk0x24[index]->unk0x0c.x = pThis->unk0x14[index]->unk0x0c.x;
			pThis->unk0x24[index]->unk0x0c.z = pThis->unk0x14[index]->unk0x0c.z;
			FUN_004232a3(pThis->unk0x14[index]->unk0x08, 3, 0.0f);
			pThis->unk0xb0[index]->unk0x60 = 0;
			pThis->unk0xb0[index] = pThis->unk0x34[index];
			pThis->unk0xb0[index]->unk0x60 |= 1;
			pThis->unk0xb0[index]->unk0x60 |= 2;
		}
	}
	if (pThis->unk0x110 >= 4 && !pThis->unk0x140 && FUN_0042336a(g_unk0x00975e44[5].unk0x08, 1.0f))
		pThis->unk0x140 = 1;
	if (pThis->unk0x110 >= 8 && pThis->unk0x140 == 1 && FUN_0042336a(g_unk0x00975e44[6].unk0x08, 1.0f))
		pThis->unk0x140 = 2;
	if (pThis->unk0x110 >= 12 && pThis->unk0x140 == 2 && FUN_0042336a(g_unk0x00975e44[5].unk0x08, 1.0f))
		pThis->unk0x140 = 3;
	if (pThis->unk0x110 >= 16 && pThis->unk0x140 == 3 && FUN_0042336a(g_unk0x00975e44[6].unk0x08, 1.0f))
		pThis->unk0x140 = 4;
	if (pThis->unk0x110 >= 20 && pThis->unk0x140 == 4 && FUN_0042336a(g_unk0x00975e44[5].unk0x08, 1.0f))
		pThis->unk0x140 = 5;
	if (pThis->unk0x110 >= 24 && pThis->unk0x140 == 5 && FUN_0042336a(g_unk0x00975e44[6].unk0x08, 1.0f))
		pThis->unk0x140 = 6;
	if (pThis->unk0x110 >= 28 && pThis->unk0x140 == 6 && FUN_0042336a(g_unk0x00975e44[5].unk0x08, 1.0f))
		pThis->unk0x140 = 7;
	if (pThis->unk0x110 >= 32 && pThis->unk0x140 == 7 && FUN_0042336a(g_unk0x00975e44[6].unk0x08, 1.0f))
		pThis->unk0x140 = 8;
	if (pThis->unk0x130 > 0) {
		int kind = pThis->unk0xf9 * 24;

		kind -= kind / (pThis->unk0xf9 * 8) * ((pThis->unk0xf9 * 8) - pThis->unk0x130);
		pThis->unk0x130--;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007c68da
int FUN_007c68da(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007c54e0* pThis = (struct sUnk007c54e0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007c68f4
int FUN_007c68f4(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007c54e0* pThis = (struct sUnk007c54e0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved007c54e0[] = {
	FILE_POINTER(0xb0, struct sUnk007c54e0, unk0xb0[0]),
	FILE_POINTER(0xb4, struct sUnk007c54e0, unk0xb0[1]),
	FILE_POINTER(0xb8, struct sUnk007c54e0, unk0xb0[2]),
	FILE_POINTER(0xbc, struct sUnk007c54e0, unk0xb0[3])
};

// FUNCTION: ISLAND2 0x007c6930
int FUN_007c6930(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007c54e0* pThis = (struct sUnk007c54e0*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x154, saved007c54e0, PART_COUNT(saved007c54e0));
}

// FUNCTION: ISLAND2 0x007c6958
int FUN_007c6958(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007c54e0* pThis = (struct sUnk007c54e0*) a;

	LoadLayout(pThis, b, 0x154, saved007c54e0, PART_COUNT(saved007c54e0));
	return 1;
}

// Unused space: 8 bytes, here j and i.
// FUNCTION: ISLAND2 0x007c6997
struct sUnk0041abfe* FUN_007c6997(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007c54e0* pThis;
	int j;
	int i;
	int loop;

	if (!c) {
		pThis = (struct sUnk007c54e0*) FUN_0041c028(sizeof(struct sUnk007c54e0), 1, FILE_NAME, 943);
		pThis->unk0x00.unk0x04 = &g_unk0x0093c550;
		pThis->unk0x64 = 60;
		pThis->unk0x66 = 60;
		pThis->unk0xf8 = 1;
		pThis->unk0x68 = 320;
		pThis->unk0x6a = 400;
		pThis->unk0x6c = 400;
		pThis->unk0x6e = 60;
		pThis->unk0xa0[0] = 0.0f;
		pThis->unk0xa0[1] = 3.0f;
		pThis->unk0xa0[2] = 6.0f;
		pThis->unk0xa0[3] = 7.0f;
		pThis->unk0x144 = FUN_00429900("wasfire.par", &g_unk0x00975e44[22].unk0x0c, -7.77f, 8.5f, 6.827f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		pThis->unk0x148 = FUN_00429900("wasfire.par", &g_unk0x00975e44[22].unk0x0c, 7.787f, 8.5f, 6.779f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		pThis->unk0x14c = FUN_00429900("wasfire.par", &g_unk0x00975e44[22].unk0x0c, 6.88f, 6.5f, -8.414f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		pThis->unk0x150 = FUN_00429900("wasfire.par", &g_unk0x00975e44[22].unk0x0c, -6.88f, 6.5f, -8.414f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		pThis->unk0x14[1] = &g_unk0x00975e44[1];
		pThis->unk0x14[1]->unk0x60 = 0;
		pThis->unk0x14[0] = &g_unk0x00975e44[2];
		pThis->unk0x14[0]->unk0x60 = 0;
		pThis->unk0x14[3] = &g_unk0x00975e44[3];
		pThis->unk0x14[3]->unk0x60 = 0;
		pThis->unk0x14[2] = &g_unk0x00975e44[4];
		pThis->unk0x14[2]->unk0x60 = 0;
		pThis->unk0x24[0] = &g_unk0x00975e44[38];
		pThis->unk0x24[1] = &g_unk0x00975e44[40];
		pThis->unk0x24[2] = &g_unk0x00975e44[42];
		pThis->unk0x24[3] = &g_unk0x00975e44[36];
		pThis->unk0xb0[0] = &g_unk0x00975e44[35];
		pThis->unk0xb0[1] = &g_unk0x00975e44[41];
		pThis->unk0xb0[2] = &g_unk0x00975e44[39];
		pThis->unk0xb0[3] = &g_unk0x00975e44[37];
		pThis->unk0x34[0] = &g_unk0x00975e44[35];
		pThis->unk0x34[1] = &g_unk0x00975e44[41];
		pThis->unk0x34[2] = &g_unk0x00975e44[39];
		pThis->unk0x34[3] = &g_unk0x00975e44[37];
		pThis->unk0x44[0] = &g_unk0x00975e44[7];
		pThis->unk0x44[1] = &g_unk0x00975e44[8];
		pThis->unk0x44[2] = &g_unk0x00975e44[9];
		pThis->unk0x44[3] = &g_unk0x00975e44[10];
		pThis->unk0x44[4] = &g_unk0x00975e44[11];
		pThis->unk0x44[5] = &g_unk0x00975e44[12];
		pThis->unk0x44[6] = &g_unk0x00975e44[13];
		pThis->unk0x60 = &g_unk0x00975e44[34];
		pThis->unk0x80 = pThis->unk0x24[0]->unk0x0c.y;
		pThis->unk0x84 = 2.0f;
	}
	else
		pThis = (struct sUnk007c54e0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x100 = 9.0f;
	pThis->unk0x104 = 48.0f;
	pThis->unk0xfc = 6.0f;
	pThis->unk0x108 = 30.0f;
	pThis->unk0x118 = -1.0f;
	pThis->unk0x60->unk0x60 = 0;
	pThis->unk0x60->unk0x62 = 32;
	pThis->unk0x10c = -1;
	pThis->unk0x74 = 2.664f;
	pThis->unk0x78 = -0.4f;
	pThis->unk0x7c = 2.264f;
	for (loop = 0; loop < 4; loop++) {
		pThis->unk0xc8[loop] = 0;
		pThis->unk0xd0[loop] = 0;
		pThis->unk0xe8[loop] = pThis->unk0x78;
		pThis->unk0x24[loop]->unk0x0c.y = pThis->unk0x80;
		pThis->unk0x14[loop]->unk0x0c.y = pThis->unk0xe8[loop];
	}
	pThis->unk0x13c = 0;
	pThis->unk0x140 = 0;
	pThis->unk0x110 = 0;
	pThis->unk0x114 = 0;
	pThis->unk0x11c = 0;
	pThis->unk0x138 = 0;
	g_unk0x05d50c1c = 0;
	pThis->unk0xc0 = 2700.0f;
	pThis->unk0x70 = 2700.0f;
	pThis->unk0xc4 = 0.0f;
	pThis->unk0x134 = 16;
	FUN_004232a3(g_unk0x00975e44[1].unk0x08, 3, 0.0f);
	FUN_004232a3(g_unk0x00975e44[2].unk0x08, 3, 3.0f);
	FUN_004232a3(g_unk0x00975e44[3].unk0x08, 3, 7.0f);
	FUN_004232a3(g_unk0x00975e44[4].unk0x08, 3, 6.0f);
	FUN_004232a3(g_unk0x00975e44[5].unk0x08, 13, 0.0f);
	FUN_004232a3(g_unk0x00975e44[6].unk0x08, 14, 0.0f);
	pThis->unk0x131 = 1;
	pThis->unk0xf9 = 0;
	pThis->unk0x130 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007c6fc8
int FUN_007c6fc8(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007c54e0* pThis = (struct sUnk007c54e0*) b;

	FUN_0042a1b0(g_unk0x05d50bb0);
	FUN_0041c050(b);
	return 1;
}
