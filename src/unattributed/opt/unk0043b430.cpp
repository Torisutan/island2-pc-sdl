// Lies next to ms\FX_Particles\c_src\CParticleActionManager.cpp or ms\FX_Particles\c_src\CParticleArray.cpp. Can hold parts of that, or files without a name.
#include "CParticleActionManager.h"
#include "SDMem2.h"
#include "unk0043b430.h"
#include "unk0043b790.h"

// Copies the contents of the file to one particle.
// FUNCTION: ISLAND2 0x0043b430
void cUnk8871a8::FUN_0043b430(struct sUnk00436bc0* a)
{
	switch (unk0x12c) {
	case 0:
		a->unk0x10 = *(class cUnk436970*) unk0x130;
		break;
	case 2:
		a->unk0x23c = *(struct sUnk0043bab0*) unk0x130;
		break;
	}
}

// The largest number of particles that the actions ask for.
// FUNCTION: ISLAND2 0x0043b480
int cUnk4393b0::FUN_0043b480()
{
	class cUnk439350* p;
	class cUnk887180* action;
	int count = 0;

	for (p = unk0x00; p; p = p->unk0x00) {
		for (action = p->unk0x04; action; action = action->unk0x04) {
			switch (action->unk0x18) {
			case 0x2f:
				if (((class cUnk8871a8*) action)->unk0x12c == 2) {
					if (count <= ((struct sUnk0043bab0*) ((class cUnk8871a8*) action)->unk0x130)->unk0x50)
						count = ((struct sUnk0043bab0*) ((class cUnk8871a8*) action)->unk0x130)->unk0x50;
				}
				break;
			case 0x27:
				if (count <= ((class cUnk8871c0*) action)->unk0x28)
					count = ((class cUnk8871c0*) action)->unk0x28;
				if (count <= ((class cUnk8871c0*) action)->unk0x2c)
					count = ((class cUnk8871c0*) action)->unk0x2c;
				break;
			}
		}
	}
	return count;
}

// FUNCTION: ISLAND2 0x0043b4e0
cUnk43b4e0::~cUnk43b4e0()
{
	if (unk0x60)
		delete[] unk0x60;
	if (unk0x64)
		delete[] unk0x64;
}

// FUNCTION: ISLAND2 0x0043b540
cUnk43b540::cUnk43b540()
{
	memset((void*) this, 0, sizeof(*this));
}

// FUNCTION: ISLAND2 0x0043b560
cUnk43b540::~cUnk43b540()
{
}

// Adds a particle.
// FUNCTION: ISLAND2 0x0043b570
struct sUnk00436bc0* cUnk43b540::FUN_0043b570()
{
	struct sUnk00436bc0* p;

	if (!unk0x33c)
		return NULL;
	p = unk0x33c->FUN_0043b6a0();
	if (p) {
		p->unk0x0c = unk0x348;
		unk0x348 = p;
		unk0x330++;
	}
	return p;
}

// Removes the current particle.
// FUNCTION: ISLAND2 0x0043b5b0
void cUnk43b540::FUN_0043b5b0(struct sUnk00436bc0* a)
{
	unk0x330--;
	if (unk0x348 == a) {
		unk0x348 = unk0x348->unk0x0c;
		unk0x33c->FUN_0043b6d0(a);
		unk0x344 = unk0x340 = unk0x348;
	}
	else {
		unk0x344->unk0x0c = a->unk0x0c;
		unk0x33c->FUN_0043b6d0(a);
		unk0x340 = unk0x344->unk0x0c;
	}
}

// Goes on to the next particle.
// FUNCTION: ISLAND2 0x0043b630
struct sUnk00436bc0* cUnk43b540::FUN_0043b630()
{
	if (unk0x340) {
		unk0x344 = unk0x340;
		unk0x340 = unk0x340->unk0x0c;
	}
	return unk0x340;
}
