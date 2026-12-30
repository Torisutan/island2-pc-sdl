#ifndef SPLINEBASE_H
#define SPLINEBASE_H

#include "vector.h"

// A plane: its normal and its distance from the origin.
struct sUnk00883f70 {
	struct Vector3 unk0x00;
	float unk0x0c;
};

// A curve through a list of points.
// VTABLE: ISLAND2 0x0088da78
class cUnk88da78 {
public:
	cUnk88da78(int a, struct Vector3* b, int c, int d);
	virtual ~cUnk88da78();

	virtual void FUN_008837e0(struct Matrix4* a, struct Vector3* b, float c) = 0;
	virtual void FUN_008833e0(struct Matrix4* a, float b) = 0;
	virtual void FUN_00883cc0(struct Vector3* a, float b) = 0;

	void FUN_00883ed0();
	void FUN_00883f70();
	int FUN_008840f0(struct Vector3** a);
	void FUN_00884150(int a, struct Vector3* b, int c);
	void FUN_008841d0(int a);
	float FUN_00884240(struct Vector3* a);

	struct sUnk00883f70* unk0x04;	// a plane for each point
	int unk0x08;			// the number of planes
	int unk0x0c;
	int unk0x10;			// the points belong to the curve
	int unk0x14;			// the number of points
	struct Vector3* unk0x18;
	float unk0x1c;			// the last result of FUN_00884240
	int unk0x20;			// the kind of curve: 0 or 1
	int unk0x24;			// the nearest point is one of the last ones
	int unk0x28;			// the nearest point
	int unk0x2c;			// the one after it
};

#endif
