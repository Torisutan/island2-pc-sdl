#ifndef SEQUENCE_H
#define SEQUENCE_H

#include "Synth.h"

// Plays MIDI files with the instruments of a DLS file, for the background sounds of some zones. Whoever changes a sequence that has been added holds a
// VoiceLock.

struct SequenceEvent {
	// In frames of the synthesizer.
	unsigned int time;
	unsigned char channel;
	unsigned char status;
	unsigned char a;
	unsigned char b;
};

struct Sequence {
	struct Sequence* next;
	// They belong to somebody else.
	const struct SequenceEvent* events;
	int count;
	// The next event, and the frame.
	int at;
	unsigned int time;
	// One of VOICE_...
	int state;
	// 0 to 127.
	int volume;
	// What the file has set.
	int volumes[16];
	struct Synth synth;
};

// Reads the events of a MIDI file, in their order. The last one has the status 0 and the time of the end. Returns how many there are, or 0 if the file is
// damaged. Without events only counts them.
int SequenceRead(const unsigned char* file, unsigned int size, struct SequenceEvent* events);
void SequenceAdd(struct Sequence* sequence);
void SequenceRemove(struct Sequence* sequence);
// Plays from the start.
void SequenceStart(struct Sequence* sequence);
// Its notes end.
void SequenceSilence(struct Sequence* sequence);
void SequenceVolume(struct Sequence* sequence, int volume);
// Before the instruments are freed: no sequence plays them any more.
void SequencesForget(const struct Instruments* instruments);
// Adds the next frames of all sequences, stereo, with the rate of the synthesizer.
void SequencesMix(float* sum, int count);

#endif
