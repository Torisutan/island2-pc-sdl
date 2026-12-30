#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "CParticleActionManager.h"
#include "CParticleManager.h"
#include "CParticleSource.h"
#include "FX_Particle.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk0041b4e0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk00881810.h"
#include "unk004391a0.h"
#include "unset.h"
#include "vectormaths.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\FX_Particles\\c_src\\CParticleSource.cpp"

int g_unk0x05d2d190;
int g_unk0x05d2d194;
struct Vector3 g_unk0x05d2d198;
struct Vector3 g_unk0x05d2d1a4;
float g_unk0x05d2d1b0[256];
float g_unk0x05d2d5b0[256];
float g_unk0x05d2d9b0[4096];
struct Matrix4 g_unk0x05d319b0[2][256];
int g_unk0x05d399b0;
int g_unk0x05d399b4;
int g_unk0x05d399b8;
float g_unk0x008a7528[9] = {0.0f, 0.125f, 0.25f, 0.375f, 0.5f, 0.6125f, 0.75f, 0.875f, 1.0f};
float g_unk0x008a754c[9] = {1.0f, 0.875f, 0.75f, 0.6125f, 0.5f, 0.375f, 0.25f, 0.125f, 0.0f};

// FUNCTION: ISLAND2 0x00436d20
cUnk436d20::cUnk436d20()
{
	unk0x000 = 0;
	unk0x001 = 0;
	unk0x008 = 0;
	unk0x004 = NULL;
	unk0x05c = new (FILE_NAME, 18) cUnk4393b0(this);
	unk0x074 = NULL;
	unk0x002 = 0;
	unk0x06c = NULL;
	unk0x070 = NULL;
	memset((void*) &unk0x07c, 0, sizeof(unk0x07c));
	g_unk0x05d2d190++;
}

// FUNCTION: ISLAND2 0x00436df0
sUnk00436df0::sUnk00436df0()
{
	unk0x00 = 0;
}

// FUNCTION: ISLAND2 0x00436e00
sUnk00436df0::~sUnk00436df0()
{
}

// FUNCTION: ISLAND2 0x00436e10
cUnk436d20::~cUnk436d20()
{
	int i;

	if (unk0x000) {
		delete[] unk0x074;
		if (unk0x06c) {
			for (i = 0; i < unk0x060; i++)
				delete unk0x06c[i];
			delete[] unk0x06c;
			delete[] unk0x070;
		}
		delete unk0x07c.unk0x33c;
	}
	delete unk0x05c;
}

// FUNCTION: ISLAND2 0x00436f50
void cUnk436d20::FUN_00436f50()
{
	unk0x05c->unk0x10 = 1;
}

// Adds an actor that the particles collide with.
// FUNCTION: ISLAND2 0x00436f60
void cUnk436d20::FUN_00436f60(struct sUnk00401b8e* a)
{
	unk0x60c.FUN_0043b760(a);
}

// Draws the particles again without moving them.
// FUNCTION: ISLAND2 0x00436f80
void cUnk436d20::FUN_00436f80()
{
	struct sUnk00436bc0* p;

	unk0x534->UnkInline0x340();
	p = unk0x534->unk0x340;
	while (p) {
		g_unk0x05d2d15c->FUN_00434390(p);
		p = unk0x534->FUN_0043b630();
	}
}

#define ADD_VECTOR(a, b) \
	(a).x += (b).x; \
	(a).y += (b).y; \
	(a).z += (b).z

// Not matched yet: the original calls FUN_00437ef0, FUN_00438030 and FUN_00436970, this gets them inline. The compiler refuses exactly those three when
// about ten parts of this function are inline functions of their own (the switch, the steps of colour, alpha and size, the place, the detail, the start
// of a particle with its nested calls and so on), but which ones cannot be seen. Then only the store of unk0x534 and the load of unk0x618 are swapped.
// STUB: ISLAND2 0x00436fd0
void cUnk436d20::FUN_00436fd0()
{
	struct sUnk00436bc0* p;
	struct sUnk00436bc0* q;
	class cUnk436970* app = NULL;
	struct sUnk0043bab0* emi;
	class cUnk43b800* mov;
	class cUnk436d20* splash;
	struct Vector3 v;
	struct Vector3 w;
	struct Vector3 u;
	struct Matrix4 m;
	struct Matrix4 n;
	float part;
	float force;
	float distance;
	float x;
	float y;
	float z;
	int state;
	int wanted;
	int count;
	int i;
	int j;
	int k;

	unk0x534 = &unk0x07c;
	state = FUN_00411495(unk0x618);
	if ((unk0x61e & state) == unk0x61c) {
		if (unk0x05c->unk0x10) {
			unk0x05c->FUN_0043a390();
			unk0x002 = 0;
		}
		unk0x5bc = unk0x57c;
		if (g_unk0x05d2d194) {
			FUN_004221e4(&unk0x53c, g_unk0x05d2d198.x, g_unk0x05d2d198.y, g_unk0x05d2d198.z, g_unk0x05d2d1a4.x, g_unk0x05d2d1a4.y, g_unk0x05d2d1a4.z);
			g_unk0x05d2d194 = 0;
		}
		FUN_004225e5(&unk0x57c, unk0x538, &unk0x53c);
		unk0x5fc.x = unk0x5bc.x - unk0x57c.x;
		unk0x5fc.y = unk0x5bc.y - unk0x57c.y;
		unk0x5fc.z = unk0x5bc.z - unk0x57c.z;
		unk0x608 = (float) sqrt(unk0x5fc.x * unk0x5fc.x + unk0x5fc.y * unk0x5fc.y + unk0x5fc.z * unk0x5fc.z);
		if (unk0x608 > 15.0f) {
			unk0x608 = 15.0f;
			FUN_00881810(&unk0x5fc);
			SCALE_VECTOR(unk0x5fc, 15.0f);
		}
		if (g_unk0x05d2d160) {
			x = unk0x538->x - g_unk0x009ccb18.unk0x00.x;
			y = unk0x538->y - g_unk0x009ccb18.unk0x00.y;
			z = unk0x538->z - g_unk0x009ccb18.unk0x00.z;
			distance = (float) sqrt(x * x + y * y + z * z);
			if (distance > g_unk0x05d29130 * 8.0f)
				part = 0.0f;
			else if (distance > g_unk0x05d29134 * 8.0f)
				part = 0.25f;
			else if (distance > g_unk0x05d29138 * 8.0f)
				part = 0.5f;
			else
				part = 1.0f;
		}
		else
			part = 1.0f;
		for (i = 0; i < 18; i++) {
			if (unk0x3cc[i].unk0x00) {
				switch (i) {
				case 8:
					unk0x534->unk0x050.unk0x60 = unk0x3cc[8].unk0x08;
					break;
				case 9:
					unk0x534->unk0x050.unk0x64 = unk0x3cc[9].unk0x08;
					break;
				case 0:
					unk0x534->unk0x050.unk0x68 = unk0x3cc[0].unk0x08;
					break;
				case 2:
					unk0x534->unk0x050.unk0x58 = unk0x3cc[2].unk0x08;
					break;
				case 3:
					unk0x534->unk0x050.unk0x5c = unk0x3cc[3].unk0x08;
					break;
				case 4:
					unk0x534->unk0x248.unk0xa4 = unk0x3cc[4].unk0x08;
					break;
				case 5:
					unk0x534->unk0x248.unk0xa8 = unk0x3cc[5].unk0x08;
					break;
				case 10:
					unk0x534->unk0x050.unk0x70 = unk0x3cc[10].unk0x08;
					break;
				case 11:
					unk0x534->unk0x050.unk0x74 = unk0x3cc[11].unk0x08;
					break;
				case 12:
					unk0x534->unk0x104.unk0x64 = unk0x3cc[12].unk0x08;
					break;
				case 13:
					unk0x534->unk0x104.unk0x68 = unk0x3cc[13].unk0x08;
					break;
				case 16:
					unk0x534->unk0x104.unk0x54 = unk0x3cc[16].unk0x08;
					break;
				case 17:
					unk0x534->unk0x104.unk0x58 = unk0x3cc[17].unk0x08;
					break;
				}
			}
		}
		unk0x05c->FUN_00439450();
		if (!unk0x05c->unk0x10 && !unk0x002 && unk0x534->unk0x050.unk0x50 > unk0x534->unk0x330) {
			unk0x534->unk0x34c += PER_FRAME(RANDOM_OF(unk0x534->unk0x050.unk0x64) + unk0x534->unk0x050.unk0x60);
			wanted = (int) (unk0x534->unk0x34c * part);
			count = min(wanted, unk0x534->unk0x050.unk0x50 - unk0x534->unk0x330);
			unk0x534->unk0x34c -= count;
			wanted = (int) ((PER_FRAME(unk0x534->unk0x050.unk0x60) + count) * unk0x608) + count;
			count = min(wanted, unk0x534->unk0x050.unk0x50);
			for (; count > 0; count--) {
				p = unk0x534->FUN_0043b570();
				if (!p)
					break;
				app = &p->unk0x10;
				emi = &p->unk0x23c;
				mov = &p->unk0xf8;
				*app = unk0x534->unk0x248;
				*emi = unk0x534->unk0x050;
				*mov = unk0x534->unk0x104;
				FUN_00422878(&mov->unk0xac);
				if (app->unk0x5c) {
					if (mov->unk0x138) {
						n = FUN_00439240(1);
						mov->unk0xac = n;
					}
					else
						FUN_00422878(&mov->unk0xac);
					m = FUN_00439240(0);
					mov->unk0x6c = m;
				}
				p->unk0x2f4 = (RANDOM_OF(p->unk0x23c.unk0x5c) + p->unk0x23c.unk0x58) * 30.0f;
				p->unk0x2f8 = p->unk0x23c.unk0x54 ? 1.0f : 1.0f / (p->unk0x2f4 + 1.0f);
				app->FUN_00437ef0(p->unk0x2f8);
				app->UnkInline0x90(p->unk0x2f8);
				app->FUN_00438030(p->unk0x2f8);
				app->FUN_00436970();
				p->unk0xf8.unk0x137 = 1;
				p->unk0x304 = &unk0x070[p->unk0x08 * unk0x068];
				for (j = 0; j < unk0x068; j++) {
					p->unk0x304[j].unk0x248 = unk0x074[j].unk0x248;
					p->unk0x304[j].unk0x104 = unk0x074[j].unk0x104;
					p->unk0x304[j].unk0x050 = unk0x074[j].unk0x050;
					p->unk0x304[j].unk0x33c = unk0x06c[p->unk0x08];
					p->unk0x304[j].unk0x33c->FUN_0043b700();
				}
				if (app->unk0xb8) {
					if (rand() % 2)
						app->unk0xc0 = -RANDOM_OF(app->unk0xc0);
					else
						app->unk0xc0 = RANDOM_OF(app->unk0xc0);
				}
				unk0x534->unk0x050.unk0x78.FUN_0043ba20(emi, mov);
				v = *&mov->unk0xac.position;
				FUN_00422772(&mov->unk0xac.position, &unk0x57c, &v);
				v = mov->unk0x110;
				FUN_004227e6(&mov->unk0x110, &unk0x57c, &v);
				force = emi->unk0x6c * NEXT_RANDOM() + emi->unk0x68;
				mov->unk0xf8.x = mov->unk0x110.x * force;
				mov->unk0xf8.y = mov->unk0x110.y * force;
				mov->unk0xf8.z = mov->unk0x110.z * force;
				w.x = mov->unk0xf8.x * NEXT_RANDOM();
				w.y = mov->unk0xf8.y * NEXT_RANDOM();
				w.z = mov->unk0xf8.z * NEXT_RANDOM();
				w.x = w.x * PER_FRAME(1.0f);
				w.y = w.y * PER_FRAME(1.0f);
				w.z = w.z * PER_FRAME(1.0f);
				ADD_VECTOR(mov->unk0xac, w);
				force = NEXT_RANDOM();
				v.x = unk0x5fc.x * force;
				v.y = unk0x5fc.y * force;
				v.z = unk0x5fc.z * force;
				ADD_VECTOR(mov->unk0xac, v);
				mov->unk0x64 += RANDOM_OF(mov->unk0x68);
				mov->unk0x5c += RANDOM_OF(mov->unk0x60);
				mov->unk0x54 += RANDOM_OF(mov->unk0x58);
				v.x = mov->unk0x128.x * NEXT_RANDOM();
				v.y = mov->unk0x128.y * NEXT_RANDOM();
				v.z = mov->unk0x128.z * NEXT_RANDOM();
				u.x = mov->unk0x128.x * NEXT_RANDOM();
				u.y = mov->unk0x128.y * NEXT_RANDOM();
				u.z = mov->unk0x128.z * NEXT_RANDOM();
				v.x -= u.x;
				v.y -= u.y;
				v.z -= u.z;
				ADD_VECTOR(mov->unk0x11c, v);
			}
		}
	}
	unk0x534->UnkInline0x340();
	q = unk0x534->unk0x340;
	while (q) {
		if (!(q->unk0x2f4 > FLT_EPSILON) && !q->unk0x23c.unk0x54) {
			if (unk0x06c) {
				if (!unk0x06c[q->unk0x08]->unk0x04) {
					unk0x534->FUN_0043b5b0(q);
					q = unk0x534->unk0x340;
				}
				else {
					FUN_004380e0(q, &unk0x60c);
					q = unk0x534->FUN_0043b630();
				}
			}
			else {
				unk0x534->FUN_0043b5b0(q);
				if (unk0x002 && !unk0x534->unk0x330)
					g_unk0x05d2d15c->FUN_00433ec0(this);
				q = unk0x534->unk0x340;
			}
		}
		else {
			if (q->unk0x2f4 > FLT_EPSILON) {
				q->unk0x2f4 -= PER_FRAME(1.0f);
				app = &q->unk0x10;
				app->unk0x64[0] += (int) PER_FRAME(app->unk0x84[0]);
				app->unk0x64[1] += (int) PER_FRAME(app->unk0x84[1]);
				app->unk0x64[2] += (int) PER_FRAME(app->unk0x84[2]);
				app->unk0x64[0] = app->unk0x84[0] > 0 ? min(app->unk0x74[0], app->unk0x64[0]) : max(app->unk0x74[0], app->unk0x64[0]);
				app->unk0x64[1] = app->unk0x84[1] > 0 ? min(app->unk0x74[1], app->unk0x64[1]) : max(app->unk0x74[1], app->unk0x64[1]);
				app->unk0x64[2] = app->unk0x84[2] > 0 ? min(app->unk0x74[2], app->unk0x64[2]) : max(app->unk0x74[2], app->unk0x64[2]);
				app->unk0x64[3] += (int) PER_FRAME(app->unk0x84[3]);
				app->unk0x64[3] = app->unk0x84[3] > 0 ? min(app->unk0x74[3], app->unk0x64[3]) : max(app->unk0x74[3], app->unk0x64[3]);
				app->unk0xa4 += PER_FRAME(app->unk0xb4);
			}
			mov = &q->unk0xf8;
			u.x = mov->unk0x11c.x * PER_FRAME(1.0f);
			u.y = mov->unk0x11c.y * PER_FRAME(1.0f);
			u.z = mov->unk0x11c.z * PER_FRAME(1.0f);
			mov->unk0xf8.x = (mov->unk0xf8.x + u.x) * mov->unk0x64;
			mov->unk0xf8.y = (mov->unk0xf8.y + u.y) * mov->unk0x64;
			mov->unk0xf8.z = (mov->unk0xf8.z + u.z) * mov->unk0x64;
			w.x = mov->unk0xf8.x * PER_FRAME(1.0f);
			w.y = mov->unk0xf8.y * PER_FRAME(1.0f);
			w.z = mov->unk0xf8.z * PER_FRAME(1.0f);
			ADD_VECTOR(mov->unk0xac, w);
			if (unk0x60c.unk0x00 && mov->FUN_0043b800(&unk0x60c, app, q)) {
				for (k = 0; k < unk0x064; k++) {
					splash = g_unk0x05d2d15c->FUN_00433ea0();
					if (splash) {
						FUN_004225e5(splash->unk0x538, &mov->unk0xac, &splash->unk0x53c);
						splash->unk0x001 = 1;
						splash->unk0x5fc.x = 0.0f;
						splash->unk0x5fc.y = 0.0f;
						splash->unk0x5fc.z = 0.0f;
						splash->unk0x078 = &unk0x078->unk0x64[k];
					}
				}
			}
			g_unk0x05d2d15c->FUN_00434390(q);
			if (unk0x068)
				FUN_004380e0(q, &unk0x60c);
			q = unk0x534->FUN_0043b630();
		}
	}
}

// SYNTHETIC: ISLAND2 0x00437ef0 SYMBOL
// ?FUN_00437ef0@cUnk436970@@QAEXM@Z
// SYNTHETIC: ISLAND2 0x00438030 SYMBOL
// ?FUN_00438030@cUnk436970@@QAEXM@Z

// Moves the particles that come out of a particle.
// FUNCTION: ISLAND2 0x004380e0
void cUnk436d20::FUN_004380e0(struct sUnk00436bc0* a, class cUnk43b750* b)
{
	class cUnk43b540* emitter = a->unk0x304;
	struct sUnk00436bc0* p;
	class cUnk436970* app;
	struct sUnk0043bab0* emi;
	class cUnk43b800* mov;
	struct Vector3 v;
	struct Vector3 w;
	struct Vector3 u;
	float amount;
	int wanted;
	int count = UNSET_INT;
	int i;

	if (a->unk0x2f4 > FLT_EPSILON) {
		for (i = 0; i < unk0x068; i++) {
			if (emitter->unk0x050.unk0x50 > emitter->unk0x330) {
				amount = RANDOM_OF(emitter->unk0x050.unk0x64) + emitter->unk0x050.unk0x60;
				emitter->unk0x34c += amount;
				wanted = (int) emitter->unk0x34c;
				count = min(wanted, emitter->unk0x050.unk0x50 - emitter->unk0x330);
				emitter->unk0x34c -= count;
			}
			for (; count > 0; count--) {
				p = emitter->FUN_0043b570();
				if (!p)
					break;
				app = &p->unk0x10;
				mov = &p->unk0xf8;
				emi = &p->unk0x23c;
				*app = emitter->unk0x248;
				*emi = emitter->unk0x050;
				*mov = emitter->unk0x104;
				p->unk0x2f4 = ((int) RANDOM_OF(emi->unk0x5c) + emi->unk0x58) * 30.0f;
				p->unk0x2f8 = 1.0f / ((int) p->unk0x2f4 - 1);
				app->FUN_00437ef0(p->unk0x2f8);
				app->UnkInline0x90(p->unk0x2f8);
				app->FUN_00438030(p->unk0x2f8);
				app->FUN_00436970();
				if (app->unk0xb8) {
					if (rand() % 2)
						app->unk0xc0 = 256.0f - RANDOM_OF(app->unk0xc0);
					else
						app->unk0xc0 = RANDOM_OF(app->unk0xc0);
				}
				mov->unk0x135 = 0;
				mov->unk0x13c = 0;
				FUN_00422878(&p->unk0xf8.unk0xac);
				emitter->unk0x050.unk0x78.FUN_0043ba20(emi, mov);
				v = *&mov->unk0xac.position;
				FUN_00422772(&mov->unk0xac.position, &a->unk0xf8.unk0xac, &v);
				v.x = a->unk0xf8.unk0xf8.x * NEXT_RANDOM();
				v.y = a->unk0xf8.unk0xf8.y * NEXT_RANDOM();
				v.z = a->unk0xf8.unk0xf8.z * NEXT_RANDOM();
				ADD_VECTOR(mov->unk0xac, v);
				v = mov->unk0x110;
				FUN_004227e6(&mov->unk0x110, &a->unk0xf8.unk0xac, &v);
				p->unk0xf8.unk0xf8.x *= RANDOM_OF(emi->unk0x6c) + emi->unk0x68;
				p->unk0xf8.unk0xf8.y *= RANDOM_OF(emi->unk0x6c) + emi->unk0x68;
				p->unk0xf8.unk0xf8.z *= RANDOM_OF(emi->unk0x6c) + emi->unk0x68;
				w = a->unk0xf8.unk0xf8;
				w.x *= NEXT_RANDOM();
				w.y *= NEXT_RANDOM();
				w.z *= NEXT_RANDOM();
				ADD_VECTOR(mov->unk0xac, w);
				amount = RANDOM_OF(mov->unk0x68);
				mov->unk0x64 += amount;
			}
			emitter++;
		}
	}
	emitter = a->unk0x304;
	for (i = unk0x068 - 1; i >= 0; i--) {
		emitter->UnkInline0x340();
		p = emitter->unk0x340;
		while (p) {
			p->unk0x2f4 -= PER_FRAME(1.0f);
			if (p->unk0x2f4 <= FLT_EPSILON) {
				if (!p->unk0x23c.unk0x54) {
					emitter->FUN_0043b5b0(p);
					p = emitter->unk0x340;
				}
			}
			else {
				app = &p->unk0x10;
				mov = &p->unk0xf8;
				app->unk0x64[0] += (int) PER_FRAME(app->unk0x84[0]);
				app->unk0x64[1] += (int) PER_FRAME(app->unk0x84[1]);
				app->unk0x64[2] += (int) PER_FRAME(app->unk0x84[2]);
				app->unk0x64[0] = app->unk0x84[0] > 0 ? min(app->unk0x74[0], app->unk0x64[0]) : max(app->unk0x74[0], app->unk0x64[0]);
				app->unk0x64[1] = app->unk0x84[1] > 0 ? min(app->unk0x74[1], app->unk0x64[1]) : max(app->unk0x74[1], app->unk0x64[1]);
				app->unk0x64[2] = app->unk0x84[2] > 0 ? min(app->unk0x74[2], app->unk0x64[2]) : max(app->unk0x74[2], app->unk0x64[2]);
				app->unk0x64[3] += (int) PER_FRAME(app->unk0x84[3]);
				app->unk0x64[3] = app->unk0x84[3] > 0 ? min(app->unk0x74[3], app->unk0x64[3]) : max(app->unk0x74[3], app->unk0x64[3]);
				app->unk0xa4 += PER_FRAME(app->unk0xb4);
				w.x = mov->unk0x11c.x * PER_FRAME(1.0f);
				w.y = mov->unk0x11c.y * PER_FRAME(1.0f);
				w.z = mov->unk0x11c.z * PER_FRAME(1.0f);
				mov->unk0xf8.x = (mov->unk0xf8.x + w.x) * mov->unk0x64;
				mov->unk0xf8.y = (mov->unk0xf8.y + w.y) * mov->unk0x64;
				mov->unk0xf8.z = (mov->unk0xf8.z + w.z) * mov->unk0x64;
				mov->FUN_0043b800(b, app, p);
				u.x = mov->unk0xf8.x * PER_FRAME(1.0f);
				u.y = mov->unk0xf8.y * PER_FRAME(1.0f);
				u.z = mov->unk0xf8.z * PER_FRAME(1.0f);
				ADD_VECTOR(mov->unk0xac, u);
				g_unk0x05d2d15c->FUN_00434390(p);
				p = emitter->FUN_0043b630();
			}
		}
		emitter++;
	}
}

// FUNCTION: ISLAND2 0x00438cd0
int cUnk436d20::FUN_00438cd0()
{
	return 0;
}

// FUNCTION: ISLAND2 0x00438ce0
void cUnk436d20::FUN_00438ce0(int a)
{
}

// Starts with a .par file. c is the position, d the angles.
// FUNCTION: ISLAND2 0x00438cf0
bool cUnk436d20::FUN_00438cf0(class cUnk43b4e0* a, struct Matrix4* b, struct Vector3* c, struct Vector3* d)
{
	int i;

	if (!a)
		return false;
	FUN_004221e4(&unk0x53c, d->x, d->y, d->z, c->x, c->y, c->z);
	unk0x538 = b;
	if (!b)
		unk0x538 = &g_unk0x05d290f0;
	unk0x5bc = *unk0x538;
	unk0x57c = *unk0x538;
	unk0x000 = 1;
	unk0x001 = 0;
	unk0x068 = a->unk0x6c;
	unk0x060 = a->unk0x68;
	unk0x064 = a->unk0x70;
	unk0x078 = a;
	unk0x608 = 0.0f;
	unk0x5fc.x = 0.0f;
	unk0x5fc.y = 0.0f;
	unk0x5fc.z = 0.0f;
	if (strlen(a->unk0x00) < sizeof(unk0x00c))
		strcpy(unk0x00c, a->unk0x00);
	unk0x05c->FUN_00439430(a->unk0x50, this);
	if (unk0x068) {
		unk0x074 = new (FILE_NAME, 777) class cUnk43b540[unk0x068];
		for (i = 0; i < unk0x068; i++)
			unk0x074[i] = a->unk0x60[i];
	}
	else
		unk0x074 = NULL;
	unk0x07c.unk0x33c = new (FILE_NAME, 788) cUnk43b650(unk0x060);
	if (a->unk0x74) {
		unk0x06c = new (FILE_NAME, 790) class cUnk43b650*[unk0x060];
		unk0x070 = new (FILE_NAME, 791) class cUnk43b540[unk0x060 * unk0x068];
		for (i = 0; i < unk0x060; i++)
			unk0x06c[i] = new (FILE_NAME, 793) cUnk43b650(a->unk0x74);
	}
	else {
		unk0x06c = NULL;
		unk0x070 = NULL;
	}
	return true;
}

// The products are in parentheses, which shows macros.
#define DOT_PRODUCT(a, b) (((a).x * (b).x) + ((a).y * (b).y) + ((a).z * (b).z))
#define CROSS_PRODUCT(to, a, b) \
	(to).x = ((a).y * (b).z) - ((a).z * (b).y); \
	(to).y = ((a).z * (b).x) - ((a).x * (b).z); \
	(to).z = ((a).x * (b).y) - ((a).y * (b).x)

// Makes a matrix that looks along a direction.
// FUNCTION: ISLAND2 0x00438fd0
void cUnk436d20::FUN_00438fd0(struct Vector3* a, struct Matrix4* b)
{
	struct Vector3 direction;
	struct Vector3 up = {0.0f, 1.0f, 0.0f};
	struct Vector3 side = {1.0f, 0.0f, 0.0f};
	struct Vector3 v;
	struct Vector3* p = &up;
	float dot;

	direction = *a;
	b->m[2][0] = direction.x;
	b->m[2][1] = direction.y;
	b->m[2][2] = direction.z;
	b->m[2][3] = 0.0f;
	if (direction.y == 1.0 || direction.y == -1.0)
		p = &side;
	dot = DOT_PRODUCT(*p, direction);
	v.x = p->x - dot * direction.x;
	v.y = p->y - dot * direction.y;
	v.z = p->z - dot * direction.z;
	FUN_00881810(&v);
	CROSS_PRODUCT(up, v, direction);
	b->m[1][0] = v.x;
	b->m[1][1] = v.y;
	b->m[1][2] = v.z;
	b->m[1][3] = 0.0f;
	b->m[0][0] = up.x;
	b->m[0][1] = up.y;
	b->m[0][2] = up.z;
	b->m[0][3] = 0.0f;
	b->x = 0.0f;
	b->y = 0.0f;
	b->z = 0.0f;
	b->w = 1.0f;
}

// Fills the tables.
// FUNCTION: ISLAND2 0x00439130
void FUN_00439130()
{
	float angle;
	float a, b, c, d, e, f;
	int i;

	for (i = 0; i < 4096; i++)
		g_unk0x05d2d9b0[i] = FUN_004209ae(1.0f);
	angle = PI * 1.25f;
	for (i = 0; i < 256; i++) {
		g_unk0x05d2d1b0[i] = (float) sin(angle);
		g_unk0x05d2d5b0[i] = (float) cos(angle);
		angle += 2.0f * PI / 256;
	}
	for (i = 1; i < 256; i++) {
		a = NEXT_RANDOM();
		b = NEXT_RANDOM();
		c = NEXT_RANDOM();
		d = NEXT_RANDOM();
		e = NEXT_RANDOM();
		f = NEXT_RANDOM();
	}
}
