#ifndef SOUNDCLASS_H
#define SOUNDCLASS_H

#include "vector.h"
#include "Miles.h"
#include "SimpleLList.h"

class cUnk85b523;

// A sound effect in memory.
struct sUnk00858cb8 {
	int unk0x00;	// number in g_unk0x00959030, or -1
	char unk0x04;	// it plays
	char unk0x05;	// the voice that plays it, or -1
	void* unk0x08;	// the file
	int unk0x0c;	// distance from which it is not heard, only of sounds with a place
};

// A voice, and the number of the sound effect it plays or -1.
struct sUnk008585c7 {
	HSAMPLE unk0x00;
	int unk0x04;
};

// The same for sounds with a place in the world.
struct sUnk00858761 {
	H3DSAMPLE unk0x00;
	int unk0x04;
};

// A driver for sound with a place in the world.
struct sUnk008588a1 {
	char* unk0x00;	// name
	HPROVIDER unk0x04;
};

// Plays the sound effects, speech and MIDI files.
class cUnk857f76 {
public:
	cUnk857f76();
	~cUnk857f76();

	void FUN_00857f76();
	void FUN_008580d3();
	void FUN_00858471();
	void FUN_0085852c();
	void FUN_008585c7();
	void FUN_00858761();
	void FUN_00858b2c(int a);
	void FUN_00858c48();
	int FUN_00858cb8(int a);
	int FUN_00858d34(int a);
	int FUN_00858de7(int a);
	void FUN_00858e04(int a);
	void FUN_00859051(int a, float* b);
	void FUN_00859482(int a);
	void FUN_008594e9(int a);
	int FUN_00859559(int a);
	int FUN_008595a9(int a);
	void FUN_008595fc(int a, int b);
	void FUN_0085963a(int a, int b);
	void FUN_00859678(int a, int b);
	void FUN_008596b9(int a, int b);
	void FUN_008596f7(int a, int b, int c);
	int FUN_00859742(int a);
	void FUN_0085978d(int a, float* b);
	H3DPOBJECT FUN_008597de();
	void FUN_0085980b(float a, float b, float c);
	struct Vector3 FUN_00859834();
	void FUN_00859876(float a, float b, float c, float d, float e, float f);
	void FUN_008598ab(H3DPOBJECT a);
	class cUnk85b523* FUN_008598d0(char* a);
	void FUN_00859975(int a, char* b);
	class cUnk85b523* FUN_0085999e(int a);
	void FUN_00859a68(const char* a);
	void FUN_00859b76(const char* a);
	void FUN_00859c66();
	void FUN_00859cda();
	void FUN_00859d3e();
	void FUN_00859d65();
	void FUN_008588a1();
	void FUN_00858a83();
	void FUN_00859306();
	void FUN_00859d8c();

	int unk0x00;  // how many of unk0x08 are used
	int unk0x04;  // how many of unk0xc88 are used
	struct sUnk00858cb8 unk0x08[200];
	struct sUnk00858cb8 unk0xc88[200];	// sounds with a place in the world
	struct sUnk00858761 unk0x1908[16];
	struct sUnk008585c7 unk0x1988[16];
	unsigned int unk0x1a08;	 // the volume of all sound effects, in percent
	int unk0x1a0c;
	PCMWAVEFORMAT unk0x1a10;
	int unk0x1a20;	// samples per second
	int unk0x1a24;	// channels
	int unk0x1a28;	// bits per sample
	int unk0x1a2c;
	HDIGDRIVER unk0x1a30;
	int unk0x1a34;
	HSTREAM unk0x1a38;
	int unk0x1a3c;
	H3DPOBJECT unk0x1a40;  // the listener
	char* unk0x1a44;	   // name of the driver in use
	HPROVIDER unk0x1a48;
	cUnk88d954<struct sUnk008588a1> unk0x1a4c;	// all drivers
	HDLSDEVICE unk0x1a58;
	HMDIDRIVER unk0x1a5c;
	void* unk0x1a60;  // the MIDI file
	void* unk0x1a64;  // the same in the form Miles plays
	HSEQUENCE unk0x1a68;
};

// GLOBAL: ISLAND2 0x009d0d50
extern class cUnk857f76 g_unk0x009d0d50;

// The volume the music had when it was last set.
// GLOBAL: ISLAND2 0x05d51b08
extern int g_unk0x05d51b08;
// The volume of the MIDI file, in percent.
// GLOBAL: ISLAND2 0x05d51b0c
extern int g_unk0x05d51b0c;
// A driver for sound with a place in the world was found.
// GLOBAL: ISLAND2 0x05d51b10
extern unsigned char g_unk0x05d51b10;

void FUN_00857f50(int a);
void FUN_00857f63(float a);
void FUN_008580c4();
void FUN_008582d6();
void FUN_00859ddb();
void FUN_00859de0();
void FUN_00859de5();
void FUN_00859dea();

#endif
