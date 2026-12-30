#ifndef UNK0043B790_H
#define UNK0043B790_H

#include "ParticleEngine_File.h"
#include "vector.h"

class cUnk436d20;
class cUnk43b540;
struct sUnk00428ab0;
struct sUnk00436bc0;

// An action of a script.
// VTABLE: ISLAND2 0x00887180
class cUnk887180 {
public:
	cUnk887180(float a, float b);
	virtual ~cUnk887180();
	virtual void FUN_0043c100() = 0;
	virtual void FUN_0043c110() = 0;
	virtual void FUN_0043c150() = 0;

	class cUnk887180* unk0x04;	// the next action of the same time
	float unk0x08;			// when it starts, in seconds
	float unk0x0c;			// how long it lasts
	int unk0x10;			// the first and the last frame
	int unk0x14;
	int unk0x18;			// the number of its name in the scripts
	int unk0x1c;			// ForNew or ForAll
	int unk0x20;
};

// EndSource
// VTABLE: ISLAND2 0x00887190
class cUnk887190 : public cUnk887180 {
public:
	cUnk887190(class cUnk436d20* a, float b, float c, float* d);
	virtual void FUN_0043c100();
	virtual void FUN_0043c110();
	virtual void FUN_0043c150();

	class cUnk436d20* unk0x24;
};

// ResetScript
// VTABLE: ISLAND2 0x0088719c
class cUnk88719c : public cUnk887180 {
public:
	cUnk88719c(class cUnk436d20* a, float b, float c, float* d);
	virtual void FUN_0043c100();
	virtual void FUN_0043c110();
	virtual void FUN_0043c150();

	class cUnk436d20* unk0x24;
};

// ExecuteScript
// VTABLE: ISLAND2 0x008871a8
class cUnk8871a8 : public cUnk887180 {
public:
	cUnk8871a8(class cUnk436d20* a, float b, char* name);
	virtual void FUN_0043c100();
	virtual void FUN_0043c110();
	virtual void FUN_0043c150();
	void FUN_0043b430(struct sUnk00436bc0* a);

	char unk0x24[260];
	class cUnk436d20* unk0x128;
	int unk0x12c;			// the kind of file: .app, .mov, .emi or .scr
	void* unk0x130;			// its contents
};

// Changes a float.
// VTABLE: ISLAND2 0x008871b4
class cUnk8871b4 : public cUnk887180 {
public:
	cUnk8871b4(float* a, float b, float c, float* d);
	virtual void FUN_0043c100();
	virtual void FUN_0043c110();
	virtual void FUN_0043c150();

	float* unk0x24;
	float unk0x28;
	float unk0x2c;
	float unk0x30;
	float unk0x34;
};

// Changes an int.
// VTABLE: ISLAND2 0x008871c0
class cUnk8871c0 : public cUnk887180 {
public:
	cUnk8871c0(int* a, float b, float c, float* d);
	virtual void FUN_0043c100();
	virtual void FUN_0043c110();
	virtual void FUN_0043c150();

	int* unk0x24;
	int unk0x28;
	int unk0x2c;
	int unk0x30;
	int unk0x34;
};

// Changes a vector.
// VTABLE: ISLAND2 0x008871cc
class cUnk8871cc : public cUnk887180 {
public:
	cUnk8871cc(struct Vector3* a, float b, float c, float* d);
	virtual void FUN_0043c100();
	virtual void FUN_0043c110();
	virtual void FUN_0043c150();

	struct Vector3* unk0x24;
	struct Vector3 unk0x28;
	struct Vector3 unk0x34;
	struct Vector3 unk0x40;
	struct Vector3 unk0x4c;
};

struct sUnk0043c940 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
	int unk0x0c;
};

// Changes a colour.
// VTABLE: ISLAND2 0x008871d8
class cUnk8871d8 : public cUnk887180 {
public:
	cUnk8871d8(struct sUnk0043c940* a, float b, float c, float* d);
	virtual void FUN_0043c100();
	virtual void FUN_0043c110();
	virtual void FUN_0043c150();

	struct sUnk0043c940* unk0x24;
	struct sUnk0043c940 unk0x28;
	struct sUnk0043c940 unk0x38;
	struct sUnk0043c940 unk0x48;
	struct sUnk0043c940 unk0x58;
	int unk0x68;
};

// SetEmiPrimitive
// VTABLE: ISLAND2 0x008871e4
class cUnk8871e4 : public cUnk887180 {
public:
	cUnk8871e4(class cUnk436d20* a, class cUnk43ba20* b, float c, float d, int e);
	virtual void FUN_0043c100();
	virtual void FUN_0043c110();
	virtual void FUN_0043c150();

	char unk0x24[264];
	class cUnk43ba20* unk0x12c;
	int unk0x130;
};

// GLOBAL: ISLAND2 0x008a75b8
extern struct sUnk00428ab0 g_unk0x008a75b8;
// A full turn divided by a number of points. The last one is half of that.
// GLOBAL: ISLAND2 0x008a75e4
extern float g_unk0x008a75e4[11];

float FUN_0043b7b0(struct Matrix4* a);

#endif
