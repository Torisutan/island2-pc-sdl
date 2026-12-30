#ifndef PERFORMER_H
#define PERFORMER_H

// Plays the music of the game: segments (.sgt) with their styles (.sty), as DirectMusic does. The notes go to Synth.cpp. Whoever calls something here
// holds a VoiceLock, except for loading.

struct Segment;
struct Instruments;

// Tells what the music does, with the numbers of DirectMusic.
enum { MUSIC_START = 0, MUSIC_END = 1, MUSIC_ALMOST_END = 2, MUSIC_LOOP = 3, MUSIC_ABORT = 4 };

// The styles are looked for in the same folder. Returns NULL if the file is missing or none.
struct Segment* SegmentLoad(const char* folder, const char* name);
// The segment must not play any more.
void SegmentFree(struct Segment* segment);
void SegmentInstruments(struct Segment* segment, const struct Instruments* instruments);

// Begins in a second, when what has been prepared is over. Ends the segment that plays now.
void PerformerPlay(struct Segment* segment);
// NULL stops whatever plays.
void PerformerStop(const struct Segment* segment);
int PerformerPlays(const struct Segment* segment);
// Before the instruments are freed.
void PerformerForget(const struct Instruments* instruments);
// Is added to the groove level of the segments, which chooses their patterns.
void PerformerGroove(int level);
// Decibels.
void PerformerVolume(float volume);
// The next message about the music, or -1.
int PerformerMessage();
// Adds the next frames, stereo, with the rate of the synthesizer.
void PerformerMix(float* sum, int count);

#endif
