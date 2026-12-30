// Lies next to ms\GSMS\c_src\GSMS_TXT.c or ms\FX_Bricks\c_src\BrickFX_Manager.c. Can hold parts of that, or files without a name.
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "compiler.h"
#include "unk00404210.h"
#include "BrickFX_Manager.h"
#include "Bricks.h"
#include "Collision.h"
#include "Common/SGGen/c_hdrs/unk00881810.h"
#include "Effects.h"
#include "GSMS_MI.h"
#include "Common/CSM/c_hdrs/TDict.h"
#include "Common/SGGen/c_hdrs/seabed.h"
#include "GSMS_TXT.h"
#include "Lights.h"
#include "Material2.h"
#include "SDAnim.h"
#include "SDGLIB_Interface.h"
#include "TextureManager.h"
#include "unk00401a20.h"
#include "unk0040e1c0.h"
#include "unk0040f790.h"
#include "NewFont.h"
#include "unk00411490.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk0042ec20.h"
#include "unk0042f8c0.h"
#include "unk00861e40.h"

#define NOT_SET ((int) 0xbabababa)
#define QUEUE_SIZE 0x64000

// A cross, a plus or a square that is drawn at the end of the frame.
struct sUnk0042ba00 {
	struct Vector3 unk0x00;
	float unk0x0c;
	unsigned int unk0x10;
	int unk0x14;
	int unk0x18;
};

// A line that is drawn at the end of the frame.
struct sUnk0042b930 {
	int unk0x00;
	struct Vector3 unk0x04;
	struct Vector3 unk0x10;
	unsigned int unk0x1c;
	unsigned int unk0x20;
};

// A text that is drawn at the end of the frame.
struct sUnk0042b7a0 {
	char unk0x00[128];
	int unk0x80;
	float unk0x84;
	float unk0x88;
	float unk0x8c;
	int unk0x90;
};

void FUN_0042b7a0(struct Vector3* a, struct Matrix4* b, int c, int d, const char* e, ...) LIKE_PRINTF(5, 6);
void FUN_0042b9c0(int a, int* b);
void FUN_0042ba80();
void FUN_0042bcb0(struct Matrix4* a, struct sUnk0042b930* b);
void FUN_0042bcf0(struct Matrix4* a, struct Vector3* b, float c, unsigned int d);
void FUN_0042be30(struct Matrix4* a, struct Vector3* b, float c, unsigned int d);
void FUN_0042bf40(struct Matrix4* a, struct Vector3* b, float c, unsigned int d);
void FUN_0042c730(struct sUnk00401b8e* a);
void FUN_0042cc00();

// GLOBAL: ISLAND2 0x008a4a08
struct Vector3 g_unk0x008a4a08 = {0.0f, -2400.0f, 0.0f};
// GLOBAL: ISLAND2 0x008a4a18
struct sUnk00428ab0 g_unk0x008a4a18 = {0, 0, 0, 0, 3, 0.01f, 0.0f};
// GLOBAL: ISLAND2 0x008a4a34
int g_unk0x008a4a34 = 1;
// GLOBAL: ISLAND2 0x008a4a38
int g_unk0x008a4a38 = 4;
// GLOBAL: ISLAND2 0x008a4a3c
float g_unk0x008a4a3c[9] = {0.25f, 1.0f, 0.25f, 0.5f, 0.25f, 1.0f, 1.0f, 0.0f, 1.0f};
// GLOBAL: ISLAND2 0x008a4a60
float g_unk0x008a4a60[9] = {0.01f, 0.2f, 0.01f, 0.01f, 0.01f, 0.2f, 0.2f, 0.0f, 0.5f};
// GLOBAL: ISLAND2 0x008a4a84
float g_unk0x008a4a84[9] = {0.25f, 1.0f, 0.25f, 0.6f, 0.25f, 1.0f, 1.0f, 0.0f, 1.0f};
// GLOBAL: ISLAND2 0x008a4aa8
int g_unk0x008a4aa8 = 2;
// GLOBAL: ISLAND2 0x008a4ab0
struct Vector3 g_unk0x008a4ab0 = {-0.5f, 2.27f, -0.12f};
// GLOBAL: ISLAND2 0x008a4ac0
struct Vector3 g_unk0x008a4ac0 = {0.0f, 1.0f, 0.0f};
// GLOBAL: ISLAND2 0x008a4ad0
struct Vector3 g_unk0x008a4ad0[5] = {
	{-1.0f, 1.0f, 0.0f},
	{0.0f, 0.0f, 0.0f},
	{-1.0f, -1.0f, 0.0f},
	{1.0f, -1.0f, 0.0f},
	{1.0f, 1.0f, 0.0f}
};
// GLOBAL: ISLAND2 0x008a4b30
int g_unk0x008a4b30 = 1;
// GLOBAL: ISLAND2 0x009d77c8
struct sUnk0042ba00 g_unk0x009d77c8[QUEUE_SIZE];
// GLOBAL: ISLAND2 0x014c77c8
int g_unk0x014c77c8;
// GLOBAL: ISLAND2 0x014c77cc
int g_unk0x014c77cc;
// GLOBAL: ISLAND2 0x014c77d0
int g_unk0x014c77d0;
// GLOBAL: ISLAND2 0x014c77d4
int g_unk0x014c77d4;
// GLOBAL: ISLAND2 0x014c77d8
struct sUnk0042b930 g_unk0x014c77d8[QUEUE_SIZE];
// GLOBAL: ISLAND2 0x022d77d8
struct sUnk0042b7a0 g_unk0x022d77d8[QUEUE_SIZE];
// GLOBAL: ISLAND2 0x05ca77d8
int g_unk0x05ca77d8;
int g_unk0x05ca77dc;
// GLOBAL: ISLAND2 0x05ca77e0
int g_unk0x05ca77e0;
// GLOBAL: ISLAND2 0x05ca77e4
int g_unk0x05ca77e4;
// GLOBAL: ISLAND2 0x05ca77e8
int g_unk0x05ca77e8;
// GLOBAL: ISLAND2 0x05ca77ec
int g_unk0x05ca77ec;
// GLOBAL: ISLAND2 0x05ca77f0
int g_unk0x05ca77f0;
int g_unk0x05ca77f8[9];
// GLOBAL: ISLAND2 0x05ca781c
int g_unk0x05ca781c;
struct Matrix4 g_unk0x05ca7820;
// GLOBAL: ISLAND2 0x05ca7864
int g_unk0x05ca7864[64];
void* g_unk0x05ca7964;
// GLOBAL: ISLAND2 0x05ca7968
int g_unk0x05ca7968;
// GLOBAL: ISLAND2 0x05ca796c
int g_unk0x05ca796c;
// GLOBAL: ISLAND2 0x05ca7970
float g_unk0x05ca7970;
// GLOBAL: ISLAND2 0x05ca7974
int g_unk0x05ca7974;
// GLOBAL: ISLAND2 0x05ca7978
int g_unk0x05ca7978;
// GLOBAL: ISLAND2 0x05ca797c
int g_unk0x05ca797c;
// The dictionaries of the bricks, the parts, the colours and the kinds of part.
void* g_unk0x05ca7984;
void* g_unk0x05d0458c;
void* g_unk0x05d04590;
void* g_unk0x05d04594;

// FUNCTION: ISLAND2 0x0042b6c0
int FUN_0042b6c0()
{
	return FUN_0040e250();
}

// FUNCTION: ISLAND2 0x0042b6d0
void FUN_0042b6d0(int a, float b, int c)
{
	FUN_0040ed70(a, b, c);
}

// FUNCTION: ISLAND2 0x0042b6f0
void FUN_0042b6f0(int a, int b, const char* c, ...)
{
	char buffer[256];
	va_list arguments;

	va_start(arguments, c);
	vsprintf(buffer, c, arguments);
	va_end(arguments);
	FUN_0040ee10(a, b, "%s", buffer);
}

// FUNCTION: ISLAND2 0x0042b730
void FUN_0042b730()
{
	FUN_0040f720();
}

// FUNCTION: ISLAND2 0x0042b740
void FUN_0042b740(const char* a)
{
}

// FUNCTION: ISLAND2 0x0042b750
int FUN_0042b750()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0042b760
void FUN_0042b760()
{
}

// FUNCTION: ISLAND2 0x0042b770
void FUN_0042b770(struct sUnk00425a90* a, int b, int c, int d, int e)
{
	FUN_0040e230(a->unk0x10[b].unk0x0c, c, d, e);
}

// FUNCTION: ISLAND2 0x0042b7a0
void FUN_0042b7a0(struct Vector3* a, struct Matrix4* b, int c, int d, const char* e, ...)
{
	char buffer[256];
	struct Vector3 position;
	float depth;
	float w;
	// The original does not set it for a text without a place in the world.
	int visible = 1;
	va_list arguments;

	if (g_unk0x05ca77d8 && g_unk0x05ca77e0) {
		va_start(arguments, e);
		vsprintf(buffer, e, arguments);
		va_end(arguments);
		if (b) {
			FUN_00410e00(b);
			visible = FUN_004111d0(&position, a, &w);
			depth = position.z;
		}
		else {
			position = *a;
			depth = 0.0001f;
		}
		if (visible) {
			strcpy(g_unk0x022d77d8[g_unk0x014c77d0].unk0x00, buffer);
			g_unk0x022d77d8[g_unk0x014c77d0].unk0x80 = c;
			g_unk0x022d77d8[g_unk0x014c77d0].unk0x84 = position.x;
			g_unk0x022d77d8[g_unk0x014c77d0].unk0x88 = position.y;
			g_unk0x022d77d8[g_unk0x014c77d0].unk0x8c = depth;
			g_unk0x022d77d8[g_unk0x014c77d0].unk0x90 = d;
			g_unk0x014c77d0++;
		}
	}
}

// FUNCTION: ISLAND2 0x0042b8d0
void FUN_0042b8d0(struct Vector3* a, struct Matrix4* b, int c, const char* d, ...)
{
	char buffer[256];
	va_list arguments;

	va_start(arguments, d);
	vsprintf(buffer, d, arguments);
	va_end(arguments);
	FUN_0042b7a0(a, b, c, 2, "%s", buffer);
}

// FUNCTION: ISLAND2 0x0042b920
void FUN_0042b920(int a)
{
	g_unk0x05ca77e4 = a;
}

// FUNCTION: ISLAND2 0x0042b930
void FUN_0042b930(struct Vector3* a, struct Vector3* b, unsigned int c, unsigned int d)
{
	if (g_unk0x05ca77e8 && g_unk0x05ca77dc) {
		g_unk0x014c77d8[g_unk0x014c77c8].unk0x00 = g_unk0x05ca77e4;
		g_unk0x014c77d8[g_unk0x014c77c8].unk0x04 = *a;
		g_unk0x014c77d8[g_unk0x014c77c8].unk0x10 = *b;
		g_unk0x014c77d8[g_unk0x014c77c8].unk0x1c = c;
		g_unk0x014c77d8[g_unk0x014c77c8].unk0x20 = d;
		g_unk0x014c77c8++;
		FUN_0042b9c0(g_unk0x014c77c8, &g_unk0x05ca77e8);
	}
}

// FUNCTION: ISLAND2 0x0042b9c0
void FUN_0042b9c0(int a, int* b)
{
	if (a >= QUEUE_SIZE) {
		*b = 0;
		if (!g_unk0x05ca77f0)
			g_unk0x05ca77f0 = MessageBox(0, "Graph Queue has overflowed\n\nDo you want to be warned aboiut this again?", "Aaaaarg", MB_YESNO) == IDNO;
	}
}

// FUNCTION: ISLAND2 0x0042ba00
void FUN_0042ba00(struct Vector3* a, int b, float c, unsigned int d)
{
	if (g_unk0x05ca77ec && g_unk0x05ca77dc) {
		g_unk0x009d77c8[g_unk0x014c77cc].unk0x00 = *a;
		g_unk0x009d77c8[g_unk0x014c77cc].unk0x0c = c;
		g_unk0x009d77c8[g_unk0x014c77cc].unk0x10 = d;
		g_unk0x009d77c8[g_unk0x014c77cc].unk0x18 = b;
		g_unk0x014c77cc++;
		FUN_0042b9c0(g_unk0x014c77cc, &g_unk0x05ca77ec);
	}
}

// FUNCTION: ISLAND2 0x0042ba80
void FUN_0042ba80()
{
	g_unk0x014c77d4 = 0;
	g_unk0x014c77d0 = 0;
	g_unk0x014c77cc = 0;
	g_unk0x014c77c8 = 0;
	g_unk0x05ca77d8 = 1;
	g_unk0x05ca77ec = 1;
	g_unk0x05ca77e8 = 1;
}

// FUNCTION: ISLAND2 0x0042bab0
void FUN_0042bab0()
{
	struct Matrix4 world;
	int fog;
	int i;

	world.m[0][0] = 1.0f;
	world.m[0][1] = 0.0f;
	world.m[0][2] = 0.0f;
	world.m[0][3] = 0.0f;
	world.m[1][0] = 0.0f;
	world.m[1][1] = 1.0f;
	world.m[1][2] = 0.0f;
	world.m[1][3] = 0.0f;
	world.m[2][0] = 0.0f;
	world.m[2][1] = 0.0f;
	world.m[2][2] = 1.0f;
	world.m[2][3] = 0.0f;
	world.m[3][0] = 0.0f;
	world.m[3][1] = 0.0f;
	world.m[3][2] = 0.0f;
	world.m[3][3] = 1.0f;
	FUN_008676a0(g_unk0x00975e70);
	fog = FUN_00407df0();
	if (FUN_00407df0())
		FUN_00407db0(0);
	FUN_00410e00(&world);
	FUN_00411090(&world);
	if (g_unk0x05ca77e0) {
		for (i = 0; i < g_unk0x014c77d0; i++) {
			FUN_0040ed70(g_unk0x022d77d8[i].unk0x80, g_unk0x022d77d8[i].unk0x8c, g_unk0x022d77d8[i].unk0x90);
			FUN_0040ee10((int) g_unk0x022d77d8[i].unk0x84, (int) g_unk0x022d77d8[i].unk0x88, "%s", g_unk0x022d77d8[i].unk0x00);
		}
	}
	if (g_unk0x05ca77dc) {
		FUN_0040dda0(0);
		FUN_0040dda0(1);
		FUN_00407ba0(29);
		for (i = 0; i < g_unk0x014c77c8; i++)
			FUN_0042bcb0(&world, &g_unk0x014c77d8[i]);
		for (i = 0; i < g_unk0x014c77cc; i++) {
			switch (g_unk0x009d77c8[i].unk0x18) {
			case 0:
				FUN_0042bcf0(&world, &g_unk0x009d77c8[i].unk0x00, g_unk0x009d77c8[i].unk0x0c, g_unk0x009d77c8[i].unk0x10);
				break;
			case 1:
				FUN_0042be30(&world, &g_unk0x009d77c8[i].unk0x00, g_unk0x009d77c8[i].unk0x0c, g_unk0x009d77c8[i].unk0x10);
				break;
			case 2:
				FUN_0042bf40(&world, &g_unk0x009d77c8[i].unk0x00, g_unk0x009d77c8[i].unk0x0c, g_unk0x009d77c8[i].unk0x10);
				break;
			}
		}
	}
	FUN_0042ba80();
	FUN_00407db0(fog);
}

// FUNCTION: ISLAND2 0x0042bcb0
void FUN_0042bcb0(struct Matrix4* a, struct sUnk0042b930* b)
{
	if (b->unk0x00)
		FUN_00861bf0(&b->unk0x04, &b->unk0x10, b->unk0x1c, b->unk0x20);
	else
		FUN_00861b70(&b->unk0x04, &b->unk0x10, b->unk0x1c, b->unk0x20);
}

// FUNCTION: ISLAND2 0x0042bcf0
void FUN_0042bcf0(struct Matrix4* a, struct Vector3* b, float c, unsigned int d)
{
	struct Vector3 center, corner[2], world[2];

	FUN_00422772(&center, a, b);
	corner[1] = center;
	corner[0] = center;
	corner[0].x -= c;
	corner[0].y -= c;
	corner[1].x += c;
	corner[1].y += c;
	FUN_00422c22(&world[0], &corner[0], a);
	FUN_00422c22(&world[1], &corner[1], a);
	FUN_00861b70(&world[0], &world[1], d, d);
	corner[1] = center;
	corner[0] = center;
	corner[0].x -= c;
	corner[0].y += c;
	corner[1].x += c;
	corner[1].y -= c;
	FUN_00422c22(&world[0], &corner[0], a);
	FUN_00422c22(&world[1], &corner[1], a);
	FUN_00861b70(&world[0], &world[1], d, d);
}

// FUNCTION: ISLAND2 0x0042be30
void FUN_0042be30(struct Matrix4* a, struct Vector3* b, float c, unsigned int d)
{
	struct Vector3 center, corner[2], world[2];

	FUN_00422772(&center, a, b);
	corner[1] = center;
	corner[0] = center;
	corner[0].x -= c;
	corner[1].x += c;
	FUN_00422c22(&world[0], &corner[0], a);
	FUN_00422c22(&world[1], &corner[1], a);
	FUN_00861b70(&world[0], &world[1], d, d);
	corner[1] = center;
	corner[0] = center;
	corner[0].y += c;
	corner[1].y -= c;
	FUN_00422c22(&world[0], &corner[0], a);
	FUN_00422c22(&world[1], &corner[1], a);
	FUN_00861b70(&world[0], &world[1], d, d);
}

// FUNCTION: ISLAND2 0x0042bf40
void FUN_0042bf40(struct Matrix4* a, struct Vector3* b, float c, unsigned int d)
{
	struct Vector3 center, corner[2], world[2];

	FUN_00422772(&center, a, b);
	corner[1].z = center.z;
	corner[0].z = center.z;
	corner[0].x = center.x - c;
	corner[0].y = center.y - c;
	corner[1].x = center.x + c;
	corner[1].y = center.y - c;
	FUN_00422c22(&world[0], &corner[0], a);
	FUN_00422c22(&world[1], &corner[1], a);
	FUN_00861b70(&world[0], &world[1], d, d);
	corner[0].x = center.x + c;
	corner[0].y = center.y + c;
	FUN_00422c22(&world[0], &corner[0], a);
	FUN_00861b70(&world[1], &world[0], d, d);
	corner[1].x = center.x - c;
	corner[1].y = center.y + c;
	FUN_00422c22(&world[1], &corner[1], a);
	FUN_00861b70(&world[0], &world[1], d, d);
	corner[0].x = center.x - c;
	corner[0].y = center.y - c;
	FUN_00422c22(&world[0], &corner[0], a);
	FUN_00861b70(&world[1], &world[0], d, d);
}

// Unproven: unk00404210.h as the first of the project's headers; with it in its alphabetical place two registers change.
// FUNCTION: ISLAND2 0x0042c090
void FUN_0042c090()
{
	char path[260];
	int number;
	int first, last;
	int i;

	if (!g_unk0x008a4a34) {
		g_unk0x05ca7968 = 0;
		return;
	}
	FUN_004114b7(198, 0);
	FUN_004114b7(197, 4);
	g_unk0x008a4a38 = 4;
	g_unk0x05ca7964 = FUN_0042c940("_data\\shadow\\shadow.Msh", 0);
	first = FUN_0042b6c0();
	sprintf(path, "%s/shadow/", g_unk0x00975d38);
	FUN_0042b4d0(path, "Text.txl");
	last = FUN_0042b6c0();
	for (i = 0; i < 9; i++) {
		number = i - last + first;
		g_unk0x05ca77f8[i] = FUN_0042b490(1, &number);
	}
	FUN_00422878(&g_unk0x05ca7820);
	g_unk0x05ca781c = 0;
	g_unk0x05ca7968 = 1;
	g_unk0x008a4a34 = 0;
	g_unk0x05ca796c = 1;
}

// Not matched yet: the stack place of angle2, four bytes before start and not after it. Order of declaration and of assignment,
// reuse of variables, parentheses and casts do not move it. Written without the variables for the angles, or point by point, it is much further off.
// STUB: ISLAND2 0x0042c180
void FUN_0042c180(struct sUnk00401b8e* a)
{
	struct Matrix4 saved, hand;
	struct Vector3 start, hit, direction, normal;
	struct Vector3 points[5];
	float x, y, z, highest, size;
	float angle, angle0, angle2, angle3, angle4;
	char found;
	int i, j, kind;

	if (!g_unk0x05ca796c)
		return;
	if (!g_unk0x05ca7968) {
		g_unk0x05ca7968 = 1;
		g_unk0x05ca796c = 0;
		return;
	}
	kind = memcmp(a->unk0x00, "PEPP", 4);
	if (!kind) {
		if (FUN_00411495(198))
			FUN_0042c730(a);
		g_unk0x008a4a38 = FUN_00411495(197);
		if (g_unk0x008a4a38 == -1)
			return;
	}
	else {
		if (!a->unk0x5c)
			return;
		x = g_unk0x009ccb18.unk0x00.x - a->unk0x0c.x;
		y = g_unk0x009ccb18.unk0x00.y - a->unk0x0c.y;
		z = g_unk0x009ccb18.unk0x00.z - a->unk0x0c.z;
		if (x * x + y * y + z * z > 6400.0f)
			return;
		if ((a->unk0x5c->unk0x0c & 16) != 16 && (a->unk0x5c->unk0x0c & 64) != 64)
			return;
		g_unk0x008a4a38 = 4;
	}
	FUN_00410ff0(&saved);
	if (a->unk0x08 && !FUN_00411495(169)) {
		FUN_004225e5(&hand, &a->unk0x0c, FUN_00423858(a->unk0x08, 0));
		start.x = hand.x;
		start.y = hand.y;
		start.z = hand.z;
		direction.x = hand.m[2][0];
		direction.z = hand.m[2][2];
	}
	else {
		start.y = ACTOR_HEIGHT(a);
		start.x = (a->unk0x0c.x);
		start.z = (a->unk0x0c.z);
		direction.x = (a->unk0x0c.m[2][0]);
		direction.z = (a->unk0x0c.m[2][2]);
	}
	start.y += g_unk0x008a4a3c[g_unk0x008a4a38] * 8.0f;
	hit = start;
	g_unk0x008a4a18.unk0x04 = &g_unk0x008a4a08;
	g_unk0x008a4a18.unk0x0c = &hit;
	g_unk0x008a4a18.unk0x08 = &normal;
	g_unk0x008a4a18.unk0x00 = &start;
	if (!g_unk0x05ca781c)
		return;
	highest = g_unk0x05de1ca0;
	hit.y = g_unk0x05de1ca0;
	for (i = 0; i < g_unk0x05ca781c; i++) {
		if (FUN_00428ab0(&g_unk0x00975e44[g_unk0x05ca7864[i]], &g_unk0x008a4a18, 0) && hit.y > highest)
			highest = hit.y;
	}
	x = direction.x;
	z = direction.z;
	angle = (float) atan2(x, z);
	hit.y = highest;
	points[1] = hit;
	angle0 = angle + 2.356f;
	angle2 = angle + 0.785f;
	angle3 = angle - 0.785f;
	angle4 = angle - 2.356f;
	size = g_unk0x008a4a84[g_unk0x008a4a38] * 8.0f;
	points[0].x = (float) (sin(angle0) * size);
	points[2].x = (float) (sin(angle2) * size);
	points[3].x = (float) (sin(angle3) * size);
	points[4].x = (float) (sin(angle4) * size);
	points[0].z = (float) (cos(angle0) * size);
	points[2].z = (float) (cos(angle2) * size);
	points[3].z = (float) (cos(angle3) * size);
	points[4].z = (float) (cos(angle4) * size);
	points[0].x += hit.x;
	points[2].x += hit.x;
	points[3].x += hit.x;
	points[4].x += hit.x;
	points[0].z += hit.z;
	points[2].z += hit.z;
	points[3].z += hit.z;
	points[4].z += hit.z;
	for (i = 0; i < 5; i++) {
		if (i != 1) {
			points[i].y = g_unk0x008a4a3c[g_unk0x008a4a38] * 8.0f + hit.y;
			g_unk0x008a4a18.unk0x0c = &direction;
			g_unk0x008a4a18.unk0x00 = &points[i];
			found = 0;
			for (j = 0; j < g_unk0x05ca781c; j++) {
				if (FUN_00428ab0(&g_unk0x00975e44[g_unk0x05ca7864[j]], &g_unk0x008a4a18, 0) && hit.y < direction.y) {
					found = 1;
					points[i] = direction;
				}
			}
			if (!found)
				points[i].y = hit.y;
		}
	}
	for (i = 0; i < 5; i++) {
		if (i != 1) {
			y = points[i].y - highest;
			if (fabs(y) > g_unk0x008a4aa8 * 8.0f) {
				if (y > 0.0f)
					points[i].y = g_unk0x008a4aa8 * 8.0f + points[1].y;
				else
					points[i].y = points[1].y - g_unk0x008a4aa8 * 8.0f;
			}
		}
	}
	for (i = 0; i < 5; i++)
		points[i].y += g_unk0x008a4a60[g_unk0x008a4a38] * 8.0f;
	FUN_00861e40(g_unk0x05ca7964, 2, points, 0);
	FUN_00407ba0(3);
	FUN_00426140(g_unk0x05ca7964, &g_unk0x05ca7820, (void*) (intptr_t) g_unk0x05ca77f8[g_unk0x008a4a38], 0);
	FUN_00410e00(&saved);
}

// FUNCTION: ISLAND2 0x0042c6d0
void FUN_0042c6d0()
{
	if (g_unk0x05ca7968)
		FUN_0042c960(g_unk0x05ca7964);
	g_unk0x05ca7968 = 0;
	g_unk0x008a4a34 = 1;
	g_unk0x05ca796c = 0;
}

// FUNCTION: ISLAND2 0x0042c710
void FUN_0042c710(int a)
{
	if (g_unk0x05ca781c < 64)
		g_unk0x05ca7864[g_unk0x05ca781c++] = a;
}

#define ROW(n) (*(struct Vector3*) facing.m[n])
#define CROSS_PRODUCT(out, a, b) \
	(out).x = (((a).y * (b).z) - ((a).z * (b).y)); \
	(out).y = (((a).z * (b).x) - ((a).x * (b).z)); \
	(out).z = (((a).x * (b).y) - ((a).y * (b).x))

// Not matched yet: only the order of instructions. It depends on the parentheses of the two cross products (docs/open.md).
// STUB: ISLAND2 0x0042c730
void FUN_0042c730(struct sUnk00401b8e* a)
{
	struct Vector3 view;
	struct Vector3* direction;
	struct Matrix4 facing, head, saved;
	struct Vector3 points[5];

	g_unk0x05ca7970 += g_unk0x008a0850;
	if ((int) g_unk0x05ca7970 & 8) {
		FUN_004225e5(&head, &a->unk0x0c, FUN_00423858(a->unk0x08, 10));
		view.x = (head.x - g_unk0x009ccb18.unk0x00.x);
		view.y = (head.y - g_unk0x009ccb18.unk0x00.y);
		view.z = (head.z - g_unk0x009ccb18.unk0x00.z);
		direction = FUN_00881810(&view);
		facing.m[2][0] = direction->x;
		facing.m[2][1] = direction->y;
		facing.m[2][2] = direction->z;
		CROSS_PRODUCT(ROW(0), view, g_unk0x008a4ac0);
		CROSS_PRODUCT(ROW(1), view, ROW(0));
		FUN_00422772((struct Vector3*) facing.m[3], &head, &g_unk0x008a4ab0);
		FUN_00422772(&points[0], &facing, &g_unk0x008a4ad0[0]);
		FUN_00422772(&points[1], &facing, &g_unk0x008a4ad0[1]);
		FUN_00422772(&points[2], &facing, &g_unk0x008a4ad0[2]);
		FUN_00422772(&points[3], &facing, &g_unk0x008a4ad0[3]);
		FUN_00422772(&points[4], &facing, &g_unk0x008a4ad0[4]);
		FUN_00410ff0(&saved);
		FUN_00861e40(g_unk0x05ca7964, 2, points, 0);
		FUN_00426140(g_unk0x05ca7964, &g_unk0x05ca7820, (void*) (intptr_t) g_unk0x05ca77f8[7], 2);
		FUN_00410e00(&saved);
	}
}

// FUNCTION: ISLAND2 0x0042c940
void* FUN_0042c940(const char* name, int b)
{
	FUN_0042a870(0);
	return FUN_008619e0(name, b);
}

// FUNCTION: ISLAND2 0x0042c960
void FUN_0042c960(void* a)
{
	FUN_00861c70(a);
}

// FUNCTION: ISLAND2 0x0042c970
int FUN_0042c970(void* a)
{
	return FUN_0042e6f0(a);
}

// FUNCTION: ISLAND2 0x0042c980
void FUN_0042c980(void* a, int b)
{
	FUN_0042e8c0(a, b);
}

// FUNCTION: ISLAND2 0x0042c9a0
int FUN_0042c9a0(const char* name)
{
	if (!g_unk0x008a4b30) {
		g_unk0x05ca7974 = 0;
		return 0;
	}
	FUN_0042cc00();
	g_unk0x05ca797c = FUN_0042f2b0(g_unk0x00975d38);
	FUN_0042e600(g_unk0x05ca797c);
	FUN_00867990();
	g_unk0x008a4b30 = 0;
	g_unk0x05ca7974 = 1;
	g_unk0x05ca7978 = 1;
	return 1;
}

// FUNCTION: ISLAND2 0x0042ca00
int FUN_0042ca00(struct sUnk00401b8e* a, int b)
{
	int number = FUN_0042eb90(a, b, 0);

	if (number == NOT_SET)
		return NOT_SET;
	return number;
}

// FUNCTION: ISLAND2 0x0042ca20
int FUN_0042ca20(struct sUnk00401b8e* a, int b, int c)
{
	int number = FUN_0042eb90(a, b, c != 0);

	if (number == NOT_SET)
		return NOT_SET;
	return number;
}

// FUNCTION: ISLAND2 0x0042ca50
void FUN_0042ca50(int a, int b, int c, struct sUnk0042ca50* d, int e)
{
	FUN_0042ecb0(a, b, c, d, e);
}

// FUNCTION: ISLAND2 0x0042ca80
void FUN_0042ca80(int a, const char* name, struct Matrix4* c)
{
	char path[260];

	sprintf(path, "%s\\brickmorph\\%s", g_unk0x00975d38, name);
	FUN_0042ed40(a, path, c);
}

// FUNCTION: ISLAND2 0x0042cac0
void FUN_0042cac0()
{
	if (g_unk0x05ca7978) {
		if (!g_unk0x05ca7974) {
			g_unk0x05ca7974 = 1;
			g_unk0x05ca7978 = 0;
			return;
		}
		FUN_00867b00();
		FUN_0042ee50();
		FUN_00867b30(g_unk0x05d045a0);
	}
}

// FUNCTION: ISLAND2 0x0042cb00
void FUN_0042cb00()
{
	if (g_unk0x05ca7974) {
		FUN_0042e670();
		FUN_0042f8c0();
		FUN_00867a80();
		g_unk0x05ca7974 = 0;
		g_unk0x008a4b30 = 1;
		g_unk0x05ca7978 = 0;
	}
}

// FUNCTION: ISLAND2 0x0042cb40
int FUN_0042cb40(int a)
{
	return FUN_0042efd0(a);
}

// FUNCTION: ISLAND2 0x0042cb50
void FUN_0042cb50(int a, struct Matrix4* b)
{
	FUN_0042f020(a, b);
}

// FUNCTION: ISLAND2 0x0042cb70
void FUN_0042cb70(struct sUnk00401b8e* a, int b)
{
	FUN_0042f080(a, b);
}

// FUNCTION: ISLAND2 0x0042cb90
void FUN_0042cb90(int a, int b)
{
	FUN_0042f230(a, b);
}

// FUNCTION: ISLAND2 0x0042cbb0
void FUN_0042cbb0(int a, float b)
{
	FUN_0042f270(a, b);
}

// FUNCTION: ISLAND2 0x0042cbd0
void FUN_0042cbd0(int a)
{
	FUN_0042e7e0(a);
}

// FUNCTION: ISLAND2 0x0042cbe0
void FUN_0042cbe0(int a, float b)
{
	FUN_0042f2a0(a, b);
}

// Makes the dictionaries of the colours, the bricks and the parts.
// FUNCTION: ISLAND2 0x0042cc00
void FUN_0042cc00()
{
	g_unk0x05d04590 = FUN_00440bf0(22);
	g_unk0x05ca7984 = FUN_00440bf0(267);
	g_unk0x05d0458c = FUN_00440bf0(30);
	g_unk0x05d04594 = FUN_00440bf0(3);

	FUN_00440cc4(g_unk0x05d04590, "DKGREY", 0);
	FUN_00440cc4(g_unk0x05d04590, "DKGREEN", 1);
	FUN_00440cc4(g_unk0x05d04590, "RED", 2);
	FUN_00440cc4(g_unk0x05d04590, "BLUE", 3);
	FUN_00440cc4(g_unk0x05d04590, "BLACK", 4);
	FUN_00440cc4(g_unk0x05d04590, "WHITE", 5);
	FUN_00440cc4(g_unk0x05d04590, "GREEN", 6);
	FUN_00440cc4(g_unk0x05d04590, "YELLOW", 7);
	FUN_00440cc4(g_unk0x05d04590, "BUFF", 8);
	FUN_00440cc4(g_unk0x05d04590, "BROWN", 9);
	FUN_00440cc4(g_unk0x05d04590, "LTGREY", 10);
	FUN_00440cc4(g_unk0x05d04590, "LTGREEN", 11);
	FUN_00440cc4(g_unk0x05d04590, "ORANGE", 12);
	FUN_00440cc4(g_unk0x05d04590, "DKBLUE", 13);
	FUN_00440cc4(g_unk0x05d04590, "UNUSED14", 14);
	FUN_00440cc4(g_unk0x05d04590, "UNUSED15", 15);
	FUN_00440cc4(g_unk0x05d04590, "TRANS_BLUE", 16);
	FUN_00440cc4(g_unk0x05d04590, "TRANS_RED", 17);
	FUN_00440cc4(g_unk0x05d04590, "TRANS_LTGREY", 18);
	FUN_00440cc4(g_unk0x05d04590, "TRANS_GREEN", 19);
	FUN_00440cc4(g_unk0x05d04590, "TRANS_YELLOW", 20);
	FUN_00440cc4(g_unk0x05d04590, "TRANS_LIME", 21);

	FUN_00440cc4(g_unk0x05ca7984, "antenna_sidespokes", 0);
	FUN_00440cc4(g_unk0x05ca7984, "antenna6", 1);
	FUN_00440cc4(g_unk0x05ca7984, "antenna8_whip_flag", 2);
	FUN_00440cc4(g_unk0x05ca7984, "antenna8_whip", 3);
	FUN_00440cc4(g_unk0x05ca7984, "arch2x8x1", 4);
	FUN_00440cc4(g_unk0x05ca7984, "awning", 5);
	FUN_00440cc4(g_unk0x05ca7984, "balcony01", 6);
	FUN_00440cc4(g_unk0x05ca7984, "bar1x6_studs", 7);
	FUN_00440cc4(g_unk0x05ca7984, "bar4x2", 8);
	FUN_00440cc4(g_unk0x05ca7984, "bar4x2_studs", 9);
	FUN_00440cc4(g_unk0x05ca7984, "bar4x3_window", 10);
	FUN_00440cc4(g_unk0x05ca7984, "bar7x3_clips", 11);
	FUN_00440cc4(g_unk0x05ca7984, "camera_body", 12);
	FUN_00440cc4(g_unk0x05ca7984, "car_base4x10", 13);
	FUN_00440cc4(g_unk0x05ca7984, "car_base4x13", 14);
	FUN_00440cc4(g_unk0x05ca7984, "car_boot", 15);
	FUN_00440cc4(g_unk0x05ca7984, "car_dash", 16);
	FUN_00440cc4(g_unk0x05ca7984, "car_door3x1_left", 17);
	FUN_00440cc4(g_unk0x05ca7984, "car_door3x1_right", 18);
	FUN_00440cc4(g_unk0x05ca7984, "car_engine", 19);
	FUN_00440cc4(g_unk0x05ca7984, "car_grill", 20);
	FUN_00440cc4(g_unk0x05ca7984, "car_mudguard", 21);
	FUN_00440cc4(g_unk0x05ca7984, "car_mudguard_str", 22);
	FUN_00440cc4(g_unk0x05ca7984, "car_seat", 23);
	FUN_00440cc4(g_unk0x05ca7984, "car_steeringwheel", 24);
	FUN_00440cc4(g_unk0x05ca7984, "chair", 25);
	FUN_00440cc4(g_unk0x05ca7984, "cone1x1", 26);
	FUN_00440cc4(g_unk0x05ca7984, "cylinder4x4_1h", 27);
	FUN_00440cc4(g_unk0x05ca7984, "cylinder4x4_5h", 28);
	FUN_00440cc4(g_unk0x05ca7984, "dingy", 29);
	FUN_00440cc4(g_unk0x05ca7984, "dingy_prop", 30);
	FUN_00440cc4(g_unk0x05ca7984, "dingy_pummel", 31);
	FUN_00440cc4(g_unk0x05ca7984, "dish2x2", 32);
	FUN_00440cc4(g_unk0x05ca7984, "dish6x6_webbed", 33);
	FUN_00440cc4(g_unk0x05ca7984, "door4x3_window", 34);
	FUN_00440cc4(g_unk0x05ca7984, "door4x5_1pane", 35);
	FUN_00440cc4(g_unk0x05ca7984, "door4x5_4pane", 36);
	FUN_00440cc4(g_unk0x05ca7984, "door4x5_6pane", 37);
	FUN_00440cc4(g_unk0x05ca7984, "door4x6_1pane", 38);
	FUN_00440cc4(g_unk0x05ca7984, "door4x6_frame", 39);
	FUN_00440cc4(g_unk0x05ca7984, "fat10x10", 40);
	FUN_00440cc4(g_unk0x05ca7984, "fat10x12", 41);
	FUN_00440cc4(g_unk0x05ca7984, "fat10x2", 42);
	FUN_00440cc4(g_unk0x05ca7984, "fat10x4", 43);
	FUN_00440cc4(g_unk0x05ca7984, "fat12x12", 44);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x1_5h", 45);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x1_6h", 46);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x1_handle", 47);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x1_headlight", 48);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x1", 49);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x1_round", 50);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x1_roundhole", 51);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x2_45slope", 52);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x2_45slopeinvert_cnr", 53);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x2_45slopeinvert", 54);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x3_33slope_corner", 55);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x3_33slope", 56);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x3_33slopeinvert", 57);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x4_18slope", 58);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x1_hinge_hole", 59);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x1_hinge_pin", 60);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x1", 61);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x1_pin", 62);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x2_45slope_cnr", 63);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x2_45slope", 64);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x2_45slopeinvert", 65);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x2_clips", 66);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x2", 67);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x2_pin", 68);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x3_33slope", 69);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x3_33slopeinvert", 70);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x4_18slope", 71);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x1_6h", 72);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x1", 73);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x1x2_66slope", 74);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x2_curve", 75);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x2", 76);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x2x2_66slope", 77);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x2x2_66slope_cnr", 78);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x2x8_66slope", 79);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x3_33slopeinvert", 80);
	FUN_00440cc4(g_unk0x05ca7984, "fat3x3_33slope_cnrinvert", 81);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x1", 82);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x10", 83);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x12", 84);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x2_dbinv45", 85);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x2", 86);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x3_33slope", 87);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x3_33slopeinvert", 88);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x4", 89);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x4_18slope_cnr", 90);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x6", 91);
	FUN_00440cc4(g_unk0x05ca7984, "fat4x8", 92);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x1_6h", 93);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x1", 94);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x10", 95);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x12", 96);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x1x6_66slope", 97);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x2_45dslope_", 98);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x2", 99);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x6_boatbow", 100);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x6", 101);
	FUN_00440cc4(g_unk0x05ca7984, "fat6x8", 102);
	FUN_00440cc4(g_unk0x05ca7984, "fat8x1", 103);
	FUN_00440cc4(g_unk0x05ca7984, "fat8x10", 104);
	FUN_00440cc4(g_unk0x05ca7984, "fat8x12", 105);
	FUN_00440cc4(g_unk0x05ca7984, "fat8x2", 106);
	FUN_00440cc4(g_unk0x05ca7984, "fat8x8", 107);
	FUN_00440cc4(g_unk0x05ca7984, "flap4x3_hinged", 108);
	FUN_00440cc4(g_unk0x05ca7984, "flat1x4_tophinge", 109);
	FUN_00440cc4(g_unk0x05ca7984, "flat2x1", 110);
	FUN_00440cc4(g_unk0x05ca7984, "flat4x1", 111);
	FUN_00440cc4(g_unk0x05ca7984, "flat6x1", 112);
	FUN_00440cc4(g_unk0x05ca7984, "flat8x1", 113);
	FUN_00440cc4(g_unk0x05ca7984, "garage_door_frame", 114);
	FUN_00440cc4(g_unk0x05ca7984, "garage_door", 115);
	FUN_00440cc4(g_unk0x05ca7984, "grill2x1", 116);
	FUN_00440cc4(g_unk0x05ca7984, "handlebar", 117);
	FUN_00440cc4(g_unk0x05ca7984, "hemisphere4x4_base", 118);
	FUN_00440cc4(g_unk0x05ca7984, "hemisphere4x4", 119);
	FUN_00440cc4(g_unk0x05ca7984, "hinge2x1_base", 120);
	FUN_00440cc4(g_unk0x05ca7984, "hinge2x1_top", 121);
	FUN_00440cc4(g_unk0x05ca7984, "hinge2x2_top", 122);
	FUN_00440cc4(g_unk0x05ca7984, "hingerod12", 123);
	FUN_00440cc4(g_unk0x05ca7984, "hook", 124);
	FUN_00440cc4(g_unk0x05ca7984, "hose_garage", 125);
	FUN_00440cc4(g_unk0x05ca7984, "hose_nozzle", 126);
	FUN_00440cc4(g_unk0x05ca7984, "hose_space", 127);
	FUN_00440cc4(g_unk0x05ca7984, "hosp_sign", 128);
	FUN_00440cc4(g_unk0x05ca7984, "klaxon", 129);
	FUN_00440cc4(g_unk0x05ca7984, "l_s_globe", 130);
	FUN_00440cc4(g_unk0x05ca7984, "lasergun", 131);
	FUN_00440cc4(g_unk0x05ca7984, "lever_base", 132);
	FUN_00440cc4(g_unk0x05ca7984, "lever", 133);
	FUN_00440cc4(g_unk0x05ca7984, "loudhailer", 134);
	FUN_00440cc4(g_unk0x05ca7984, "mast", 135);
	FUN_00440cc4(g_unk0x05ca7984, "panel2x4x3", 136);
	FUN_00440cc4(g_unk0x05ca7984, "panel4x3_window", 137);
	FUN_00440cc4(g_unk0x05ca7984, "parasol", 138);
	FUN_00440cc4(g_unk0x05ca7984, "parasol_stand", 139);
	FUN_00440cc4(g_unk0x05ca7984, "parasol_table", 140);
	FUN_00440cc4(g_unk0x05ca7984, "pizzaoven_door", 141);
	FUN_00440cc4(g_unk0x05ca7984, "police_car_box", 142);
	FUN_00440cc4(g_unk0x05ca7984, "prop_large", 143);
	FUN_00440cc4(g_unk0x05ca7984, "prop_rotor", 144);
	FUN_00440cc4(g_unk0x05ca7984, "prop_small_base2x2", 145);
	FUN_00440cc4(g_unk0x05ca7984, "prop_small", 146);
	FUN_00440cc4(g_unk0x05ca7984, "roadsign_oct", 147);
	FUN_00440cc4(g_unk0x05ca7984, "roof2x1_sloped", 148);
	FUN_00440cc4(g_unk0x05ca7984, "roof2x2_sloped_cnr", 150);
	FUN_00440cc4(g_unk0x05ca7984, "roof2x2", 149);
	FUN_00440cc4(g_unk0x05ca7984, "roof4x2", 151);
	FUN_00440cc4(g_unk0x05ca7984, "roof4x2_sloped", 152);
	FUN_00440cc4(g_unk0x05ca7984, "shutter", 153);
	FUN_00440cc4(g_unk0x05ca7984, "shuttle_engine", 154);
	FUN_00440cc4(g_unk0x05ca7984, "space_tower_arm", 155);
	FUN_00440cc4(g_unk0x05ca7984, "support_angle", 156);
	FUN_00440cc4(g_unk0x05ca7984, "support_str_tall", 157);
	FUN_00440cc4(g_unk0x05ca7984, "tap1x1", 158);
	FUN_00440cc4(g_unk0x05ca7984, "thin_2x1_offset", 159);
	FUN_00440cc4(g_unk0x05ca7984, "thin10x1", 160);
	FUN_00440cc4(g_unk0x05ca7984, "thin10x10", 161);
	FUN_00440cc4(g_unk0x05ca7984, "thin10x12", 162);
	FUN_00440cc4(g_unk0x05ca7984, "thin10x2", 163);
	FUN_00440cc4(g_unk0x05ca7984, "thin12x12", 164);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x1_clip_horz", 165);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x1_clip", 166);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x1_clip_vert", 167);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x1_cliplight", 168);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x1", 169);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x1_round", 170);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x2_1stud", 171);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x2_handle", 172);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x2_handle2", 173);
	FUN_00440cc4(g_unk0x05ca7984, "thin1x2_jet", 174);
	FUN_00440cc4(g_unk0x05ca7984, "thin2x1_2fingers", 175);
	FUN_00440cc4(g_unk0x05ca7984, "thin2x1_handle", 176);
	FUN_00440cc4(g_unk0x05ca7984, "thin2x1_hinge_hole", 177);
	FUN_00440cc4(g_unk0x05ca7984, "thin2x1_hinge_pin", 178);
	FUN_00440cc4(g_unk0x05ca7984, "thin2x1_hook", 179);
	FUN_00440cc4(g_unk0x05ca7984, "thin2x1", 180);
	FUN_00440cc4(g_unk0x05ca7984, "thin2x2_hole", 182);
	FUN_00440cc4(g_unk0x05ca7984, "thin2x2", 181);
	FUN_00440cc4(g_unk0x05ca7984, "thin2x2_upright", 183);
	FUN_00440cc4(g_unk0x05ca7984, "thin3x2", 184);
	FUN_00440cc4(g_unk0x05ca7984, "thin3x2_rounded", 185);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x1_hinge_door", 186);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x1", 187);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x10", 188);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x12", 189);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x2_hinge", 190);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x2", 191);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x4", 192);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x4_shuttleroof", 193);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x6", 194);
	FUN_00440cc4(g_unk0x05ca7984, "thin4x8", 195);
	FUN_00440cc4(g_unk0x05ca7984, "thin5x2_zbend", 196);
	FUN_00440cc4(g_unk0x05ca7984, "thin6x1", 197);
	FUN_00440cc4(g_unk0x05ca7984, "thin6x10", 198);
	FUN_00440cc4(g_unk0x05ca7984, "thin6x12", 199);
	FUN_00440cc4(g_unk0x05ca7984, "thin6x2", 200);
	FUN_00440cc4(g_unk0x05ca7984, "thin6x6", 201);
	FUN_00440cc4(g_unk0x05ca7984, "thin6x6_boatbow", 202);
	FUN_00440cc4(g_unk0x05ca7984, "thin6x7_boatbow", 203);
	FUN_00440cc4(g_unk0x05ca7984, "thin6x8", 204);
	FUN_00440cc4(g_unk0x05ca7984, "thin8x1", 205);
	FUN_00440cc4(g_unk0x05ca7984, "thin8x10", 206);
	FUN_00440cc4(g_unk0x05ca7984, "thin8x12", 207);
	FUN_00440cc4(g_unk0x05ca7984, "thin8x2", 208);
	FUN_00440cc4(g_unk0x05ca7984, "thin8x8", 209);
	FUN_00440cc4(g_unk0x05ca7984, "track", 210);
	FUN_00440cc4(g_unk0x05ca7984, "track_arch", 211);
	FUN_00440cc4(g_unk0x05ca7984, "wedge4x4_triple_but", 212);
	FUN_00440cc4(g_unk0x05ca7984, "wedge4x4_triple", 213);
	FUN_00440cc4(g_unk0x05ca7984, "wedge6x4_invert", 214);
	FUN_00440cc4(g_unk0x05ca7984, "wedge6x4", 215);
	FUN_00440cc4(g_unk0x05ca7984, "wheel01", 216);
	FUN_00440cc4(g_unk0x05ca7984, "wheel02", 217);
	FUN_00440cc4(g_unk0x05ca7984, "winch", 218);
	FUN_00440cc4(g_unk0x05ca7984, "winch_wheel", 219);
	FUN_00440cc4(g_unk0x05ca7984, "window_bay", 220);
	FUN_00440cc4(g_unk0x05ca7984, "window_bay_mantle", 221);
	FUN_00440cc4(g_unk0x05ca7984, "window_info_cornersolid", 222);
	FUN_00440cc4(g_unk0x05ca7984, "window_info_straight", 223);
	FUN_00440cc4(g_unk0x05ca7984, "window_shuttle", 224);
	FUN_00440cc4(g_unk0x05ca7984, "window_space_roof", 225);
	FUN_00440cc4(g_unk0x05ca7984, "window1x4x3_", 226);
	FUN_00440cc4(g_unk0x05ca7984, "window1x4x3_1pane", 227);
	FUN_00440cc4(g_unk0x05ca7984, "window1x4x3", 228);
	FUN_00440cc4(g_unk0x05ca7984, "window1x4x3_shut", 229);
	FUN_00440cc4(g_unk0x05ca7984, "window1x4x4_1pane", 230);
	FUN_00440cc4(g_unk0x05ca7984, "window1x4x5_1pane", 231);
	FUN_00440cc4(g_unk0x05ca7984, "window2x4x3_sloped", 232);
	FUN_00440cc4(g_unk0x05ca7984, "window3x4x4_invert", 233);
	FUN_00440cc4(g_unk0x05ca7984, "window4x2", 234);
	FUN_00440cc4(g_unk0x05ca7984, "window4x4x3sloped_2pane", 235);
	FUN_00440cc4(g_unk0x05ca7984, "window4x6_3pane", 236);
	FUN_00440cc4(g_unk0x05ca7984, "window6x2_45dslope", 237);
	FUN_00440cc4(g_unk0x05ca7984, "window6x3", 238);
	FUN_00440cc4(g_unk0x05ca7984, "windscreen2x4", 239);
	FUN_00440cc4(g_unk0x05ca7984, "windscreen3x4", 240);
	FUN_00440cc4(g_unk0x05ca7984, "windscreen4x4x3_hinge", 241);
	FUN_00440cc4(g_unk0x05ca7984, "windscreen6x3", 242);
	FUN_00440cc4(g_unk0x05ca7984, "wing16x14", 243);
	FUN_00440cc4(g_unk0x05ca7984, "wing3x3_thin", 244);
	FUN_00440cc4(g_unk0x05ca7984, "wing4x4", 245);
	FUN_00440cc4(g_unk0x05ca7984, "wing6x3", 246);
	FUN_00440cc4(g_unk0x05ca7984, "wing7x12_left", 247);
	FUN_00440cc4(g_unk0x05ca7984, "wing7x12_right", 248);
	FUN_00440cc4(g_unk0x05ca7984, "wing9x4", 249);
	FUN_00440cc4(g_unk0x05ca7984, "fat10x1", 250);
	FUN_00440cc4(g_unk0x05ca7984, "fat12x1", 251);
	FUN_00440cc4(g_unk0x05ca7984, "flat1x1", 252);
	FUN_00440cc4(g_unk0x05ca7984, "flat2x2", 253);
	FUN_00440cc4(g_unk0x05ca7984, "window4x6_1pane", 254);
	FUN_00440cc4(g_unk0x05ca7984, "fat1x1_eye", 255);
	FUN_00440cc4(g_unk0x05ca7984, "fat2x2_eye", 256);
	FUN_00440cc4(g_unk0x05ca7984, "brick00", 257);
	FUN_00440cc4(g_unk0x05ca7984, "brick01", 258);
	FUN_00440cc4(g_unk0x05ca7984, "brick02", 259);
	FUN_00440cc4(g_unk0x05ca7984, "brick03", 260);
	FUN_00440cc4(g_unk0x05ca7984, "brick04", 261);
	FUN_00440cc4(g_unk0x05ca7984, "brick05", 262);
	FUN_00440cc4(g_unk0x05ca7984, "brick06", 263);
	FUN_00440cc4(g_unk0x05ca7984, "brick07", 264);
	FUN_00440cc4(g_unk0x05ca7984, "brick08", 265);
	FUN_00440cc4(g_unk0x05ca7984, "brick09", 266);

	FUN_00440cc4(g_unk0x05d0458c, "AUTO09", 0);
	FUN_00440cc4(g_unk0x05d0458c, "AUTO08", 1);
	FUN_00440cc4(g_unk0x05d0458c, "AUTO07", 2);
	FUN_00440cc4(g_unk0x05d0458c, "AUTO06", 3);
	FUN_00440cc4(g_unk0x05d0458c, "AUTO05", 4);
	FUN_00440cc4(g_unk0x05d0458c, "AUTO04", 5);
	FUN_00440cc4(g_unk0x05d0458c, "AUTO03", 6);
	FUN_00440cc4(g_unk0x05d0458c, "AUTO02", 7);
	FUN_00440cc4(g_unk0x05d0458c, "AUTO01", 8);
	FUN_00440cc4(g_unk0x05d0458c, "AUTO00", 9);
	FUN_00440cc4(g_unk0x05d0458c, "PART00", 10);
	FUN_00440cc4(g_unk0x05d0458c, "PART01", 11);
	FUN_00440cc4(g_unk0x05d0458c, "PART02", 12);
	FUN_00440cc4(g_unk0x05d0458c, "PART03", 13);
	FUN_00440cc4(g_unk0x05d0458c, "PART04", 14);
	FUN_00440cc4(g_unk0x05d0458c, "PART05", 15);
	FUN_00440cc4(g_unk0x05d0458c, "PART06", 16);
	FUN_00440cc4(g_unk0x05d0458c, "PART07", 17);
	FUN_00440cc4(g_unk0x05d0458c, "PART08", 18);
	FUN_00440cc4(g_unk0x05d0458c, "PART09", 19);
	FUN_00440cc4(g_unk0x05d0458c, "PART10", 20);
	FUN_00440cc4(g_unk0x05d0458c, "PART11", 21);
	FUN_00440cc4(g_unk0x05d0458c, "PART12", 22);
	FUN_00440cc4(g_unk0x05d0458c, "PART13", 23);
	FUN_00440cc4(g_unk0x05d0458c, "PART14", 24);
	FUN_00440cc4(g_unk0x05d0458c, "PART15", 25);
	FUN_00440cc4(g_unk0x05d0458c, "PART16", 26);
	FUN_00440cc4(g_unk0x05d0458c, "PART17", 27);
	FUN_00440cc4(g_unk0x05d0458c, "PART18", 28);
	FUN_00440cc4(g_unk0x05d0458c, "PART19", 29);

	FUN_00440cc4(g_unk0x05d04594, "AUTO", 0);
	FUN_00440cc4(g_unk0x05d04594, "BASEDON", 1);
	FUN_00440cc4(g_unk0x05d04594, "VECTOR", 2);
}
