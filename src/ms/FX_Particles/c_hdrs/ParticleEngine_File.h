#ifndef PARTICLEENGINE_FILE_H
#define PARTICLEENGINE_FILE_H

#include "vector.h"
#include "vectormaths.h"

struct sUnk00436bc0;
class cUnk43b4e0;
class cUnk436260;

// The look of a particle: the contents of an .app file.
class cUnk436970 {
public:
	void FUN_00436970();
	void FUN_00437ef0(float a);
	void FUN_00438030(float a);
	void UnkInline0x90(float a);	// the original has no copy of its own of this one, so also no address to name it by

	char unk0x00[80];	// name of the file
	int unk0x50;
	int unk0x54;		// iSSprite
	int unk0x58;		// iESprite
	int unk0x5c;		// iUseModel
	int unk0x60;		// iMaterial
	int unk0x64[4];		// rgbaSColour
	int unk0x74[4];		// rgbaEColour
	int unk0x84[4];		// what is added to the colour in a frame
	float unk0x94;		// fVSColour
	float unk0x98;		// fVEColour
	float unk0x9c;		// fVSAlpha
	float unk0xa0;		// fVEAlpha
	float unk0xa4;		// fSSize
	float unk0xa8;		// fESize
	float unk0xac;		// fVSSize
	float unk0xb0;		// fVESize
	float unk0xb4;		// what is added to the size in a frame
	char unk0xb8;
	float unk0xbc;		// fSCTIndex
	float unk0xc0;		// fSCTIndexInc
	int unk0xc4;		// index of the sine and cosine tables
	float unk0xc8[8];	// texture coordinates of the four corners
};

// How a particle moves: the contents of a .mov file.
class cUnk43b800 {
public:
	int FUN_0043b800(class cUnk43b750* a, class cUnk436970* b, struct sUnk00436bc0* c);

	// Makes the speed from the direction. The original has no copy of its own of this one, so also no address to name it by.
	void UnkInline0xf8()
	{
		MULTIPLY_VECTOR(unk0xf8, unk0x110, unk0x50);
	}

	char unk0x00[80];	// name of the file
	float unk0x50;		// fSpeedScale
	float unk0x54;		// fBounce
	float unk0x58;		// fDBounce
	float unk0x5c;		// fGround
	float unk0x60;		// fDGround
	float unk0x64;		// fAir
	float unk0x68;		// fDAir
	struct Matrix4 unk0x6c;
	struct Matrix4 unk0xac;
	int unk0xec[3];
	struct Vector3 unk0xf8;	// speed
	int unk0x104[3];
	struct Vector3 unk0x110;	// direction
	struct Vector3 unk0x11c;	// vGravity
	struct Vector3 unk0x128;	// vDGravity
	char unk0x134;
	char unk0x135;
	char unk0x136;		// bRandBounceRot
	char unk0x137;
	char unk0x138;		// bRandInitRot
	char unk0x139;		// bRandBounceAngle
	int unk0x13c;
	int unk0x140;
};

// The shape that particles come out of.
class cUnk43ba20 {
public:
	void FUN_0043ba20(struct sUnk0043bab0* a, class cUnk43b800* b);
	void FUN_0043bab0(struct sUnk0043bab0* a, class cUnk43b800* b);
	void FUN_0043bbd0(struct sUnk0043bab0* a, class cUnk43b800* b);
	void FUN_0043bce0(struct sUnk0043bab0* a, class cUnk43b800* b);
	void FUN_0043be10(struct sUnk0043bab0* a, class cUnk43b800* b);
	void FUN_0043bf60(struct sUnk0043bab0* a, class cUnk43b800* b);

	int unk0x00;		// Box, Line, Sphere, Ring or Circle
	struct Vector3 unk0x04;
	int unk0x10[3];
	union {
		struct {
			struct Vector3 unk0x1c;	// Size
		} box;
		struct {
			struct Vector3 unk0x1c;	// LineStart
			struct Vector3 unk0x28;	// LineEnd
		} line;
		struct {
			int unk0x1c;	// EmitMode
			int unk0x20;	// AngleMode
			float unk0x24;	// Angle0
			float unk0x28;	// Angle1
			float unk0x2c;	// DAngle0
			float unk0x30;	// DAngle1
			int unk0x34;	// Points
			float unk0x38;	// Radius
		} sphere;
		struct {
			int unk0x1c;	// EmitMode
			int unk0x20;	// AngleMode
			float unk0x24;	// Radius
			float unk0x28;	// Angle0
			float unk0x2c;	// DAngle0
			int unk0x30;	// Points
		} ring;
		struct {
			float unk0x1c;	// Radius
		} circle;
	};
};

// How particles come out of their source: the contents of an .emi file.
struct sUnk0043bab0 {
	char unk0x00[80];	// name of the file
	int unk0x50;		// iMaxParticles
	char unk0x54;		// whether they live for ever: fLifespan is negative
	float unk0x58;		// fLifespan
	float unk0x5c;		// fDLifespan
	float unk0x60;		// fDensity
	float unk0x64;		// fDDensity
	float unk0x68;		// fForce
	float unk0x6c;		// fDForce
	float unk0x70;		// fIncAngle
	float unk0x74;		// fExcAngle
	class cUnk43ba20 unk0x78;
};

// What the files in the folder of the particles hold.
struct sUnk05d2d168 {
	int unk0x00;				// how many .app files there are
	int unk0x04;				// .emi
	int unk0x08;				// .mov
	int unk0x0c;				// .par
	int unk0x10;				// .swl
	class cUnk436970* unk0x14;
	struct sUnk0043bab0* unk0x18;
	class cUnk43b800* unk0x1c;
	class cUnk43b4e0* unk0x20;
	class cUnk436260* unk0x24;
};

// GLOBAL: ISLAND2 0x05d2d168
extern struct sUnk05d2d168 g_unk0x05d2d168;

class cUnk436970* FUN_004347d0(char* name);
int FUN_00434860();
class cUnk43b4e0* FUN_00434870(const char* name);
int FUN_00434900();
struct sUnk0043bab0* FUN_00434910(char* name);
int FUN_004349a0();
class cUnk43b800* FUN_004349b0(char* name);
int FUN_00434a40();
class cUnk436260* FUN_00434a50(const char* name);
int FUN_00434ae0();
void FUN_00434af0(char* path);
void FUN_00434b00(char* path);
void FUN_00434c40();
void FUN_00434df0(char* path);
void FUN_00434eb0(char* path, const char* name, int c);
void FUN_00434f20(struct sUnk008613f8* a, class cUnk436970* b);
void FUN_004351e0(char* path);
void FUN_004352a0(char* path, const char* name, int c);
void FUN_00435310(struct sUnk008613f8* a, class cUnk43b800* b);
void FUN_00435550(char* path);
void FUN_00435610(char* path, const char* name, int c);
void FUN_00435680(struct sUnk008613f8* a, struct sUnk0043bab0* b);
void FUN_004357f0(char* path);
void FUN_004358b0(char* path, const char* name, int c);
void FUN_00435920();
void FUN_00435950(class cUnk43b4e0* a);
void FUN_00435af0(class cUnk43b4e0* a);
void FUN_00435ec0(char* path);

#endif
