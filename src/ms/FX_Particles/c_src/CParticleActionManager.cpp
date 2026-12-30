#include <stdio.h>
#include <string.h>

#include "AIT2BFile.h"
#include "CParticleAction.h"
#include "CParticleActionManager.h"
#include "CParticleSource.h"
#include "SDMem2.h"
#include "debugbreak.h"
#include "unk00404210.h"
#include "unk0041aa00.h"
#include "unk004391a0.h"
#include "unk0043b790.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\FX_Particles\\c_src\\CParticleActionManager.cpp"

// FUN_0043a420 takes the addresses of members, also if it reads a script without a particle system.
#ifdef __clang__
#define NO_NULL_CHECK __attribute__((no_sanitize("null")))
#else
#define NO_NULL_CHECK
#endif

// FUNCTION: ISLAND2 0x00439350
cUnk439350::cUnk439350(class cUnk887180* a)
{
	unk0x00 = NULL;
	unk0x04 = a;
}

// Adds an action behind the shorter ones.
// FUNCTION: ISLAND2 0x00439370
void cUnk439350::FUN_00439370(class cUnk887180* a)
{
	class cUnk887180* previous = unk0x04;
	class cUnk887180* p = unk0x04;

	while (p && p->unk0x0c <= a->unk0x0c) {
		previous = p;
		p = p->unk0x04;
	}
	p = previous->unk0x04;
	previous->unk0x04 = a;
	a->unk0x04 = p;
}

// FUNCTION: ISLAND2 0x004393b0
cUnk4393b0::cUnk4393b0(class cUnk436d20* a)
{
	unk0x0c = NULL;
	unk0x00 = unk0x04 = unk0x08 = NULL;
	unk0x10 = unk0x11 = 0;
	unk0x18 = 0;
	unk0x14 = a;
}

// FUNCTION: ISLAND2 0x004393e0
cUnk4393b0::~cUnk4393b0()
{
	class cUnk439350* p = unk0x00;
	class cUnk439350* lastTime;
	class cUnk887180* action;
	class cUnk887180* last;

	while (p) {
		action = p->unk0x04;
		while (action) {
			last = action;
			action = action->unk0x04;
			delete last;
		}
		lastTime = p;
		p = p->unk0x00;
		delete lastTime;
	}
}

// FUNCTION: ISLAND2 0x00439430
void cUnk4393b0::FUN_00439430(struct sUnk008613f8* a, class cUnk436d20* b)
{
	unk0x10 = 1;
	FUN_0043a3d0(a, b);
}

// Does the actions of this frame. Those for all particles also change the ones that are out.
// FUNCTION: ISLAND2 0x00439450
void cUnk4393b0::FUN_00439450()
{
	class cUnk439350* time;
	class cUnk887180* action;
	struct sUnk00436bc0* p;
	float value;
	struct Vector3 vector;
	struct sUnk0043c940 colour;

	for (time = unk0x08; time; time = time->unk0x00) {
		for (action = time->unk0x0c; action; action = action->unk0x04) {
			if (g_unk0x009ccafc < action->unk0x10 || g_unk0x009ccafc > action->unk0x14)
				continue;
			action->FUN_0043c100();
			if (action->unk0x1c != 44)
				continue;
			switch (action->unk0x18) {
			case 18:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c)
					p->unk0xf8.unk0x64 = value;
				break;
			case 19:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c)
					p->unk0xf8.unk0x68 = value;
				break;
			case 24:
				vector = ((class cUnk8871cc*) action)->unk0x4c;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c)
					p->unk0xf8.unk0x11c = vector;
				break;
			case 25:
				vector = ((class cUnk8871cc*) action)->unk0x4c;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c)
					p->unk0xf8.unk0x128 = vector;
				break;
			case 20:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c)
					p->unk0xf8.unk0x54 = value;
				break;
			case 21:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c)
					p->unk0xf8.unk0x58 = value;
				break;
			case 22:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c)
					p->unk0xf8.unk0x5c = value;
				break;
			case 23:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c)
					p->unk0xf8.unk0x60 = value;
				break;
			case 5:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					p->unk0x10.unk0xa4 = value;
					p->unk0x10.FUN_00438030(1.0f / p->unk0x2f4);
				}
				break;
			case 6:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					p->unk0x10.unk0xa8 = value;
					p->unk0x10.FUN_00438030(1.0f / p->unk0x2f4);
				}
				break;
			case 13:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					p->unk0x10.unk0xac = value;
					p->unk0x10.FUN_00438030(1.0f / p->unk0x2f4);
				}
				break;
			case 14:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					p->unk0x10.unk0xb0 = value;
					p->unk0x10.FUN_00438030(1.0f / p->unk0x2f4);
				}
				break;
			case 7:
				colour = ((class cUnk8871d8*) action)->unk0x58;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					*(struct sUnk0043c940*) p->unk0x10.unk0x64 = colour;
					p->unk0x10.FUN_00437ef0(1.0f / p->unk0x2f4);
				}
				break;
			case 8:
				colour = ((class cUnk8871d8*) action)->unk0x58;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					*(struct sUnk0043c940*) p->unk0x10.unk0x74 = colour;
					p->unk0x10.FUN_00437ef0(1.0f / p->unk0x2f4);
				}
				break;
			case 9:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					p->unk0x10.unk0x94 = value;
					p->unk0x10.FUN_00437ef0(1.0f / p->unk0x2f4);
				}
				break;
			case 10:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					p->unk0x10.unk0x98 = value;
					p->unk0x10.FUN_00437ef0(1.0f / p->unk0x2f4);
				}
				break;
			case 11:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					p->unk0x10.unk0x9c = value;
					p->unk0x10.UnkInline0x90(1.0f / p->unk0x2f4);
				}
				break;
			case 12:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					p->unk0x10.unk0xa0 = value;
					p->unk0x10.UnkInline0x90(1.0f / p->unk0x2f4);
				}
				break;
			case 36:
				value = ((class cUnk8871b4*) action)->unk0x34;
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c) {
					p->unk0xf8.unk0x50 = value;
					p->unk0xf8.UnkInline0xf8();
				}
				break;
			case 47:
				for (p = unk0x0c->unk0x348; p; p = p->unk0x0c)
					((class cUnk8871a8*) action)->FUN_0043b430(p);
				break;
			}
		}
	}
}

// Starts the script again.
// FUNCTION: ISLAND2 0x0043a390
void cUnk4393b0::FUN_0043a390()
{
	class cUnk439350* p;
	class cUnk887180* action;

	for (p = unk0x08; p; p = p->unk0x00) {
		for (action = p->unk0x0c; action; action = action->unk0x04)
			action->FUN_0043c110();
	}
	unk0x10 = 0;
	unk0x11 = 0;
}

// Reads the script.
// FUNCTION: ISLAND2 0x0043a3d0
void cUnk4393b0::FUN_0043a3d0(struct sUnk008613f8* a, class cUnk436d20* b)
{
	unk0x0c = b ? &b->unk0x07c : NULL;
	FUN_0043a420(a, b, 1, 0);
	for (unk0x08 = unk0x00; unk0x08; unk0x08 = unk0x08->unk0x00)
		unk0x08->unk0x0c = unk0x08->unk0x04;
	unk0x08 = unk0x00;
}

// Reads the lines behind [SCRIPT], or all lines of a script file, whose times count from d on.
// FUNCTION: ISLAND2 0x0043a420
NO_NULL_CHECK void cUnk4393b0::FUN_0043a420(struct sUnk008613f8* a, class cUnk436d20* b, int c, float d)
{
	char path[260];
	char shape[260];
	char setting[260];
	char file[260];
	char which[260];
	char name[260];
	float values[10];
	float length;
	float time;
	int i;
	class cUnk887180* action;
	struct sUnk008613f8* script;

	for (i = 0; i < a->unk0x108; i++) {
		if (!strnicmp(a->unk0x110[i], "[SCRIPT]", strlen("[SCRIPT]"))) {
			i++;
			break;
		}
	}
	action = NULL;
	unk0x18 = 0;
	for (; i < a->unk0x108; i++) {
		sscanf(a->unk0x110[i], "%s %s %f %f %f %f %f %f %f %f %f %f %f %f", which, name, &time, &length, &values[0], &values[1], &values[2],
			&values[3], &values[4], &values[5], &values[6], &values[7], &values[8], &values[9]);
		time += d;
		switch (FUN_004392c0(g_unk0x008a5fc8, name)) {
		case 46:	// EndSource
			action = new (FILE_NAME, 338) cUnk887190(b, time, length, values);
			break;
		case 45:	// ResetScript
			action = new (FILE_NAME, 342) cUnk88719c(b, time, length, values);
			break;
		case 47:	// ExecuteScript
			sscanf(a->unk0x110[i], "%s %s %f %s", which, name, &time, file);
			action = new (FILE_NAME, 353) cUnk8871a8(b, time, file);
			if (!strnicmp(".scr", strrchr(file, '.'), 4)) {
				sprintf(path, "%sparticle\\%s", g_unk0x00975d38, file);
				script = FUN_008613f8(path, 1);
				if (script) {
					if (FUN_008612b0(script))
						FUN_0043a420(script, b, 0, time);
					FUN_0086184b(script);
				}
			}
			break;
		case 34:	// fIncAngle
			action = new (FILE_NAME, 369) cUnk8871b4(&unk0x0c->unk0x050.unk0x70, time, length, values);
			break;
		case 35:	// fExcAngle
			action = new (FILE_NAME, 370) cUnk8871b4(&unk0x0c->unk0x050.unk0x74, time, length, values);
			break;
		case 30:	// fDensity
			action = new (FILE_NAME, 371) cUnk8871b4(&unk0x0c->unk0x050.unk0x60, time, length, values);
			break;
		case 31:	// fDDensity
			action = new (FILE_NAME, 372) cUnk8871b4(&unk0x0c->unk0x050.unk0x64, time, length, values);
			break;
		case 32:	// fForce
			action = new (FILE_NAME, 373) cUnk8871b4(&unk0x0c->unk0x050.unk0x68, time, length, values);
			break;
		case 33:	// fDForce
			action = new (FILE_NAME, 374) cUnk8871b4(&unk0x0c->unk0x050.unk0x6c, time, length, values);
			break;
		case 5:	// fSSize
			action = new (FILE_NAME, 375) cUnk8871b4(&unk0x0c->unk0x248.unk0xa4, time, length, values);
			break;
		case 6:	// fESize
			action = new (FILE_NAME, 376) cUnk8871b4(&unk0x0c->unk0x248.unk0xa8, time, length, values);
			break;
		case 13:	// fVSSize
			action = new (FILE_NAME, 377) cUnk8871b4(&unk0x0c->unk0x248.unk0xac, time, length, values);
			break;
		case 14:	// fVESize
			action = new (FILE_NAME, 378) cUnk8871b4(&unk0x0c->unk0x248.unk0xb0, time, length, values);
			break;
		case 18:	// fAir
			action = new (FILE_NAME, 379) cUnk8871b4(&unk0x0c->unk0x104.unk0x64, time, length, values);
			break;
		case 19:	// fDAir
			action = new (FILE_NAME, 380) cUnk8871b4(&unk0x0c->unk0x104.unk0x68, time, length, values);
			break;
		case 20:	// fBounce
			action = new (FILE_NAME, 381) cUnk8871b4(&unk0x0c->unk0x104.unk0x54, time, length, values);
			break;
		case 21:	// fDBounce
			action = new (FILE_NAME, 382) cUnk8871b4(&unk0x0c->unk0x104.unk0x58, time, length, values);
			break;
		case 22:	// fGround
			action = new (FILE_NAME, 383) cUnk8871b4(&unk0x0c->unk0x104.unk0x5c, time, length, values);
			break;
		case 23:	// fDGround
			action = new (FILE_NAME, 384) cUnk8871b4(&unk0x0c->unk0x104.unk0x60, time, length, values);
			break;
		case 36:	// fSpeedScale
			action = new (FILE_NAME, 385) cUnk8871b4(&unk0x0c->unk0x104.unk0x50, time, length, values);
			break;
		case 1:	// fSCTIndex
			action = new (FILE_NAME, 386) cUnk8871b4(&unk0x0c->unk0x248.unk0xbc, time, length, values);
			break;
		case 2:	// fSCTIndexInc
			action = new (FILE_NAME, 387) cUnk8871b4(&unk0x0c->unk0x248.unk0xc0, time, length, values);
			break;
		case 37:	// fLifespan
			action = new (FILE_NAME, 389) cUnk8871b4(&unk0x0c->unk0x050.unk0x58, time, length, values);
			break;
		case 38:	// fDLifespan
			action = new (FILE_NAME, 390) cUnk8871b4(&unk0x0c->unk0x050.unk0x5c, time, length, values);
			break;
		case 3:	// iSSprite
			action = new (FILE_NAME, 391) cUnk8871c0(&unk0x0c->unk0x248.unk0x54, time, length, values);
			break;
		case 4:	// iESprite
			action = new (FILE_NAME, 392) cUnk8871c0(&unk0x0c->unk0x248.unk0x58, time, length, values);
			break;
		case 41:	// SetEmiPrimitive
			sscanf(a->unk0x110[i], "%s %s %f %f %s %s %f %f %f %f %f %f %f %f", which, name, &time, &length, shape, setting, &values[0],
				&values[1], &values[2], &values[3], &values[4], &values[5], &values[6], &values[7], &values[8]);
			action = FUN_0043cc50(b, &unk0x0c->unk0x050.unk0x78, which, name, &time, &length, shape, setting, values);
			if (!action)
				action = FUN_0043cc50(b, &unk0x0c->unk0x050.unk0x78, which, name, &time, &length, shape, setting, values);
			break;
		case 42:	// SetEmissionParticle
			sscanf(a->unk0x110[i], "%s %s %f %s", which, name, &time, file);
			break;
		case 39:	// iMaxParticles
			action = new (FILE_NAME, 464) cUnk8871c0(&unk0x0c->unk0x050.unk0x50, time, length, values);
			b->unk0x060 = b->unk0x060 > (int) values[0] ? b->unk0x060 : (int) values[0];
			break;
		case 7:	// rgbaSColour
			action = new (FILE_NAME, 469) cUnk8871d8((struct sUnk0043c940*) &unk0x0c->unk0x248.unk0x64, time, length, values);
			break;
		case 8:	// rgbaEColour
			action = new (FILE_NAME, 470) cUnk8871d8((struct sUnk0043c940*) &unk0x0c->unk0x248.unk0x74, time, length, values);
			break;
		case 9:	// fVSColour
			action = new (FILE_NAME, 472) cUnk8871b4(&unk0x0c->unk0x248.unk0x94, time, length, values);
			break;
		case 10:	// fVEColour
			action = new (FILE_NAME, 473) cUnk8871b4(&unk0x0c->unk0x248.unk0x98, time, length, values);
			break;
		case 11:	// fVSAlpha
			action = new (FILE_NAME, 474) cUnk8871b4(&unk0x0c->unk0x248.unk0x9c, time, length, values);
			break;
		case 12:	// fVEAlpha
			action = new (FILE_NAME, 475) cUnk8871b4(&unk0x0c->unk0x248.unk0xa0, time, length, values);
			break;
		case 24:	// vGravity
			action = new (FILE_NAME, 477) cUnk8871cc(&unk0x0c->unk0x104.unk0x11c, time, length, values);
			break;
		case 25:	// vDGravity
			action = new (FILE_NAME, 478) cUnk8871cc(&unk0x0c->unk0x104.unk0x128, time, length, values);
			break;
		default:
			DEBUG_BREAK();
			break;
		}
		if (action) {
			action->unk0x18 = FUN_004392c0(g_unk0x008a5fc8, name);
			action->unk0x1c = FUN_004392c0(g_unk0x008a5fc8, which);
			FUN_0043b2d0(action, time);
		}
	}
}

// Adds an action to those of its time.
// FUNCTION: ISLAND2 0x0043b2d0
void cUnk4393b0::FUN_0043b2d0(class cUnk887180* a, float b)
{
	class cUnk439350* p;
	class cUnk439350* previous;
	class cUnk439350* next;

	if (!unk0x00)
		unk0x00 = new (FILE_NAME, 505) cUnk439350(a);
	else {
		previous = unk0x00;
		for (p = unk0x00; p && p->unk0x04->unk0x08 <= b; p = p->unk0x00)
			previous = p;
		if (previous->unk0x04->unk0x08 == b)
			previous->FUN_00439370(a);
		else {
			next = previous->unk0x00;
			previous->unk0x00 = new (FILE_NAME, 524) cUnk439350(a);
			previous->unk0x00->unk0x00 = next;
		}
	}
	unk0x18++;
}

// Makes a copy with the actions in an array, and does nothing with it.
// FUNCTION: ISLAND2 0x0043b3b0
int cUnk4393b0::FUN_0043b3b0(class cUnk436d20* a)
{
	class cUnk4393b0* copy = new (FILE_NAME, 537) cUnk4393b0(a);
	class cUnk887180* action;

	copy->unk0x1c = new (FILE_NAME, 539) class cUnk887180*[unk0x18];
	for (; unk0x00; unk0x00 = unk0x00->unk0x00) {
		for (action = unk0x00->unk0x04; action; action = action->unk0x04)
			copy->unk0x1c[0] = action;
	}
	return 0;
}
