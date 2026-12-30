// Lies next to ms\FX_Particles\c_src\CParticleCollList.cpp or ms\FX_Particles\c_src\CParticleAction.cpp. Can hold parts of that, or files without a name.
#include <math.h>
#include <string.h>

#include "CParticleActionManager.h"
#include "CParticleCollList.h"
#include "CParticleSource.h"
#include "Collision.h"
#include "SDMem2.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk0041aa00.h"
#include "unk00881810.h"
#include "unk0043b790.h"
#include "vectormaths.h"

#define FRAMES_PER_SECOND 30.0f

// The frame that is a number of seconds after another one.
#define FRAME_AFTER(frame, seconds) ((frame) - (int) ((seconds) * -FRAMES_PER_SECOND))

struct sUnk00428ab0 g_unk0x008a75b8 = {0, 0, 0, 0, 3, 0.0f, 0.0f};
float g_unk0x008a75e4[11] = {0.0f, 0.0f, 2.0f * PI / 2.0f, 2.0f * PI / 3.0f, 2.0f * PI / 4.0f, 2.0f * PI / 5.0f, 2.0f * PI / 6.0f, 2.0f * PI / 7.0f, 2.0f * PI / 8.0f, 2.0f * PI / 9.0f, PI / 10.0f};

// FUNCTION: ISLAND2 0x0043b790
cUnk43b750::~cUnk43b750()
{
	struct sUnk0043b760* p;

	while (unk0x00) {
		p = unk0x00;
		unk0x00 = p->unk0x08;
		delete p;
	}
}

// The first angle of a rotation.
// FUNCTION: ISLAND2 0x0043b7b0
float FUN_0043b7b0(struct Matrix4* a)
{
	float x = (float) asin(-a->m[0][2]);

	if (fabs(atan2(a->m[2][0], a->m[2][2])) > PI / 2.0f) {
		if (x > 0.0f)
			return PI - x;
		return -PI - x;
	}
	return x;
}

// Checks one particle for collisions.
// FUNCTION: ISLAND2 0x0043b800
int cUnk43b800::FUN_0043b800(class cUnk43b750* a, class cUnk436970* b, struct sUnk00436bc0* c)
{
	struct sUnk0043b760* p = a->unk0x00;
	struct Vector3 hit;
	struct Vector3 normal;
	float size = b->unk0xa4;
	int result = 0;
	int found;

	hit.x = hit.y = hit.z = 0.0f;
	for (; p; p = p->unk0x08) {
		g_unk0x008a75b8.unk0x00 = &unk0xac.position;
		g_unk0x008a75b8.unk0x04 = &unk0xf8;
		g_unk0x008a75b8.unk0x0c = &hit;
		g_unk0x008a75b8.unk0x08 = &normal;
		g_unk0x008a75b8.unk0x18 = g_unk0x008a75b8.unk0x14 = size;
		found = FUN_00428ab0(p->unk0x00, &g_unk0x008a75b8, 1);
		if (*(const int*) "bubb" == *(int*) unk0x00 && unk0xac.y > 87.0f) {
			c->unk0x2f4 = 0;
			return 0;
		}
		if (found) {
			if (*(const int*) "PCOL" == *(int*) p->unk0x00->unk0x00) {
				c->unk0x2f4 = 0;
				return 0;
			}
			FUN_0088193e(&unk0xf8, &unk0xf8, &normal);
			unk0xac.x = hit.x;
			unk0xac.y = hit.y;
			unk0xac.z = hit.z;
			if (unk0x54 > 0.0f) {
				SCALE_VECTOR(unk0xf8, unk0x54);
				if (unk0xf8.x * unk0xf8.x + unk0xf8.y * unk0xf8.y + unk0xf8.z * unk0xf8.z < 0.0015f) {
					unk0x54 = unk0xf8.x = unk0xf8.y = unk0xf8.z = 0.0f;
					b->unk0xc0 = 0.0f;
					if (unk0x137)
						unk0x137 = 0;
				}
				return 1;
			}
			b->unk0xc0 = 0.0f;
			SCALE_VECTOR(unk0xf8, unk0x5c);
			if (unk0x137) {
				unk0x137 = 0;
				result = 1;
			}
			return result;
		}
	}
	return result;
}

// Puts a particle at the place where it comes out.
// FUNCTION: ISLAND2 0x0043ba20
void cUnk43ba20::FUN_0043ba20(struct sUnk0043bab0* a, class cUnk43b800* b)
{
	unk0x04.x = 0;
	unk0x04.y = 0;
	unk0x04.z = 1.0f;
	switch (unk0x00) {
	case 1:
		FUN_0043bbd0(a, b);
		break;
	case 2:
		FUN_0043bce0(a, b);
		break;
	case 3:
		FUN_0043be10(a, b);
		break;
	case 4:
		FUN_0043bf60(a, b);
		break;
	default:
		FUN_0043bab0(a, b);
		break;
	}
}

// FUNCTION: ISLAND2 0x0043bab0
void cUnk43ba20::FUN_0043bab0(struct sUnk0043bab0* a, class cUnk43b800* b)
{
	struct Vector3 v;
	struct Matrix4 m;

	v.x = NEXT_RANDOM() * box.unk0x1c.x * 2.0f - box.unk0x1c.x;
	v.y = NEXT_RANDOM() * box.unk0x1c.y * 2.0f - box.unk0x1c.y;
	v.z = NEXT_RANDOM() * box.unk0x1c.z * 2.0f - box.unk0x1c.z;
	*&b->unk0xac.position = v;
	FUN_00422878(&m);
	FUN_00422929(&m, RANDOM_BETWEEN(a->unk0x74, a->unk0x70));
	FUN_00422b16(&m, RANDOM_OF(2.0f * PI));
	b->unk0x110 = *(struct Vector3*) m.m[2];
}

// FUNCTION: ISLAND2 0x0043bbd0
void cUnk43ba20::FUN_0043bbd0(struct sUnk0043bab0* a, class cUnk43b800* b)
{
	struct Vector3 v;
	struct Matrix4 m;
	float part;

	v.x = line.unk0x28.x - line.unk0x1c.x;
	v.y = line.unk0x28.y - line.unk0x1c.y;
	v.z = line.unk0x28.z - line.unk0x1c.z;
	part = NEXT_RANDOM();
	v.x *= part;
	v.y *= part;
	v.z *= part;
	b->unk0xac.x = v.x + line.unk0x1c.x;
	b->unk0xac.y = v.y + line.unk0x1c.y;
	b->unk0xac.z = v.z + line.unk0x1c.z;
	FUN_00422878(&m);
	FUN_00422929(&m, RANDOM_OF(a->unk0x70 - a->unk0x74) + a->unk0x74);
	FUN_00422b16(&m, RANDOM_OF(2.0f * PI));
	b->unk0x110 = *(struct Vector3*) m.m[2];
}

// FUNCTION: ISLAND2 0x0043bce0
void cUnk43ba20::FUN_0043bce0(struct sUnk0043bab0* a, class cUnk43b800* b)
{
	struct Vector3 v;
	struct Matrix4 m;
	struct Matrix4 unused;

	FUN_00422878(&unused);
	if (sphere.unk0x20 != 13) {
		v.x = RANDOM_OF(-2.0f * PI);
		v.y = RANDOM_OF(-2.0f * PI);
		v.z = 0;
	}
	else {
		SET_VECTOR(v, sphere.unk0x24, sphere.unk0x28, 0);
		sphere.unk0x24 += sphere.unk0x2c;
		sphere.unk0x28 += sphere.unk0x30;
		sphere.unk0x24 += g_unk0x008a75e4[sphere.unk0x34];
		sphere.unk0x28 += g_unk0x008a75e4[sphere.unk0x34];
	}
	FUN_00421f40(&m, v.x, v.y, 0);
	v.x = 0;
	v.y = 0;
	v.z = 1.0f;
	FUN_00422772(&b->unk0x110, &m, &v);
	MULTIPLY_VECTOR(b->unk0xac, b->unk0x110, sphere.unk0x38);
}

// FUNCTION: ISLAND2 0x0043be10
void cUnk43ba20::FUN_0043be10(struct sUnk0043bab0* a, class cUnk43b800* b)
{
	struct Matrix4 m;
	float turn;
	int i;

	if (ring.unk0x20 != 13)
		ring.unk0x28 = RANDOM_OF(2.0f * PI) - PI;
	else {
		ring.unk0x28 = g_unk0x008a75e4[ring.unk0x30] + ring.unk0x2c + ring.unk0x28;
		if (ring.unk0x28 > PI)
			ring.unk0x28 -= 2.0f * PI;
		else if (ring.unk0x28 < -PI)
			ring.unk0x28 += 2.0f * PI;
	}
	FUN_00422878(&m);
	FUN_00422878(&m);
	FUN_00422929(&m, RANDOM_OF(a->unk0x70 - a->unk0x74) + a->unk0x74);
	FUN_00422b16(&m, ring.unk0x28);
	b->unk0x110 = *(struct Vector3*) m.m[2];
	turn = (ring.unk0x28 + PI) * (1.0f / (2.0f * PI));
	i = (int) (turn * 256.0f);
	b->unk0xac.x = g_unk0x05d2d1b0[i] * ring.unk0x24;
	b->unk0xac.y = g_unk0x05d2d5b0[i] * ring.unk0x24;
	b->unk0xac.z = 0;
}

// FUNCTION: ISLAND2 0x0043bf60
void cUnk43ba20::FUN_0043bf60(struct sUnk0043bab0* a, class cUnk43b800* b)
{
	struct Vector3 v;
	struct Matrix4 m;
	float angle;
	float radius;

	angle = FUN_004209ae(6.283f);
	radius = FUN_004209ae(a->unk0x78.circle.unk0x1c);
	v.x = (float) (sin(angle) * radius);
	v.y = (float) (cos(angle) * radius);
	v.z = 0;
	*&b->unk0xac.position = v;
	FUN_00422878(&m);
	FUN_00422929(&m, RANDOM_BETWEEN(a->unk0x74, a->unk0x70));
	FUN_00422b16(&m, RANDOM_OF(2.0f * PI));
	b->unk0x110 = *(struct Vector3*) m.m[2];
}
