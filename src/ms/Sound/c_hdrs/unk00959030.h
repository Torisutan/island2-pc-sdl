#ifndef UNK00959030_H
#define UNK00959030_H

// A sound effect.
struct sUnk00959030 {
	const char* unk0x00;		   // file
	unsigned int unk0x04;  // volume, in percent
	int unk0x08;		   // how often it plays, 0 for ever
	float unk0x0c;		   // distance up to which it has its full volume
	float unk0x10;		   // distance from which it is not heard
	int unk0x14;		   // left or right, 64 in the middle
	int unk0x18;		   // playback rate
	int unk0x1c;
};

// The music of a zone.
struct sUnk0096ed68 {
	const char* unk0x00;	// name
	const char* unk0x04;	// folder
	const char* unk0x08;	// segment
	const char* unk0x0c;	// instruments
};

// Background sounds that play as MIDI.
struct sUnk0096eff8 {
	const char* unk0x00;	// name
	const char* unk0x04;	// file
	const char* unk0x08;	// instruments
	int unk0x0c;	// volume, in percent
};

// GLOBAL: ISLAND2 0x00959030
extern struct sUnk00959030 g_unk0x00959030[902];
// Names of the files with speech.
// GLOBAL: ISLAND2 0x00968148
extern const char* g_unk0x00968148[1732];
// GLOBAL: ISLAND2 0x0096ed68
extern struct sUnk0096ed68 g_unk0x0096ed68[41];
// GLOBAL: ISLAND2 0x0096eff8
extern struct sUnk0096eff8 g_unk0x0096eff8[6];

#endif
