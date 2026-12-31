// Stands for src/ms/DX8Movie/c_src/MSFMV.cpp where DirectShow is missing. The movies are MPEG-1 with MPEG layer 2 sound. pl_mpeg decodes the pictures, a
// renderer shows them, and the mixer decodes and plays the sound.
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "MSFMV.h"
#include "Platform.h"
#include "Renderer.h"
#include "SDMode.h"
#include "SDPad.h"
#include "sound/Voice.h"
#include "unk00404210.h"

#define PL_MPEG_IMPLEMENTATION
#define PLM_NO_STDIO
#include "pl_mpeg/pl_mpeg.h"

// A picture that is so many milliseconds late is left out, but not more than some in a row.
#define TOO_LATE 60
#define MOST_LEFT_OUT 5

struct Movie {
	unsigned char* file;
	size_t size;
	plm_t* pictures;
	// All of the sound without the pictures between it. NULL if there is none.
	unsigned char* sound;
	size_t soundSize;
	struct Voice voice;
	unsigned char* pixels;
};

static int ReadMovie(struct Movie* movie, const char* name)
{
	FILE* file = PlatformOpen(name, "rb");
	long size;

	if (!file)
		return 0;
	fseek(file, 0, SEEK_END);
	size = ftell(file);
	rewind(file);
	if (size > 0 && (movie->file = (unsigned char*) malloc((size_t) size)))
		movie->size = fread(movie->file, 1, (size_t) size, file);
	fclose(file);
	return movie->size > 0;
}

// The packets of the sound one after the other.
static void CollectSound(struct Movie* movie)
{
	plm_demux_t* parts = plm_demux_create(plm_buffer_create_with_memory(movie->file, movie->size, FALSE), TRUE);
	plm_packet_t* packet;

	if (plm_demux_has_headers(parts) && plm_demux_get_num_audio_streams(parts) > 0 && (movie->sound = (unsigned char*) malloc(movie->size))) {
		while ((packet = plm_demux_decode(parts))) {
			if (packet->type != PLM_DEMUX_PACKET_AUDIO_1 || packet->length > movie->size - movie->soundSize)
				continue;
			memcpy(movie->sound + movie->soundSize, packet->data, packet->length);
			movie->soundSize += packet->length;
		}
	}
	plm_demux_destroy(parts);
}

static void CloseMovie(struct Movie* movie)
{
	if (movie->pictures)
		plm_destroy(movie->pictures);
	free(movie->pixels);
	free(movie->sound);
	free(movie->file);
}

static int OpenMovie(struct Movie* movie, const char* name)
{
	memset(movie, 0, sizeof(*movie));
	if (ReadMovie(movie, name)) {
		movie->pictures = plm_create_with_memory(movie->file, movie->size, FALSE);
		if (movie->pictures && plm_has_headers(movie->pictures) && plm_get_width(movie->pictures) > 0 && plm_get_height(movie->pictures) > 0) {
			plm_set_audio_enabled(movie->pictures, FALSE);
			movie->pixels = (unsigned char*) malloc((size_t) (plm_get_width(movie->pictures) * plm_get_height(movie->pictures) * 4));
			if (movie->pixels) {
				CollectSound(movie);
				return 1;
			}
		}
	}
	CloseMovie(movie);
	return 0;
}

static unsigned char Byte(int value)
{
	return (unsigned char) (value < 0 ? 0 : value > 255 ? 255 : value);
}

// From the colours of television (ITU-R BT.601), in whole numbers of 1 / 65536, as racers2-pc-sdl does it.
static void ToPixels(const plm_frame_t* frame, unsigned char* pixel)
{
	unsigned int x;
	unsigned int y;

	for (y = 0; y < frame->height; y++) {
		const unsigned char* light = frame->y.data + y * frame->y.width;
		const unsigned char* blue = frame->cb.data + y / 2 * frame->cb.width;
		const unsigned char* red = frame->cr.data + y / 2 * frame->cr.width;

		for (x = 0; x < frame->width; x++, pixel += 4) {
			int grey = (light[x] - 16) * 76309 + 32768;
			int cb = blue[x / 2] - 128;
			int cr = red[x / 2] - 128;

			pixel[0] = Byte((grey + cr * 104597) >> 16);
			pixel[1] = Byte((grey - cb * 25675 - cr * 53279) >> 16);
			pixel[2] = Byte((grey + cb * 132201) >> 16);
			pixel[3] = 255;
		}
	}
}

static int StillSounds(struct Movie* movie)
{
	VoiceLock lock;

	return movie->voice.state == VOICE_PLAYING;
}

static void Play(struct Movie* movie, const struct Renderer* renderer, int canStop)
{
	struct RendererImage* image = renderer->CreateImage(plm_get_width(movie->pictures), plm_get_height(movie->pictures), 1);
	plm_frame_t* frame = plm_decode_video(movie->pictures);
	unsigned long start;
	double end = 0.0;
	double rate = plm_get_framerate(movie->pictures);
	int leftOut = 0;
	int wait;

	if (movie->sound) {
		VoiceLock lock;

		VoiceStart(&movie->voice);
	}
	start = PlatformTicks();
	while (!FUN_00404560() && !(PlatformKeyPressed() && canStop)) {
		wait = (int) ((frame ? frame->time : end) * 1000.0) - (int) (PlatformTicks() - start);
		if (wait > 0) {
			PlatformSleep(wait < 10 ? wait : 10);
			continue;
		}
		if (!frame) {
			if (!StillSounds(movie))
				break;
			PlatformSleep(5);
			continue;
		}
		if (wait > -TOO_LATE || leftOut >= MOST_LEFT_OUT) {
			leftOut = 0;
			ToPixels(frame, movie->pixels);
			renderer->WriteImage(image, movie->pixels);
			renderer->Show(image, 4.0 / 3.0);
		} else
			leftOut++;
		end = frame->time + (rate > 0.0 ? 1.0 / rate : 0.0);
		frame = plm_decode_video(movie->pictures);
	}
	renderer->DeleteImage(image);
}

int g_unk0x05d516e8;

// Plays the movie with this name from the folder of the game.
void FUN_0081c670(const char* name)
{
	char path[512];

	sprintf(path, "%s%s", g_unk0x009764d4, name);
	FUN_0081c6d3(path, g_unk0x00975b90, 1);
}

// Plays a movie to its end. A key stops it if a is set. Returns -1 if there is none.
int FUN_0081c6d3(char* name, HWND, int a)
{
	const struct Renderer* renderer;
	const char* problem;
	struct Movie* movie;
	int openedSound;

	// The states of a test must not depend on whether the movies are there.
	if (g_unk0x05d516e8 || IsTestMode())
		return 0;
	renderer = StartRenderer(&problem);
	movie = (struct Movie*) malloc(sizeof(struct Movie));
	if (problem || !movie || !OpenMovie(movie, name)) {
		free(movie);
		return -1;
	}
	g_unk0x05d516e8 = 1;
	FUN_0042002b(0);
	PlatformShowPointer(0);
	// The game has closed its sound for the movie, or not opened it yet.
	openedSound = VoicesStart();
	if (movie->sound) {
		VoiceSetMpeg(&movie->voice, movie->sound, (unsigned int) movie->soundSize, plm_get_samplerate(movie->pictures));
		VoiceAdd(&movie->voice);
	}
	// A key that was pressed before does not count.
	PlatformKeyPressed();
	Play(movie, renderer, a);
	if (movie->sound)
		VoiceRemove(&movie->voice);
	if (openedSound)
		VoicesStop();
	CloseMovie(movie);
	free(movie);
	PlatformShowPointer(1);
	FUN_0042002b(1);
	g_unk0x05d516e8 = 0;
	return 0;
}
