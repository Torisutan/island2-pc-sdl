// No assert names this file.
#include <math.h>

#include "compiler.h"
#include "DrawHUD.h"
#include "maths.h"
#include "SDAnim.h"
#include "unk0044a0e0.h"
#include "unk00421f40.h"
#include "unk00448250.h"
#include "unset.h"

// How something follows a path of waypoints: it drives from one to the next and turns in an arc before it gets there.

// The upper bits of the flags, which tell what it goes to, and the state of the turn.
#define MODE_MASK 0xf0000000
#define TURN_MASK 0x7000

// Evidence: the result is stored in a temporary as a float, like that of FABS in maths.h.
#define ATAN2(x, y) ((float) atan2((double) (x), (double) (y)))

// Evidence: the first value is loaded on its own, which shows its parentheses, in FUN_004488fe, FUN_00448a17, FUN_00448e18 and FUN_0044947a.
#define ARC_SPEED(speed, b, c) ((float) ((float) ((speed) * cos(b)) * cos(c)))
#define SPEED_PER_FRAME(a, speed) ((speed) * (a)->unk0x80 * g_unk0x008a0850)

// Evidence: a block stands between the values and the call of atan2 after them; without one, the last value stays in the FPU.
#define SET_PLACE(place, x, z) \
	{ \
		(place).unk0x00 = x; \
		(place).unk0x04 = z; \
	}

// Evidence: the same four lines stand in five functions here.
#define WRAP_ANGLE(angle) \
	if ((angle) < -PI) \
		(angle) += 2.0f * PI; \
	else if ((angle) > PI) \
		(angle) -= 2.0f * PI

// GLOBAL: ISLAND2 0x05d49d9c
float g_unk0x05d49d9c;

// Takes a out of the list at a waypoint.
// FUNCTION: ISLAND2 0x00448250
void FUN_00448250(struct sUnk05d40270* a, int b, int c, int d)
{
	struct sUnk05d40270* p;
	struct sUnk05d40270* previous = 0;

	if (c < 0)
		return;
	if (g_unk0x05d42178[b].unk0x00 < c)
		return;
	p = g_unk0x05d42178[b].unk0x1ef8[c].unk0x14[d];
	while (p) {
		if (p == a) {
			if (!previous)
				g_unk0x05d42178[b].unk0x1ef8[c].unk0x14[d] = p->unk0x24[d];
			else
				previous->unk0x24[d] = p->unk0x24[d];
			return;
		}
		previous = p;
		p = p->unk0x24[d];
	}
}

// Puts a into the list at a waypoint.
// FUNCTION: ISLAND2 0x00448311
void FUN_00448311(struct sUnk05d40270* a, int b, int c, int d)
{
	struct sUnk05d40270* p;

	if (c < 0)
		return;
	if (g_unk0x05d42178[b].unk0x00 < c)
		return;
	p = g_unk0x05d42178[b].unk0x1ef8[c].unk0x14[d];
	while (p) {
		if (p == a)
			return;
		p = p->unk0x24[d];
	}
	a->unk0x24[d] = g_unk0x05d42178[b].unk0x1ef8[c].unk0x14[d];
	g_unk0x05d42178[b].unk0x1ef8[c].unk0x14[d] = a;
}

// FUNCTION: ISLAND2 0x004483c8
void FUN_004483c8(struct sUnk05d40270* a)
{
	int n;

	if (a->unk0x1a >= 0)
		FUN_00448250(a, a->unk0x04, a->unk0x1a, 1);
	if (a->unk0x1c >= 0)
		FUN_00448250(a, a->unk0x04, a->unk0x1c, 0);
	if (a->unk0x1e >= 0 && a->unk0x04 == 1 && g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1e].unk0x10 == 4) {
		n = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1e].unk0x12;
		if (n >= 0)
			FUN_00448250(a, 0, a->unk0x1a, 2);
	}
}

// FUNCTION: ISLAND2 0x0044849d
void FUN_0044849d(struct sUnk05d40270* a)
{
	int n;

	FUN_004483c8(a);
	if (a->unk0x1a >= 0)
		FUN_00448311(a, a->unk0x04, a->unk0x1a, 1);
	if (a->unk0x1c >= 0)
		FUN_00448311(a, a->unk0x04, a->unk0x1c, 0);
	if (a->unk0x1e >= 0 && a->unk0x04 == 1 && g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1e].unk0x10 == 4) {
		n = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1e].unk0x12;
		if (n >= 0)
			FUN_00448311(a, 0, a->unk0x1a, 2);
	}
}

// FUNCTION: ISLAND2 0x0044857e
void FUN_0044857e(struct sUnk05d40270* a, int b)
{
	int n;

	if (b < 0)
		b = 0;
	if (a->unk0x04 == 1 && g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1e].unk0x10 == 4) {
		n = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1e].unk0x12;
		if (n >= 0)
			FUN_00448250(a, 0, n, 2);
	}
	a->unk0x1e = b;
}

// FUNCTION: ISLAND2 0x0044860c
void FUN_0044860c(struct sUnk05d40270* a, int b)
{
	struct sUnk0044a0f6 d;
	int n;

	FUN_00448250(a, a->unk0x04, b, 1);
	FUN_00448250(a, a->unk0x04, a->unk0x1a, 1);
	a->unk0x1a = b;
	if (b >= 0) {
		FUN_00448311(a, a->unk0x04, a->unk0x1a, 1);
		if (a->unk0x04 == 1 && g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x10 == 4) {
			n = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x12;
			if (n >= 0)
				FUN_00448311(a, 0, n, 2);
		}
		SET_PLACE(d, (g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x00.x - g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1e].unk0x00.x) * 0.125f, (g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x00.z - g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1e].unk0x00.z) * 0.125f);
		a->unk0x5c = (float) atan2(d.unk0x00, d.unk0x04);
		a->unk0x68 = FUN_0044a0f6(&d);
	}
}

// FUNCTION: ISLAND2 0x004487b0
void FUN_004487b0(struct sUnk05d40270* a, int b)
{
	struct sUnk0044a0f6 d;

	if (a->unk0x1c >= 0)
		FUN_00448250(a, a->unk0x04, a->unk0x1c, 0);
	a->unk0x1c = b;
	if (b < 0) {
		a->unk0x58 = a->unk0x5c;
		return;
	}
	FUN_00448250(a, a->unk0x04, b, 0);
	SET_PLACE(d, (g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1c].unk0x00.x - g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x00.x) * 0.125f, (g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1c].unk0x00.z - g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x00.z) * 0.125f);
	a->unk0x58 = (float) atan2(d.unk0x00, d.unk0x04);
	a->unk0x68 = FUN_0044a0f6(&d);
	FUN_00448311(a, a->unk0x04, a->unk0x1c, 0);
}

// FUNCTION: ISLAND2 0x004488fe
void FUN_004488fe(struct sUnk05d40270* a)
{
	float turn;
	float part;
	float quarter;

	a->unk0x70 = 0.0f;
	a->unk0x6c = 1.0f;
	if (FABS(a->unk0x20) < 0.01f) {
		a->unk0x54 = a->unk0x40;
		a->unk0x48 = 0.0f;
	}
	else {
		turn = DIVIDED(a->unk0x44, FABS(a->unk0x20));
		a->unk0x54 = turn;
		part = a->unk0x54 * 0.25f;
		quarter = a->unk0x54 * 0.125f;
		a->unk0x48 = ARC_SPEED(a->unk0x44, part, quarter);
		turn = DIVIDED(a->unk0x48, FABS(a->unk0x20));
		a->unk0x54 = turn;
	}
}

// Prepares the turn at the next waypoint: 0 while it is too far, 2 if there is no need for an arc.
// FUNCTION: ISLAND2 0x00448a17
int FUN_00448a17(struct sUnk05d40270* a, struct sUnk00449a5e* b, int c)
{
	float cut;
	float speed;
	float r = UNSET_FLOAT;
	int loose;
	float turn;
	float t;
	float sinTurn;
	float area;
	float h;
	float excess;
	float diameter;
	float cosTheta;
	float start;

	loose = 0;
	turn = a->unk0x58 - a->unk0x5c;
	WRAP_ANGLE(turn);
	if (FABS(turn) < DEGREES(10)) {
		a->unk0x70 = 0.0f;
		speed = DIVIDED(a->unk0x44, a->unk0x4c);
		a->unk0x54 = speed;
		return 2;
	}
	if (FABS(turn) > DEGREES(170))
		return 0;
	h = turn * 0.5f;
	sinTurn = (float) sin(h);
	cosTheta = (float) cos(h);
	t = sinTurn / cosTheta;
	if (!c) {
		if (FABS(a->unk0x20) < 0.001f)
			a->unk0x70 = 0.0f;
		else
			a->unk0x70 = -a->unk0x20 * t;
	}
	if (g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x10 == 1)
		speed = 0.1f;
	switch (c) {
	case 0:
		r = a->unk0x4c;
		break;
	case 0x2000:
		if (!a->unk0x04) {
			if (g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x10 == 1) {
				loose = 1;
				if (a->unk0x20 < 0.0f && h < 0.0f)
					r = a->unk0x50;
				else if (a->unk0x20 > 0.0f && h > 0.0f)
					r = a->unk0x50;
				else
					r = a->unk0x50 * 2.0f;
			}
			else
				r = a->unk0x50;
		}
		else
			r = a->unk0x50;
		break;
	case 0x3000:
		cut = a->unk0x50 - a->unk0x4c;
		r = cut * 0.5f + a->unk0x4c;
		break;
	}
	excess = r / cosTheta - r;
	if (excess > a->unk0x74 && !loose)
		return 0;
	start = FABS(t) * r;
	area = start * start;
	if (area > a->unk0x7c)
		return 0;
	diameter = start * 2.0f;
	area = diameter * diameter;
	if (area > a->unk0x68)
		return 0;
	a->unk0x6c = 1.0f + start;
	speed = DIVIDED(a->unk0x44, r);
	a->unk0x54 = speed;
	turn = a->unk0x54 * 0.25f;
	h = a->unk0x54 * 0.125f;
	a->unk0x48 = ARC_SPEED(FABS(a->unk0x44), turn, h);
	speed = DIVIDED(a->unk0x48, r);
	a->unk0x54 = speed;
	if (!a->unk0x04) {
		if (g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x10 == 2)
			return 2;
		if (loose)
			return 2;
	}
	return 1;
}

// Turns towards the angle of a: 0 when it is reached.
// FUNCTION: ISLAND2 0x00448e18
int FUN_00448e18(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	float step = SPEED_PER_FRAME(a, a->unk0x54);

	if (b->unk0x14 > step)
		b->unk0x00 -= step;
	else if (-step > b->unk0x14)
		b->unk0x00 += step;
	else {
		b->unk0x00 = a->unk0x60;
		return 0;
	}
	WRAP_ANGLE(b->unk0x00);
	return 1;
}

// FUNCTION: ISLAND2 0x00448ed2
int FUN_00448ed2(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	struct sUnk05d40270* p;
	int n;

	if (FABS(b->unk0x14) > a->unk0x54)
		return 0;
	n = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x12;
	p = g_unk0x05d42178[0].unk0x1ef8[n].unk0x14[1];
	while (p) {
		if (p != a && !(p->unk0x00 & 0x1000000)) {
			a->unk0x00 |= 0x1000000;
			return 1;
		}
		p = p->unk0x24[1];
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00448f7a
int FUN_00448f7a(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	struct sUnk05d40270* p;
	int other;
	int self;

	self = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x11;
	p = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1c].unk0x14[0];
	while (p) {
		if (p != a && !(p->unk0x00 & 0x1000000) && p->unk0x1a != a->unk0x1a) {
			other = g_unk0x05d42178[a->unk0x04].unk0x1ef8[p->unk0x1a].unk0x11;
			if (other >= self) {
				a->unk0x00 |= 0x1000000;
				return 1;
			}
		}
		p = p->unk0x24[0];
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0044904b
int FUN_0044904b(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	struct sUnk05d40270* p = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x14[2];

	while (p) {
		if (p != a && p->unk0x04 == 1 && !(p->unk0x00 & 0x1000000)) {
			a->unk0x00 |= 0x1000000;
			return 1;
		}
		p = p->unk0x24[2];
	}
	return 0;
}

// Finds the one ahead, and stops if that is too near.
// FUNCTION: ISLAND2 0x004490bf
int FUN_004490bf(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	struct sUnk0044a0f6 d;
	struct sUnk05d40270* other;
	struct Vector3 delta;
	float squared;
	float nearest;

	nearest = -1e38f;
	other = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x14[1];
	a->unk0x10 = 0;
	while (other) {
		if (other != a && other->unk0x08->unk0x60 & 2 && other->unk0x1e == a->unk0x1e && other->unk0x7c < a->unk0x7c && other->unk0x7c > nearest) {
			nearest = other->unk0x7c;
			a->unk0x10 = other;
		}
		other = other->unk0x24[1];
	}
	if (!a->unk0x10 && a->unk0x1c >= 0) {
		other = g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1c].unk0x14[1];
		nearest = -1e38f;
		while (other) {
			if (other != a && other->unk0x08->unk0x60 & 2 && other->unk0x1e == a->unk0x1a) {
				delta.x = a->unk0x08->unk0x0c.x - other->unk0x08->unk0x0c.x;
				delta.y = a->unk0x08->unk0x0c.y - other->unk0x08->unk0x0c.y;
				delta.z = a->unk0x08->unk0x0c.z - other->unk0x08->unk0x0c.z;
				squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
				if (squared > nearest) {
					nearest = squared;
					a->unk0x10 = other;
				}
			}
			other = other->unk0x24[1];
		}
	}
	if (!a->unk0x10)
		return 0;
	SET_PLACE(d, (a->unk0x08->unk0x0c.x - a->unk0x10->unk0x08->unk0x0c.x) * 0.125f, (a->unk0x08->unk0x0c.z - a->unk0x10->unk0x08->unk0x0c.z) * 0.125f);
	squared = FUN_0044a0f6(&d);
	if (squared < a->unk0x78) {
		if (!(a->unk0x00 & 0x200000)) {
			a->unk0x00 |= 0x1000000;
			return 1;
		}
		a->unk0x00 |= 0x400000;
	}
	return 0;
}

// Must it wait? FUN_004490bf looks at the one ahead, the others at the junctions.
// FUNCTION: ISLAND2 0x00449316
int FUN_00449316(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	a->unk0x00 &= ~0x1000000;
	a->unk0x00 &= ~0x400000;
	if (FUN_004490bf(a, b))
		return 1;
	if (a->unk0x04 == 0) {
		if (!(a->unk0x00 & 0x100000) && a->unk0x1a >= 0 && g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x10 == 4 && FUN_0044904b(a, b))
			return 1;
		if (a->unk0x1c >= 0 && g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1c].unk0x10 == 2 && FUN_00448f7a(a, b))
			return 1;
	}
	else if (a->unk0x04 == 1) {
		if (!(a->unk0x00 & 0x100000) && a->unk0x1a >= 0 && g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x10 == 4 && FUN_00448ed2(a, b))
			return 1;
	}
	return 0;
}

// Unproven: the empty statement for a turn that is under way; only the jump around the other branch shows it.
// FUNCTION: ISLAND2 0x0044947a
void FUN_0044947a(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	int result;
	float s;
	int state;
	struct sUnk0044a0f6 delta;
	int which;

	state = a->unk0x00 & TURN_MASK;
	if (FUN_00449316(a, b))
		return;
	result = FUN_00448e18(a, b);
	if (result == 1)
		which = 2;
	else {
		which = 1;
		if (state == 0x1000)
			;
		else {
			a->unk0x00 &= ~TURN_MASK;
			result = FUN_00448a17(a, b, state);
			switch (state) {
			case 0:
				if (result == 0) {
					FUN_004488fe(a);
					a->unk0x00 |= 0x1000;
				}
				else if (result == 2)
					a->unk0x00 |= 0x1000;
				else
					a->unk0x00 |= 0x2000;
				break;
			case 0x2000:
				if (result)
					a->unk0x00 |= 0x1000;
				else
					a->unk0x00 |= 0x3000;
				break;
			case 0x3000:
				a->unk0x00 |= 0x1000;
				break;
			}
		}
	}
	if (which) {
		if (which == 2)
			s = SPEED_PER_FRAME(a, a->unk0x48);
		else
			s = SPEED_PER_FRAME(a, a->unk0x44);
		SET_PLACE(delta, (float) (sin(b->unk0x00) * s), (float) (cos(b->unk0x00) * s));
		b->unk0x18 += s;
		b->unk0x04.unk0x00 += delta.unk0x00;
		b->unk0x04.unk0x04 += delta.unk0x04;
	}
}

// FUNCTION: ISLAND2 0x00449646
int FUN_00449646(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	b->unk0x14 = b->unk0x00 - a->unk0x60;
	WRAP_ANGLE(b->unk0x14);
	a->unk0x54 = a->unk0x40;
	if (!FUN_00448e18(a, b))
		return -3;
	return -2;
}

// FUNCTION: ISLAND2 0x004496d4
int FUN_004496d4(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	struct sUnk0044a0f6 d;

	if ((a->unk0x00 & 0x60000000) == 0x60000000) {
		if (!a->unk0x3c) {
			a->unk0x00 |= 2;
			a->unk0x00 &= ~MODE_MASK;
			return -1;
		}
		SET_PLACE(d, a->unk0x30.x * 0.125f - b->unk0x04.unk0x00, a->unk0x30.z * 0.125f - b->unk0x04.unk0x04);
	}
	else {
		if (!a->unk0x14) {
			a->unk0x00 |= 2;
			a->unk0x00 &= ~MODE_MASK;
			return -1;
		}
		SET_PLACE(d, a->unk0x14->unk0x0c.x * 0.125f - b->unk0x04.unk0x00, a->unk0x14->unk0x0c.z * 0.125f - b->unk0x04.unk0x04);
	}
	a->unk0x60 = ATAN2(d.unk0x00, d.unk0x04);
	b->unk0x14 = b->unk0x00 - a->unk0x60;
	WRAP_ANGLE(b->unk0x14);
	a->unk0x54 = a->unk0x40;
	if (!FUN_00448e18(a, b))
		return -3;
	return -2;
}

// FUNCTION: ISLAND2 0x00449853
void FUN_00449853(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	if (a->unk0x1a < 0) {
		if (a->unk0x14) {
			a->unk0x00 &= ~MODE_MASK;
			a->unk0x00 |= 0x20000000;
		}
		else {
			a->unk0x00 &= ~4;
			a->unk0x00 |= 2;
		}
	}
	else {
		FUN_0044857e(a, a->unk0x1a);
		FUN_0044860c(a, a->unk0x1c);
		a->unk0x00 &= ~TURN_MASK;
		if (a->unk0x1a >= 0)
			FUN_004487b0(a, FUN_00448049(a->unk0x04, a->unk0x1a, a->unk0x18));
	}
}

// FUNCTION: ISLAND2 0x00449916
int FUN_00449916(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	float sine;
	struct sUnk0044a0f6 d;
	float cosine;
	struct sUnk0044a0f6 ahead;

	SET_PLACE(d, a->unk0x30.x * 0.125f - b->unk0x04.unk0x00, a->unk0x30.z * 0.125f - b->unk0x04.unk0x04);
	a->unk0x60 = ATAN2(d.unk0x00, d.unk0x04);
	sine = (float) sin(a->unk0x60);
	cosine = (float) cos(a->unk0x60);
	SET_PLACE(ahead, sine, cosine);
	b->unk0x14 = b->unk0x00 - a->unk0x60;
	WRAP_ANGLE(b->unk0x14);
	d.unk0x00 += ahead.unk0x00;
	d.unk0x04 += ahead.unk0x04;
	a->unk0x7c = FUN_0044a0f6(&d);
	if (a->unk0x7c < 1.0f) {
		a->unk0x00 &= ~4;
		a->unk0x00 |= 2;
		return 0;
	}
	return 1;
}

// Evidence: the jump goes to the start of the loop and not to its condition, where continue goes.
// FUNCTION: ISLAND2 0x00449a5e
int FUN_00449a5e(struct sUnk05d40270* a, struct sUnk00449a5e* b)
{
	float s;
	struct sUnk0044a0f6 to;
	float range;
	struct sUnk0044a0f6 across;
	float cosin;
	struct sUnk0044a0f6 delta;
	int passed;
	struct sUnk0044a0f6 point;

	passed = 0;
	do {
again:
		passed = 0;
		if (a->unk0x1a < 0)
			return 0;
		if (a->unk0x18 == a->unk0x1e)
			return 0;
		if (a->unk0x1a == a->unk0x1e) {
			FUN_00449853(a, b);
			goto again;
		}
		s = (float) sin(a->unk0x5c);
		cosin = (float) cos(a->unk0x5c);
		SET_PLACE(across, SCALED(a->unk0x20, cosin) + (1.0f + a->unk0x70) * s, -s * a->unk0x20 + (1.0f + a->unk0x70) * cosin);
		SET_PLACE(point, g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x00.x * 0.125f, g_unk0x05d42178[a->unk0x04].unk0x1ef8[a->unk0x1a].unk0x00.z * 0.125f);
		SET_PLACE(to, point.unk0x00 + across.unk0x00, point.unk0x04 + across.unk0x04);
		SET_PLACE(delta, to.unk0x00 - b->unk0x04.unk0x00, to.unk0x04 - b->unk0x04.unk0x04);
		a->unk0x60 = ATAN2(delta.unk0x00, delta.unk0x04);
		b->unk0x14 = b->unk0x00 - a->unk0x60;
		WRAP_ANGLE(b->unk0x14);
		a->unk0x7c = FUN_0044a0f6(&delta);
		range = SQUARE(a->unk0x6c);
		if (a->unk0x7c < range) {
			FUN_00449853(a, b);
			passed = 1;
		}
	} while (passed);
	return 1;
}

// FUNCTION: ISLAND2 0x00449c81
void FUN_00449c81(struct sUnk05d40270* a)
{
	int n;

	if (!(a->unk0x00 & 0x18))
		return;
	if (a->unk0x00 & 0x60000000)
		return;
	if (!(a->unk0x00 & 4)) {
		FUN_0044860c(a, FUN_00448049(a->unk0x04, a->unk0x1e, a->unk0x18));
		FUN_004487b0(a, FUN_00448049(a->unk0x04, a->unk0x1a, a->unk0x18));
		FUN_004488fe(a);
	}
	else if (a->unk0x00 & 8) {
		if (a->unk0x1a == a->unk0x1e) {
			FUN_0044860c(a, FUN_00448049(a->unk0x04, a->unk0x1e, a->unk0x18));
			FUN_004487b0(a, FUN_00448049(a->unk0x04, a->unk0x1a, a->unk0x18));
			FUN_004488fe(a);
		}
		else {
			n = FUN_00448049(a->unk0x04, a->unk0x1a, a->unk0x18);
			if (n == a->unk0x1e) {
				FUN_0044857e(a, a->unk0x1a);
				FUN_0044860c(a, n);
				FUN_004487b0(a, FUN_00448049(a->unk0x04, n, a->unk0x18));
				FUN_004488fe(a);
			}
			else
				FUN_004487b0(a, FUN_00448049(a->unk0x04, a->unk0x1a, a->unk0x18));
		}
	}
	else
		FUN_004487b0(a, FUN_00448049(a->unk0x04, a->unk0x1a, a->unk0x18));
	a->unk0x00 |= 4;
	a->unk0x00 &= ~TURN_MASK;
	a->unk0x00 &= ~0x18;
}

// FUNCTION: ISLAND2 0x00449eb6
int FUN_00449eb6(struct sUnk05d40270* a, struct Vector3* b, float* c, float* d)
{
	struct sUnk00449a5e p;
	int r;
	int mode;

	r = 0;
	FUN_00449c81(a);
	p.unk0x00 = *c;
	WRAP_ANGLE(p.unk0x00);
	p.unk0x04.unk0x00 = b->x * 0.125f;
	p.unk0x04.unk0x04 = b->z * 0.125f;
	g_unk0x05d49d9c = b->y;
	p.unk0x18 = 0.0f;
	mode = a->unk0x00 & MODE_MASK;
	switch (mode) {
	case 0x10000000:
		if (FUN_00449916(a, &p)) {
			FUN_0044947a(a, &p);
			r = -4;
		}
		else {
			a->unk0x00 |= 2;
			a->unk0x00 &= ~TURN_MASK;
			r = -1;
		}
		break;
	case (int) 0x80000000:
		if (a->unk0x00 & 4) {
			if (FUN_00449a5e(a, &p)) {
				FUN_0044947a(a, &p);
				r = a->unk0x1a;
				break;
			}
			if ((a->unk0x00 & MODE_MASK) != 0x20000000) {
				r = -1;
				a->unk0x00 |= 2;
				a->unk0x00 &= ~TURN_MASK;
				break;
			}
		}
		else {
			r = -1;
			break;
		}
		FALLTHROUGH;
	case 0x20000000:
	case 0x60000000:
		r = FUN_004496d4(a, &p);
		break;
	case 0x40000000:
		a->unk0x54 = a->unk0x40;
		r = FUN_00449646(a, &p);
		break;
	}
	b->x = p.unk0x04.unk0x00 * 8.0f;
	b->z = p.unk0x04.unk0x04 * 8.0f;
	*c = p.unk0x00;
	*d = p.unk0x18;
	return r;
}
