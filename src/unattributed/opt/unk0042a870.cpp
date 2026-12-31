// Lies next to ms\GSMS\c_src\SwapText.c or ms\GSMS\c_src\GSMS_TXT.c. Can hold parts of that, or files without a name.
#include <string.h>
#include <windows.h>

#include "Platform.h"
#include "Collision.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "SDAnim.h"
#include "SDGLIB_Interface.h"
#include "SDMode.h"
#include "unattributed/opt/c_hdrs/unk0040a640.h"
#include "unattributed/opt/c_hdrs/unk0040e1c0.h"
#include "unattributed/opt/c_hdrs/unk0040f790.h"
#include "unattributed/opt/c_hdrs/unk00861e40.h"
#include "unattributed/opt/c_hdrs/unk00862050.h"
#include "unattributed/opt/c_hdrs/unk00864e00.h"
#include "unattributed/opt/c_hdrs/unk0042b6c0.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

#define NOT_SET ((int) 0xbabababa)

// GLOBAL: ISLAND2 0x008a4810
int g_unk0x008a4810 = 1;
// GLOBAL: ISLAND2 0x008a4814
float g_unk0x008a4814[5] = {1.0f, 0.8f, 0.6f, 0.4f, 0.2f};
// GLOBAL: ISLAND2 0x008a4890
float g_unk0x008a4890 = 3.0f;
// GLOBAL: ISLAND2 0x008a4898
struct Matrix4 g_unk0x008a4898 = {{{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}}};
// GLOBAL: ISLAND2 0x008a48d8
struct Matrix4* g_unk0x008a48d8 = &g_unk0x008a4898;
// GLOBAL: ISLAND2 0x008a48dc
int g_unk0x008a48dc = 1;
// How long a frame should take.
// GLOBAL: ISLAND2 0x009d28d0
__int64 g_unk0x009d28d0;
// GLOBAL: ISLAND2 0x009d28d8
LARGE_INTEGER g_unk0x009d28d8;
// GLOBAL: ISLAND2 0x009d28e0
int g_unk0x009d28e0[1000];
// GLOBAL: ISLAND2 0x009d3880
struct Vector3 g_unk0x009d3880[1000];
// GLOBAL: ISLAND2 0x009d6760
int g_unk0x009d6760;
// GLOBAL: ISLAND2 0x009d6768
LARGE_INTEGER g_unk0x009d6768;
// GLOBAL: ISLAND2 0x009d6778
LARGE_INTEGER g_unk0x009d6778;
// GLOBAL: ISLAND2 0x009d6780
float g_unk0x009d6780[1000];
// GLOBAL: ISLAND2 0x009d7720
LARGE_INTEGER g_unk0x009d7720;
// GLOBAL: ISLAND2 0x009d7728
__int64 g_unk0x009d7728;
// GLOBAL: ISLAND2 0x009d7790
int g_unk0x009d7790;
// GLOBAL: ISLAND2 0x009d7794
unsigned int g_unk0x009d7794;
// GLOBAL: ISLAND2 0x009d7798
int g_unk0x009d7798;
// GLOBAL: ISLAND2 0x009d779c
int g_unk0x009d779c;
// GLOBAL: ISLAND2 0x009d77ac
int g_unk0x009d77ac;
// GLOBAL: ISLAND2 0x009d77b0
int g_unk0x009d77b0;
// GLOBAL: ISLAND2 0x009d77b4
int g_unk0x009d77b4;

// FUNCTION: ISLAND2 0x0042a870
void FUN_0042a870(int a)
{
	static unsigned long shown;

	// The turning picture while loading. Without it a test does not depend on what is loaded, and is faster.
	if (IsTestMode())
		return;
	// Not in the original, which shows it after each part it loads. Each time waits for the screen, and that took most of the time of loading.
	if (PlatformTicks() - shown < 30)
		return;
	PlatformSetLoading(1);
	FUN_0040a3a0(0);
	FUN_0040a510();
	PlatformSetLoading(0);
	shown = PlatformTicks();
}

// FUNCTION: ISLAND2 0x0042a890
void FUN_0042a890(float a)
{
	FUN_00861e80(a);
}

// FUNCTION: ISLAND2 0x0042a8a0
void FUN_0042a8a0(float a)
{
	FUN_00861e90(a);
}

// FUNCTION: ISLAND2 0x0042a8b0
float FUN_0042a8b0()
{
	return g_unk0x008929b0;
}

// FUNCTION: ISLAND2 0x0042a8c0
float FUN_0042a8c0()
{
	return g_unk0x008929ac;
}

// FUNCTION: ISLAND2 0x0042a8d0
void FUN_0042a8d0()
{
	g_unk0x008929b0 = 400.0f;
	g_unk0x009d7794 = 0;
	g_unk0x009d779c = 0;
}

// FUNCTION: ISLAND2 0x0042a8f0
void FUN_0042a8f0(float a)
{
	g_unk0x009d7794 = 0;
	g_unk0x008929b0 = a;
	g_unk0x009d779c = 0;
}

// FUNCTION: ISLAND2 0x0042a910
void FUN_0042a910(int a, int b)
{
	int difference;

	if (g_unk0x009d7790) {
		if (b - g_unk0x009d7798 != 1) {
			g_unk0x009d7798 = b;
			g_unk0x009d779c = 0;
			return;
		}
		g_unk0x009d7798 = b;
		if (g_unk0x009d779c++ >= 10) {
			g_unk0x009d7798 = b;
			if (a < 0) {
				if (g_unk0x009d7794 == 4) {
					if (g_unk0x008929b0 < 390.0f)
						g_unk0x008929b0 += 50.0f;
					else
						g_unk0x009d7794 += a;
				}
				else if (g_unk0x009d7794 > 0) {
					g_unk0x009d7794 += a;
				}
			}
			else {
				if (g_unk0x009d7794 < 4)
					g_unk0x009d7794 += a;
				else if (g_unk0x008929b0 > 240.0f)
					g_unk0x008929b0 -= 50.0f;
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0042a9e0
void FUN_0042a9e0(int a)
{
	g_unk0x009d6760 = a;
	g_unk0x009d6778.QuadPart = PlatformCounterFrequency();
	g_unk0x009d28d0 = (__int64) (g_unk0x009d6778.QuadPart * (1.0 / 30.0));
	g_unk0x009d6768.QuadPart = PlatformCounter();
	g_unk0x009d28d8 = g_unk0x009d6768;
}

// FUNCTION: ISLAND2 0x0042aa40
void FUN_0042aa40(int a)
{
	float t;

	if (g_unk0x008a4810) {
		g_unk0x009d7720.QuadPart = PlatformCounter();
		g_unk0x009d7728 = PlatformFrameLength(g_unk0x009d7720.QuadPart - g_unk0x009d28d8.QuadPart, g_unk0x009d28d0);
		if (g_unk0x009d7728 < g_unk0x009d28d0) {
			if (g_unk0x009d7728 < g_unk0x009d28d0 - 10000)
				FUN_0042a910(-1, a);
		}
		else if (g_unk0x009d7728 > g_unk0x009d28d0) {
			FUN_0042a910(1, a);
		}
		if (a < 5) {
			g_unk0x008a0850 = 1.0f;
			t = 1.0f;
		}
		else {
			t = (float) g_unk0x009d7728 / (float) g_unk0x009d28d0;
			if (t > 15.0f)
				t = 1.0f;
		}
		if (t / g_unk0x008a0850 >= g_unk0x008a4890)
			g_unk0x008a0850 *= g_unk0x008a4890;
		else
			g_unk0x008a0850 = t;
		g_unk0x008a0854 = 1.0f / g_unk0x008a0850;
		g_unk0x009d28d8 = g_unk0x009d7720;
		if (a - g_unk0x009d6760 >= 30) {
			g_unk0x009d6768 = g_unk0x009d7720;
			g_unk0x009d6760 = a;
			g_unk0x009d77ac = 0;
			g_unk0x009d77b0 = 0;
			g_unk0x009d77b4 = 0;
		}
	}
}

// FUNCTION: ISLAND2 0x0042ab90
int FUN_0042ab90(struct sUnk00425a90* a, struct sUnk00401b8e* b)
{
	struct Vector3 position;
	float distance, scale, limit;
	unsigned int first, i;
	int lod;

	if (a->unk0x04 <= 1)
		return 0;
	if (b->unk0x60 & 0x100)
		return 0;
	if (b->unk0x60 & 0x200)
		return 1;
	if (b->unk0x60 & 0x400 && a->unk0x04 >= 2)
		return 2;
	position.x = b->unk0x0c.x;
	position.y = b->unk0x0c.y;
	position.z = b->unk0x0c.z;
	distance = FUN_0040a260(&position);
	distance = distance * g_unk0x008929a8;
	if (!strnicmp(b->unk0x00, "PEPP", 4)) {
		scale = 1.0f;
		lod = 0;
		first = 0;
	}
	else {
		if (g_unk0x009d7790 == 2) {
			scale = g_unk0x008a4814[g_unk0x009d7794];
			first = 1;
		}
		else {
			scale = 1.0f;
			first = g_unk0x009d7794 + 1;
		}
		if (first >= a->unk0x04)
			return a->unk0x04 - 1;
		lod = first - 1;
		if (lod < 0)
			lod = 0;
	}
	for (i = first; i < a->unk0x04; i++) {
		limit = a->unk0x10[i].unk0x04 * scale;
		if (distance > limit * limit)
			lod = i;
	}
	return lod;
}

// FUNCTION: ISLAND2 0x0042acd0
void FUN_0042acd0(struct Matrix4* a)
{
	g_unk0x008a48d8 = &g_unk0x008a4898;
	if (a)
		g_unk0x008a48d8 = a;
}

// FUNCTION: ISLAND2 0x0042acf0
void FUN_0042acf0(struct sUnk00401b8e* a, struct Matrix4* b)
{
	struct sUnk00425a90* model = a->unk0x04;
	struct sUnk00425a90* part;
	struct Matrix4 world, local;
	struct Matrix4* bones;
	struct sUnk00425bb0* mesh;
	int lod, n;
	unsigned int i;

	FUN_0042367a(a->unk0x08, b);
	bones = FUN_00423822(a->unk0x08);
	if (g_unk0x008a48dc) {
		lod = FUN_0042ab90(model, a);
		if (lod >= 0) {
			mesh = &model->unk0x10[lod];
			FUN_00861b50(mesh->unk0x08, mesh->unk0x0c, mesh->unk0x10, bones);
			for (i = 0; i < 10; i++) {
				if (model->unk0x0c[i].unk0x00) {
					part = model->unk0x0c[i].unk0x08;
					n = lod >= (int) part->unk0x04 ? part->unk0x04 - 1 : lod;
					if (model->unk0x0c[i].unk0x04 != -1) {
						FUN_004225e5(&world, &a->unk0x0c, &bones[model->unk0x0c[i].unk0x04]);
						if (!model->unk0x0c[i].unk0x0c) {
							FUN_00410e00(&world);
						}
						else {
							FUN_004225e5(&local, &world, model->unk0x0c[i].unk0x0c);
							FUN_00410e00(&local);
						}
					}
					else if (!model->unk0x0c[i].unk0x0c) {
						FUN_00410e00(&local);
					}
					else {
						FUN_004225e5(&local, model->unk0x0c[i].unk0x0c, &a->unk0x0c);
						FUN_00410e00(&local);
					}
					mesh = &part->unk0x10[n];
					if (mesh->unk0x10 != 0xffffff)
						FUN_00861b30(mesh->unk0x08, mesh->unk0x0c, 1);
					else
						FUN_00861b30(mesh->unk0x08, mesh->unk0x0c, 2);
				}
			}
		}
	}
	FUN_0042c180(a);
}

// FUNCTION: ISLAND2 0x0042ae80
void FUN_0042ae80(struct sUnk00401b8e* a, int b)
{
	struct sUnk00429720* p;
	int count = 0;
	int i;
	struct sUnk00401b8e* actor;

	actor = a;
	for (i = 0; i < b; i++, actor++) {
		if (!(actor->unk0x60 & 2)) {
			actor->unk0x60 &= ~1;
		}
		else {
			p = (struct sUnk00429720*) actor->unk0x58;
			if (actor->unk0x58 != NOT_SET && actor->unk0x58) {
				FUN_00422772(&g_unk0x009d3880[count], &actor->unk0x0c, &p->unk0x0c);
				g_unk0x009d6780[count] = p->unk0x24;
				count++;
			}
			else {
				actor->unk0x60 |= 1;
			}
		}
	}
	FUN_0040a720(g_unk0x009d3880, g_unk0x009d6780, count, g_unk0x009d28e0);
	actor = a;
	count = 0;
	for (i = 0; i < b; i++, actor++) {
		if (actor->unk0x60 & 2) {
			p = (struct sUnk00429720*) actor->unk0x58;
			if (actor->unk0x58 != NOT_SET && actor->unk0x58) {
				if (g_unk0x009d28e0[count])
					actor->unk0x60 |= 1;
				else
					actor->unk0x60 &= ~1;
				count++;
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0042af70
void FUN_0042af70(struct sUnk00401b8e* a, int b, struct sUnk00424c9c* c)
{
	struct Vector3 center;
	struct Matrix4 world;
	struct sUnk00429720* p;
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
	FUN_00410e00(&world);
	for (i = 0; i < b; i++) {
		if (!(a[i].unk0x60 & 2)) {
			a[i].unk0x60 &= ~1;
		}
		else {
			p = (struct sUnk00429720*) a[i].unk0x58;
			if (a[i].unk0x58 != NOT_SET && a[i].unk0x58) {
				FUN_00422772(&center, &a[i].unk0x0c, &p->unk0x0c);
				if (FUN_004109c0(&center, p->unk0x24))
					a[i].unk0x60 |= 1;
				else
					a[i].unk0x60 &= ~1;
			}
			else {
				a[i].unk0x60 |= 1;
			}
		}
	}
	FUN_00411090(&world);
}

// FUNCTION: ISLAND2 0x0042b080
void FUN_0042b080(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00425a90* model = a->unk0x04;
	struct sUnk00425bb0* mesh;
	int lod;

	if (model && !(a->unk0x60 & 0x8000) && a->unk0x60 & 1 && a->unk0x60 & 2) {
		strnicmp(a->unk0x00, "LAND", 4);
		FUN_00410e00(&a->unk0x0c);
		if (a->unk0x08) {
			FUN_0042acf0(a, g_unk0x008a48d8);
		}
		else {
			lod = FUN_0042ab90(model, a);
			if (lod >= 0) {
				mesh = &model->unk0x10[lod];
				FUN_00861b10(mesh->unk0x08, (void*) (intptr_t) mesh->unk0x0c, mesh->unk0x10);
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0042b100
void FUN_0042b100(float a)
{
	FUN_00862c60(a);
}

// FUNCTION: ISLAND2 0x0042b110
void FUN_0042b110(float a, float b)
{
	FUN_008631b0(a, b);
}

// FUNCTION: ISLAND2 0x0042b130
void FUN_0042b130(void* a, int b, int c, int d)
{
	FUN_00864e40(a, b, c, d);
}

// FUNCTION: ISLAND2 0x0042b150
void FUN_0042b150(struct sUnk00401b8e* a, int b, int c)
{
	struct sUnk00425a90* model = a->unk0x04;
	unsigned int i;

	if (model) {
		for (i = 0; i < model->unk0x04; i++) {
			if (b & (1 << i))
				model->unk0x10[i].unk0x10 = c;
		}
	}
}

// FUNCTION: ISLAND2 0x0042b1a0
void FUN_0042b1a0(int a)
{
	FUN_0040a640(a);
}

// FUNCTION: ISLAND2 0x0042b1b0
void* FUN_0042b1b0()
{
	return (void*) (intptr_t) FUN_0040a6a0();
}

// FUNCTION: ISLAND2 0x0042b1c0
int FUN_0042b1c0(struct Vector3* a, struct Vector3* b, float* c)
{
	return FUN_004111d0(a, b, c);
}

// FUNCTION: ISLAND2 0x0042b1e0
void FUN_0042b1e0(struct Vector3* a, struct Vector3* b, int c, int d)
{
	FUN_00861b70(a, b, c, d);
}

// FUNCTION: ISLAND2 0x0042b200
void FUN_0042b200(struct sUnk00425a90* a, int b)
{
	struct sUnk00425a90* part;
	unsigned int i, j, k;

	if (a) {
		for (i = 0; i < a->unk0x04; i++) {
			FUN_00865020(a->unk0x10[i].unk0x08, b);
			for (j = 0; j < 10; j++) {
				if (a->unk0x0c[j].unk0x00) {
					part = a->unk0x0c[j].unk0x08;
					for (k = 0; k < part->unk0x04; k++)
						FUN_00865020(part->unk0x10[k].unk0x08, b);
				}
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0042b2c0
void FUN_0042b2c0(struct sUnk00401b8e* a, int b)
{
	struct sUnk00425a90* model = a->unk0x04;
	struct sUnk00425a90* part;
	unsigned int i, j, k;

	if (model) {
		for (i = 0; i < model->unk0x04; i++) {
			FUN_00865020(model->unk0x10[i].unk0x08, b);
			for (j = 0; j < 10; j++) {
				if (model->unk0x0c[j].unk0x00) {
					part = model->unk0x0c[j].unk0x08;
					for (k = 0; k < part->unk0x04; k++)
						FUN_00865020(part->unk0x10[k].unk0x08, b);
				}
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0042b390
void FUN_0042b390(struct sUnk00401b8e* a, int (*b)())
{
	struct sUnk00425a90* model = a->unk0x04;
	struct sUnk00425a90* part;
	unsigned int i, j, k;

	for (i = 0; i < model->unk0x04; i++) {
		FUN_00861ef0(model->unk0x10[i].unk0x08, b);
		for (j = 0; j < 10; j++) {
			if (model->unk0x0c[j].unk0x00) {
				part = model->unk0x0c[j].unk0x08;
				for (k = 0; k < part->unk0x04; k++)
					FUN_00861ef0(part->unk0x10[k].unk0x08, b);
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0042b450
void FUN_0042b450(int* a, int* b, int* c, int* d)
{
	FUN_00408890(a, b, c, d);
}

// FUNCTION: ISLAND2 0x0042b470
int FUN_0042b470(int a, struct sUnk00411420* b)
{
	return FUN_0040e1e0(a, b);
}

// FUNCTION: ISLAND2 0x0042b490
int FUN_0042b490(int a, int* b)
{
	return FUN_0040e1c0(a, b);
}

// FUNCTION: ISLAND2 0x0042b4b0
int FUN_0042b4b0()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0042b4c0
void FUN_0042b4c0()
{
	FUN_0040e2b0();
}
