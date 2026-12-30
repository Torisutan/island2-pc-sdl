#include <math.h>

#include "CParticleManager.h"
#include "CParticleSource.h"
#include "CParticleSwirl.h"
#include "FX_Particle.h"
#include "ParticleEngine_File.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00421f40.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\FX_Particles\\c_src\\CParticleSwirl.cpp"
#define NUM_RINGS 8
#define FRAMES_PER_SECOND 30.0f

// FUNCTION: ISLAND2 0x00436260
cUnk436260::cUnk436260()
{
	int i;

	unk0x00 = 0;
	unk0x01 = 0;
	unk0x5c = 0;
	for (i = 0; i < NUM_RINGS; i++)
		unk0x60[i].unk0x12c = NULL;
}

// FUNCTION: ISLAND2 0x00436290
cUnk436260::~cUnk436260()
{
	int i;

	for (i = 0; i < unk0x5c; i++)
		delete unk0x60[i].unk0x12c;
}

// Starts as a copy of an .swl file.
// Unproven: unk0x60[i] once where the other lines use ring. It decides the member that the loop's pointer stands on.
// FUNCTION: ISLAND2 0x004362d0
void cUnk436260::FUN_004362d0(const char* name, struct Vector3* b, struct Vector3* c)
{
	struct Matrix4 m;
	struct sUnk004362d0* ring;
	class cUnk436260* file = FUN_00434a50(name);
	int i;

	if (file) {
		*this = *file;
		unk0x00 = 1;
		unk0x01 = 0;
		unk0x02 = 0;
		for (i = 0; i < unk0x5c; i++) {
			ring = &unk0x60[i];
			unk0x60[i].unk0x12c = new (FILE_NAME, 57) cUnk43b650(ring->unk0x04);
			ring->unk0x30 = *c;
			ring->unk0x24 = *c;
			FUN_004221e4(&ring->unk0x6c, ring->unk0x24.x, ring->unk0x24.y, ring->unk0x24.z, b->x, b->y, b->z);
			FUN_00422878(&ring->unk0xec);
			m = ring->unk0xec;
			FUN_004225e5(&ring->unk0xac, &m, &ring->unk0x6c);
		}
	}
}

// Draws the particles again without moving them.
// FUNCTION: ISLAND2 0x00436430
void cUnk436260::FUN_00436430()
{
	int state;
	int i;
	int j;

	for (i = 0; i < unk0x5c; i++) {
		state = FUN_00411495(unk0x04);
		if ((state & unk0x0a) == unk0x08) {
			FUN_00436c70();
			for (j = 0; j < unk0x60[i].unk0x04; j++)
				g_unk0x05d2d15c->FUN_00434390(&unk0x60[i].unk0x12c->unk0x10[j]);
		}
	}
}

// Moves the particles; the first time it makes them.
// FUNCTION: ISLAND2 0x004364c0
void cUnk436260::FUN_004364c0()
{
	struct sUnk00436bc0* p;
	float angle;
	float step;
	int state;
	int i;
	int k;
	int j;

	state = FUN_00411495(unk0x04);
	if ((state & unk0x0a) == unk0x08) {
		if (!unk0x02) {
			for (i = 0; i < unk0x5c; i++) {
				angle = unk0x60[i].unk0x14;
				step = 2.0f * PI / unk0x60[i].unk0x04;
				for (j = 0; j < unk0x60[i].unk0x04; j++) {
					p = unk0x60[i].unk0x12c->FUN_0043b6a0();
					p->unk0x10 = *unk0x60[i].unk0x00;
					FUN_00422878(&p->unk0xf8.unk0xac);
					p->unk0x2f4 = (RANDOM_OF(p->unk0x23c.unk0x5c) + p->unk0x23c.unk0x58) * FRAMES_PER_SECOND;
					p->unk0x2f8 = p->unk0x23c.unk0x54 ? 1.0f : 1.0f / (p->unk0x2f4 + 1.0f);
					p->unk0x10.FUN_00437ef0(p->unk0x2f8);
					p->unk0x10.UnkInline0x90(p->unk0x2f8);
					p->unk0x10.FUN_00438030(p->unk0x2f8);
					p->unk0x10.FUN_00436970();
					p->unk0xf8.unk0x137 = 1;
					p->unk0xf8.unk0x54 = unk0x60[i].unk0x10;
					p->unk0xf8.unk0x5c = j * step + angle;
					p->unk0xf8.unk0x60 = unk0x60[i].unk0x08 * unk0x60[i].unk0x0c;
				}
			}
			unk0x02 = 1;
		}
		for (k = 0; k < unk0x5c; k++) {
			FUN_00436c70();
			for (j = 0; j < unk0x60[k].unk0x04; j++) {
				p = &unk0x60[k].unk0x12c->unk0x10[j];
				FUN_00436bc0(p, &unk0x60[k].unk0xac);
				g_unk0x05d2d15c->FUN_00434390(p);
			}
		}
	}
}

// SYNTHETIC: ISLAND2 0x00436970 SYMBOL
// ?FUN_00436970@cUnk436970@@QAEXXZ

// Moves a particle around the middle of its ring.
// FUNCTION: ISLAND2 0x00436bc0
void cUnk436260::FUN_00436bc0(struct sUnk00436bc0* a, struct Matrix4* b)
{
	struct Vector3 v;

	v.x = (float) (sin(a->unk0xf8.unk0x5c) * a->unk0xf8.unk0x54);
	v.y = (float) (cos(a->unk0xf8.unk0x5c) * a->unk0xf8.unk0x54);
	v.z = 0.0f;
	FUN_00422772(&a->unk0xf8.unk0xac.position, b, &v);
	a->unk0xf8.unk0x5c += PER_FRAME(a->unk0xf8.unk0x60);
}

// FUNCTION: ISLAND2 0x00436c30
void cUnk436260::FUN_00436c30(struct Matrix4* a)
{
	int i;

	for (i = 0; i < unk0x5c; i++)
		unk0x60[i].unk0xec = *a;
}

// Swings the rings.
// FUNCTION: ISLAND2 0x00436c70
void cUnk436260::FUN_00436c70()
{
	struct sUnk004362d0* ring;
	int i;

	for (i = 0; i < unk0x5c; i++) {
		ring = &unk0x60[i];
		ring->unk0x24.x = ring->unk0x30.x + ring->unk0x3c.x;
		ring->unk0x24.y = ring->unk0x30.y + ring->unk0x3c.y;
		ring->unk0x24.z = ring->unk0x30.z + ring->unk0x3c.z;
		ring->unk0x3c.x = (float) (sin(ring->unk0x20) * ring->unk0x18);
		ring->unk0x20 += ring->unk0x1c;
		FUN_004221e4(&ring->unk0x6c, ring->unk0x24.x, ring->unk0x24.y, ring->unk0x24.z, ring->unk0x6c.x, ring->unk0x6c.y,
			ring->unk0x6c.z);
		FUN_004225e5(&ring->unk0xac, &ring->unk0xec, &ring->unk0x6c);
	}
}

// FUNCTION: ISLAND2 0x00436d10
void cUnk436260::FUN_00436d10()
{
	unk0x01 = 0;
}
