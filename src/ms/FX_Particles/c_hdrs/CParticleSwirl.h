#ifndef CPARTICLESWIRL_H
#define CPARTICLESWIRL_H

#include "CParticleArray.h"
#include "vector.h"

// One ring of a swirl.
struct sUnk004362d0 {
	class cUnk436970* unk0x00;
	int unk0x04;			// how many particles it has
	int unk0x08;			// 1 or -1, the way they turn
	float unk0x0c;			// how fast they turn
	float unk0x10;			// their distance from its middle
	float unk0x14;			// the angle of the first one
	float unk0x18;			// how far and how fast the ring swings
	float unk0x1c;
	float unk0x20;
	struct Vector3 unk0x24;		// its angles: the sum of the next two
	struct Vector3 unk0x30;
	struct Vector3 unk0x3c;
	int unk0x48[9];
	struct Matrix4 unk0x6c;
	struct Matrix4 unk0xac;
	struct Matrix4 unk0xec;
	class cUnk43b650* unk0x12c;
};

// Particles that turn around something: the contents of an .swl file.
class cUnk436260 {
public:
	cUnk436260();
	~cUnk436260();
	void FUN_004362d0(const char* name, struct Vector3* b, struct Vector3* c);
	void FUN_00436430();
	void FUN_004364c0();
	void FUN_00436bc0(struct sUnk00436bc0* a, struct Matrix4* b);
	void FUN_00436c30(struct Matrix4* a);
	void FUN_00436c70();
	void FUN_00436d10();

	char unk0x00;
	char unk0x01;
	char unk0x02;
	int unk0x04;
	short unk0x08;
	short unk0x0a;
	char unk0x0c[80];		// name of the file
	int unk0x5c;			// how many of unk0x60
	struct sUnk004362d0 unk0x60[8];
	int unk0x9e0;
};

#endif
