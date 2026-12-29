#include <math.h>
#include <stdio.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z27TRX/c_hdrs/egg.h"
#include "Common/Z27TRX/c_hdrs/GameLoop.h"
#include "Common/Z27TRX/c_hdrs/logs.h"
#include "Common/Z27TRX/c_hdrs/trex.h"
#include "Common/Z27TRX/c_hdrs/unk006a4140.h"
#include "CParticleManager.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk00881b60.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z27TRX\\c_src\\trex.c"

// Evidence: the speeds are loaded before the time, which shows their parentheses.
#define JUMP_HEIGHT(start, speed, gravity, time) ((speed) * (time) + (gravity) * (time) * (time) * 0.5f + (start))

float g_unk0x008fe160[6] = {30.0f, 20.0f, 25.0f, 15.0f, 40.0f, 15.0f};
int g_unk0x008fe178[6] = {60, 40, 60, 110, 60, 30};
int g_unk0x008fe190 = 7500;
int g_unk0x008fe194 = 5000;
int g_unk0x008fe198 = 2500;
struct Vector3 g_unk0x008fe1a0 = {0.0f, 0.1f, 1.07f};
struct Vector3 g_unk0x008fe1b0 = {0.0f, 4.0f, 0.0f};
struct sUnk00428ab0 g_unk0x008fe1c0 = {0, 0, 0, 0, 3, 0.01f, 0.0f};
int g_unk0x008fe1dc[4] = {19, 21, 24, 25};
struct sUnk0041af55 g_unk0x008fe1f0 = {FUN_006a847b, FUN_006a8dee, 0, FUN_006a8e08, FUN_006a8e69, FUN_006a8e44};
int g_unk0x05d4e1bc;
int g_unk0x05d4e1c0;

// Evidence: the two gotos leave a jump to the same place behind the return, which an if with && does not.
// Unproven: the block around target.
// FUNCTION: ISLAND2 0x006a65f0
int FUN_006a65f0(struct sUnk00401b8e* a, struct sUnk006a847b* b)
{
	int kill;
	int which;
	struct Vector3 dir;
	float animSpeed;
	float delta;
	int j;
	float intensity;
	struct Vector3 here;
	int speech;
	int pad;
	int action;
	int pressed;
	int plane;
	struct Vector3 surface;
	int anim;
	float prevX;
	int hit;

	delta = PER_FRAME(1.0f);
	b->unk0x3c -= delta;
	if (b->unk0x3c < 0.0f) {
		b->unk0x3c = 0.0f;
		g_unk0x05d4e070 = 1;
	}
	g_unk0x05d4e094 = b->unk0x3c;
	FUN_006a72e0(b);
	pad = g_unk0x00975e7c;
	pressed = (pad ^ b->unk0x64) & pad;
	b->unk0x64 = pad;
	anim = 16;
	b->unk0x80 = 1;
	prevX = b->unk0x70;
	if (!b->unk0x58) {
		float fraction;

		b->unk0x6c += PER_FRAME(b->unk0x60);
		animSpeed = DIVIDED(b->unk0x60, b->unk0x18);
		if (pad & 2) {
			b->unk0x60 += b->unk0x24;
			if (b->unk0x60 > b->unk0x18)
				b->unk0x60 = b->unk0x18;
		}
		if (pad & 1) {
			b->unk0x60 -= b->unk0x24 * 4.0f;
			if (b->unk0x60 < b->unk0x14)
				b->unk0x60 = b->unk0x14;
		}
		fraction = (b->unk0x60 - b->unk0x14) / (b->unk0x18 - b->unk0x14);
		fraction = 0.5f * fraction;
		b->unk0x28 = (1.0f - fraction) * 0.8f;
		if (pressed & 4 && b->unk0x74 > -1.0f) {
			b->unk0x78 = b->unk0x74;
			b->unk0x74 -= 1.0f;
		}
		if (pressed & 8 && b->unk0x74 < 1.0f) {
			b->unk0x78 = b->unk0x74;
			b->unk0x74 += 1.0f;
		}
		if (pressed & 0x40) {
			if (FUN_0042332b(a->unk0x08) == 16) {
				float number;

				anim = 3;
				number = FUN_004209ae(4.0f);
				if (number <= 1.0f)
					FUN_0042a1a0(g_unk0x05d4e13c);
				else if (number <= 2.0f)
					FUN_0042a1a0(g_unk0x05d4e140);
				else if (number <= 3.0f)
					FUN_0042a1a0(g_unk0x05d4e144);
				else
					FUN_0042a1a0(g_unk0x05d4e148);
				b->unk0xd4 ^= 1;
			}
			else {
				float number;

				number = FUN_004209ae(4.0f);
				if (number <= 1.0f)
					FUN_0042a1a0(g_unk0x05d4e13c);
				else if (number <= 2.0f)
					FUN_0042a1a0(g_unk0x05d4e140);
				else if (number <= 3.0f)
					FUN_0042a1a0(g_unk0x05d4e144);
				else
					FUN_0042a1a0(g_unk0x05d4e148);
			}
		}
	}
	else
		animSpeed = 1.0f;
	intensity = b->unk0x60 * 0.1f;
	FUN_004338a0(g_unk0x05d4e1c0, 0, &intensity);
	{
		float target;

		target = b->unk0x74 * 16.0f;
		if (b->unk0x70 < target)
			b->unk0x70 = MIN(target, b->unk0x70 + PER_FRAME(b->unk0x28 * 8.0f));
		if (b->unk0x70 > target)
			b->unk0x70 = MAX(target, b->unk0x70 - PER_FRAME(b->unk0x28 * 8.0f));
	}
	here.x = b->unk0x2c.x + b->unk0x70;
	here.y = 0.0f;
	here.z = b->unk0x6c;
	plane = a->unk0x64;
	here.y = FUN_00881b65(&here, 4.0f, &plane);
	here.y = MAX(0.1f, here.y);
	if (g_unk0x05d4e130) {
		struct Vector3 normal;

		dir.x = 0.0f;
		dir.y = 32.0f;
		dir.z = 0.0f;
		g_unk0x008fe1c0.unk0x0c = &surface;
		g_unk0x008fe1c0.unk0x08 = &normal;
		g_unk0x008fe1c0.unk0x04 = &dir;
		g_unk0x008fe1c0.unk0x00 = &here;
		if (FUN_00428ab0(g_unk0x05d4e130, &g_unk0x008fe1c0, 0)) {
			here.y = surface.y;
			if (!b->unk0xd8) {
				b->unk0xd8 = 1;
				FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR11", &speech);
				FUN_0041dd01(speech, -1);
			}
		}
		FUN_00429ff0(g_unk0x05d4e168, &g_unk0x05d4e130->unk0x0c.x);
	}
	if (!b->unk0x58 && pressed & 0x20 && !b->unk0x50) {
		b->unk0x50 = 1;
		b->unk0x48 = here.y;
		b->unk0x40 = 28.0f;
		b->unk0x44 = -56.0f;
		b->unk0x54 = 0.0f;
		FUN_004299c0(g_unk0x05d4e1c0, 1, 1, 1);
		j = (int) FUN_004209ae(FUN_0041df61());
		j &= 1;
		FUN_0042a1a0(g_unk0x05d4e150[j]);
		j = (int) FUN_004209ae(FUN_0041df61());
		j &= 1;
		FUN_0042a1a0(g_unk0x05d4e0b4[j]);
		FUN_0042a1b0(g_unk0x05d4e16c);
		FUN_0042a1a0(g_unk0x05d4e160);
		anim = 17;
		which = (int) FUN_004209ae(FUN_0041df61()) % 7;
		switch (which) {
		case 0:
			FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR08", &speech);
			FUN_0041dd01(speech, -1);
			break;
		case 1:
			FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR10", &speech);
			FUN_0041dd01(speech, -1);
			break;
		}
	}
	if (!FUN_0042a190(g_unk0x05d4e160) && !FUN_0042a190(g_unk0x05d4e16c))
		FUN_0042a1a0(g_unk0x05d4e16c);
	if (b->unk0x50) {
		float ratio;

		ratio = b->unk0x54 * 0.0333f;
		b->unk0x4c = JUMP_HEIGHT(b->unk0x48, b->unk0x40, b->unk0x44, ratio);
		if (b->unk0x4c < here.y) {
			if (!b->unk0x58) {
				anim = 4;
				FUN_0042a1a0(g_unk0x05d4e15c);
			}
			b->unk0xc4 = 1;
			FUN_004299c0(g_unk0x05d4e1c0, 2, 1, 1);
			b->unk0x50 = 0;
		}
		else
			here.y = b->unk0x4c;
		b->unk0x54 += delta;
	}
	if (b->unk0xb8 == 1) {
		b->unk0xbc -= delta;
		if (b->unk0xbc < 0.0f) {
			a->unk0x60 |= 2;
			b->unk0x38->unk0x60 |= 2;
			b->unk0xb8 = 2;
		}
		else if (b->unk0xbc < 0.2f) {
			a->unk0x60 |= 2;
			b->unk0x38->unk0x60 |= 2;
		}
		else {
			int time;

			time = (int) b->unk0xbc;
			if (time & 2) {
				a->unk0x60 |= 2;
				b->unk0x38->unk0x60 |= 2;
			}
			else {
				a->unk0x60 &= ~2;
				b->unk0x38->unk0x60 &= ~2;
			}
		}
	}
	if (!b->unk0x58 && b->unk0xb8 != 1) {
		int found;

		found = 0;
		hit = 0;
		kill = 0;
		if (FUN_006a79af(a, b, &here, &anim))
			goto animate;
		if (FUN_006a7381(a, b, &here, &anim, prevX))
			goto animate;
		b->unk0xb8 = 0;
	}
animate:
	if (anim != 16)
		FUN_004232a3(a->unk0x08, anim, 0.0f);
	else {
		action = FUN_0042332b(a->unk0x08);
		if (action == 6 || action == 5)
			animSpeed = 1.0f;
		if (FUN_0042336a(a->unk0x08, animSpeed)) {
			switch (action) {
			case 3:
				anim = 16;
				break;
			case 22:
			case 23:
				anim = 16;
				break;
			case 6:
				b->unk0x60 = b->unk0x14;
				if (b->unk0x5c)
					anim = 6;
				else {
					b->unk0xc4 = 1;
					FUN_004299c0(g_unk0x05d4e1c0, 2, 1, 1);
				}
				break;
			case 5:
				b->unk0x60 = b->unk0x14;
				if (b->unk0x5c)
					anim = 6;
				else {
					b->unk0xc4 = 1;
					FUN_004299c0(g_unk0x05d4e1c0, 2, 1, 1);
				}
				break;
			case 1:
			case 2:
			case 9:
			case 28:
			case 29:
				b->unk0x58 = 0;
				b->unk0x6c += 24.0f;
				b->unk0xc4 = 1;
				FUN_004299c0(g_unk0x05d4e1c0, 2, 1, 1);
				plane = a->unk0x64;
				here.x = b->unk0x2c.x + b->unk0x70;
				here.z = b->unk0x6c;
				here.y = FUN_00881b65(&here, 4.0f, &plane);
				b->unk0x60 = b->unk0x14;
				b->unk0xb8 = 1;
				b->unk0xbc = 75.0f;
				break;
			case 17:
				anim = 7;
				break;
			case 7:
				anim = 15;
				break;
			case 15:
				anim = 15;
				break;
			case 4:
				anim = 16;
				break;
			default:
				anim = action;
				break;
			}
			if (anim != action)
				FUN_004232a3(a->unk0x08, anim, 0.0f);
		}
	}
	FUN_006a7c06(a, b);
	a->unk0x64 = plane;
	a->unk0x0c.x = here.x;
	a->unk0x0c.y = here.y;
	a->unk0x0c.z = here.z;
	if (b->unk0xc4) {
		FUN_004299a0(g_unk0x05d4e1c0, &a->unk0x0c);
		b->unk0xc4 = 0;
	}
	FUN_004299a0(g_unk0x05d4e1c0, &a->unk0x0c);
	return 1;
}

// FUNCTION: ISLAND2 0x006a72e0
void FUN_006a72e0(struct sUnk006a847b* a)
{
	int value;

	if (a->unk0xc8) {
		a->unk0xcc -= PER_FRAME(1.0f);
		if (a->unk0xcc < 0.0f) {
			a->unk0xc8 = 0;
			a->unk0xd0 = 0;
			FUN_00420610(0, 0, 0);
		}
		else {
			value = a->unk0xd0;
			FUN_00420610(0, value, value);
		}
	}
}

// FUNCTION: ISLAND2 0x006a7381
struct sUnk00401b8e* FUN_006a7381(struct sUnk00401b8e* a, struct sUnk006a847b* b, struct Vector3* c, int* d, float e)
{
	int kind;
	struct Vector3 dir;
	int j;
	struct sUnk00401b8e* pActor;
	int speech;
	struct Vector3 here;
	struct Vector3 vec;
	struct sUnk00401b8e* pHit;
	struct Vector3 contact;

	dir.x = g_unk0x008fe1a0.x * 8.0f;
	dir.y = g_unk0x008fe1a0.y * 8.0f;
	dir.z = -(g_unk0x008fe1a0.z * 8.0f);
	here.x = c->x;
	here.y = c->y + 0.4f;
	here.z = c->z + 6.0f;
	pHit = FUN_00428a30(a, &here, &dir, &contact, &vec, 3);
	if (pHit && !b->unk0xb8) {
		if (e != b->unk0x70) {
			here.x = e + b->unk0x2c.x;
			pActor = FUN_00428a30(a, &here, &dir, &contact, &vec, 3);
			if (!pActor) {
				kind = *(int*) pHit->unk0x00;
				if (kind != 'DNAL') {
					if (kind == 'TATS') {
						FUN_004114b7(251, 1);
						FUN_004299a0(g_unk0x008fde78, &pHit->unk0x0c);
						FUN_004299a0(g_unk0x008fde78, &pHit->unk0x0c);
					}
					if (b->unk0x70 > e)
						*d = 23;
					else
						*d = 22;
					c->x = e + b->unk0x2c.x;
					b->unk0x70 = e;
					b->unk0x74 = b->unk0x78;
					FUN_0042a1a0(g_unk0x05d4e0a0);
					FUN_006a7939(b, 1);
					return pHit;
				}
				return NULL;
			}
		}
		if (pHit) {
			kind = *(int*) pHit->unk0x00;
			if (kind != 'DNAL')
				FUN_004299c0(g_unk0x05d4e1c0, 1, 1, 1);
			switch (kind) {
			case '2PTS':
			case 'CLOV':
			case 'KCOR':
			case 'PMTS':
				FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR09", &speech);
				FUN_0041dd01(speech, -1);
				FUN_0042a1a0(g_unk0x05d4e194);
				b->unk0x58 = 1;
				*d = 9;
				FUN_006a7939(b, 0);
				b->unk0xc0++;
				break;
			case 'CNEF':
				FUN_0042a1a0(g_unk0x05d4e1a8);
				b->unk0x58 = 1;
				*d = 9;
				FUN_006a7939(b, 0);
				b->unk0xc0++;
				break;
			case 'TATS':
				b->unk0x58 = 1;
				*d = 9;
				FUN_004114b7(251, 1);
				FUN_004299a0(g_unk0x008fde78, &pHit->unk0x0c);
				FUN_004299a0(g_unk0x008fde78, &pHit->unk0x0c);
				FUN_006a7939(b, 0);
				b->unk0xc0++;
				FUN_00429ff0(g_unk0x05d4e0d0, &pHit->unk0x0c.x);
				FUN_0042a1a0(g_unk0x05d4e194);
				break;
			case 'FDLB':
			case 'RDLB':
				b->unk0x4c = 0.0f;
				b->unk0x50 = 0;
				b->unk0x58 = 1;
				*d = 1;
				FUN_006a7939(b, 0);
				b->unk0xc0++;
				FUN_0042a1a0(g_unk0x05d4e19c);
				j = (int) FUN_004209ae(FUN_0041df61());
				j &= 1;
				FUN_0042a1a0(g_unk0x05d4e134[j]);
				j = (int) FUN_004209ae(FUN_0041df61());
				j &= 1;
				FUN_0042a1a0(g_unk0x05d4e0d8[j]);
				break;
			case 'SGOL':
				b->unk0x4c = 0.0f;
				b->unk0x50 = 0;
				b->unk0x58 = 1;
				*d = 1;
				FUN_006a7939(b, 0);
				b->unk0xc0++;
				FUN_0042a1a0(g_unk0x05d4e19c);
				j = (int) FUN_004209ae(FUN_0041df61());
				j &= 1;
				FUN_0042a1a0(g_unk0x05d4e134[j]);
				j = (int) FUN_004209ae(FUN_0041df61());
				j &= 1;
				FUN_0042a1a0(g_unk0x05d4e0d8[j]);
				break;
			default:
				pHit = NULL;
				break;
			}
		}
	}
	return pHit;
}

// FUNCTION: ISLAND2 0x006a7939
void FUN_006a7939(struct sUnk006a847b* a, int b)
{
	int value;

	if (!a->unk0xc8) {
		a->unk0xc8 = 1;
		a->unk0xcc = g_unk0x008fe160[b];
		a->unk0xd0 = g_unk0x008fe178[b];
		value = a->unk0xd0;
		FUN_00420610(0, value, value);
	}
}

// FUNCTION: ISLAND2 0x006a79af
struct sUnk00401b8e* FUN_006a79af(struct sUnk00401b8e* a, struct sUnk006a847b* b, struct Vector3* c, int* d)
{
	int kind;
	struct Vector3 dir;
	struct Vector3 here;
	struct Vector3 vec;
	struct sUnk00401b8e* pHit;
	struct Vector3 contact;

	dir = g_unk0x008fe1b0;
	here = *c;
	pHit = FUN_00428210(a, &here, &dir, &contact, &vec, 3, 2.0f, 0.08f);
	if (pHit && !b->unk0xb8) {
		kind = *(int*) pHit->unk0x00;
		if (kind != 'DNAL')
			FUN_004299c0(g_unk0x05d4e1c0, 1, 1, 1);
		switch (kind) {
		case 'NRUB':
			if (!b->unk0x5c) {
				b->unk0x5c = 1;
				*d = 5;
				b->unk0x60 = b->unk0x14;
				FUN_006a7939(b, 5);
				b->unk0xc0++;
				FUN_0042a1a0(g_unk0x05d4e11c);
				FUN_004299c0(g_unk0x05d4e1c0, 1, 1, 1);
			}
			break;
		case 'GOLS':
			b->unk0x58 = 1;
			FUN_006a7939(b, 3);
			b->unk0xc0++;
			FUN_0042a1a0(g_unk0x05d4e0ac);
			if (FUN_006a57ca(pHit) < 0)
				*d = 29;
			else
				*d = 28;
			break;
		case 'KLOY':
		case 'SGGE':
			FUN_006a5375(pHit);
			b->unk0x58 = 1;
			*d = 2;
			FUN_0042a1a0(g_unk0x05d4e0e0);
			FUN_006a7939(b, 4);
			b->unk0xc0++;
			break;
		default:
			pHit = NULL;
			break;
		}
		if (kind != 'NRUB')
			b->unk0x5c = 0;
	}
	else
		b->unk0x5c = 0;
	return pHit;
}

// Unused space: 4 bytes, here j.
// FUNCTION: ISLAND2 0x006a7c06
void FUN_006a7c06(struct sUnk00401b8e* a, struct sUnk006a847b* b)
{
	int j;
	int frame;
	int anim;

	anim = FUN_0042332b(a->unk0x08);
	switch (anim) {
	case 3:
	case 16:
		frame = (int) FUN_0042333f(a->unk0x08);
		if (!b->unk0x50 && !b->unk0x5c) {
			switch (b->unk0xdc) {
			case 0:
				if (frame >= 2) {
					FUN_0042a1a0(g_unk0x05d4e184);
					b->unk0xdc = 1;
				}
				return;
			case 1:
				if (frame >= 12) {
					FUN_0042a1a0(g_unk0x05d4e188);
					b->unk0xdc = 2;
				}
				return;
			case 2:
				if (FUN_0042352a(a->unk0x08, 1.0f))
					b->unk0xdc = 3;
				return;
			case 3:
				if (frame >= 2) {
					FUN_0042a1a0(g_unk0x05d4e18c);
					b->unk0xdc = 4;
				}
				return;
			case 4:
				if (frame >= 12) {
					FUN_0042a1a0(g_unk0x05d4e190);
					b->unk0xdc = 5;
				}
				return;
			case 5:
				if (FUN_0042352a(a->unk0x08, 1.0f))
					b->unk0xdc = 0;
				break;
			}
		}
		break;
	}
}

// FUNCTION: ISLAND2 0x006a7d90
int FUN_006a7d90(struct sUnk00401b8e* a, struct sUnk006a847b* b)
{
	int pad;
	int pressed;

	FUN_0042336a(a->unk0x08, 1.0f);
	pad = g_unk0x00975e7c;
	pressed = (pad ^ b->unk0x64) & pad;
	b->unk0x64 = pad;
	FUN_004114b7(250, 4);
	FUN_004232a3(a->unk0x08, 16, 0.0f);
	FUN_004299c0(g_unk0x05d4e1c0, 2, 1, 1);
	FUN_004299a0(g_unk0x05d4e1c0, &a->unk0x0c);
	FUN_004299a0(g_unk0x05d4e1c0, &a->unk0x0c);
	return 1;
}

// FUNCTION: ISLAND2 0x006a7e4e
int FUN_006a7e4e(struct sUnk00401b8e* a, struct sUnk006a847b* b)
{
	float ratio;
	float intensity;
	struct Vector3 here;
	int anim;

	if (!g_unk0x05d4e070) {
		b->unk0x6c += PER_FRAME(b->unk0x18);
		a->unk0x0c.x = b->unk0x2c.x;
		a->unk0x0c.z = b->unk0x6c;
		a->unk0x0c.y = FUN_00881b65(&a->unk0x0c.position, 4.0f, &a->unk0x64);
		FUN_0042336a(a->unk0x08, 1.0f);
		FUN_006a7c06(a, b);
	}
	else {
		a->unk0x60 |= 2;
		b->unk0x38->unk0x60 |= 2;
		if (!b->unk0x50) {
			if (!FUN_006a7381(a, b, &here, &anim, b->unk0x70)) {
				if (b->unk0x60 > 0.0f) {
					b->unk0x60 -= PER_FRAME(0.05f);
					if (b->unk0x60 < 0.0f)
						b->unk0x60 = 0.0f;
					here.x = a->unk0x0c.x;
					here.y = a->unk0x0c.y;
					b->unk0x6c += PER_FRAME(b->unk0x60);
				}
			}
			else {
				here.x = a->unk0x0c.x;
				here.y = a->unk0x0c.y;
				b->unk0x60 = 0.0f;
			}
			intensity = b->unk0x60 * 0.1f;
			FUN_004338a0(g_unk0x05d4e1c0, 0, &intensity);
		}
		else {
			here.x = b->unk0x2c.x + b->unk0x70;
			here.y = 0.0f;
			here.z = b->unk0x6c;
			here.y = FUN_00881b65(&here, 4.0f, &a->unk0x64);
			ratio = b->unk0x54 * 0.0333f;
			b->unk0x4c = JUMP_HEIGHT(b->unk0x48, b->unk0x40, b->unk0x44, ratio);
			if (b->unk0x4c < here.y) {
				b->unk0x50 = 0;
				FUN_004299a0(g_unk0x05d4e1c0, &a->unk0x0c);
				FUN_004299c0(g_unk0x05d4e1c0, 2, 1, 1);
			}
			else {
				here.y = b->unk0x4c;
				if (!FUN_006a79af(a, b, &here, &anim))
					b->unk0x54 += PER_FRAME(1.0f);
			}
			b->unk0x6c += PER_FRAME(b->unk0x60);
		}
		a->unk0x0c.x = here.x;
		a->unk0x0c.y = here.y;
		a->unk0x0c.z = b->unk0x6c;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006a813c
int FUN_006a813c(struct sUnk00401b8e* a, struct sUnk006a847b* b)
{
	int anim;

	if (FUN_0042336a(a->unk0x08, 1.0f)) {
		anim = FUN_0042332b(a->unk0x08);
		switch (anim) {
		case 25:
			FUN_004232a3(a->unk0x08, 26, 0.0f);
			FUN_004114b7(250, 7);
			break;
		case 24:
			FUN_004114b7(250, 7);
			break;
		case 21:
			FUN_004232a3(a->unk0x08, 8, 0.0f);
			FUN_004114b7(250, 7);
			break;
		case 19:
			FUN_004232a3(a->unk0x08, 20, 0.0f);
			break;
		case 20:
			FUN_004232a3(a->unk0x08, 20, 0.0f);
			FUN_004114b7(250, 7);
			break;
		}
		FUN_004299c0(g_unk0x05d4e1c0, 1, 1, 1);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006a8274
void FUN_006a8274(struct sUnk00401b8e* a, struct sUnk00401b8e* b)
{
	float frame = UNSET_FLOAT;
	int anim = UNSET_INT;

	if (a) {
		switch (FUN_0042332b(b->unk0x08)) {
		case 13:
			anim = 8;
			break;
		case 16:
			anim = 9;
			break;
		case 17:
			anim = 23;
			break;
		case 9:
			anim = 1;
			break;
		case 6:
			anim = 2;
			break;
		case 1:
			anim = 14;
			break;
		case 7:
			anim = 7;
			break;
		case 15:
			anim = 10;
			break;
		case 4:
			anim = 5;
			break;
		case 3:
			anim = 13;
			break;
		case 29:
			anim = 11;
			break;
		case 28:
			anim = 12;
			break;
		case 2:
			anim = 3;
			break;
		case 5:
			anim = 6;
			break;
		case 24:
			anim = 18;
			break;
		case 25:
			anim = 20;
			break;
		case 26:
			anim = 21;
			break;
		case 23:
			anim = 24;
			break;
		case 22:
			anim = 15;
			break;
		case 21:
			anim = 16;
			break;
		case 8:
			anim = 16;
			break;
		case 20:
			anim = 19;
			break;
		case 19:
			anim = 22;
			break;
		}
		frame = FUN_0042333f(b->unk0x08);
		FUN_004232a3(a->unk0x08, anim, frame);
		a->unk0x64 = b->unk0x64;
		a->unk0x0c = b->unk0x0c;
	}
}

// FUNCTION: ISLAND2 0x006a847b
int FUN_006a847b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006a847b* pThis = (struct sUnk006a847b*) b;
	int status;
	int anim;

	status = FUN_00411495(250);
	FUN_00429e70();
	switch (status) {
	case 4:
		if (pThis->unk0x6c > 4112.0f) {
			a->unk0x60 |= 2;
			pThis->unk0x38->unk0x60 |= 2;
			status = 5;
			FUN_004114b7(250, status);
			FUN_004232a3(a->unk0x08, 16, 0.0f);
			FUN_006a8c0b(pThis);
		}
		if (g_unk0x05d4e070) {
			status = 5;
			FUN_004114b7(250, status);
		}
		break;
	case 5:
		if (pThis->unk0x6c > 4336.0f) {
			int medal;
			int score;

			pThis->unk0x6c = 4336.0f;
			status = 6;
			FUN_004114b7(250, status);
			score = (int) (pThis->unk0x3c - 5400.0f);
			score *= 5;
			if (score < 0)
				score = 0;
			score += pThis->unk0xc0 * 250;
			score = 10000 - score;
			if (score < 0)
				score = 0;
			g_unk0x05d4e074 = score;
			medal = FUN_006a881b(score);
			anim = g_unk0x008fe1dc[medal];
			FUN_004114b7(255, medal);
			FUN_0042a1a0(g_unk0x05d4e0f0);
			FUN_004232a3(a->unk0x08, anim, 0.0f);
			FUN_004299c0(g_unk0x05d4e1c0, 1, 1, 1);
		}
		else if (pThis->unk0x60 <= 0.0f) {
			anim = 19;
			FUN_004114b7(255, 0);
			FUN_0042a1a0(g_unk0x05d4e0ec);
			FUN_004232a3(a->unk0x08, anim, 0.0f);
			status = 6;
			FUN_004114b7(250, status);
			g_unk0x05d4e074 = 0;
		}
		break;
	}
	switch (status) {
	case 0:
	case 1:
		FUN_006a7d90(a, pThis);
		FUN_006a8c3e(a, pThis);
		break;
	case 4:
		FUN_006a65f0(a, pThis);
		FUN_006a8c3e(a, pThis);
		break;
	case 5:
		FUN_006a7e4e(a, pThis);
		FUN_006a8d13(a, pThis);
		break;
	case 6:
		FUN_006a813c(a, pThis);
		FUN_006a8d13(a, pThis);
		break;
	}
	sprintf(g_unk0x05d3fde0.unk0x0c.unk0x04, "%d", pThis->unk0xc0);
	g_unk0x05d3fde0.unk0x28.unk0x04 = pThis->unk0xb8 ? 0xff7f7f7f : -1;
	FUN_006a8274(pThis->unk0x38, a);
	if (pThis->unk0x80)
		FUN_006a88ba(a, pThis);
	g_unk0x05d4e07c = pThis->unk0x68;
	return 1;
}

// FUNCTION: ISLAND2 0x006a881b
int FUN_006a881b(int a)
{
	int medal;

	if (a > g_unk0x008fe190)
		medal = 3;
	else if (a > g_unk0x008fe194)
		medal = 2;
	else if (a > g_unk0x008fe198)
		medal = 1;
	else
		medal = 0;
	if (medal > FUN_00411495(26))
		FUN_004114b7(26, medal);
	if (a > FUN_00411495(135))
		FUN_004114b7(135, a);
	return medal;
}

// FUNCTION: ISLAND2 0x006a88ba
void FUN_006a88ba(struct sUnk00401b8e* a, struct sUnk006a847b* b)
{
	struct Vector3 point;
	struct Matrix4 matrix;
	int j;
	float ground;
	float bearing;
	struct Vector3 side;
	struct Matrix4 transform;
	struct Vector3 to;
	int plane;
	float fHeight;
	struct Vector3 front;

	plane = a->unk0x64;
	fHeight = a->unk0x0c.y;
	transform = a->unk0x0c;
	front.x = transform.m[2][0];
	front.y = transform.m[2][1];
	front.z = transform.m[2][2];
	bearing = atan2(front.x, front.z);
	FUN_004220a1(&transform, 0.0f, bearing, 0.0f);
	FUN_004225e5(&matrix, &a->unk0x0c, &transform);
	front.x = matrix.m[2][0];
	front.y = matrix.m[2][1];
	front.z = matrix.m[2][2];
	side.x = matrix.m[0][0];
	side.y = matrix.m[0][1];
	side.z = matrix.m[0][2];
	to.y = fHeight;
	point.x = front.x * 6.4f + matrix.x;
	point.z = front.z * 6.4f + matrix.z;
	to.x = side.x * 2.64f + point.x;
	to.z = side.z * 2.64f + point.z;
	b->unk0x88[0].x = to.x;
	b->unk0x88[0].z = to.z;
	j = plane;
	ground = FUN_00881b65(&to, 4.0f, &j);
	b->unk0x88[0].y = (ground == -10000000.0f ? fHeight : ground);
	to.x = point.x - side.x * 2.64f;
	to.z = point.z - side.z * 2.64f;
	b->unk0x88[1].x = to.x;
	b->unk0x88[1].z = to.z;
	j = plane;
	ground = FUN_00881b65(&to, 4.0f, &j);
	b->unk0x88[1].y = (ground == -10000000.0f ? fHeight : ground);
	point.x = matrix.x - front.x * 6.4f;
	point.z = matrix.z - front.z * 6.4f;
	to.x = side.x * 2.64f + point.x;
	to.z = side.z * 2.64f + point.z;
	b->unk0x88[2].x = to.x;
	b->unk0x88[2].z = to.z;
	j = plane;
	ground = FUN_00881b65(&to, 4.0f, &j);
	b->unk0x88[2].y = (ground == -10000000.0f ? fHeight : ground);
	to.x = point.x - side.x * 2.64f;
	to.z = point.z - side.z * 2.64f;
	b->unk0x88[3].x = to.x;
	b->unk0x88[3].z = to.z;
	j = plane;
	ground = FUN_00881b65(&to, 4.0f, &j);
	b->unk0x88[3].y = (ground == -10000000.0f ? fHeight : ground);
}

// FUNCTION: ISLAND2 0x006a8c0b
void FUN_006a8c0b(struct sUnk006a847b* a)
{
	if (a->unk0xc8) {
		a->unk0xc8 = 0;
		FUN_00420610(0, 0, 0);
	}
}

// FUNCTION: ISLAND2 0x006a8c3e
void FUN_006a8c3e(struct sUnk00401b8e* a, struct sUnk006a847b* b)
{
	float ground;
	struct Vector3 here;

	if (b->unk0x68 < b->unk0x6c)
		b->unk0x68 = b->unk0x6c;
	here.x = b->unk0x2c.x;
	here.y = 0.0f;
	here.z = b->unk0x68 + 12.0f;
	g_unk0x009ccb18.unk0x00.x = here.x + 74.0f;
	g_unk0x009ccb18.unk0x00.y = here.y + 24.0f;
	g_unk0x009ccb18.unk0x00.z = here.z;
	g_unk0x009ccb18.unk0x0c.x = here.x + b->unk0x70;
	g_unk0x009ccb18.unk0x0c.z = here.z;
	ground = FUN_00881b65(&g_unk0x009ccb18.unk0x0c, 4.0f, &g_unk0x009ccb0c);
	if (ground > -1.0f)
		g_unk0x009ccb18.unk0x0c.y = ground;
}

// FUNCTION: ISLAND2 0x006a8d13
void FUN_006a8d13(struct sUnk00401b8e* a, struct sUnk006a847b* b)
{
	struct Vector3 here;

	if (!g_unk0x05d4e070 && g_unk0x009ccb0c != 0x2260000) {
		g_unk0x009ccb0c = 0x2260000;
		here.x = b->unk0x2c.x;
		here.y = 0.0f;
		here.z = 4400.0f;
		g_unk0x009ccb18.unk0x00.x = here.x;
		g_unk0x009ccb18.unk0x00.y = here.y + 14.0f;
		g_unk0x009ccb18.unk0x00.z = here.z;
		g_unk0x009ccb18.unk0x0c.x = here.x;
		g_unk0x009ccb18.unk0x0c.y = here.y + 14.0f;
		g_unk0x009ccb18.unk0x0c.z = here.z - 8.0f;
		b->unk0x68 = 4400.0f;
		FUN_00429d30(34.0f, 250.0f, 250.0f, 100.0f, 0xcacce1, 1);
	}
}

// FUNCTION: ISLAND2 0x006a8dee
int FUN_006a8dee(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006a847b* pThis = (struct sUnk006a847b*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006a8e08
int FUN_006a8e08(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006a847b* pThis = (struct sUnk006a847b*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x006a8e44
int FUN_006a8e44(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006a847b* pThis = (struct sUnk006a847b*) a;

	*b = &pThis->unk0x3c;
	return SAVED_SIZE(struct sUnk006a847b, unk0x3c);
}

// FUNCTION: ISLAND2 0x006a8e69
int FUN_006a8e69(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006a847b* pThis = (struct sUnk006a847b*) a;

	memcpy(&pThis->unk0x3c, b, SAVED_SIZE(struct sUnk006a847b, unk0x3c));
	return 1;
}

// FUNCTION: ISLAND2 0x006a8ea5
struct sUnk0041abfe* FUN_006a8ea5(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk006a8ea5* pData = (struct sUnk006a8ea5*) b;
	struct sUnk006a847b* pThis;
	struct Vector3* pos;

	if (!c) {
		float intensity;

		pThis = (struct sUnk006a847b*) FUN_0041c028(sizeof(struct sUnk006a847b), 1, FILE_NAME, 2028);
		pThis->unk0x00.unk0x04 = &g_unk0x008fe1f0;
		pThis->unk0x2c.x = a->unk0x0c.x;
		pThis->unk0x2c.y = a->unk0x0c.y;
		pThis->unk0x2c.z = a->unk0x0c.z;
		FUN_004299a0(g_unk0x05d4e1c0, &a->unk0x0c);
		intensity = 0.0f;
		FUN_004338a0(g_unk0x05d4e1c0, 0, &intensity);
	}
	else {
		FUN_0042a0b0(g_unk0x05d4e168);
		pThis = (struct sUnk006a847b*) c;
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0xd8 = 0;
	pThis->unk0x50 = 0;
	pThis->unk0x6c = pThis->unk0x2c.z;
	pThis->unk0x68 = pThis->unk0x6c;
	pThis->unk0x14 = 0.6f;
	pThis->unk0x18 = 1.4f;
	pThis->unk0x60 = pThis->unk0x14;
	pThis->unk0x24 = 0.02f;
	pThis->unk0x64 = 0;
	pThis->unk0x70 = 0.0f;
	pThis->unk0x20 = -24.0f;
	pThis->unk0x1c = 24.0f;
	pThis->unk0x28 = 0.8f;
	pThis->unk0x38 = pData->unk0x04;
	pThis->unk0x84 = pData->unk0x00;
	pThis->unk0x80 = 1;
	FUN_004232a3(a->unk0x08, 13, 0.0f);
	FUN_004232a3(pThis->unk0x38->unk0x08, 13, 0.0f);
	FUN_006a8274(pThis->unk0x38, a);
	pThis->unk0x5c = 0;
	pThis->unk0x58 = 0;
	pThis->unk0x3c = 5400.0f;
	g_unk0x05d4e094 = 5400.0f;
	g_unk0x05d4e070 = 0;
	pThis->unk0x74 = 0.0f;
	pThis->unk0x78 = 0.0f;
	pThis->unk0xc0 = 0;
	pThis->unk0xbc = 0.0f;
	pThis->unk0xb8 = 0;
	pos = &g_unk0x00975e44[335].unk0x0c.position;
	pThis->unk0xc8 = 0;
	pThis->unk0xcc = 0.0f;
	pThis->unk0xd0 = 0;
	pThis->unk0xd4 = 0;
	FUN_006a8c3e(a, pThis);
	FUN_006a88ba(a, pThis);
	pThis->unk0xdc = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006a9150
void FUN_006a9150()
{
	int tag;
	int i;

	g_unk0x05d2d160 = 1;
	g_unk0x05d29130 = 50.0f;
	g_unk0x05d29134 = 25.0f;
	g_unk0x05d29138 = 15.0f;
	if (!g_unk0x009747d8)
		FUN_00433900();
	else {
		for (i = 0; i < g_unk0x00975e40; i++) {
			tag = *(int*) g_unk0x00975e44[i].unk0x00;
			switch (tag) {
			case 'PPEP':
				g_unk0x05d4e1c0 = FUN_00429900("trexfeet", &g_unk0x00975e44[i].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
				break;
			case 'NRUB':
				g_unk0x05d4e1bc = FUN_00429900("trexburn", &g_unk0x00975e44[i].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
				break;
			case 'CLOV':
				g_unk0x05d4e1bc = FUN_00429900("trexvol01", &g_unk0x00975e44[i].unk0x0c, 0.0f, 4.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
				g_unk0x05d4e1bc = FUN_00429900("trexvol03", &g_unk0x00975e44[i].unk0x0c, 0.0f, 10.4f, 0.0f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
				break;
			}
		}
	}
}
