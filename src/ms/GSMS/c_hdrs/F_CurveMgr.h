#ifndef F_CURVEMGR_H
#define F_CURVEMGR_H

#include "vector.h"

class cUnk88da78;

// The parameters of FUN_00881e20.
struct sUnk00881c20 {
	int unk0x00;			// copy the points
	int unk0x04;			// the number of points
	struct Vector3* unk0x08;
	int unk0x0c;			// the kind of curve
};

// A curve of either kind.
class cUnk881c20 {
public:
	cUnk881c20(struct sUnk00881c20* a);
	~cUnk881c20();

	int FUN_00881cf0();
	void FUN_00881d00(int a);

	int unk0x00[9];
	class cUnk88da78* unk0x24;
};

// The curves, by number.
// GLOBAL: ISLAND2 0x05de212c
extern class cUnk881c20** g_unk0x05de212c;
// GLOBAL: ISLAND2 0x05de2130
extern int g_unk0x05de2130;
// The lines that make a cross at a point of a curve.
// GLOBAL: ISLAND2 0x00975160
extern struct Vector3 g_unk0x00975160[4][2];

int FUN_00881e20(struct Vector3* a, int b, int c, int d);
int FUN_00881fc0(const char* name);
void FUN_008820c0(int a);
void FUN_00882140(int a, float b, struct Matrix4* c);
void FUN_00882160(int a, float b, struct Vector3* c, struct Matrix4* d, int e);
int FUN_008821c0(int a);
void FUN_00882050();
void FUN_008821e0(int a, int b);
void FUN_00882390(int a);
unsigned char FUN_008823d0(int a, struct Vector3* b);
int FUN_00882400(int a, struct Vector3* b);
float FUN_008823b0(struct Vector3* a, int b);
int FUN_00882450();

#endif
