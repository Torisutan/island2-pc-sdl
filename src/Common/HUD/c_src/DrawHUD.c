#include <math.h>
#include <stdio.h>
#include <string.h>

#include "DrawHUD.h"
#include "FileLayout.h"
#include "GSMS_TXT.h"
#include "Platform.h"
#include "maths.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00404210.h"
#include "unk0040a640.h"
#include "unk00412d60.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00448250.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\HUD\\c_src\\DrawHUD.c"

// Draws what stands on the screen during the game, and keeps the list of those that follow waypoints.

// A place on a screen of 800 by 600.
#define SCREEN_X(x) ((int) ((x) * g_unk0x05d3fdd4 / 800.0f))
#define SCREEN_Y(y) ((int) ((y) * g_unk0x05d4026c / 600.0f))
// Not in the original: what stands at the left or right edge does so in a wide picture, too.
#define EDGE_X(x) (SCREEN_X(x) + ((x) < 400 ? -1 : 1) * PlatformSide((int) g_unk0x05d3fdd4))

// GLOBAL: ISLAND2 0x008a825c
int g_unk0x008a825c = 640;
// GLOBAL: ISLAND2 0x008a8260
int g_unk0x008a8260 = 480;

// The bars at the top and at the bottom of the screen: what they do, and which kind.
// GLOBAL: ISLAND2 0x05d3fd88
int g_unk0x05d3fd88;
// GLOBAL: ISLAND2 0x05d3fd8c
int g_unk0x05d3fd8c;
// GLOBAL: ISLAND2 0x05d3fd90
int g_unk0x05d3fd90;
// GLOBAL: ISLAND2 0x05d3fd94
struct sUnk00424245 g_unk0x05d3fd94;
// GLOBAL: ISLAND2 0x05d3fda4
struct sUnk00424245 g_unk0x05d3fda4;
// GLOBAL: ISLAND2 0x05d3fdb4
float g_unk0x05d3fdb4;
// GLOBAL: ISLAND2 0x05d3fdb8
float g_unk0x05d3fdb8;
// GLOBAL: ISLAND2 0x05d3fdbc
float g_unk0x05d3fdbc;
// GLOBAL: ISLAND2 0x05d3fdc0
float g_unk0x05d3fdc0;
// GLOBAL: ISLAND2 0x05d3fdc4
struct sUnk0040e260 g_unk0x05d3fdc4;
// GLOBAL: ISLAND2 0x05d3fdcc
int g_unk0x05d3fdcc;
// GLOBAL: ISLAND2 0x05d3fdd0
float g_unk0x05d3fdd0;
// GLOBAL: ISLAND2 0x05d3fdd4
float g_unk0x05d3fdd4;
int g_unk0x05d3fdd8;
// GLOBAL: ISLAND2 0x05d3fddc
int g_unk0x05d3fddc;
struct sUnk00445342 g_unk0x05d3fde0;
// GLOBAL: ISLAND2 0x05d4026c
float g_unk0x05d4026c;
struct sUnk05d40270 g_unk0x05d40270[60];
int g_unk0x05d42160;
// GLOBAL: ISLAND2 0x05d42168
char g_unk0x05d42168[5];
// GLOBAL: ISLAND2 0x05d42170
char g_unk0x05d42170[5];
struct sUnk05d42178 g_unk0x05d42178[4];

// FUNCTION: ISLAND2 0x004450c0
void FUN_004450c0(int a)
{
	g_unk0x05d3fd8c = a;
	g_unk0x05d3fd88 = 1;
}

// FUNCTION: ISLAND2 0x004450d7
int FUN_004450d7()
{
	return g_unk0x05d3fd8c;
}

// FUNCTION: ISLAND2 0x004450e1
void FUN_004450e1()
{
	switch (g_unk0x05d3fd88) {
	case 0:
		return;
	case 1:
		FUN_00445118();
		break;
	case 2:
		FUN_00445211();
		break;
	}
	FUN_00445311();
}

// FUNCTION: ISLAND2 0x00445118
void FUN_00445118()
{
	float a;
	float b;
	float c;

	switch (g_unk0x05d3fd8c) {
	case 0:
		g_unk0x05d3fd88 = 0;
		break;
	case 1:
	case 2:
		FUN_0040a6b0(&a, &b, &c);
		g_unk0x05d3fdc0 = b * 0.4375f * 0.5f;
		g_unk0x05d3fd90 = g_unk0x05d3fd8c;
		g_unk0x05d3fdb4 = 0.0f;
		g_unk0x05d3fd94.unk0x00 = 0;
		g_unk0x05d3fd94.unk0x08 = (int) a;
		g_unk0x05d3fd94.unk0x04 = 0;
		g_unk0x05d3fda4.unk0x00 = 0;
		g_unk0x05d3fda4.unk0x08 = (int) a;
		g_unk0x05d3fda4.unk0x0c = (int) b;
		g_unk0x05d3fdbc = b;
		g_unk0x05d3fdc4.unk0x00 = g_unk0x05d3fdcc;
		g_unk0x05d3fdc4.unk0x04 = 0;
		g_unk0x05d3fdb8 = g_unk0x05d3fdbc / 30.0f;
		g_unk0x05d3fd88 = 2;
		break;
	}
}

// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x00445211
void FUN_00445211()
{
	int old = FUN_0040a6a0();

	switch (g_unk0x05d3fd8c) {
	case 1:
	case 2:
		g_unk0x05d3fdb4 += g_unk0x05d3fdb8 * g_unk0x008a0850;
		if ((int) g_unk0x05d3fdb4 >= g_unk0x05d3fdc0) {
			g_unk0x05d3fdb4 = g_unk0x05d3fdc0 * 1.0f;
			g_unk0x05d3fdb8 = 0.0f;
		}
		g_unk0x05d3fd94.unk0x0c = (int) g_unk0x05d3fdb4;
		g_unk0x05d3fda4.unk0x04 = (int) g_unk0x05d3fdbc - (int) g_unk0x05d3fdb4;
		FUN_0040a640(0);
		if (g_unk0x05d3fd8c == 1)
			FUN_00423e67(&g_unk0x05d3fd94, 0xff000000, &g_unk0x05d3fdc4);
		FUN_00423e67(&g_unk0x05d3fda4, 0xff000000, &g_unk0x05d3fdc4);
		break;
	}
	FUN_0040a640(old);
}

// FUNCTION: ISLAND2 0x00445311
void FUN_00445311()
{
}

// Unused space: 28 bytes, here text.
// FUNCTION: ISLAND2 0x00445316
void FUN_00445316()
{
	struct sUnk004456b5 text;
}

// FUNCTION: ISLAND2 0x00445320
void FUN_00445320()
{
	FUN_00424897(g_unk0x05d3fdd8);
	FUN_00424897(g_unk0x05d3fddc);
}

// FUNCTION: ISLAND2 0x00445342
void FUN_00445342()
{
	int before;
	char path[260];
	int w;
	int h;
	int i;
	int* numbers;
	int after;

	FUN_0041df20(&g_unk0x008a825c, &g_unk0x008a8260, &h, &w);
	FUN_004450c0(0);
	memset(&g_unk0x05d3fde0, 0, sizeof(g_unk0x05d3fde0));
	g_unk0x05d3fde0.unk0x04.unk0x00 = -1;
	g_unk0x05d3fde0.unk0x28.unk0x00 = -1;
	g_unk0x05d3fde0.unk0x45c.unk0x00 = 0;
	for (i = 0; i < 5; i++)
		g_unk0x05d3fde0.unk0x45c.unk0x08[i].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x00 = 0;
	for (i = 0; i < 5; i++)
		g_unk0x05d3fde0.unk0x42c.unk0x08[i].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 0;
	for (i = 0; i < 12; i++)
		g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = -1;
	FUN_004450c0(0);
	g_unk0x05d3fdd8 = FUN_00424886("_data/fonts/balloon24");
	g_unk0x05d3fddc = FUN_00424886("data/fonts/csm/csm");
	before = FUN_0042b6c0();
	sprintf(path, "%soverlays/HUDfx/", g_unk0x00975d38);
	FUN_0042b4d0(path, "Text.opt");
	after = FUN_0042b6c0();
	numbers = (int*) FUN_0041c028((after - before + 1) * sizeof(int), 1, FILE_NAME, 103);
	for (i = 0; i < after - before; i++)
		numbers[i] = i - (after - before);
	g_unk0x05d3fdcc = FUN_0042b490(after - before, numbers);
	FUN_0041c050(numbers);
}

// FUNCTION: ISLAND2 0x00445589
void FUN_00445589(int a, struct sUnk00445589* b)
{
	struct sUnk0040e260 fill;
	int i;
	struct sUnk00424245 box;

	fill.unk0x00 = b->unk0x04;
	box.unk0x00 = EDGE_X(a);
	box.unk0x08 = EDGE_X(a + 60);
	for (i = 0; i < 5; i++) {
		if (b->unk0x08[i].unk0x00 >= 0) {
			fill.unk0x04 = b->unk0x08[i].unk0x00;
			box.unk0x04 = SCREEN_Y(516 - i * 72);
			box.unk0x0c = box.unk0x04 + SCREEN_Y(60);
			FUN_00423e67(&box, b->unk0x08[i].unk0x04, &fill);
		}
	}
}

// FUNCTION: ISLAND2 0x0044566f
void FUN_0044566f(char* a, struct sUnk00421226* b, int c)
{
	char* s = FUN_00421888(b, a);
	int length = strlen(s);

	if (length >= c)
		return;
	strcpy(a, s);
}

// FUNCTION: ISLAND2 0x004456b5
void FUN_004456b5()
{
	struct sUnk0040e260 fill;
	struct sUnk00424245 box;

	fill.unk0x00 = g_unk0x05d3fde0.unk0x00;
	if (g_unk0x05d3fde0.unk0x04.unk0x00 >= 0) {
		fill.unk0x04 = g_unk0x05d3fde0.unk0x04.unk0x00;
		box.unk0x00 = EDGE_X(20);
		box.unk0x04 = SCREEN_Y(20);
		box.unk0x08 = EDGE_X(80);
		box.unk0x0c = SCREEN_Y(80);
		FUN_00423e67(&box, g_unk0x05d3fde0.unk0x04.unk0x04, &fill);
	}
	if (g_unk0x05d3fde0.unk0x28.unk0x00 >= 0) {
		fill.unk0x04 = g_unk0x05d3fde0.unk0x28.unk0x00;
		box.unk0x00 = EDGE_X(716);
		box.unk0x04 = SCREEN_Y(20);
		box.unk0x08 = EDGE_X(776);
		box.unk0x0c = SCREEN_Y(80);
		FUN_00423e67(&box, g_unk0x05d3fde0.unk0x28.unk0x04, &fill);
	}
	if (g_unk0x05d3fde0.unk0x0c.unk0x04[0]) {
		if (g_unk0x05d3fde0.unk0x0c.unk0x00) {
			FUN_0044566f(g_unk0x05d3fde0.unk0x0c.unk0x04, g_unk0x05d3fde0.unk0x0c.unk0x00, 20);
			g_unk0x05d3fde0.unk0x0c.unk0x00 = 0;
		}
		FUN_00424bac(g_unk0x05d3fdd8, 0, g_unk0x05d3fde0.unk0x0c.unk0x18, g_unk0x05d3fde0.unk0x0c.unk0x04, EDGE_X(100), SCREEN_Y(69));
	}
	if (g_unk0x05d3fde0.unk0x30.unk0x04[0]) {
		if (g_unk0x05d3fde0.unk0x30.unk0x00) {
			FUN_0044566f(g_unk0x05d3fde0.unk0x30.unk0x04, g_unk0x05d3fde0.unk0x30.unk0x00, 20);
			g_unk0x05d3fde0.unk0x30.unk0x00 = 0;
		}
		FUN_00424ab7(g_unk0x05d3fdd8, 0, g_unk0x05d3fde0.unk0x30.unk0x18, g_unk0x05d3fde0.unk0x30.unk0x04, EDGE_X(699), SCREEN_Y(69));
	}
	if (g_unk0x05d3fde0.unk0x4c.unk0x04[0]) {
		if (g_unk0x05d3fde0.unk0x4c.unk0x00) {
			FUN_0044566f(g_unk0x05d3fde0.unk0x4c.unk0x04, g_unk0x05d3fde0.unk0x4c.unk0x00, 200);
			g_unk0x05d3fde0.unk0x4c.unk0x00 = 0;
		}
		FUN_004249e1(g_unk0x05d3fdd8, 0, g_unk0x05d3fde0.unk0x4c.unk0x18, g_unk0x05d3fde0.unk0x4c.unk0x04, SCREEN_X(400), SCREEN_Y(69));
	}
}

// FUNCTION: ISLAND2 0x00445973
void FUN_00445973()
{
	if (g_unk0x05d3fde0.unk0x68.unk0x04[0]) {
		if (g_unk0x05d3fde0.unk0x68.unk0x00) {
			FUN_0044566f(g_unk0x05d3fde0.unk0x68.unk0x04, g_unk0x05d3fde0.unk0x68.unk0x00, 200);
			g_unk0x05d3fde0.unk0x68.unk0x00 = 0;
		}
		FUN_004249e1(g_unk0x05d3fddc, 0, g_unk0x05d3fde0.unk0x68.unk0xcc, g_unk0x05d3fde0.unk0x68.unk0x04, SCREEN_X(400), SCREEN_Y(542));
	}
	if (g_unk0x05d3fde0.unk0x138.unk0x04[0]) {
		if (g_unk0x05d3fde0.unk0x138.unk0x00) {
			FUN_0044566f(g_unk0x05d3fde0.unk0x138.unk0x04, g_unk0x05d3fde0.unk0x138.unk0x00, 200);
			g_unk0x05d3fde0.unk0x138.unk0x00 = 0;
		}
		FUN_004249e1(g_unk0x05d3fddc, 0, g_unk0x05d3fde0.unk0x138.unk0xcc, g_unk0x05d3fde0.unk0x138.unk0x04, SCREEN_X(400), SCREEN_Y(566));
	}
	if (g_unk0x05d3fde0.unk0x208.unk0x04[0]) {
		if (g_unk0x05d3fde0.unk0x208.unk0x00) {
			FUN_0044566f(g_unk0x05d3fde0.unk0x208.unk0x04, g_unk0x05d3fde0.unk0x208.unk0x00, 200);
			g_unk0x05d3fde0.unk0x208.unk0x00 = 0;
		}
		FUN_004249e1(g_unk0x05d3fddc, 0, g_unk0x05d3fde0.unk0x208.unk0xcc, g_unk0x05d3fde0.unk0x208.unk0x04, SCREEN_X(400), SCREEN_Y(494));
	}
	if (g_unk0x05d3fde0.unk0x2d8.unk0x04[0]) {
		if (g_unk0x05d3fde0.unk0x2d8.unk0x00) {
			FUN_0044566f(g_unk0x05d3fde0.unk0x2d8.unk0x04, g_unk0x05d3fde0.unk0x2d8.unk0x00, 200);
			g_unk0x05d3fde0.unk0x2d8.unk0x00 = 0;
		}
		FUN_004249e1(g_unk0x05d3fddc, 0, g_unk0x05d3fde0.unk0x2d8.unk0xcc, g_unk0x05d3fde0.unk0x2d8.unk0x04, SCREEN_X(400), SCREEN_Y(518));
	}
}

// FUNCTION: ISLAND2 0x00445b84
void FUN_00445b84(int a, int b, int c, struct sUnk00445b84* d)
{
	float t;
	int count;
	struct sUnk0040e260 fill;
	int length;
	float f;
	int i;
	struct sUnk00424245 box;
	int top;
	float n;

	fill.unk0x00 = d->unk0x04;
	n = d->unk0x78 - d->unk0x7c;
	if (d->unk0x78 > d->unk0x7c) {
		if (d->unk0x80 > d->unk0x78)
			f = 1.0f;
		else if (d->unk0x80 < d->unk0x7c)
			f = 0.0f;
		else {
			t = d->unk0x80 - d->unk0x7c;
			f = t / n;
		}
	}
	else {
		if (d->unk0x80 < d->unk0x78)
			f = 1.0f;
		else if (d->unk0x80 > d->unk0x7c)
			f = 0.0f;
		else {
			t = d->unk0x80 - d->unk0x7c;
			f = t / n;
		}
	}
	if (d->unk0x70.unk0x00 >= 0) {
		count = 12;
		length = 192;
		top = (int) (508.0f - length * f);
		fill.unk0x04 = d->unk0x70.unk0x00;
		box.unk0x00 = EDGE_X(b);
		box.unk0x04 = SCREEN_Y(top - 16);
		box.unk0x08 = EDGE_X(b + 32);
		box.unk0x0c = SCREEN_Y(top + 16);
		FUN_00423e67(&box, d->unk0x70.unk0x04, &fill);
	}
	else {
		count = (int) (12 * f + 0.5f);
		if (count > 12)
			count = 12;
		else if (count < 0)
			count = 0;
	}
	box.unk0x00 = EDGE_X(a);
	box.unk0x08 = EDGE_X(a + 32);
	for (i = 0; i < count; i++) {
		if (d->unk0x10[i].unk0x00 >= 0) {
			fill.unk0x04 = d->unk0x10[i].unk0x00;
			box.unk0x04 = SCREEN_Y(492 - i * 16);
			box.unk0x0c = box.unk0x04 + SCREEN_Y(16);
			FUN_00423e67(&box, d->unk0x10[i].unk0x04, &fill);
		}
	}
	if (d->unk0x08.unk0x00 >= 0) {
		fill.unk0x04 = d->unk0x08.unk0x00;
		box.unk0x00 = EDGE_X(c);
		box.unk0x04 = SCREEN_Y(516);
		box.unk0x08 = EDGE_X(c + 60);
		box.unk0x0c = SCREEN_Y(576);
		FUN_00423e67(&box, d->unk0x08.unk0x04, &fill);
	}
}

// FUNCTION: ISLAND2 0x00445ecf
void FUN_00445ecf()
{
	int left;
	unsigned int width;
	int yPos;
	int height;

	FUN_0040a6b0(&g_unk0x05d3fdd4, &g_unk0x05d4026c, &g_unk0x05d3fdd0);
	FUN_00429d00(&left, &yPos, &width, &height);
	FUN_00429cf0(0, 0, 0, 0);
	FUN_004450e1();
	if (FUN_004450d7() != 2 && FUN_004450d7() != 1) {
		if (g_unk0x05d3fde0.unk0x42c.unk0x00)
			FUN_00445589(20, &g_unk0x05d3fde0.unk0x42c);
		if (g_unk0x05d3fde0.unk0x45c.unk0x00)
			FUN_00445589(716, &g_unk0x05d3fde0.unk0x45c);
		FUN_004456b5();
		if (g_unk0x05d3fde0.unk0x3a8.unk0x00)
			FUN_00445b84(732, 696, 716, &g_unk0x05d3fde0.unk0x3a8);
	}
	FUN_00445973();
	FUN_00429cf0(left, yPos, width, height);
}

// FUNCTION: ISLAND2 0x00445fab
int FUN_00445fab(const char* a)
{
	int before;
	int i;
	int after;
	int handle;
	int* numbers;

	before = FUN_0042b6c0();
	FUN_0042b4d0(a, "Text.opt");
	after = FUN_0042b6c0();
	numbers = (int*) FUN_0041c028((after - before + 1) * sizeof(int), 1, FILE_NAME, 544);
	for (i = 0; i < after - before; i++)
		numbers[i] = i - (after - before);
	handle = FUN_0042b490(after - before, numbers);
	FUN_0041c050(numbers);
	return handle;
}

// FUNCTION: ISLAND2 0x00446053
void FUN_00446053(int* a, int* b)
{
	*b = g_unk0x05d3fddc;
	*a = SCREEN_X(280) * 2;
}

// FUNCTION: ISLAND2 0x00446081
void FUN_00446081()
{
	FUN_004450c0(0);
}

// FUNCTION: ISLAND2 0x00446090
void FUN_00446090()
{
	int i;

	g_unk0x05d42160 = 0;
	for (i = 0; i < 60; i++)
		g_unk0x05d40270[i].unk0x00 = 0;
}

// FUNCTION: ISLAND2 0x004460cf
void FUN_004460cf(int a, int b, struct sUnk00401b8e* c)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x00 &= ~4;
	g_unk0x05d40270[index].unk0x1e = b;
	c->unk0x0c.x = g_unk0x05d42178[g_unk0x05d40270[index].unk0x04].unk0x1ef8[b].unk0x00.x;
	c->unk0x0c.y = g_unk0x05d42178[g_unk0x05d40270[index].unk0x04].unk0x1ef8[b].unk0x00.y;
	c->unk0x0c.z = g_unk0x05d42178[g_unk0x05d40270[index].unk0x04].unk0x1ef8[b].unk0x00.z;
}

// Makes one that follows a path, for an actor. -1 for c finds the nearest waypoint, -3 leaves its start open.
// FUNCTION: ISLAND2 0x00446195
int FUN_00446195(int a, struct sUnk00401b8e* b, int c)
{
	struct Vector3 d;
	float least;
	int path;
	int i;
	float squared;

	if (g_unk0x05d42178[a].unk0x00 < 1)
		return 0;
	for (i = 0; i < 60; i++) {
		if (!g_unk0x05d40270[i].unk0x00)
			break;
	}
	if (i == 60)
		return 0;
	path = i;
	memset(&g_unk0x05d40270[path], 0, sizeof(struct sUnk05d40270));
	g_unk0x05d40270[path].unk0x04 = a;
	g_unk0x05d40270[path].unk0x40 = DEGREES(5);
	g_unk0x05d40270[path].unk0x50 = 200.0f;
	g_unk0x05d40270[path].unk0x4c = 20.0f;
	g_unk0x05d40270[path].unk0x74 = 20.0f;
	g_unk0x05d40270[path].unk0x48 = 0.0f;
	g_unk0x05d40270[path].unk0x80 = 1.0f;
	g_unk0x05d40270[path].unk0x08 = b;
	if (b) {
		for (i = 0; i < 4; i++)
			g_unk0x05d40270[path].unk0x0c[i] = b->unk0x00[i];
	}
	else {
		for (i = 0; i < 4; i++)
			g_unk0x05d40270[path].unk0x0c[i] = 0;
	}
	g_unk0x05d40270[path].unk0x1a = c;
	if (!a)
		g_unk0x05d40270[path].unk0x78 = 3.75f;
	else
		g_unk0x05d40270[path].unk0x78 = 0.36f;
	g_unk0x05d40270[path].unk0x00 = 11;
	g_unk0x05d40270[path].unk0x6c = 1.0f;
	if (c < 0 && c == -1 && b) {
		least = 1e38f;
		c = -1;
		for (i = 0; i < g_unk0x05d42178[a].unk0x00; i++) {
			d.x = b->unk0x0c.x - g_unk0x05d42178[a].unk0x1ef8[i].unk0x00.x;
			d.y = b->unk0x0c.y - g_unk0x05d42178[a].unk0x1ef8[i].unk0x00.y;
			d.z = b->unk0x0c.z - g_unk0x05d42178[a].unk0x1ef8[i].unk0x00.z;
			squared = d.x * d.x + d.y * d.y + d.z * d.z;
			if (squared < least) {
				least = squared;
				c = i;
			}
		}
	}
	if (c >= 0) {
		FUN_004460cf(path + 1, c, b);
		for (i = 0; i < g_unk0x05d42178[a].unk0x00; i++) {
			if (i != c && FUN_00448049(a, c, i) == i) {
				FUN_0044860c(&g_unk0x05d40270[path], i);
				g_unk0x05d40270[path].unk0x1c = -1;
				break;
			}
		}
	}
	else if (c == -3) {
		g_unk0x05d40270[path].unk0x1e = 0;
		g_unk0x05d40270[path].unk0x1a = 0;
	}
	else {
		g_unk0x05d40270[path].unk0x1e = -1;
		g_unk0x05d40270[path].unk0x1a = -1;
	}
	return path + 1;
}

// The two tests are always true; & was meant.
// FUNCTION: ISLAND2 0x00446565
void FUN_00446565(int a, int* b, int* c)
{
	int index = a - 1;

	if (g_unk0x05d40270[index].unk0x00 | 0x200000)
		*b = 1;
	else
		*b = 0;
	if (g_unk0x05d40270[index].unk0x00 | 0x100000)
		*c = 1;
	else
		*c = 0;
}

// FUNCTION: ISLAND2 0x004465cf
void FUN_004465cf(int a, int b, int c)
{
	int index = a - 1;

	if (b == 1)
		g_unk0x05d40270[index].unk0x00 |= 0x200000;
	else if (b == 0)
		g_unk0x05d40270[index].unk0x00 &= ~0x200000;
	if (c == 1)
		g_unk0x05d40270[index].unk0x00 |= 0x100000;
	else if (c == 0)
		g_unk0x05d40270[index].unk0x00 &= ~0x100000;
}

// FUNCTION: ISLAND2 0x0044668c
void FUN_0044668c(int a, int b)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x04 = b;
}

// FUNCTION: ISLAND2 0x004466af
int FUN_004466af(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x04;
}

// FUNCTION: ISLAND2 0x004466cf
int FUN_004466cf(int a)
{
	int index = a - 1;

	return g_unk0x05d42178[g_unk0x05d40270[index].unk0x04].unk0x00;
}

// FUNCTION: ISLAND2 0x004466fb
void FUN_004466fb(int a)
{
	int index = a - 1;

	if (index < 0)
		return;
	if (!g_unk0x05d40270[index].unk0x00)
		return;
	if (g_unk0x05d42178[g_unk0x05d40270[index].unk0x04].unk0x00 > 0)
		FUN_004483c8(&g_unk0x05d40270[index]);
	g_unk0x05d40270[index].unk0x00 = 0;
}

// FUNCTION: ISLAND2 0x00446771
void FUN_00446771(int a, float* b)
{
	int index = a - 1;

	*b = g_unk0x05d40270[index].unk0x20;
}

// FUNCTION: ISLAND2 0x00446796
void FUN_00446796(int a, float b)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x20 = b;
}

// FUNCTION: ISLAND2 0x004467b9
void FUN_004467b9(int a)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x20 = -g_unk0x05d40270[index].unk0x20;
}

// FUNCTION: ISLAND2 0x004467ea
void FUN_004467ea(int a)
{
	int i;

	for (i = 0; i < 60; i++) {
		if (g_unk0x05d40270[i].unk0x00 && g_unk0x05d40270[i].unk0x04 == a)
			g_unk0x05d40270[i].unk0x20 = -g_unk0x05d40270[i].unk0x20;
	}
}

// FUNCTION: ISLAND2 0x00446852
int FUN_00446852(int a)
{
	int index = a - 1;

	if (g_unk0x05d40270[index].unk0x00 & 2)
		return 0;
	if (!(g_unk0x05d40270[index].unk0x00 & 4))
		return 0;
	if ((g_unk0x05d40270[index].unk0x00 & 0xf0000000) == 0x10000000)
		return 3;
	if (g_unk0x05d40270[index].unk0x00 & 0xf0000000 & 0x60000000)
		return 4;
	return 2;
}

// FUNCTION: ISLAND2 0x004468e4
void FUN_004468e4(int a, int b, int c)
{
	int slot = a - 1;
	int same = c;

	if (b < 0)
		b = 0;
	else if (b > g_unk0x05d42178[g_unk0x05d40270[slot].unk0x04].unk0x00)
		b = g_unk0x05d42178[g_unk0x05d40270[slot].unk0x04].unk0x00 - 1;
	if (g_unk0x05d40270[slot].unk0x00 & 2) {
		g_unk0x05d40270[slot].unk0x00 &= ~2;
		same = 0;
	}
	if ((g_unk0x05d40270[slot].unk0x00 & 0xf0000000) == 0x20000000) {
		g_unk0x05d40270[slot].unk0x00 &= ~0xf0000000;
		same = 0;
	}
	if ((g_unk0x05d40270[slot].unk0x00 & 0xf0000000) == 0x10000000) {
		g_unk0x05d40270[slot].unk0x00 &= ~0xf0000000;
		same = 0;
	}
	if (g_unk0x05d40270[slot].unk0x18 == b) {
		if (c == 1)
			same = 1;
	}
	else
		g_unk0x05d40270[slot].unk0x18 = b;
	g_unk0x05d40270[slot].unk0x00 &= ~0xf0000000;
	if (!same)
		g_unk0x05d40270[slot].unk0x00 |= 0x80000008;
	else
		g_unk0x05d40270[slot].unk0x00 |= 0x80000010;
}

// FUNCTION: ISLAND2 0x00446ac6
int FUN_00446ac6(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x18;
}

// FUNCTION: ISLAND2 0x00446ae7
int FUN_00446ae7(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x1e;
}

// FUNCTION: ISLAND2 0x00446b08
int FUN_00446b08(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x1a;
}

// FUNCTION: ISLAND2 0x00446b29
void FUN_00446b29(int a)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x00 |= 0x1000000;
	g_unk0x05d40270[index].unk0x00 |= 2;
}

// FUNCTION: ISLAND2 0x00446b7f
int FUN_00446b7f(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x00 & 0x1000000;
}

// FUNCTION: ISLAND2 0x00446ba4
int FUN_00446ba4(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x00 & 0x400000;
}

// FUNCTION: ISLAND2 0x00446bc9
struct sUnk00401b8e* FUN_00446bc9(int a)
{
	int index = a - 1;

	if (!g_unk0x05d40270[index].unk0x10)
		return 0;
	return g_unk0x05d40270[index].unk0x10->unk0x08;
}

// FUNCTION: ISLAND2 0x00446c02
void FUN_00446c02(int a)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x00 |= 0x1000000;
	g_unk0x05d40270[index].unk0x00 &= ~2;
}

// FUNCTION: ISLAND2 0x00446c58
int FUN_00446c58(int a)
{
	int index = a - 1;

	return !(g_unk0x05d40270[index].unk0x00 & 2);
}

// FUNCTION: ISLAND2 0x00446c80
void FUN_00446c80(int a)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x00 = 9;
}

// FUNCTION: ISLAND2 0x00446ca4
void FUN_00446ca4(int a, struct sUnk00401b8e* b)
{
	struct sUnk00449a5e p;
	int slot = a - 1;
	struct Vector3 to;
	struct Vector3 local;

	if (b) {
		p.unk0x00 = b->unk0x50;
		p.unk0x04.unk0x00 = b->unk0x0c.x * 0.125f;
		p.unk0x04.unk0x04 = b->unk0x0c.z * 0.125f;
		if (g_unk0x05d40270[slot].unk0x1a >= 0) {
			FUN_00449a5e(&g_unk0x05d40270[slot], &p);
			b->unk0x50 = g_unk0x05d40270[slot].unk0x60;
			FUN_004220a1(&b->unk0x0c, b->unk0x4c, b->unk0x50, b->unk0x54);
		}
		if (FABS(g_unk0x05d40270[slot].unk0x20) > 0.001f && g_unk0x05d40270[slot].unk0x1e >= 0) {
			local.x = g_unk0x05d40270[slot].unk0x20 * 8.0f;
			local.z = 0.0f;
			local.y = 0.0f;
			FUN_004227e6(&to, &b->unk0x0c, &local);
			b->unk0x0c.x = to.x + g_unk0x05d42178[g_unk0x05d40270[slot].unk0x04].unk0x1ef8[g_unk0x05d40270[slot].unk0x1e].unk0x00.x;
			b->unk0x0c.y = to.y + g_unk0x05d42178[g_unk0x05d40270[slot].unk0x04].unk0x1ef8[g_unk0x05d40270[slot].unk0x1e].unk0x00.y;
			b->unk0x0c.z = to.z + g_unk0x05d42178[g_unk0x05d40270[slot].unk0x04].unk0x1ef8[g_unk0x05d40270[slot].unk0x1e].unk0x00.z;
		}
	}
}

// FUNCTION: ISLAND2 0x00446e87
void FUN_00446e87(int a, float b)
{
	int index = a - 1;

	if (index < 0)
		return;
	if (!g_unk0x05d40270[index].unk0x00)
		return;
	g_unk0x05d40270[index].unk0x80 = b;
}

// Unproven: the parentheses around the two members; the loads show them, but not the macro they come from.
// FUNCTION: ISLAND2 0x00446ec6
void FUN_00446ec6(int a, float b)
{
	int slot = a - 1;
	float angle;
	float rate;
	float now;

	if (g_unk0x05d40270[slot].unk0x44 != b && FABS(g_unk0x05d40270[slot].unk0x44) > 0.01f && g_unk0x05d40270[slot].unk0x00 & 0x1000) {
		angle = (g_unk0x05d40270[slot].unk0x54);
		now = (g_unk0x05d40270[slot].unk0x48) * b / g_unk0x05d40270[slot].unk0x44;
		rate = angle * now / g_unk0x05d40270[slot].unk0x48;
		g_unk0x05d40270[slot].unk0x48 = now;
		g_unk0x05d40270[slot].unk0x54 = rate;
	}
	g_unk0x05d40270[slot].unk0x44 = b;
}

// FUNCTION: ISLAND2 0x00446fc4
float FUN_00446fc4(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x44;
}

// FUNCTION: ISLAND2 0x00446fe4
void FUN_00446fe4(int a, float b)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x40 = FABS(b);
}

// FUNCTION: ISLAND2 0x0044701a
void FUN_0044701a(int a, float* b)
{
	int index = a - 1;

	*b = g_unk0x05d40270[index].unk0x40;
}

// FUNCTION: ISLAND2 0x0044703f
float FUN_0044703f(int a)
{
	int slot = a - 1;
	float step = PER_FRAME(g_unk0x05d40270[slot].unk0x40);

	return step;
}

// FUNCTION: ISLAND2 0x0044706a
void FUN_0044706a(int a, float b)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x4c = b;
}

// FUNCTION: ISLAND2 0x0044708d
void FUN_0044708d(int a, float b)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x50 = b;
}

// FUNCTION: ISLAND2 0x004470b0
void FUN_004470b0(int a, float b)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x78 = b * b;
}

// FUNCTION: ISLAND2 0x004470d6
float FUN_004470d6(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x78;
}

// FUNCTION: ISLAND2 0x004470f6
void FUN_004470f6(int a, float b)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x74 = b;
}

// FUNCTION: ISLAND2 0x00447119
float FUN_00447119(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x74;
}

// FUNCTION: ISLAND2 0x00447139
void FUN_00447139(int a, struct sUnk00401b8e* b)
{
	int index = a - 1;
}

// FUNCTION: ISLAND2 0x0044714a
void FUN_0044714a(int a, int b, float c)
{
	int from = a - 1;
	int copy = b - 1;
	struct sUnk00401b8e* model = g_unk0x05d40270[copy].unk0x08;
	float d;

	memcpy(&g_unk0x05d40270[copy], &g_unk0x05d40270[from], sizeof(struct sUnk05d40270));
	g_unk0x05d40270[copy].unk0x08 = model;
	g_unk0x05d40270[copy].unk0x0c[0] = model->unk0x00[0];
	g_unk0x05d40270[copy].unk0x0c[1] = model->unk0x00[1];
	g_unk0x05d40270[copy].unk0x0c[2] = model->unk0x00[2];
	g_unk0x05d40270[copy].unk0x0c[3] = model->unk0x00[3];
	if (FABS(c) > 0.05f) {
		d = FUN_004209e7(g_unk0x05d40270[copy].unk0x7c);
		d += c;
		g_unk0x05d40270[copy].unk0x7c = d * d;
	}
	g_unk0x05d40270[copy].unk0x24[2] = 0;
	g_unk0x05d40270[copy].unk0x24[1] = 0;
	g_unk0x05d40270[copy].unk0x24[0] = 0;
}

// FUNCTION: ISLAND2 0x00447297
void FUN_00447297(int a, struct sUnk00401b8e* b, int c)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x00 |= 1;
	g_unk0x05d40270[index].unk0x1e = c;
	g_unk0x05d40270[index].unk0x1a = c;
	g_unk0x05d40270[index].unk0x1c = c;
	FUN_0044849d(&g_unk0x05d40270[index]);
}

// FUNCTION: ISLAND2 0x0044731d
void FUN_0044731d(int a, void* b)
{
	int index = a - 1;

	FUN_004483c8(&g_unk0x05d40270[index]);
}

// FUNCTION: ISLAND2 0x00447346
void FUN_00447346(int a, struct sUnk00401b8e* b)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x00 |= 1;
	FUN_0044849d(&g_unk0x05d40270[index]);
}

// FUNCTION: ISLAND2 0x00447390
int FUN_00447390(int a, struct Vector3* b, float* c, float* d)
{
	int index = a - 1;

	if (g_unk0x05d40270[index].unk0x00 & 2) {
		*d = 0.0f;
		return -1;
	}
	return FUN_00449eb6(&g_unk0x05d40270[index], b, c, d);
}

// FUNCTION: ISLAND2 0x004473e9
void FUN_004473e9(int a, struct sUnk00401b8e* b)
{
	int slot = a - 1;
	int same = 0;

	g_unk0x05d40270[slot].unk0x14 = b;
	if (b) {
		if (g_unk0x05d40270[slot].unk0x00 & 2) {
			g_unk0x05d40270[slot].unk0x00 &= ~2;
			same = 1;
		}
		g_unk0x05d40270[slot].unk0x00 &= ~0xf0000000;
		g_unk0x05d40270[slot].unk0x00 |= 0x20000000;
	}
}

// FUNCTION: ISLAND2 0x004474a2
void FUN_004474a2(int a, struct Vector3* b)
{
	int slot = a - 1;
	int same = 0;

	if (b) {
		g_unk0x05d40270[slot].unk0x30 = *b;
		g_unk0x05d40270[slot].unk0x3c = 1;
		if (g_unk0x05d40270[slot].unk0x00 & 2) {
			g_unk0x05d40270[slot].unk0x00 &= ~2;
			same = 1;
		}
		g_unk0x05d40270[slot].unk0x00 &= ~0xf0000000;
		g_unk0x05d40270[slot].unk0x00 |= 0x60000000;
	}
	else {
		g_unk0x05d40270[slot].unk0x3c = 0;
		g_unk0x05d40270[slot].unk0x00 &= ~0xf0000000;
		g_unk0x05d40270[slot].unk0x00 |= 2;
	}
}

// FUNCTION: ISLAND2 0x004475d8
void FUN_004475d8(int a, int b)
{
	int index = a - 1;

	FUN_004474a2(a, FUN_004478d8(g_unk0x05d40270[index].unk0x04, b));
}

// FUNCTION: ISLAND2 0x00447612
void FUN_00447612(int a, float b)
{
	int index = a - 1;

	g_unk0x05d40270[index].unk0x60 = b;
	if (g_unk0x05d40270[index].unk0x00 & 2)
		g_unk0x05d40270[index].unk0x00 &= ~2;
	g_unk0x05d40270[index].unk0x00 &= ~0xf0000000;
	g_unk0x05d40270[index].unk0x00 |= 0x40000000;
}

// FUNCTION: ISLAND2 0x004476b1
float FUN_004476b1(int a)
{
	int index = a - 1;

	return g_unk0x05d40270[index].unk0x7c;
}

// FUNCTION: ISLAND2 0x004476d1
void FUN_004476d1(int a, struct Vector3* b)
{
	int index = a - 1;

	if (b) {
		g_unk0x05d40270[index].unk0x30 = *b;
		g_unk0x05d40270[index].unk0x00 &= ~0xf0000000;
		g_unk0x05d40270[index].unk0x00 &= ~0x1000000;
		g_unk0x05d40270[index].unk0x00 &= ~0x7000;
		g_unk0x05d40270[index].unk0x00 &= ~2;
		g_unk0x05d40270[index].unk0x00 |= 0x10000000;
	}
	else {
		g_unk0x05d40270[index].unk0x00 &= ~0xf0000000;
		g_unk0x05d40270[index].unk0x00 |= 2;
	}
}

// FUNCTION: ISLAND2 0x004477fd
void FUN_004477fd(int a)
{
	int index = a - 1;
}

// FUNCTION: ISLAND2 0x0044780e
int FUN_0044780e(char* name, int b)
{
	int length = strlen(name);
	int i;

	for (i = 0; i < g_unk0x05d42178[b].unk0x00; i++) {
		if (!strncmp(g_unk0x05d42178[b].unk0x1f00 + g_unk0x05d42178[b].unk0x1f04[i], name, length))
			return i;
	}
	return -1;
}

// FUNCTION: ISLAND2 0x00447890
int FUN_00447890(int a, int b, int c)
{
	return FUN_00448049(a, b, c);
}

// FUNCTION: ISLAND2 0x004478a9
void FUN_004478a9(int a, int b, struct Vector3* c)
{
	*c = g_unk0x05d42178[a].unk0x1ef8[b].unk0x00;
}

// FUNCTION: ISLAND2 0x004478d8
struct Vector3* FUN_004478d8(int a, int b)
{
	return &g_unk0x05d42178[a].unk0x1ef8[b].unk0x00;
}

// FUNCTION: ISLAND2 0x004478f4
int FUN_004478f4(int a)
{
	return g_unk0x05d42178[a].unk0x00;
}

// FUNCTION: ISLAND2 0x00447908
void FUN_00447908(int a, int b, int* c, int* d, int* e)
{
	struct sUnk05d42178* zone = &g_unk0x05d42178[a];
	int i;
	int region = zone->unk0x1ef8[b].unk0x0c;

	if (region < 0) {
		*e = zone->unk0x1ef8[b].unk0x0e;
		*d = 1;
	}
	else {
		*d = 0;
		for (i = 0; i < zone->unk0x00; i++) {
			if (FUN_00447ea7(a, b, i)) {
				e[*d] = i;
				(*d)++;
			}
		}
	}
	*c = zone->unk0x1ef8[b].unk0x0c;
	if (*c < 0) {
		i = zone->unk0x1ef8[b].unk0x0e;
		*c = zone->unk0x1ef8[b].unk0x0c;
	}
}

// FUNCTION: ISLAND2 0x00447a0f
int FUN_00447a0f(int a, struct sUnk00401b8e* b, int c)
{
	struct sUnk0044406e* p;

	if (b) {
		p = b->unk0x5c;
		if (p->unk0x10)
			return p->unk0x10;
	}
	return FUN_00446195(a, b, c);
}

// An entry as it is saved. unk0x10 points to another entry; in the save it has the address that this one has in the original.
#define SAVED_ENTRY_SIZE 0x84
#define SAVED_ENTRIES 0x05d40270
static const struct FilePart savedEntry[] = {
	FILE_PART(0x00, struct sUnk05d40270, unk0x00),
	FILE_POINTER(0x08, struct sUnk05d40270, unk0x08),
	FILE_PART(0x0c, struct sUnk05d40270, unk0x0c),
	FILE_POINTER(0x10, struct sUnk05d40270, unk0x10),
	FILE_POINTER(0x14, struct sUnk05d40270, unk0x14),
	FILE_PART(0x18, struct sUnk05d40270, unk0x18),
	FILE_POINTER(0x24, struct sUnk05d40270, unk0x24[0]),
	FILE_POINTER(0x28, struct sUnk05d40270, unk0x24[1]),
	FILE_POINTER(0x2c, struct sUnk05d40270, unk0x24[2])
};

// FUNCTION: ISLAND2 0x00447a4b
int FUN_00447a4b(void* a)
{
	char* p;
	int i;
	int n;
	int bytes;

	n = 60 * SAVED_ENTRY_SIZE;
	p = (char*) a;
	bytes = n;
	for (i = 0; i < 60; i++) {
		struct sUnk05d40270 entry = g_unk0x05d40270[i];

		if (entry.unk0x10)
			entry.unk0x10 = (struct sUnk05d40270*) (intptr_t) (SAVED_ENTRIES + (entry.unk0x10 - g_unk0x05d40270) * SAVED_ENTRY_SIZE);
		WriteLayout(p + i * SAVED_ENTRY_SIZE, &entry, SAVED_ENTRY_SIZE, savedEntry, PART_COUNT(savedEntry));
	}
	p += n;
	n = 4;
	for (i = 0; i < 60; i++) {
		if (g_unk0x05d40270[i].unk0x00) {
			if (g_unk0x05d40270[i].unk0x14)
				memcpy(p, g_unk0x05d40270[i].unk0x14, n);
			else
				memcpy(p, g_unk0x05d42168, n);
		}
		else
			memcpy(p, g_unk0x05d42170, n);
		bytes += n;
		p += n;
	}
	return bytes;
}

// Unused space: 8 bytes, here unused and x.
// FUNCTION: ISLAND2 0x00447b35
int FUN_00447b35(void* a)
{
	char* p;
	int used;
	int unused;
	int slot;
	int flag;
	int length;
	int x;
	int j;
	int k;
	int m;
	char id[5];

	length = 60 * SAVED_ENTRY_SIZE;
	flag = 0;
	p = (char*) a;
	for (slot = 0; slot < 60; slot++) {
		struct sUnk05d40270* entry = &g_unk0x05d40270[slot];
		intptr_t number;

		ReadLayout(entry, p + slot * SAVED_ENTRY_SIZE, SAVED_ENTRY_SIZE, savedEntry, PART_COUNT(savedEntry));
		number = ((intptr_t) entry->unk0x10 - SAVED_ENTRIES) / SAVED_ENTRY_SIZE;
		entry->unk0x10 = entry->unk0x10 && number >= 0 && number < 60 ? &g_unk0x05d40270[number] : NULL;
	}
	used = length;
	p += length;
	length = 4;
	for (slot = 0; slot < 60; slot++) {
		memcpy(id, p, length);
		if (g_unk0x05d40270[slot].unk0x00)
			g_unk0x05d40270[slot].unk0x14 = FUN_00413999(id);
		else
			g_unk0x05d40270[slot].unk0x14 = 0;
		used += length;
		p += length;
	}
	for (slot = 0; slot < 60; slot++) {
		for (j = 0; j < 3; j++)
			g_unk0x05d40270[slot].unk0x24[j] = 0;
		if (g_unk0x05d40270[slot].unk0x00)
			g_unk0x05d40270[slot].unk0x08 = FUN_00413999(g_unk0x05d40270[slot].unk0x0c);
	}
	for (j = 0; j < 4; j++) {
		for (k = 0; k < g_unk0x05d42178[j].unk0x00; k++) {
			for (m = 0; m < 3; m++)
				g_unk0x05d42178[j].unk0x1ef8[k].unk0x14[m] = 0;
		}
	}
	for (slot = 0; slot < 60; slot++) {
		if (!g_unk0x05d40270[slot].unk0x08 && g_unk0x05d40270[slot].unk0x00)
			g_unk0x05d40270[slot].unk0x00 = 0;
		if (g_unk0x05d40270[slot].unk0x00)
			FUN_0044849d(&g_unk0x05d40270[slot]);
	}
	return used;
}

// FUNCTION: ISLAND2 0x00447d80
int FUN_00447d80(int a, int b)
{
	if (b < 0)
		return 0;
	if (b > g_unk0x05d42178[a].unk0x00)
		return 0;
	return 1;
}

// FUNCTION: ISLAND2 0x00447dac
int FUN_00447dac(int a, int b)
{
	return g_unk0x05d42178[a].unk0x1ef8[b].unk0x0c < 0;
}

// FUNCTION: ISLAND2 0x00447dd4
int FUN_00447dd4(int a, int b, int c)
{
	int to;
	int area;

	if (g_unk0x05d42178[a].unk0x1ef8[c].unk0x0c < 0) {
		to = g_unk0x05d42178[a].unk0x1ef8[c].unk0x0e;
		if (b == to)
			return 1;
		return 0;
	}
	area = g_unk0x05d42178[a].unk0x1ef8[b].unk0x0c;
	if (area < 0) {
		b = g_unk0x05d42178[a].unk0x1ef8[b].unk0x0e;
		if (b == c)
			return 1;
		return 0;
	}
	if (area == g_unk0x05d42178[a].unk0x1ef8[c].unk0x0c)
		return 1;
	return 0;
}

// FUNCTION: ISLAND2 0x00447ea7
int FUN_00447ea7(int a, int b, int c)
{
	int to;
	int place;
	int room;
	int found;

	if (g_unk0x05d42178[a].unk0x1ef8[c].unk0x0c < 0) {
		to = g_unk0x05d42178[a].unk0x1ef8[c].unk0x0e;
		if (b == to)
			return 1;
		return 0;
	}
	room = g_unk0x05d42178[a].unk0x1ef8[b].unk0x0c;
	if (room < 0) {
		b = g_unk0x05d42178[a].unk0x1ef8[b].unk0x0e;
		if (b == c)
			return 1;
		return 0;
	}
	if (room == g_unk0x05d42178[a].unk0x1ef8[c].unk0x0c)
		to = g_unk0x05d42178[a].unk0x1ef8[c].unk0x0e;
	else
		to = g_unk0x05d42178[a].unk0x1ef8[c].unk0x0c + g_unk0x05d42178[a].unk0x1efc[room].unk0x04;
	place = g_unk0x05d42178[a].unk0x1ef8[b].unk0x0e * g_unk0x05d42178[a].unk0x1efc[room].unk0x00 + to;
	found = g_unk0x05d42178[a].unk0x1efc[room].unk0x08[place];
	return found == c;
}

// Unused space: 4 bytes, here index.
// FUNCTION: ISLAND2 0x0044803b
float FUN_0044803b(int a)
{
	int index;

	return 1.0f;
}

// The waypoint that comes after b on the way to c.
// FUNCTION: ISLAND2 0x00448049
int FUN_00448049(int a, int b, int c)
{
	int to;
	int place;
	int region;

	if (b < 0 || c < 0 || b >= g_unk0x05d42178[a].unk0x00 || c >= g_unk0x05d42178[a].unk0x00) {
		if (b >= g_unk0x05d42178[a].unk0x00)
			b = g_unk0x05d42178[a].unk0x00 - 1;
		if (c >= g_unk0x05d42178[a].unk0x00)
			c = g_unk0x05d42178[a].unk0x00 - 1;
	}
	if (b == c)
		return b;
	if (g_unk0x05d42178[a].unk0x1ef8[c].unk0x0c < 0) {
		to = g_unk0x05d42178[a].unk0x1ef8[c].unk0x0e;
		if (b == to)
			return c;
		c = to;
	}
	region = g_unk0x05d42178[a].unk0x1ef8[b].unk0x0c;
	if (region < 0) {
		b = g_unk0x05d42178[a].unk0x1ef8[b].unk0x0e;
		return b;
	}
	if (region == g_unk0x05d42178[a].unk0x1ef8[c].unk0x0c)
		to = g_unk0x05d42178[a].unk0x1ef8[c].unk0x0e;
	else
		to = g_unk0x05d42178[a].unk0x1ef8[c].unk0x0c + g_unk0x05d42178[a].unk0x1efc[region].unk0x04;
	place = g_unk0x05d42178[a].unk0x1ef8[b].unk0x0e * g_unk0x05d42178[a].unk0x1efc[region].unk0x00 + to;
	return g_unk0x05d42178[a].unk0x1efc[region].unk0x08[place];
}
