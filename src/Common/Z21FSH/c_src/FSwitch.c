#include <float.h>
#include <math.h>
#include <string.h>

#include "Common/Z21FSH/c_hdrs/FSwitch.h"
#include "Common/Z21FSH/c_hdrs/Fishing.h"
#include "Common/Z21FSH/c_hdrs/GameLoop.h"
#include "Common/Z21FSH/c_hdrs/Init.h"
#include "Common/Z21FSH/c_hdrs/unk0081b690.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "debugbreak.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z21FSH\\c_src\\FSwitch.c"

struct sUnk0041af55 g_unk0x00949ad8 = {FUN_0080a72a, FUN_0080ac62, FUN_0080ad9f, FUN_0080ac7c, FUN_0080acfc, FUN_0080acda};
struct sUnk05d50ff0 g_unk0x05d50ff0[32];
struct sUnk0080e98a* g_unk0x05d51570;
int g_unk0x05d51574;

// FUNCTION: ISLAND2 0x0080a3c0
void FUN_0080a3c0()
{
	int i;

	for (i = 0; i < 32; i++)
		g_unk0x05d50ff0[i].unk0x00 = 0;
}

// Lets the text a blink b times. c and d are how long it is shown and hidden.
// FUNCTION: ISLAND2 0x0080a3f9
void FUN_0080a3f9(const char* a, int b, int c, int d, int e, int f)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (!g_unk0x05d50ff0[i].unk0x00) {
			strcpy(g_unk0x05d50ff0[i].unk0x04, a);
			g_unk0x05d50ff0[i].unk0x10 = c;
			g_unk0x05d50ff0[i].unk0x14 = d;
			g_unk0x05d50ff0[i].unk0x1c = b;
			g_unk0x05d50ff0[i].unk0x18 = 1;
			g_unk0x05d50ff0[i].unk0x28 = g_unk0x05d50ff0[i].unk0x10;
			g_unk0x05d50ff0[i].unk0x00 = 1;
			g_unk0x05d50ff0[i].unk0x20 = e;
			g_unk0x05d50ff0[i].unk0x24 = f;
			break;
		}
	}
}

// Draws the texts that blink.
// FUNCTION: ISLAND2 0x0080a4e3
void FUN_0080a4e3(struct sUnk0080ad16* a)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (g_unk0x05d50ff0[i].unk0x00) {
			if (g_unk0x05d50ff0[i].unk0x18) {
				FUN_00421cc4(g_unk0x05d50fd8, g_unk0x05d50ef0, g_unk0x05d50ff0[i].unk0x04, 1, 0, g_unk0x05d50ff0[i].unk0x20, g_unk0x05d50ff0[i].unk0x24, 36);
				g_unk0x05d50ff0[i].unk0x28 -= PER_FRAME(1.0f);
				if (g_unk0x05d50ff0[i].unk0x28 <= 0.0f) {
					g_unk0x05d50ff0[i].unk0x18 = 0;
					g_unk0x05d50ff0[i].unk0x28 = g_unk0x05d50ff0[i].unk0x14;
				}
			}
			else {
				g_unk0x05d50ff0[i].unk0x28 -= PER_FRAME(1.0f);
				if (g_unk0x05d50ff0[i].unk0x28 <= 0.0f) {
					g_unk0x05d50ff0[i].unk0x18 = 1;
					g_unk0x05d50ff0[i].unk0x28 = g_unk0x05d50ff0[i].unk0x10;
					g_unk0x05d50ff0[i].unk0x1c--;
					if (g_unk0x05d50ff0[i].unk0x1c <= 0)
						g_unk0x05d50ff0[i].unk0x00 = 0;
				}
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0080a690
void FUN_0080a690(struct sUnk0080ad16* a)
{
}

// FUNCTION: ISLAND2 0x0080a695
int FUN_0080a695()
{
	int state = FUN_00411495(251);

	if (g_unk0x05d51570->unk0x84 < 7 && state == 2)
		return 1;
	if (state == 1)
		return 1;
	return 0;
}

// FUNCTION: ISLAND2 0x0080a6e8
int FUN_0080a6e8()
{
	int state = FUN_00411495(88);

	if (state < 43)
		return 0;
	if (state == 43)
		return 1;
	return 2;
}

// Sends the player to the nearest place to fish when the button is pressed, or lets him walk again.
// Unused space: a word and three words that are not used, behind least and which.
// FUNCTION: ISLAND2 0x0080a72a
int FUN_0080a72a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0080ad16* pThis = (struct sUnk0080ad16*) b;
	int mode;
	struct Vector3 dummy2;
	int found;
	int i;
	struct Vector3 place;
	struct Vector3 vec;
	float inv;
	float unused2;
	float least;
	float distance;

	if (!g_unk0x05d51574) {
		g_unk0x05d51570 = (struct sUnk0080e98a*) pThis->unk0x00.unk0x10;
		g_unk0x05d51570 = (struct sUnk0080e98a*) g_unk0x05d51570->unk0x00.unk0x10;
		g_unk0x05d51574 = 1;
	}
	FUN_0080a690(pThis);
	FUN_0080a4e3(pThis);
	if (FUN_00441102())
		return 2;
	if (g_unk0x00975e80 & 64) {
		if (FUN_0080a695()) {
			if (g_unk0x05d51570->unk0x84 >= 5 || g_unk0x05d51570->unk0x84 == 1) {
				FUN_004232a3(g_unk0x00975e44[6].unk0x08, 13, 0.0f);
				mode = FUN_00411495(251);
				if (mode == 1) {
					found = 0;
					COPY_POSITION(place, a);
					g_unk0x05d51570->unk0x3c = place;
					vec.x = g_unk0x05d50ef8[0].unk0x04.x - place.x;
					vec.y = g_unk0x05d50ef8[0].unk0x04.y - place.y;
					vec.z = g_unk0x05d50ef8[0].unk0x04.z - place.z;
					least = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
					for (i = 1; i < 8; i++) {
						vec.x = g_unk0x05d50ef8[i].unk0x04.x - place.x;
						vec.y = g_unk0x05d50ef8[i].unk0x04.y - place.y;
						vec.z = g_unk0x05d50ef8[i].unk0x04.z - place.z;
						distance = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
						if (distance < least) {
							found = i;
							least = distance;
						}
					}
					g_unk0x05d51570->unk0x48 = g_unk0x05d50ef8[found].unk0x04;
					g_unk0x05d51570->unk0xe0 = found;
					g_unk0x05d51570->unk0xdc = 1;
					g_unk0x05d51570->unk0x54.x = g_unk0x05d50ef8[found].unk0x04.x - place.x;
					g_unk0x05d51570->unk0x54.y = g_unk0x05d50ef8[found].unk0x04.y - place.y;
					g_unk0x05d51570->unk0x54.z = g_unk0x05d50ef8[found].unk0x04.z - place.z;
					g_unk0x05d51570->unk0x18 = (float) sqrt(g_unk0x05d51570->unk0x54.x * g_unk0x05d51570->unk0x54.x + g_unk0x05d51570->unk0x54.y * g_unk0x05d51570->unk0x54.y + g_unk0x05d51570->unk0x54.z * g_unk0x05d51570->unk0x54.z);
					g_unk0x05d51570->unk0x84 = 2;
					g_unk0x05d51570->unk0xa8 = g_unk0x05d51570->unk0x18 / 0.8f;
					if (g_unk0x05d51570->unk0xa8 <= 0.0f)
						g_unk0x05d51570->unk0x88 = 0;
					else {
						g_unk0x05d51570->unk0x88 = 1;
						inv = 1.0f / g_unk0x05d51570->unk0xa8;
						g_unk0x05d51570->unk0x54.x *= inv;
						g_unk0x05d51570->unk0x54.y *= inv;
						g_unk0x05d51570->unk0x54.z *= inv;
					}
					COPY_ROW(vec, a->unk0x0c, 2);
					g_unk0x05d51570->unk0x20 = (float) atan2(g_unk0x05d51570->unk0x54.x, g_unk0x05d51570->unk0x54.z);
					g_unk0x05d51570->unk0x1c = (float) atan2(vec.x, vec.z);
					if (g_unk0x05d51570->unk0x20 < g_unk0x05d51570->unk0x1c)
						g_unk0x05d51570->unk0x20 += PI * 2.0f;
					g_unk0x05d51570->unk0x24 = g_unk0x05d51570->unk0x20 - g_unk0x05d51570->unk0x1c;
					if (g_unk0x05d51570->unk0x24 > PI)
						g_unk0x05d51570->unk0x24 = -(PI * 2.0f - g_unk0x05d51570->unk0x24);
					g_unk0x05d51570->unk0xac = FABS(g_unk0x05d51570->unk0x24 / 0.1f);
					g_unk0x05d51570->unk0x24 = g_unk0x05d51570->unk0x24 / g_unk0x05d51570->unk0xac;
					FUN_004114b7(251, 2);
					if (_isnan(g_unk0x05d51570->unk0x54.x))
						DEBUG_BREAK();
					if (_isnan(g_unk0x05d51570->unk0x1c))
						DEBUG_BREAK();
				}
				else if (mode == 2) {
					FUN_004232a3(g_unk0x00975e44[6].unk0x08, 58, 0.0f);
					g_unk0x05d51570->unk0x8c = 0;
					FUN_004114b7(251, 1);
				}
			}
		}
	}
	return 2;
}

// FUNCTION: ISLAND2 0x0080ac62
int FUN_0080ac62(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080ad16* pThis = (struct sUnk0080ad16*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0080ac7c
int FUN_0080ac7c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0080ad16* pThis = (struct sUnk0080ad16*) b;

	FUN_0042b080(a, b, c, d);
	if (g_unk0x05d51570->unk0x84 < 13 && g_unk0x05d51570->unk0x84 != 0)
		FUN_0081b794();
	return 1;
}

// FUNCTION: ISLAND2 0x0080acda
int FUN_0080acda(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0080ad16* pThis = (struct sUnk0080ad16*) a;

	*b = &pThis->unk0x15;
	return 0;
}

// FUNCTION: ISLAND2 0x0080acfc
int FUN_0080acfc(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0080ad16* pThis = (struct sUnk0080ad16*) a;

	return 1;
}

// FUNCTION: ISLAND2 0x0080ad16
struct sUnk0041abfe* FUN_0080ad16(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0080ad16* pThis;

	if (!c) {
		pThis = (struct sUnk0080ad16*) FUN_0041c028(sizeof(struct sUnk0080ad16), 1, FILE_NAME, 407);
		pThis->unk0x00.unk0x04 = &g_unk0x00949ad8;
	}
	else
		pThis = (struct sUnk0080ad16*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004114b7(251, 1);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0080ad9f
int FUN_0080ad9f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080ad16* pThis = (struct sUnk0080ad16*) b;

	FUN_0041c050(b);
	return 1;
}
