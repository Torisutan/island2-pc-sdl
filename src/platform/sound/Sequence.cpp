// The MIDI files of the background sounds, as Miles plays them.
#include <stdlib.h>
#include <string.h>

#include "Sequence.h"
#include "Voice.h"

// Miles moves every event to a step of its clock.
#define STEPS 120
#define DEFAULT_TEMPO 500000

struct Track {
	const unsigned char* at;
	const unsigned char* end;
	// When its next event is, in parts of a quarter note.
	unsigned int time;
	int status;
};

static struct Sequence* sequences;

static unsigned int Big(const unsigned char* bytes, int size)
{
	unsigned int number = 0;

	while (size--)
		number = number << 8 | *bytes++;
	return number;
}

// Seven bits in each byte.
static unsigned int Length(struct Track* track)
{
	unsigned int number = 0;

	while (track->at < track->end) {
		number = number << 7 | (*track->at & 0x7f);
		if (!(*track->at++ & 0x80))
			break;
	}
	return number;
}

int SequenceRead(const unsigned char* file, unsigned int size, struct SequenceEvent* events)
{
	struct Track tracks[64];
	struct Track* track;
	int trackCount = 0;
	int count = 0;
	unsigned int at = 14;
	unsigned int division;
	unsigned int tempo = DEFAULT_TEMPO;
	unsigned int time = 0;
	unsigned int length;
	double seconds = 0.0;
	int type;
	int i;

	if (size < at || memcmp(file, "MThd", 4))
		return 0;
	division = Big(file + 12, 2);
	if (!division || division & 0x8000)
		return 0;
	while (at + 8 <= size && trackCount < 64) {
		length = Big(file + at + 4, 4);
		if (length > size - at - 8)
			length = size - at - 8;
		if (!memcmp(file + at, "MTrk", 4)) {
			track = &tracks[trackCount++];
			track->at = file + at + 8;
			track->end = track->at + length;
			track->status = 0;
			track->time = 0;
			track->time = Length(track);
		}
		at += 8 + length;
	}
	for (;;) {
		track = NULL;
		for (i = 0; i < trackCount; i++) {
			if (tracks[i].at < tracks[i].end && (!track || tracks[i].time < track->time))
				track = &tracks[i];
		}
		if (track) {
			seconds += (double) (track->time - time) * tempo / division / 1000000.0;
			time = track->time;
		}
		// Those that wait for an end that is missing would never stop.
		if (seconds > 36000.0)
			return 0;
		if (events) {
			memset(&events[count], 0, sizeof(events[count]));
			events[count].time = (unsigned int) ((double) (int) (seconds * STEPS) * (double) SYNTH_RATE / STEPS);
		}
		if (!track)
			return count + 1;
		if (*track->at & 0x80)
			track->status = *track->at++;
		if (track->status == 0xff || track->status == 0xf0 || track->status == 0xf7) {
			type = track->status == 0xff && track->at < track->end ? *track->at++ : 0;
			length = Length(track);
			if (length > (unsigned int) (track->end - track->at))
				length = (unsigned int) (track->end - track->at);
			if (type == 0x51 && length == 3)
				tempo = Big(track->at, 3);
			track->at += length;
			if (type == 0x2f)
				track->at = track->end;
		} else {
			length = (track->status & 0xe0) == 0xc0 ? 1 : 2;
			if (track->status < 0x80 || length > (unsigned int) (track->end - track->at)) {
				track->at = track->end;
				continue;
			}
			if (events) {
				events[count].status = (unsigned char) (track->status & 0xf0);
				events[count].channel = track->status & 0xf;
				events[count].a = track->at[0];
				events[count].b = length == 2 ? track->at[1] : 0;
			}
			count++;
			track->at += length;
		}
		track->time += Length(track);
	}
}

void SequenceAdd(struct Sequence* sequence)
{
	VoiceLock lock;

	sequence->next = sequences;
	sequences = sequence;
}

void SequenceRemove(struct Sequence* sequence)
{
	VoiceLock lock;
	struct Sequence** link = &sequences;

	while (*link && *link != sequence)
		link = &(*link)->next;
	if (*link)
		*link = sequence->next;
}

void SequenceStart(struct Sequence* sequence)
{
	int i;

	SequenceSilence(sequence);
	for (i = 0; i < 16; i++) {
		sequence->volumes[i] = 127;
		SynthEvent(&sequence->synth, i, 0xb0, 121, 0);
		SynthEvent(&sequence->synth, i, 0xb0, 7, sequence->volume);
	}
	sequence->at = 0;
	sequence->time = 0;
	sequence->state = sequence->count ? VOICE_PLAYING : VOICE_DONE;
}

void SequenceSilence(struct Sequence* sequence)
{
	int i;

	for (i = 0; i < 16; i++)
		SynthEvent(&sequence->synth, i, 0xb0, 123, 0);
}

void SequenceVolume(struct Sequence* sequence, int volume)
{
	int i;

	sequence->volume = volume < 0 ? 0 : volume > 127 ? 127 : volume;
	for (i = 0; i < 16; i++)
		SynthEvent(&sequence->synth, i, 0xb0, 7, sequence->volumes[i] * sequence->volume / 127);
}

static void Play(struct Sequence* sequence, const struct SequenceEvent* event)
{
	int b = event->b;

	if (!event->status) {
		SequenceSilence(sequence);
		sequence->state = VOICE_DONE;
		return;
	}
	if (event->status == 0xb0 && event->a == 7) {
		sequence->volumes[event->channel] = b;
		b = b * sequence->volume / 127;
	}
	SynthEvent(&sequence->synth, event->channel, event->status, event->a, b);
}

static void Mix(struct Sequence* sequence, float* sum, int count)
{
	int frames;

	while (count > 0) {
		while (sequence->state == VOICE_PLAYING && sequence->events[sequence->at].time <= sequence->time)
			Play(sequence, &sequence->events[sequence->at++]);
		frames = count;
		if (sequence->state == VOICE_PLAYING) {
			if (sequence->events[sequence->at].time - sequence->time < (unsigned int) frames)
				frames = (int) (sequence->events[sequence->at].time - sequence->time);
			sequence->time += (unsigned int) frames;
		}
		SynthMix(&sequence->synth, sum, frames);
		sum += frames * 2;
		count -= frames;
	}
}

void SequencesForget(const struct Instruments* instruments)
{
	VoiceLock lock;
	struct Sequence* sequence;

	for (sequence = sequences; sequence; sequence = sequence->next)
		SynthForget(&sequence->synth, instruments);
}

void SequencesMix(float* sum, int count)
{
	struct Sequence* sequence;

	for (sequence = sequences; sequence; sequence = sequence->next)
		Mix(sequence, sum, count);
}
