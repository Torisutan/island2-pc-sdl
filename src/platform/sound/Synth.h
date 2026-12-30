#ifndef SYNTH_H
#define SYNTH_H

// Plays notes with the instruments of a DLS file, as the synthesizer of DirectMusic does. It needs only the parts of DLS that the files of the game have.

// The original leaves DirectMusic at its default rate.
enum { SYNTH_RATE = 22050, SYNTH_CHANNELS = 32, SYNTH_VOICES = 99 };

struct Instruments;

// Reads a DLS file. file comes from malloc and belongs to the instruments from then on. Returns NULL (and frees the file) if it is none.
struct Instruments* InstrumentsLoad(unsigned char* file, unsigned int size);
// The same with the name of the file. Returns NULL if it is missing too.
struct Instruments* InstrumentsOpen(const char* path);
void InstrumentsFree(struct Instruments* instruments);

struct Region;

struct SynthVoice {
	// NULL if the voice is free.
	const struct Region* region;
	const struct Instruments* instruments;
	int channel;
	int key;
	// The key is up.
	int released;
	// The key is up, but the pedal holds the note.
	int held;
	// Which note of the synthesizer this was.
	unsigned int number;
	// In frames of the sample.
	double at;
	// Hundredths of a semitone, without the pitch wheel.
	int cents;
	// Decibels.
	float loudness;
	float gain[2];
	int isNew;
	// The envelope: the attack goes from 0 to 1, the rest is in decibels.
	float attack;
	float attackStep;
	float fall;
};

struct SynthChannel {
	// The bank and the number of the instrument, as in the file.
	unsigned int bank;
	unsigned int program;
	int volume;
	int expression;
	int pan;
	// -8192 to 8191, and how many semitones that is.
	int bend;
	int bendRange;
	int pedal;
	int parameter;
	// Which instruments the notes take.
	const struct Instruments* instruments;
};

struct Synth {
	struct SynthChannel channels[SYNTH_CHANNELS];
	struct SynthVoice voices[SYNTH_VOICES];
	unsigned int notes;
	// Decibels.
	float volume;
};

void SynthInit(struct Synth* synth);
// The channels play these instruments from now on.
void SynthInstruments(struct Synth* synth, const struct Instruments* instruments);
// Before the instruments are freed: ends their notes.
void SynthForget(struct Synth* synth, const struct Instruments* instruments);
void SynthEvent(struct Synth* synth, int channel, int status, int a, int b);
// Adds count frames, stereo.
void SynthMix(struct Synth* synth, float* sum, int count);

#endif
