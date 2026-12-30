// Turns the segments and styles of DirectMusic into notes. The rules were found by recording what Microsoft's DirectMusic makes of the files of the
// game (docs/TESTING.md), so it knows only what these have.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Performer.h"
#include "Riff.h"
#include "Synth.h"

// Parts of a quarter note.
#define BEAT 768
// How far ahead the music is prepared, in seconds. What the game changes is heard so much later.
#define AHEAD 1.0
#define MESSAGES 32

struct Note {
	int time;
	int length;
	int value;
	int velocity;
	int mode;
	// Bits: the variations that have the note.
	unsigned int variations;
};

struct Curve {
	int time;
	int length;
	int from;
	int to;
	int type;
	int shape;
	int controller;
	int channel;
	unsigned int variations;
};

struct Part {
	unsigned char id[16];
	int length;
	int mode;
	// The variations that the chords of the game allow.
	int variations[32];
	int variationCount;
	struct Note* notes;
	int noteCount;
	struct Curve* curves;
	int curveCount;
};

struct PartUse {
	const struct Part* part;
	int channel;
	// Uses with the same number, except 0, choose the same variation.
	int lock;
	int level;
};

struct Pattern {
	int length;
	int lowGroove;
	int highGroove;
	struct PartUse* uses;
	int useCount;
};

struct Style {
	char name[64];
	struct Part* parts;
	int partCount;
	struct Pattern* patterns;
	int patternCount;
	struct Style* next;
};

struct StyleTime {
	int time;
	const struct Style* style;
};

struct Tempo {
	int time;
	double beats;
};

struct Groove {
	int time;
	int level;
	int range;
};

struct Chord {
	int time;
	struct {
		unsigned int chord;
		unsigned int scale;
		unsigned int levels;
		int root;
		int scaleRoot;
	} parts[4];
	int partCount;
};

struct BandItem {
	int channel;
	unsigned int patch;
	unsigned int flags;
	int pan;
	int volume;
	int transpose;
	int bendRange;
};

struct Band {
	int time;
	struct BandItem* items;
	int itemCount;
};

struct SequenceNote {
	int time;
	int length;
	int channel;
	int status;
	int a;
	int b;
};

struct Segment {
	const struct Instruments* instruments;
	int repeats;
	int length;
	int start;
	int loopStart;
	int loopEnd;
	struct Tempo* tempos;
	int tempoCount;
	struct Groove* grooves;
	int grooveCount;
	struct Chord* chords;
	int chordCount;
	struct StyleTime* styles;
	int styleCount;
	struct Band* bands;
	int bandCount;
	struct SequenceNote* notes;
	int noteCount;
	struct Curve* curves;
	int curveCount;
	struct Style* loaded;
};

// Something for the synthesizer, or a message for the game.
struct Event {
	// In frames.
	double time;
	// Equal times keep their order.
	unsigned int order;
	short channel;
	unsigned char status;
	unsigned char a;
	unsigned char b;
};

enum { EVENT_MESSAGE = 1, EVENT_INSTRUMENTS = 2 };

static struct Synth synth;
static int hasSynth;

// The events to come, as a heap.
static struct Event* events;
static int eventCount;
static int eventRoom;
static unsigned int eventOrder;

// How many frames have been played, and prepared.
static double played;
static double prepared;

static struct Segment* current;
static int repeatsLeft;
// This run through the segment: where it is in the segment, where it ends there, and when the point runFrom comes.
static int runAt;
static int runFrom;
static int runEnd;
static double runTime;
static int isFirstRun;
// The first segment after silence begins with it.
static const struct Instruments* instrumentsToCome;

static int grooveLevel;

static int messages[MESSAGES];
static int messageCount;

// ---- the files ----

template <class T> static T* Array(int count)
{
	return (T*) calloc((size_t) (count + 1), sizeof(T));
}

// An array in the file: the size of an item, then the items. Returns how many there are.
static int Items(struct Chunk chunk, unsigned int smallest, unsigned int* size)
{
	if (chunk.size < 4)
		return 0;
	*size = U32(chunk.data);
	return *size < smallest ? 0 : (int) ((chunk.size - 4) / *size);
}

static unsigned char* ReadFrom(const char* folder, const char* name, unsigned int* size)
{
	char path[512];

	if (snprintf(path, sizeof(path), "%s\\%s", folder, name) >= (int) sizeof(path))
		return NULL;
	return ReadFile(path, size);
}

// The time of a grid line, with the time signature in front of parts and patterns.
static int GridTime(const unsigned char* signature, int grid)
{
	int beat = 4 * BEAT / (signature[1] ? signature[1] : 256);
	int grids = (int) U16(signature + 2);

	if (!grids)
		return 0;
	return grid / grids * beat + grid % grids * beat / grids;
}

static int Measures(const unsigned char* signature, int count)
{
	return GridTime(signature, (int) (U16(signature + 2) * signature[0] * (unsigned int) count));
}

static void ReadPart(struct Part* part, struct Chunk chunk)
{
	struct Chunk header = Find(chunk, "prth");
	struct Chunk notes = Find(chunk, "note");
	struct Chunk curves = Find(chunk, "crve");
	unsigned int size;
	int i;

	if (header.size < 153)
		return;
	memcpy(part->id, header.data + 132, 16);
	part->length = Measures(header.data, (int) U16(header.data + 148));
	part->mode = header.data[150];
	for (i = 0; i < 32; i++) {
		// The upper bits are for the kinds of chords; without the others no chord allows the variation.
		if (U32(header.data + 4 + i * 4) & 0x1fffffff)
			part->variations[part->variationCount++] = i;
	}
	part->noteCount = Items(notes, 22, &size);
	part->notes = Array<struct Note>(part->noteCount);
	for (i = 0; i < part->noteCount; i++) {
		const unsigned char* item = notes.data + 4 + (unsigned int) i * size;
		struct Note* note = &part->notes[i];

		note->time = GridTime(header.data, (int) U32(item)) + (short) U16(item + 12);
		note->variations = U32(item + 4);
		note->length = (int) U32(item + 8);
		note->value = (int) U16(item + 14);
		note->velocity = item[16];
		note->mode = item[21];
	}
	part->curveCount = Items(curves, 28, &size);
	part->curves = Array<struct Curve>(part->curveCount);
	for (i = 0; i < part->curveCount; i++) {
		const unsigned char* item = curves.data + 4 + (unsigned int) i * size;
		struct Curve* curve = &part->curves[i];

		curve->time = GridTime(header.data, (int) U32(item)) + (short) U16(item + 16);
		curve->variations = U32(item + 4);
		curve->length = (int) U32(item + 8);
		curve->from = (short) U16(item + 18);
		curve->to = (short) U16(item + 20);
		curve->type = item[24];
		curve->shape = item[25];
		curve->controller = item[26];
	}
}

static void ReadPattern(struct Pattern* pattern, struct Chunk chunk, const struct Style* style)
{
	struct Chunk header = Find(chunk, "ptnh");
	struct Chunk item;
	struct Chunk use;
	char name[4];
	int i;

	pattern->uses = Array<struct PartUse>(Count(chunk, "pref"));
	if (header.size < 10)
		return;
	pattern->lowGroove = header.data[4];
	pattern->highGroove = header.data[5];
	pattern->length = Measures(header.data, (int) U16(header.data + 8));
	while (Next(&chunk, name, &item)) {
		if (!Is(name, "pref"))
			continue;
		use = Find(item, "prfc");
		if (use.size < 22)
			continue;
		for (i = 0; i < style->partCount; i++) {
			if (!memcmp(style->parts[i].id, use.data, 16)) {
				struct PartUse* u = &pattern->uses[pattern->useCount++];

				u->part = &style->parts[i];
				u->channel = use.size >= 28 ? (int) U32(use.data + 24) : (int) U16(use.data + 16);
				u->lock = use.data[18];
				u->level = use.data[19] & 31;
				break;
			}
		}
	}
}

static const struct Style* LoadStyle(struct Segment* segment, const char* folder, const char* file)
{
	struct Style* style;
	struct Chunk rest;
	struct Chunk form;
	struct Chunk chunk;
	unsigned int size;
	unsigned char* data;
	char name[4];

	for (style = segment->loaded; style; style = style->next) {
		if (!strcmp(style->name, file))
			return style;
	}
	data = ReadFrom(folder, file, &size);
	if (!data)
		return NULL;
	rest.data = data;
	rest.size = size;
	if (!Next(&rest, name, &form) || !Is(name, "DMST")) {
		free(data);
		return NULL;
	}
	style = Array<struct Style>(1);
	style->next = segment->loaded;
	segment->loaded = style;
	snprintf(style->name, sizeof(style->name), "%s", file);
	style->parts = Array<struct Part>(Count(form, "part"));
	style->patterns = Array<struct Pattern>(Count(form, "pttn"));
	for (rest = form; Next(&rest, name, &chunk);) {
		if (Is(name, "part"))
			ReadPart(&style->parts[style->partCount++], chunk);
	}
	for (rest = form; Next(&rest, name, &chunk);) {
		if (Is(name, "pttn"))
			ReadPattern(&style->patterns[style->patternCount++], chunk, style);
	}
	free(data);
	return style;
}

static void ReadStyles(struct Segment* segment, struct Chunk list, const char* folder)
{
	struct Chunk item;
	struct Chunk time;
	struct Chunk file;
	char name[4];
	char path[64];
	unsigned int i;

	segment->styles = Array<struct StyleTime>(Count(list, "strf"));
	while (Next(&list, name, &item)) {
		if (!Is(name, "strf"))
			continue;
		time = Find(item, "stmp");
		file = Find(Find(item, "DMRF"), "file");
		if (time.size < 4 || !file.data)
			continue;
		for (i = 0; i < sizeof(path) - 1 && i * 2 + 1 < file.size && U16(file.data + i * 2); i++)
			path[i] = (char) U16(file.data + i * 2);
		path[i] = '\0';
		segment->styles[segment->styleCount].time = (int) U32(time.data);
		segment->styles[segment->styleCount++].style = LoadStyle(segment, folder, path);
	}
}

static void ReadBands(struct Segment* segment, struct Chunk list)
{
	struct Chunk item;
	struct Chunk header;
	struct Chunk instruments;
	struct Chunk instrument;
	char name[4];

	list = Find(list, "lbdl");
	segment->bands = Array<struct Band>(Count(list, "lbnd"));
	while (Next(&list, name, &item)) {
		struct Band* band = &segment->bands[segment->bandCount];

		if (!Is(name, "lbnd"))
			continue;
		header = Find(item, "bd2h");
		if (header.size < 4)
			header = Find(item, "bdih");
		if (header.size < 4)
			continue;
		segment->bandCount++;
		band->time = (int) U32(header.data);
		instruments = Find(Find(item, "DMBD"), "lbil");
		band->items = Array<struct BandItem>(Count(instruments, "lbin"));
		while (Next(&instruments, name, &instrument)) {
			struct BandItem* to = &band->items[band->itemCount];
			struct Chunk bins = Find(instrument, "bins");

			if (!Is(name, "lbin") || bins.size < 36)
				continue;
			band->itemCount++;
			to->patch = U32(bins.data);
			to->channel = (int) U32(bins.data + 24);
			to->flags = U32(bins.data + 28);
			to->pan = bins.data[32];
			to->volume = bins.data[33];
			to->transpose = (short) U16(bins.data + 34);
			to->bendRange = bins.size >= 42 ? (short) U16(bins.data + 40) : 2;
		}
	}
}

static void ReadChords(struct Segment* segment, struct Chunk list)
{
	struct Chunk item;
	char name[4];
	unsigned int size;
	unsigned int step;
	unsigned int i;

	segment->chords = Array<struct Chord>(Count(list, "crdb"));
	while (Next(&list, name, &item)) {
		struct Chord* chord = &segment->chords[segment->chordCount];

		if (!Is(name, "crdb") || item.size < 12)
			continue;
		size = U32(item.data);
		if (size < 36 || size > item.size - 12)
			continue;
		segment->chordCount++;
		chord->time = (int) U32(item.data + 4 + 32);
		step = U32(item.data + 4 + size + 4);
		for (i = 0; i < U32(item.data + 4 + size) && i < 4 && step >= 18 && step < 1000 && 12 + size + (i + 1) * step <= item.size; i++) {
			const unsigned char* part = item.data + 12 + size + i * step;

			chord->parts[i].chord = U32(part);
			chord->parts[i].scale = U32(part + 4);
			chord->parts[i].levels = U32(part + 12);
			chord->parts[i].root = part[16] & 127;
			chord->parts[i].scaleRoot = part[17] & 127;
			chord->partCount++;
		}
	}
}

static void ReadSequence(struct Segment* segment, struct Chunk chunk)
{
	struct Chunk list = Find(chunk, "evtl");
	struct Chunk curves = Find(chunk, "curl");
	unsigned int size;
	int i;

	segment->noteCount = Items(list, 17, &size);
	segment->notes = Array<struct SequenceNote>(segment->noteCount);
	for (i = 0; i < segment->noteCount; i++) {
		const unsigned char* item = list.data + 4 + (unsigned int) i * size;
		struct SequenceNote* note = &segment->notes[i];

		note->time = (int) (U32(item) + (unsigned int) ((short) U16(item + 12)));
		note->length = (int) U32(item + 4);
		note->channel = (int) U32(item + 8);
		note->status = item[14];
		note->a = item[15];
		note->b = item[16];
	}
	segment->curveCount = Items(curves, 28, &size);
	segment->curves = Array<struct Curve>(segment->curveCount);
	for (i = 0; i < segment->curveCount; i++) {
		const unsigned char* item = curves.data + 4 + (unsigned int) i * size;
		struct Curve* curve = &segment->curves[i];

		curve->time = (int) (U32(item) + (unsigned int) ((short) U16(item + 16)));
		curve->length = (int) U32(item + 4);
		curve->channel = (int) U32(item + 12);
		curve->from = (short) U16(item + 18);
		curve->to = (short) U16(item + 20);
		curve->type = item[24];
		curve->shape = item[25];
		curve->controller = item[26];
		curve->variations = 0xffffffff;
	}
}

static void ReadTrack(struct Segment* segment, struct Chunk track, const char* folder)
{
	struct Chunk chunk;
	char name[4];
	unsigned int size;
	int count;
	int i;

	while (Next(&track, name, &chunk)) {
		if (Is(name, "tetr") && !segment->tempos) {
			count = Items(chunk, 12, &size);
			segment->tempos = Array<struct Tempo>(count);
			for (i = 0; i < count; i++) {
				const unsigned char* item = chunk.data + 4 + (unsigned int) i * size;

				segment->tempos[i].time = (int) U32(item);
				memcpy(&segment->tempos[i].beats, item + (size >= 16 ? 8 : 4), 8);
				if (segment->tempos[i].beats >= 1.0 && segment->tempos[i].beats <= 1000.0)
					segment->tempoCount++;
				else
					break;
			}
		} else if (Is(name, "cmnd") && !segment->grooves) {
			segment->grooveCount = Items(chunk, 10, &size);
			segment->grooves = Array<struct Groove>(segment->grooveCount);
			for (i = 0; i < segment->grooveCount; i++) {
				const unsigned char* item = chunk.data + 4 + (unsigned int) i * size;

				segment->grooves[i].time = (int) U32(item);
				segment->grooves[i].level = item[8];
				segment->grooves[i].range = item[9];
			}
		} else if (Is(name, "cord") && !segment->chords)
			ReadChords(segment, chunk);
		else if (Is(name, "sttr") && !segment->styles)
			ReadStyles(segment, chunk, folder);
		else if (Is(name, "DMBT") && !segment->bands)
			ReadBands(segment, chunk);
		else if (Is(name, "seqt") && !segment->notes)
			ReadSequence(segment, chunk);
	}
}

struct Segment* SegmentLoad(const char* folder, const char* name)
{
	struct Segment* segment;
	struct Chunk rest;
	struct Chunk form;
	struct Chunk header;
	struct Chunk tracks;
	struct Chunk track;
	unsigned int size;
	unsigned char* data = ReadFrom(folder, name, &size);
	char id[4];

	if (!data)
		return NULL;
	rest.data = data;
	rest.size = size;
	if (!Next(&rest, id, &form) || !Is(id, "DMSG") || (header = Find(form, "segh")).size < 24) {
		free(data);
		return NULL;
	}
	segment = Array<struct Segment>(1);
	segment->repeats = (int) U32(header.data);
	segment->length = (int) U32(header.data + 4);
	segment->start = (int) U32(header.data + 8);
	segment->loopStart = (int) U32(header.data + 12);
	segment->loopEnd = (int) U32(header.data + 16);
	if (segment->loopEnd <= 0 || segment->loopEnd > segment->length)
		segment->loopEnd = segment->length;
	if (segment->loopStart < 0 || segment->loopStart >= segment->loopEnd)
		segment->loopStart = 0;
	if (segment->start < 0 || segment->start >= segment->length)
		segment->start = 0;
	for (tracks = Find(form, "trkl"); Next(&tracks, id, &track);) {
		if (Is(id, "DMTK"))
			ReadTrack(segment, track, folder);
	}
	free(data);
	if (segment->length <= 0) {
		SegmentFree(segment);
		return NULL;
	}
	return segment;
}

void SegmentFree(struct Segment* segment)
{
	struct Style* style;
	int i;

	while ((style = segment->loaded) != NULL) {
		segment->loaded = style->next;
		for (i = 0; i < style->partCount; i++) {
			free(style->parts[i].notes);
			free(style->parts[i].curves);
		}
		for (i = 0; i < style->patternCount; i++)
			free(style->patterns[i].uses);
		free(style->parts);
		free(style->patterns);
		free(style);
	}
	for (i = 0; i < segment->bandCount; i++)
		free(segment->bands[i].items);
	free(segment->bands);
	free(segment->tempos);
	free(segment->grooves);
	free(segment->chords);
	free(segment->styles);
	free(segment->notes);
	free(segment->curves);
	free(segment);
}

void SegmentInstruments(struct Segment* segment, const struct Instruments* instruments)
{
	segment->instruments = instruments;
}

// ---- the events ----

static int IsBefore(const struct Event* a, const struct Event* b)
{
	return a->time < b->time || (a->time == b->time && (int) (a->order - b->order) < 0);
}

static void AddEvent(double time, int channel, int status, int a, int b)
{
	struct Event event = {time, eventOrder++, (short) channel, (unsigned char) status, (unsigned char) a, (unsigned char) b};
	int i;

	if (eventCount == eventRoom) {
		eventRoom = eventRoom ? eventRoom * 2 : 1024;
		events = (struct Event*) realloc(events, (size_t) eventRoom * sizeof(*events));
	}
	for (i = eventCount++; i > 0 && IsBefore(&event, &events[(i - 1) / 2]); i = (i - 1) / 2)
		events[i] = events[(i - 1) / 2];
	events[i] = event;
}

static void SinkEvent(int i, struct Event event)
{
	int child;

	while ((child = i * 2 + 1) < eventCount) {
		if (child + 1 < eventCount && IsBefore(&events[child + 1], &events[child]))
			child++;
		if (IsBefore(&event, &events[child]))
			break;
		events[i] = events[child];
		i = child;
	}
	events[i] = event;
}

static struct Event TakeEvent()
{
	struct Event first = events[0];

	eventCount--;
	if (eventCount)
		SinkEvent(0, events[eventCount]);
	return first;
}

// Leaves out what begins at this time or later. The notes that sound then end.
static void CutEvents(double time)
{
	int count = 0;
	int i;

	for (i = 0; i < eventCount; i++) {
		if (events[i].time < time)
			events[count++] = events[i];
		else if ((events[i].status & 0xf0) == 0x80) {
			events[count] = events[i];
			events[count++].time = time;
		}
	}
	eventCount = count;
	for (i = eventCount / 2 - 1; i >= 0; i--)
		SinkEvent(i, events[i]);
}

// ---- the segment that plays ----

// Frames from the point runFrom of the segment.
static double Duration(int from, int to)
{
	double frames = 0.0;
	double beats = 120.0;
	int i;

	for (i = 0; i < current->tempoCount && current->tempos[i].time <= from; i++)
		beats = current->tempos[i].beats;
	for (; i < current->tempoCount && current->tempos[i].time < to; i++) {
		frames += (current->tempos[i].time - from) * 60.0 * (double) SYNTH_RATE / (beats * BEAT);
		from = current->tempos[i].time;
		beats = current->tempos[i].beats;
	}
	return frames + (to - from) * 60.0 * (double) SYNTH_RATE / (beats * BEAT);
}

static double TimeOf(int time)
{
	return runTime + Duration(runFrom, time);
}

// The random numbers of the original come from the C library of Windows, and begin anew with every start of the game.
static int Random(int count)
{
	static unsigned int state = 1;

	state = state * 214013 + 2531011;
	return (int) (state >> 16 & 0x7fff) % count;
}

// The next key above that belongs to the scale.
static int ScaleStep(int key, unsigned int scale, int root)
{
	int i;

	for (i = 0; i < 24; i++) {
		key++;
		if (scale >> (key - root + 24) % 12 & 1)
			break;
	}
	return key;
}

// The key for a note of a style: a tone of the chord, then steps up in the scale, then semitones. Returns -1 for none.
static int KeyOf(int value, int mode, int time, int level)
{
	// C major, for segments without chords.
	static const struct Chord common = {0, {{0x91, 0xab5ab5, 0xffffffff, 12, 0}}, 1};
	const struct Chord* chord = &common;
	int part;
	int key = -1;
	int tone;
	int i;

	for (i = 0; i < current->chordCount && (i == 0 || current->chords[i].time <= time); i++)
		chord = &current->chords[i];
	if (!chord->partCount)
		chord = &common;
	if (mode == 0)
		return value;
	for (part = 0; part < chord->partCount - 1 && !(chord->parts[part].levels >> level & 1); part++)
		;
	if (mode == 1)
		return value + chord->parts[part].scaleRoot;
	tone = value >> 8 & 15;
	for (i = 0; i < 24 && tone >= 0; i++) {
		if (chord->parts[part].chord >> i & 1) {
			key = i;
			tone--;
		}
	}
	if (key < 0)
		return -1;
	key += chord->parts[part].root;
	// More tones than the chord has go on in thirds.
	for (i = (value >> 4 & 15) + (tone + 1) * 2; i > 0; i--)
		key = ScaleStep(key, chord->parts[part].scale, chord->parts[part].scaleRoot);
	return key + (value >> 12) * 12 - 12 + ((value & 15) ^ 8) - 8;
}

// How many semitones the band at this time adds.
static int Transposition(int channel, int time)
{
	int result = 0;
	int i;
	int j;

	for (i = 0; i < current->bandCount; i++) {
		const struct Band* band = &current->bands[i];

		for (j = 0; band->time <= time && j < band->itemCount; j++) {
			if (band->items[j].channel == channel && band->items[j].flags & 0x80)
				result = band->items[j].transpose;
		}
	}
	return result;
}

static void AddNote(int time, int length, int channel, int key, int velocity)
{
	if (channel < 0 || channel >= SYNTH_CHANNELS)
		return;
	key += Transposition(channel, time);
	if (key < 0 || key > 127)
		return;
	AddEvent(TimeOf(time), channel, 0x90, key, velocity);
	AddEvent(TimeOf(time + length), channel, 0x80, key, 0);
}

static void AddCurveValue(const struct Curve* curve, int channel, int time, int value)
{
	if (curve->type == 3) {
		value = value < 0 ? 0 : value > 16383 ? 16383 : value;
		AddEvent(TimeOf(time), channel, 0xe0, value & 127, value >> 7);
	} else if (curve->type == 4) {
		value = value < 0 ? 0 : value > 127 ? 127 : value;
		AddEvent(TimeOf(time), channel, 0xb0, curve->controller, value);
	}
}

// Changes the pitch or a controller step by step.
static void AddCurve(const struct Curve* curve, int channel, int time)
{
	int step = curve->type == 3 ? 10 : 1;
	int last = 0x10000;
	int value;
	int i;

	if (channel < 0 || channel >= SYNTH_CHANNELS)
		return;
	if (curve->shape == 1 || curve->length <= 0)
		AddCurveValue(curve, channel, time, curve->to);
	else {
		for (i = 0; i < curve->length; i += step) {
			double part = (double) i / curve->length;

			if (curve->shape == 4)
				part = 0.5 - 0.5 * cos(part * 3.14159265358979);
			value = (int) (curve->from + (curve->to - curve->from) * part);
			if (value != last)
				AddCurveValue(curve, channel, time + i, value);
			last = value;
		}
		if (last != curve->to)
			AddCurveValue(curve, channel, time + curve->length, curve->to);
	}
}

static void AddBand(const struct Band* band, int time)
{
	double at = TimeOf(time);
	int i;

	for (i = 0; i < band->itemCount; i++) {
		const struct BandItem* item = &band->items[i];

		if (item->channel < 0 || item->channel >= SYNTH_CHANNELS)
			continue;
		if (item->flags & 1) {
			AddEvent(at, item->channel, 0xb0, 32, item->patch >> 8 & 127);
			AddEvent(at, item->channel, 0xb0, 0, item->patch >> 16 & 127);
			AddEvent(at, item->channel, 0xc0, item->patch & 127, 0);
		}
		if (item->flags & 0x2000) {
			AddEvent(at, item->channel, 0xb0, 101, 0);
			AddEvent(at, item->channel, 0xb0, 100, 0);
			AddEvent(at, item->channel, 0xb0, 6, item->bendRange);
		}
		if (item->flags & 0x40)
			AddEvent(at, item->channel, 0xb0, 7, item->volume);
		if (item->flags & 0x20)
			AddEvent(at, item->channel, 0xb0, 10, item->pan);
	}
}

// Adds what the part has from this time to the end. start is where its pattern begins.
static void AddPart(const struct PartUse* use, int variation, int start, int from, int end)
{
	const struct Part* part = use->part;
	int repeat;
	int i;

	for (repeat = start; repeat < end; repeat += part->length) {
		for (i = 0; i < part->curveCount; i++) {
			const struct Curve* curve = &part->curves[i];

			if (curve->variations >> variation & 1 && repeat + curve->time >= from && repeat + curve->time < end)
				AddCurve(curve, use->channel, repeat + curve->time);
		}
		for (i = 0; i < part->noteCount; i++) {
			const struct Note* note = &part->notes[i];
			int time = repeat + note->time;

			if (note->variations >> variation & 1 && time >= from && time < end) {
				int key = KeyOf(note->value, note->mode == 16 ? part->mode : note->mode, time, use->level);

				if (key >= 0)
					AddNote(time, note->length, use->channel, key, note->velocity);
			}
		}
		if (part->length <= 0)
			break;
	}
}

static int GrooveAt(int time)
{
	int level = 1;
	int i;

	for (i = 0; i < current->grooveCount && current->grooves[i].time <= time; i++)
		level = current->grooves[i].level;
	level += grooveLevel;
	return level < 1 ? 1 : level > 100 ? 100 : level;
}

// Plays a pattern of a style from this time on, and returns when it ends. If a loop begins in the middle of the style, which began at styleTime, so does
// the pattern.
static int AddPattern(const struct Style* style, int styleTime, int time, int end)
{
	const struct Pattern* fitting[256];
	const struct Pattern* pattern;
	int locks[256];
	int level = GrooveAt(time);
	int count = 0;
	int start = time;
	int room = end - time;
	int i;

	// The longest ones that end before the level changes.
	for (i = 0; i < current->grooveCount; i++) {
		if (current->grooves[i].time > time && current->grooves[i].time - time < room)
			room = current->grooves[i].time - time;
	}
	for (i = 0; i < style->patternCount && count < 256; i++) {
		pattern = &style->patterns[i];
		if (pattern->lowGroove > level || pattern->highGroove < level || pattern->length <= 0 || pattern->length > room)
			continue;
		if (count && pattern->length > fitting[0]->length)
			count = 0;
		if (!count || pattern->length == fitting[0]->length)
			fitting[count++] = pattern;
	}
	// Else one that is too long, or of another level.
	for (i = 0; !count && i < style->patternCount; i++) {
		if (style->patterns[i].lowGroove <= level && style->patterns[i].highGroove >= level && style->patterns[i].length > 0)
			fitting[count++] = &style->patterns[i];
	}
	for (i = 0; !count && i < style->patternCount; i++) {
		if (style->patterns[i].length > 0)
			fitting[count++] = &style->patterns[i];
	}
	if (!count)
		return end;
	pattern = fitting[Random(count)];
	if (time == runFrom)
		start -= (time - styleTime) % pattern->length;
	if (start + pattern->length < end)
		end = start + pattern->length;
	memset(locks, -1, sizeof(locks));
	for (i = 0; i < pattern->useCount; i++) {
		const struct PartUse* use = &pattern->uses[i];
		int variation;

		if (!use->part->variationCount)
			continue;
		if (use->lock && locks[use->lock] >= 0)
			variation = locks[use->lock];
		else
			variation = use->part->variations[Random(use->part->variationCount)];
		if (use->lock)
			locks[use->lock] = variation;
		AddPart(use, variation, start, time, end);
	}
	return end;
}

// Begins to go through the segment, or its loop.
static void StartRun(int from, double time)
{
	const struct Band* first = NULL;
	int i;

	runFrom = from;
	runAt = from;
	runEnd = repeatsLeft > 0 ? current->loopEnd : current->length;
	runTime = time;
	AddEvent(time, 0, EVENT_MESSAGE, isFirstRun ? MUSIC_START : MUSIC_LOOP, 0);
	// The original uses a random number for every style that it skips.
	for (i = 1; i < current->styleCount && current->styles[i].time <= from; i++)
		Random(1);
	for (i = 0; i < current->bandCount; i++) {
		if (current->bands[i].time <= from)
			first = &current->bands[i];
	}
	// The loop keeps the instruments that it finds.
	if (first && isFirstRun)
		AddBand(first, from);
	for (i = 0; i < current->bandCount; i++) {
		if (current->bands[i].time >= from + isFirstRun && current->bands[i].time < runEnd)
			AddBand(&current->bands[i], current->bands[i].time);
	}
	for (i = 0; i < current->curveCount; i++) {
		if (current->curves[i].time >= from && current->curves[i].time < runEnd)
			AddCurve(&current->curves[i], current->curves[i].channel, current->curves[i].time);
	}
	for (i = 0; i < current->noteCount; i++) {
		const struct SequenceNote* note = &current->notes[i];

		if (note->time >= from && note->time < runEnd && (note->status & 0xf0) == 0x90)
			AddNote(note->time, note->length, note->channel, note->a, note->b);
	}
}

// Goes on in the segment until this time is prepared.
static void Prepare(double until)
{
	while (current && TimeOf(runAt) < until) {
		const struct Style* style = NULL;
		int styleTime = 0;
		int end = runEnd;
		int i;

		for (i = 0; i < current->styleCount; i++) {
			if (current->styles[i].time <= runAt) {
				style = current->styles[i].style;
				styleTime = current->styles[i].time;
			} else {
				if (current->styles[i].time < end)
					end = current->styles[i].time;
				break;
			}
		}
		runAt = style ? AddPattern(style, styleTime, runAt, end) : end;
		if (runAt < runEnd)
			continue;
		if (repeatsLeft > 0) {
			repeatsLeft--;
			isFirstRun = 0;
			StartRun(current->loopStart, TimeOf(runEnd));
		} else {
			AddEvent(TimeOf(runEnd), 0, EVENT_MESSAGE, MUSIC_END, 0);
			prepared = TimeOf(runEnd);
			current = NULL;
		}
	}
	if (prepared < until)
		prepared = until;
}

static void NeedSynth()
{
	if (!hasSynth)
		SynthInit(&synth);
	hasSynth = 1;
}

void PerformerPlay(struct Segment* segment)
{
	double start = played + AHEAD * (double) SYNTH_RATE;

	NeedSynth();
	CutEvents(start);
	if (current)
		AddEvent(start, 0, EVENT_MESSAGE, MUSIC_ABORT, 0);
	AddEvent(start, 0, EVENT_INSTRUMENTS, 0, 0);
	instrumentsToCome = segment->instruments;
	current = segment;
	repeatsLeft = segment->repeats;
	isFirstRun = 1;
	StartRun(segment->start, start);
}

void PerformerStop(const struct Segment* segment)
{
	if (!PerformerPlays(segment))
		return;
	CutEvents(played);
	AddEvent(played, 0, EVENT_MESSAGE, MUSIC_ABORT, 0);
	current = NULL;
}

int PerformerPlays(const struct Segment* segment)
{
	return current && (!segment || segment == current);
}

void PerformerForget(const struct Instruments* instruments)
{
	if (instrumentsToCome == instruments)
		instrumentsToCome = NULL;
	NeedSynth();
	SynthForget(&synth, instruments);
}

void PerformerGroove(int level)
{
	grooveLevel = level;
}

void PerformerVolume(float volume)
{
	NeedSynth();
	synth.volume = volume;
}

int PerformerMessage()
{
	int message = messages[0];

	if (!messageCount)
		return -1;
	messageCount--;
	memmove(messages, messages + 1, (size_t) messageCount * sizeof(messages[0]));
	return message;
}

static void DoEvent(const struct Event* event)
{
	if (event->status == EVENT_MESSAGE) {
		if (messageCount < MESSAGES)
			messages[messageCount++] = event->a;
	} else if (event->status == EVENT_INSTRUMENTS)
		SynthInstruments(&synth, instrumentsToCome);
	else
		SynthEvent(&synth, event->channel, event->status, event->a, event->b);
}

void PerformerMix(float* sum, int count)
{
	int frames;

	NeedSynth();
	Prepare(played + count + AHEAD * (double) SYNTH_RATE);
	while (count > 0) {
		while (eventCount && events[0].time < played + 1.0) {
			struct Event event = TakeEvent();

			DoEvent(&event);
		}
		frames = count;
		if (eventCount && events[0].time - played < frames)
			frames = (int) (events[0].time - played);
		SynthMix(&synth, sum, frames);
		sum += frames * 2;
		count -= frames;
		played += frames;
	}
}
