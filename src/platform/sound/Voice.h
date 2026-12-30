#ifndef VOICE_H
#define VOICE_H

// The sounds that play, for Miles.cpp. The sound card asks for the mixed sound in a thread of its own, so whoever changes a voice holds a VoiceLock.

struct Mp3;

// The states have the numbers of Miles.
enum { VOICE_DONE = 2, VOICE_PLAYING = 4, VOICE_STOPPED = 8 };

struct Voice {
	struct Voice* next;
	// A file in memory: where its sound starts, how long it is and how far it has been read, in bytes. The memory belongs to somebody else.
	const unsigned char* data;
	unsigned int size;
	unsigned int at;
	int channels;
	int bits;
	// NULL if the file is not MPEG.
	struct Mp3* mp3;
	int state;
	// How often it still plays, 0 for ever.
	int loops;
	// Frames per second.
	int rate;
	// 0 to 127, and 0 (left) to 127 (right).
	int volume;
	int pan;
	// With a place in the world, pan does not count.
	int hasPlace;
	float place[3];
	float minDistance;
	float maxDistance;

	// For the mixer. The sound is between two frames of the file, the second of which is missing at the end.
	float from[2];
	float to[2];
	int hasTo;
	double part;
	float gain[2];
	int newGain;
};

struct Listener {
	float place[3];
	float front[3];
	float up[3];
};

struct VoiceLock {
	VoiceLock();
	~VoiceLock();
};

// Opens the sound card. Without one, and in test mode, the sounds take as long but are not heard. Returns 1 if it has opened it, 0 if there is none or it
// was open.
int VoicesStart();
void VoicesStop();
void VoiceAdd(struct Voice* voice);
void VoiceRemove(struct Voice* voice);
// The mixer hears with this one; NULL is one at 0, 0, 0.
void VoiceListener(const struct Listener* listener);
// Gives a stopped voice a WAV file, of PCM or MP3. Returns 0 if it is something else. size is that of the memory.
int VoiceSetFile(struct Voice* voice, const void* file, unsigned int size);
// The same with MPEG sound, layer 1 to 3, without a WAV file around it. The volume is the full one.
int VoiceSetMpeg(struct Voice* voice, const void* sound, unsigned int size, int rate);
// Plays from the start.
void VoiceStart(struct Voice* voice);
// To call before memory with files is freed.
void VoiceForget(const void* memory, unsigned int size);
// The parts of a WAV file. Returns 0 if it is none.
struct WaveFile {
	unsigned int format;
	int channels;
	int rate;
	unsigned int bytesPerSecond;
	int bits;
	const unsigned char* data;
	unsigned int size;
};
int ReadWaveFile(struct WaveFile* wave, const void* file, unsigned int size);

#endif
