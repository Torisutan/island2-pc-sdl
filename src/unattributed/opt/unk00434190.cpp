// Lies next to ms\FX_Particles\c_src\CParticleManager.cpp or ms\FX_Particles\c_src\ParticleEngine_File.cpp. Can hold parts of that, or files without a name.
#include "CParticleActionManager.h"
#include "CParticleManager.h"
#include "CParticleSource.h"
#include "CParticleSwirl.h"
#include "Effects.h"
#include "notset.h"
#include "SDAnim.h"
#include "unk00421f40.h"
#include "unk004335a0.h"
#include "unk00868f30.h"

#define NUM_SOURCES 150
#define NUM_SWIRLS 150
#define MAX_PARTICLES 0x1000
#define MAX_OTHERS 0x400

// What FUN_004343e0 and FUN_00434490 return when nothing is free.
// The number of a swirl has this in it, that of a source has not.
#define SWIRL 0x1000

// Makes the four corners of a particle; gives the number that is left after clipping.
// FUNCTION: ISLAND2 0x00434190
int cUnk887150::FUN_00434190(int a, struct sUnk00868de0* b, struct sUnk00868f30* c)
{
	struct sUnk00868f30 clipped[12];
	struct sUnk00436bc0* p = unk0x20[a];
	float z = b->unk0x08;
	float w = g_unk0x05d2d158 * b->unk0x0c;
	unsigned long colour = ((p->unk0x10.unk0x64[3] & 0xff00) << 16) + ((p->unk0x10.unk0x64[0] & 0xff00) << 8) + (p->unk0x10.unk0x64[1] & 0xff00) + ((p->unk0x10.unk0x64[2] & 0xff00) >> 8);
	// The angle is below 0 after some turns to the left; the original then reads in front of the tables.
	int angle = p->unk0x10.unk0xc4 & 0xff;
	float x = (g_unk0x05d2d1b0[angle] * p->unk0x10.unk0xa4 * w) * unk0x38;
	float y = (g_unk0x05d2d5b0[angle] * p->unk0x10.unk0xa4 * w) * unk0x38;
	int count;

	if (!g_unk0x05d290e8) {
		p->unk0x10.unk0xbc += PER_FRAME(p->unk0x10.unk0xc0);
		p->unk0x10.unk0xc4 = (int) (p->unk0x10.unk0xbc + 256.0f) % 256;
	}
	c[0].unk0x00 = y + b->unk0x00;
	c[0].unk0x04 = x + b->unk0x04;
	c[0].unk0x08 = z;
	c[0].unk0x0c = w;
	c[0].unk0x10 = colour;
	c[0].unk0x14 = p->unk0x10.unk0xc8[0];
	c[0].unk0x18 = p->unk0x10.unk0xc8[1];
	c[1].unk0x00 = b->unk0x00 - x;
	c[1].unk0x04 = y + b->unk0x04;
	c[1].unk0x08 = z;
	c[1].unk0x0c = w;
	c[1].unk0x10 = colour;
	c[1].unk0x14 = p->unk0x10.unk0xc8[2];
	c[1].unk0x18 = p->unk0x10.unk0xc8[3];
	c[2].unk0x00 = b->unk0x00 - y;
	c[2].unk0x04 = b->unk0x04 - x;
	c[2].unk0x08 = z;
	c[2].unk0x0c = w;
	c[2].unk0x10 = colour;
	c[2].unk0x14 = p->unk0x10.unk0xc8[4];
	c[2].unk0x18 = p->unk0x10.unk0xc8[5];
	c[3].unk0x00 = x + b->unk0x00;
	c[3].unk0x04 = b->unk0x04 - y;
	c[3].unk0x08 = z;
	c[3].unk0x0c = w;
	c[3].unk0x10 = colour;
	c[3].unk0x14 = p->unk0x10.unk0xc8[6];
	c[3].unk0x18 = p->unk0x10.unk0xc8[7];
	count = FUN_00868f30(c, clipped);
	c->unk0x20 = (float) count;
	c->unk0x1c = (float) p->unk0x10.unk0x60;
	return count;
}

// Ends all sources.
// FUNCTION: ISLAND2 0x00434360
void cUnk887150::FUN_00434360()
{
	int i;

	for (i = 0; i < NUM_SOURCES; i++)
		unk0x04[i].FUN_00436f50();
}

// Adds a particle to those that are drawn in this frame.
// FUNCTION: ISLAND2 0x00434390
void cUnk887150::FUN_00434390(struct sUnk00436bc0* a)
{
	if (a->unk0x10.unk0x5c) {
		if (unk0x18 < MAX_OTHERS)
			unk0x28[unk0x18++] = a;
	}
	else if (unk0x14 < MAX_PARTICLES)
		unk0x20[unk0x14++] = a;
}

// Starts a source; gives its number.
// FUNCTION: ISLAND2 0x004343e0
int cUnk887150::FUN_004343e0(const char* name, struct Matrix4* b, struct Vector3* c, struct Vector3* d, int e, int f, int g)
{
	int i;

	for (i = 0; i < NUM_SOURCES; i++) {
		if (!unk0x04[i].unk0x000) {
			if (!unk0x04[i].FUN_00438cf0(FUN_00434870(name), b, c, d))
				return NOT_SET;
			unk0x04[i].unk0x001 = 1;
			unk0x04[i].unk0x614 = 1;
			unk0x04[i].unk0x618 = e;
			unk0x04[i].unk0x61c = g;
			unk0x04[i].unk0x61e = f;
			return i;
		}
	}
	return NOT_SET;
}

// Starts a swirl; gives its number.
// FUNCTION: ISLAND2 0x00434490
int cUnk887150::FUN_00434490(const char* name, struct Matrix4* b, struct Vector3* c, struct Vector3* d, int e, int f, int g)
{
	int i;

	for (i = 0; i < NUM_SWIRLS; i++) {
		if (!unk0x10[i].unk0x00) {
			unk0x10[i].FUN_004362d0(name, c, d);
			unk0x10[i].unk0x01 = 1;
			unk0x10[i].unk0x04 = e;
			unk0x10[i].unk0x08 = g;
			unk0x10[i].unk0x0a = f;
			return i + SWIRL;
		}
	}
	return NOT_SET;
}

// Places a source or a swirl.
// FUNCTION: ISLAND2 0x00434520
void cUnk887150::FUN_00434520(int a, struct Matrix4* b)
{
	if ((a & SWIRL) == SWIRL) {
		a -= a & SWIRL;
		if (unk0x10[a].unk0x00 && b)
			unk0x10[a].FUN_00436c30(b);
	}
	else if (unk0x04[a].unk0x000 && b) {
		unk0x04[a].unk0x5bc = *b;
		unk0x04[a].unk0x538 = b;
		FUN_004225e5(&unk0x04[a].unk0x57c, unk0x04[a].unk0x538, &unk0x04[a].unk0x53c);
	}
}

// FUNCTION: ISLAND2 0x004345d0
void cUnk887150::FUN_004345d0(int a, int b, short c, short d)
{
	if ((a & SWIRL) == SWIRL) {
		a -= a & SWIRL;
		if (unk0x10[a].unk0x00) {
			unk0x10[a].unk0x04 = b;
			unk0x10[a].unk0x08 = d;
			unk0x10[a].unk0x0a = c;
		}
	}
	else if (unk0x04[a].unk0x000) {
		// The condition assigns 0x61c and 0x61e and does not compare them. Probably a bug of the original.
		if (unk0x04[a].unk0x618 != b && (unk0x04[a].unk0x61c = d) && (unk0x04[a].unk0x61e = c))
			unk0x04[a].unk0x05c->unk0x10 = 1;
		unk0x04[a].unk0x618 = b;
		unk0x04[a].unk0x61c = d;
		unk0x04[a].unk0x61e = c;
	}
}

// FUNCTION: ISLAND2 0x004346b0
void cUnk887150::FUN_004346b0(int a)
{
	unk0x04[a].FUN_00436f50();
}

// FUNCTION: ISLAND2 0x004346d0
void cUnk887150::FUN_004346d0(int a, struct sUnk00401b8e* b)
{
	unk0x04[a].FUN_00436f60(b);
}

// Gives a source another value for something.
// FUNCTION: ISLAND2 0x00434700
void cUnk887150::FUN_00434700(int a, int b, void* c)
{
	switch (b) {
	case 0:
	case 2:
	case 3:
	case 4:
	case 5:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 16:
	case 17:
		unk0x04[a].unk0x3cc[b].unk0x00 = 1;
		unk0x04[a].unk0x3cc[b].unk0x08 = *(float*) c;
		break;
	}
}

// Ends everything.
// FUNCTION: ISLAND2 0x00434780
void cUnk887150::FUN_00434780()
{
	int i;

	for (i = 0; i < NUM_SOURCES; i++) {
		if (unk0x04[i].unk0x000)
			unk0x04[i].FUN_00436f50();
	}
	for (i = 0; i < NUM_SWIRLS; i++) {
		if (unk0x10[i].unk0x00)
			unk0x10[i].FUN_00436d10();
	}
}
