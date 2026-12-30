#include <stdio.h>

#include "CParticleActionManager.h"
#include "CParticleManager.h"
#include "CParticleSource.h"
#include "CParticleSwirl.h"
#include "Effects.h"
#include "GSMS_TXT.h"
#include "Material2.h"
#include "SDMem2.h"
#include "unk00404210.h"
#include "unk0040a640.h"
#include "unk0040e1c0.h"
#include "unk0040f790.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00868f30.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\FX_Particles\\c_src\\CParticleManager.cpp"

#define NUM_SOURCES 150
#define NUM_SWIRLS 150
#define MAX_PARTICLES 0x1000
#define MAX_OTHERS 0x400

// GLOBAL: ISLAND2 0x008a5db8
struct Matrix4 g_unk0x008a5db8 = {{{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}}};
struct Matrix4 g_unk0x05d290f0;
float g_unk0x05d29130;
float g_unk0x05d29134;
float g_unk0x05d29138;
// The numbers of the visible particles.
// GLOBAL: ISLAND2 0x05d2913c
int g_unk0x05d2913c[MAX_PARTICLES];
// GLOBAL: ISLAND2 0x05d2d140
struct sUnk05d2d140 g_unk0x05d2d140;
float g_unk0x05d2d158;
int g_unk0x05d2d160;

// FUNCTION: ISLAND2 0x00433930
cUnk887150::cUnk887150(char* a, const char* b, int c)
{
	char path[260];
	char textures[260];
	int first;
	int last;
	int count;
	int* numbers;
	int i;

	FUN_00439130();
	unk0x14 = 0;
	unk0x18 = 0;
	sprintf(path, "%s%s/particle/", a, b);
	FUN_00434af0(path);
	first = FUN_0042b6c0();
	sprintf(textures, "%s%s/particle/", g_unk0x00975d38, b);
	FUN_0042b4d0(textures, "Text.opt");
	last = FUN_0042b6c0();
	count = last - first;
	numbers = (int*) FUN_0041c028(count * sizeof(int) + sizeof(int), 1, FILE_NAME, 63);
	for (i = 0; i < count; i++)
		numbers[i] = i - last + first;
	unk0x3c = FUN_0042b490(count, numbers);
	FUN_0041c050(numbers);
	FUN_0040a6b0(&unk0x2c, &unk0x30, &unk0x34);
	unk0x38 = unk0x2c / unk0x34;
	unk0x04 = new (FILE_NAME, 81) class cUnk436d20[NUM_SOURCES];
	unk0x10 = new (FILE_NAME, 82) class cUnk436260[NUM_SWIRLS];
	unk0x08 = NULL;
	unk0x20 = (struct sUnk00436bc0**) FUN_0041c028(MAX_PARTICLES * sizeof(struct sUnk00436bc0*), 1, FILE_NAME, 85);
	unk0x28 = (struct sUnk00436bc0**) FUN_0041c028(MAX_OTHERS * sizeof(struct sUnk00436bc0*), 1, FILE_NAME, 86);
	unk0x24 = (float*) FUN_0041c028(MAX_PARTICLES * sizeof(float), 1, FILE_NAME, 87);
	unk0x14 = 0;
	unk0x18 = 0;
	for (i = 0; i < MAX_PARTICLES; i++)
		unk0x20[i] = NULL;
	for (i = 0; i < MAX_OTHERS; i++)
		unk0x28[i] = NULL;
	g_unk0x05d2d140.unk0x00 = FUN_00867fb0(MAX_PARTICLES);
	FUN_00422878(&g_unk0x05d290f0);
	g_unk0x05d2d160 = 0;
	g_unk0x05d29130 = 50.0f;
	g_unk0x05d29134 = 25.0f;
	g_unk0x05d29138 = 15.0f;
}

// SYNTHETIC: ISLAND2 0x00433bc0
// cUnk887150::`scalar deleting destructor'

// SYNTHETIC: ISLAND2 0x00433be0
// cUnk436d20::`vector deleting destructor'

// SYNTHETIC: ISLAND2 0x00433c40
// cUnk436260::`vector deleting destructor'

// FUNCTION: ISLAND2 0x00433ca0
cUnk887150::~cUnk887150()
{
	FUN_00867ec0();
	if (unk0x20)
		FUN_0041c050(unk0x20);
	if (unk0x28)
		FUN_0041c050(unk0x28);
	if (unk0x24)
		FUN_0041c050(unk0x24);
	delete[] unk0x04;
	delete[] unk0x10;
	delete[] unk0x08;
}

// Makes the sources of the splashes: enough for all sources that are in use.
// FUNCTION: ISLAND2 0x00433d60
void cUnk887150::FUN_00433d60()
{
	int i;

	unk0x1c = 0;
	for (i = 0; i < NUM_SOURCES; i++) {
		if (unk0x04[i].unk0x000 && unk0x04[i].unk0x064)
			unk0x1c += unk0x04[i].unk0x060 * unk0x04[i].unk0x064;
	}
	if (!unk0x1c) {
		unk0x08 = NULL;
		return;
	}
	unk0x0c = unk0x08 = new (FILE_NAME, 147) class cUnk436d20[unk0x1c];
	for (i = 0; i < unk0x1c; i++) {
		unk0x08[i].unk0x000 = 1;
		unk0x08[i].unk0x618 = 2;
		unk0x08[i].unk0x61e = 1;
		unk0x08[i].unk0x61c = 1;
	}
	for (i = 0; i < unk0x1c - 1; i++)
		unk0x08[i].unk0x004 = &unk0x08[i + 1];
}

// Takes a source for a splash.
// FUNCTION: ISLAND2 0x00433ea0
class cUnk436d20* cUnk887150::FUN_00433ea0()
{
	class cUnk436d20* source = unk0x0c;

	if (source) {
		source->unk0x614 = 1;
		unk0x0c->unk0x002 = 0;
		unk0x0c = unk0x0c->unk0x004;
	}
	return source;
}

// FUNCTION: ISLAND2 0x00433ec0
void cUnk887150::FUN_00433ec0(class cUnk436d20* a)
{
	a->unk0x004 = unk0x0c;
	unk0x0c = a;
}

// FUNCTION: ISLAND2 0x00433ed0
void cUnk887150::FUN_00433ed0()
{
}

// FUNCTION: ISLAND2 0x00433ee0
void cUnk887150::FUN_00433ee0()
{
}

// Draws the particles again without moving them.
// FUNCTION: ISLAND2 0x00433ef0
void cUnk887150::FUN_00433ef0()
{
	int i;

	unk0x14 = 0;
	unk0x18 = 0;
	g_unk0x05d2d158 = 1.0f / g_unk0x008929a8;
	for (i = 0; i < NUM_SOURCES; i++) {
		if (unk0x04[i].unk0x001)
			unk0x04[i].FUN_00436f80();
	}
	for (i = 0; i < NUM_SWIRLS; i++) {
		if (unk0x10[i].unk0x01)
			unk0x10[i].FUN_00436430();
	}
	for (i = 0; i < unk0x1c; i++) {
		if (unk0x08[i].unk0x001)
			unk0x08[i].FUN_00436f80();
	}
}

// Moves the particles.
// FUNCTION: ISLAND2 0x00433f90
int cUnk887150::FUN_00433f90()
{
	int i;

	unk0x14 = 0;
	unk0x18 = 0;
	g_unk0x05d2d158 = 1.0f / g_unk0x008929a8;
	for (i = 0; i < NUM_SOURCES; i++) {
		if (unk0x04[i].unk0x000 && unk0x04[i].unk0x001)
			unk0x04[i].FUN_00436fd0();
	}
	for (i = 0; i < NUM_SWIRLS; i++) {
		if (unk0x10[i].unk0x01)
			unk0x10[i].FUN_004364c0();
	}
	for (i = 0; i < unk0x1c; i++) {
		if (unk0x08[i].unk0x000) {
			if (unk0x08[i].unk0x05c->unk0x10)
				unk0x08[i].unk0x05c->FUN_0043a390();
			if (unk0x08[i].unk0x001)
				unk0x08[i].FUN_00436fd0();
		}
	}
	return unk0x14;
}

// Draws the particles.
// FUNCTION: ISLAND2 0x00434050
void cUnk887150::FUN_00434050()
{
	struct sUnk00868f30* vertex;
	int count;
	int i;
	int corners;

	FUN_00410e00(&g_unk0x008a5db8);
	unk0x40 = FUN_008681d0(g_unk0x05d2d140.unk0x00);
	unk0x4c = -1;
	for (i = 0; i < unk0x14; i++) {
		unk0x40[i].x = unk0x20[i]->unk0xf8.unk0xac.x;
		unk0x40[i].y = unk0x20[i]->unk0xf8.unk0xac.y;
		unk0x40[i].z = unk0x20[i]->unk0xf8.unk0xac.z;
		unk0x24[i] = unk0x20[i]->unk0x10.unk0xa4;
	}
	count = unk0x14;
	g_unk0x05d2d140.unk0x04 = &unk0x48;
	g_unk0x05d2d140.unk0x08 = unk0x20;
	g_unk0x05d2d140.unk0x0c = &count;
	g_unk0x05d2d140.unk0x10 = g_unk0x05d2913c;
	g_unk0x05d2d140.unk0x14 = unk0x24;
	unk0x44 = FUN_00868de0(&g_unk0x05d2d140);
	vertex = unk0x48;
	for (i = 0; i < count; i++) {
		if (unk0x20[i]) {
			corners = FUN_00434190(g_unk0x05d2913c[i], &unk0x44[i], vertex);
			if (corners < 3)
				vertex++;
			else
				vertex += corners;
		}
	}
	FUN_0040e260(unk0x3c);
	FUN_00868240(g_unk0x05d2d140.unk0x00, count);
}
