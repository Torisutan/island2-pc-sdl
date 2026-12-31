#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "Manager.h"
#include "Platform.h"
#include "SDMode.h"
#include "unk00401a20.h"
#ifndef PROBE
#include "unattributed/od/c_hdrs/unk00404a40.h"
#endif
#include "unk00404fb0.h"
#include "unk00411490.h"
#include "unk0041aa00.h"

// The clock of the test mode: a number that can be divided by 1000 and by the 30 frames per second of the game.
#define TEST_FREQUENCY 3000000
#define FRAMES_PER_SECOND 30
// With /rate:<frames per second> a test has more or fewer frames, and the numbers in its script are still those of 30 frames per second.
static int rate = FRAMES_PER_SECOND;
// The clock of a zone starts at this multiple of its number, so that it does not depend on the frames before.
#define ZONE_TIME (1000LL * TEST_FREQUENCY)
// The variables of the game, see FUN_00411495.
#define NUM_VARIABLES 319

struct TestEvent {
	int zone;
	int frame;
	char what[16];
	int key;
	int length;
	int right;
	int down;
	float place[3];
};

// The names of the keys in SDPad.cpp.
struct sUnk0089e5a8 {
	int unk0x00;
	const char* unk0x04;
};
// src/probe has them at the addresses of the retail program.
#ifndef PROBE
extern struct sUnk0089e5a8 g_unk0x0089e5a8[];
extern int g_unk0x00896c90[NUM_VARIABLES];
#endif

static int startZone = -1;
static int renderer = PLATFORM_OPENGL;
static int checkVulkan;
static int recordSound;
static int wantedWidth;
static int wantedHeight;
static int wantedAcross;
static int wantedDown;
static double wantedShape;
static int wantedBetween = -1;
static int showsBetween = 1;
static int restores;
static int harder;
static int levels;
static int testing;
// The number of zones entered so far, and the frame in this one.
static int zone;
static int frame;
static int waits;
static long long extra;
static struct TestEvent events[1024];
static int numEvents;
static FILE* trace;
static int traceRandom;

static void FindRandomEvent();

void SetTestMode()
{
	testing = 1;
}

int IsTestMode()
{
	return testing;
}

// The retail program shows more pictures before its first zone. They must not count, as some zones set themselves up by the clock before they start.
#ifndef EXTRA_FIRST_FRAMES
#define EXTRA_FIRST_FRAMES 0
#endif

// Counts frames, not time. A loop that waits for the time to pass inside a frame gets a step forward after a while.
static long long TestCounter()
{
	if (++waits > 1000)
		extra += TEST_FREQUENCY / 1000;
	return zone * ZONE_TIME + (zone || frame < EXTRA_FIRST_FRAMES ? frame : frame - EXTRA_FIRST_FRAMES) * (long long) (TEST_FREQUENCY / rate) + extra;
}

// A zone asks for the frequency, and then for the time from which its first frame counts. That is a frame ago: after a load, a first frame that
// takes no time would stop the game for good, as FUN_0042aa40 only lets the length of a frame grow by a factor.
static int startsClock;

long long PlatformCounterFrequency()
{
	startsClock = 1;
	return testing ? TEST_FREQUENCY : SystemCounterFrequency();
}

long long PlatformCounter()
{
	if (!testing)
		return SystemCounter();
	if (startsClock) {
		startsClock = 0;
		return TestCounter() - TEST_FREQUENCY / rate;
	}
	return TestCounter();
}

// Asking for this does not count as waiting.
unsigned long TestModeTicks()
{
	return (unsigned long) ((zone * ZONE_TIME + frame * (long long) (TEST_FREQUENCY / rate) + extra) / (TEST_FREQUENCY / 1000));
}

int TestModeRecordsSound()
{
	return recordSound;
}

unsigned long PlatformTicks()
{
	if (testing)
		return (unsigned long) (TestCounter() / (TEST_FREQUENCY / 1000));
	return SystemTicks();
}

int PlatformSeed()
{
	return testing ? 1 : (int) time(0);
}

void PlatformSleep(int milliseconds)
{
	if (testing)
		extra += (long long) milliseconds * (TEST_FREQUENCY / 1000);
	else
		SystemSleep(milliseconds);
}

[[noreturn]] static void Fail(const char* message, const char* detail)
{
	FILE* file = fopen("test.log", "w");

	if (file) {
		fprintf(file, "error: %s %s\n", message, detail);
		fclose(file);
	}
	exit(2);
}

static int KeyNamed(const char* name)
{
	int i;

	for (i = 0; g_unk0x0089e5a8[i].unk0x00 != -1; i++) {
		if (!stricmp(g_unk0x0089e5a8[i].unk0x04, name))
			return g_unk0x0089e5a8[i].unk0x00;
	}
	Fail("unknown key", name);
}

int PlatformRenderer()
{
	return renderer;
}

int PlatformCheckVulkan()
{
	return checkVulkan;
}

int PlatformWantedSize(int* width, int* height)
{
	*width = wantedWidth;
	*height = wantedHeight;
	return wantedWidth != 0;
}

int PlatformWantedPixels(int* width, int* height)
{
	*width = wantedAcross;
	*height = wantedDown;
	return wantedAcross > 0 && wantedDown > 0;
}

int PlatformShowsBetween()
{
	return showsBetween;
}

int PlatformWantedBetween()
{
	return wantedBetween;
}

int PlatformRestores()
{
	return restores;
}

int PlatformIsHarder()
{
	return harder;
}

int PlatformShowsLevels()
{
	return levels;
}

double PlatformWantedShape()
{
	return wantedShape;
}

int PlatformStartZone()
{
	return startZone;
}

void StartTestMode(const char* commandLine)
{
	const char* option = strstr(commandLine, "/test:");
	char name[256];
	char line[256];
	char key[64];
	int across;
	int down;
	FILE* script;
	struct TestEvent* event;

	if (strstr(commandLine, "/zone:"))
		startZone = atoi(strstr(commandLine, "/zone:") + 6);
	if (strstr(commandLine, "/renderer none"))
		renderer = PLATFORM_NO_RENDERER;
	if (strstr(commandLine, "/renderer vulkan"))
		renderer = PLATFORM_VULKAN;
	showsBetween = strstr(commandLine, "/nobetween") == NULL;
	restores = !strstr(commandLine, "/norestored") && (!option || strstr(commandLine, "/restored"));
	harder = strstr(commandLine, "/harder") != NULL;
	levels = strstr(commandLine, "/levels") != NULL;
	checkVulkan = strstr(commandLine, "/checkvulkan") != NULL;
	recordSound = strstr(commandLine, "/recordsound") != NULL;
	if (strstr(commandLine, "/opengles"))
		renderer = PLATFORM_OPENGLES;
	if (strstr(commandLine, "/size:") && sscanf(strstr(commandLine, "/size:"), "/size:%dx%d", &wantedWidth, &wantedHeight) != 2)
		wantedWidth = 0;
	// The game has no others, and without a size it has nothing to start with.
	if (wantedWidth && !(wantedWidth == 640 && wantedHeight == 480) && !(wantedWidth == 800 && wantedHeight == 600) &&
		!(wantedWidth == 1024 && wantedHeight == 768) && !(wantedWidth == 1280 && wantedHeight == 1024)) {
		fprintf(stderr, "/size: %dx%d is none of 640x480, 800x600, 1024x768 and 1280x1024 and is ignored. /pixels: sets the pixels of the picture.\n",
			wantedWidth, wantedHeight);
		wantedWidth = 0;
	}
	if (strstr(commandLine, "/pixels:") && sscanf(strstr(commandLine, "/pixels:") + 8, "%dx%d", &wantedAcross, &wantedDown) != 2)
		wantedAcross = 0;
	if (strstr(commandLine, "/aspect:") && sscanf(strstr(commandLine, "/aspect:") + 8, "%d:%d", &across, &down) == 2 && across > 0 && down > 0)
		wantedShape = (double) across / down;
	if (!option || sscanf(option + 6, "%255s", name) != 1)
		return;
	script = fopen(name, "r");
	if (!script)
		Fail("cannot open", name);
	while (fgets(line, sizeof(line), script)) {
		event = &events[numEvents];
		key[0] = 0;
		event->length = 1;
		if (line[0] == '#' || sscanf(line, "%d.%d %15s %63s %d", &event->zone, &event->frame, event->what, key, &event->length) < 3)
			continue;
		if (!strcmp(event->what, "key"))
			event->key = KeyNamed(key);
		else if (!strcmp(event->what, "mouse")) {
			if (sscanf(key, "%d,%d", &event->right, &event->down) != 2)
				Fail("mouse needs two numbers", line);
		} else if (!strcmp(event->what, "set")) {
			if (sscanf(key, "%d,%d", &event->right, &event->down) != 2 || event->right < 0 || event->right >= NUM_VARIABLES)
				Fail("set needs a variable and its value", line);
		} else if (!strcmp(event->what, "place")) {
			if (sscanf(key, "%f,%f,%f", &event->place[0], &event->place[1], &event->place[2]) != 3)
				Fail("place needs three numbers", line);
		} else if (!strcmp(event->what, "story")) {
			event->right = atoi(key);
			if (event->right < 0 || event->right > 71)
				Fail("the story has the steps 0 to 71", line);
		} else if (!strcmp(event->what, "button"))
			event->key = atoi(key) & 7;
		else if (strcmp(event->what, "picture") && strcmp(event->what, "dump") && strcmp(event->what, "random") && strcmp(event->what, "scene") && strcmp(event->what, "quit"))
			Fail("unknown command", line);
		if (++numEvents == sizeof(events) / sizeof(events[0]))
			Fail("too many lines in", name);
	}
	fclose(script);
	if (strstr(commandLine, "/between:"))
		wantedBetween = atoi(strstr(commandLine, "/between:") + 9);
	if (strstr(commandLine, "/rate:"))
		rate = atoi(strstr(commandLine, "/rate:") + 6);
	if (rate <= 0 || TEST_FREQUENCY % rate)
		Fail("cannot divide a second into", strstr(commandLine, "/rate:"));
	for (int i = 0; i < numEvents; i++) {
		events[i].frame = events[i].frame * rate / FRAMES_PER_SECOND;
		if (!strcmp(events[i].what, "key") || !strcmp(events[i].what, "button"))
			events[i].length = events[i].length * rate / FRAMES_PER_SECOND;
	}
	trace = fopen("test.log", "w");
	if (!trace)
		exit(2);
	testing = 1;
	FindRandomEvent();
}

// Precision and rounding of the x87 FPU, on which the results of the original depend.
static unsigned int FpuControl()
{
#ifdef _MSC_VER
	// For 64 bits it has no assembly, and does not use this FPU. This is what Windows starts it with.
	return 0x37f;
#else
	unsigned short control;

	__asm__("fnstcw %0" : "=m"(control));
	return control;
#endif
}

void TestModeKeys(unsigned char* keys)
{
	int i;

	for (i = 0; i < numEvents; i++) {
		if (!strcmp(events[i].what, "key") && zone == events[i].zone && frame >= events[i].frame && frame < events[i].frame + events[i].length)
			keys[events[i].key] = 0x80;
	}
}

void TestModeMouse(int* move, unsigned char* buttons)
{
	int i;

	for (i = 0; i < numEvents; i++) {
		if (zone != events[i].zone || frame < events[i].frame || frame >= events[i].frame + events[i].length)
			continue;
		if (!strcmp(events[i].what, "mouse")) {
			move[0] += events[i].right;
			move[1] += events[i].down;
		} else if (!strcmp(events[i].what, "button"))
			buttons[events[i].key] = 0x80;
	}
}

static struct {
	void* stream;
	int zone;
	int end;
} streams[64];

void TestModeNote(const char* what, const char* name)
{
	if (trace)
		fprintf(trace, "  %s %s\n", what, name);
}

void TestModeStartStream(void* stream, int length)
{
	int i;

	if (!stream)
		return;
	for (i = 0; i < 63 && streams[i].stream && streams[i].stream != stream; i++)
		;
	streams[i].stream = stream;
	streams[i].zone = zone;
	streams[i].end = frame + length * rate / 1000;
	fprintf(trace, "  stream of %d ms\n", length);
}

int TestModeStreamStatus(void* stream)
{
	int i;

	for (i = 0; i < 64; i++) {
		if (stream && streams[i].stream == stream)
			return streams[i].zone == zone && frame < streams[i].end ? 4 : 2;
	}
	return 2;
}

static unsigned int Hash(unsigned int hash, const void* data, int size)
{
	const unsigned char* p = (const unsigned char*) data;

	while (size-- > 0)
		hash = (hash ^ *p++) * 16777619u;
	return hash;
}

// The variables and all objects, without the pointers in them (unk0x58 is one of them).
static unsigned int HashObjects()
{
	unsigned int hash = 2166136261u;
	int i;

	for (i = 0; i < g_unk0x00975e40; i++) {
		struct sUnk00401b8e* object = &g_unk0x00975e44[i];

		hash = Hash(hash, object->unk0x00, 4);
		hash = Hash(hash, &object->unk0x0c, sizeof(object->unk0x0c));
		hash = Hash(hash, &object->unk0x4c, 3 * sizeof(float));
		hash = Hash(hash, &object->unk0x60, 2 * sizeof(short));
	}
	return hash;
}

static void DumpObjects()
{
	int i;

	for (i = 0; i < g_unk0x00975e40; i++) {
		struct sUnk00401b8e* object = &g_unk0x00975e44[i];

		fprintf(trace, "  %d %.4s %08x %.9g %.9g %.9g  %.9g %.9g %.9g  %x %x\n", i, object->unk0x00, Hash(0, &object->unk0x0c, sizeof(object->unk0x0c)),
			(double) object->unk0x0c.x, (double) object->unk0x0c.y, (double) object->unk0x0c.z, (double) object->unk0x4c, (double) object->unk0x50, (double) object->unk0x54,
			(unsigned int) object->unk0x60, (unsigned int) object->unk0x62);
	}
}

// Writes the commands of the cutscene that are at work: what they are, how long they wait and how long they last.
static void DumpScene()
{
	int i;

	for (i = 0; g_unk0x05d39bd8 && i < g_unk0x05d39bd8->unk0x00; i++) {
		struct sUnk0043e267* command = &g_unk0x05d39bd8->unk0x58[i];

		fprintf(trace, "  command %d kind %d %.4s state %d waits %.9g lasts %.9g %d\n", i, command->unk0x00,
			command->unk0x14 ? command->unk0x14->unk0x00 : "-", command->unk0x04, (double) command->unk0x0c, (double) command->unk0x10, command->unk0x18);
	}
}

// Writes the picture that is about to be shown as a BMP file.
static void SavePicture()
{
	LPDIRECTDRAWSURFACE7 target;
	DDSURFACEDESC2 surface;
	BITMAPFILEHEADER file;
	BITMAPINFOHEADER info;
	char name[64];
	FILE* out;
	int y;

	memset(&surface, 0, sizeof(surface));
	surface.dwSize = sizeof(surface);
	if (g_unk0x00976078->GetRenderTarget(&target) != D3D_OK)
		return;
	if (target->Lock(NULL, &surface, DDLOCK_WAIT | DDLOCK_READONLY, NULL) != DD_OK) {
		target->Release();
		return;
	}
	sprintf(name, "test%02d.%05d.bmp", zone, frame);
	out = fopen(name, "wb");
	if (out && surface.ddpfPixelFormat.dwRGBBitCount == 32) {
		memset(&file, 0, sizeof(file));
		memset(&info, 0, sizeof(info));
		info.biSize = sizeof(info);
		info.biWidth = (LONG) surface.dwWidth;
		info.biHeight = (LONG) surface.dwHeight;
		info.biPlanes = 1;
		info.biBitCount = 32;
		file.bfType = 0x4d42;
		file.bfOffBits = sizeof(file) + sizeof(info);
		file.bfSize = file.bfOffBits + surface.dwWidth * surface.dwHeight * 4;
		fwrite(&file, sizeof(file), 1, out);
		fwrite(&info, sizeof(info), 1, out);
		for (y = (int) (surface.dwHeight - 1); y >= 0; y--)
			fwrite((char*) surface.lpSurface + y * surface.lPitch, 4, surface.dwWidth, out);
	}
	if (out)
		fclose(out);
	target->Unlock(NULL);
	target->Release();
}

// Writes the places that led to the number: most come through one helper. Both programs keep the frame pointers.
void TestModeRandom(void* const* caller)
{
	if (traceRandom)
		fprintf(trace, "  random %08x for %p %p\n", g_randomState, caller[1], ((void* const*) caller[0])[1]);
}

static void FindRandomEvent()
{
	int i;

	traceRandom = 0;
	for (i = 0; i < numEvents; i++) {
		if (!strcmp(events[i].what, "random") && events[i].zone == zone && events[i].frame == frame)
			traceRandom = 1;
	}
}

// What the parts of the program before took from the random numbers does not matter for this zone.
void TestModeZone()
{
	if (!testing)
		return;
	zone++;
	frame = 0;
	extra = 0;
	srand((unsigned int) zone);
	FindRandomEvent();
}

int TestModeFrame()
{
	static int before[NUM_VARIABLES];
	static unsigned int control;
	int show = 0;
	int i;

	if (!testing)
		return 1;
	if (FpuControl() != control)
		fprintf(trace, "  FPU control %04x\n", control = FpuControl());
	fprintf(trace, "%d.%d vars %08x objects %d %08x", zone, frame, Hash(2166136261u, g_unk0x00896c90, NUM_VARIABLES * sizeof(int)), g_unk0x00975e40, HashObjects());
	if (g_unk0x009ccb00)
		fprintf(trace, " player %.4s %.3f %.3f %.3f", g_unk0x009ccb00->unk0x00, (double) g_unk0x009ccb00->unk0x0c.x, (double) g_unk0x009ccb00->unk0x0c.y,
			(double) g_unk0x009ccb00->unk0x0c.z);
	fprintf(trace, " random %08x\n", g_randomState);
	for (i = 0; i < NUM_VARIABLES; i++) {
		if (g_unk0x00896c90[i] != before[i])
			fprintf(trace, "  variable %d: %d\n", i, g_unk0x00896c90[i]);
		before[i] = g_unk0x00896c90[i];
	}
	fflush(trace);
	for (i = 0; i < numEvents; i++) {
		// A picture in between also needs the frame before.
		if (wantedBetween >= 0 && events[i].zone == zone && events[i].frame == frame + 1 && !strcmp(events[i].what, "picture"))
			show = 1;
		if (events[i].zone != zone || events[i].frame != frame)
			continue;
		if (!strcmp(events[i].what, "picture")) {
			SavePicture();
			show = 1;
		} else if (!strcmp(events[i].what, "dump"))
			DumpObjects();
		else if (!strcmp(events[i].what, "scene"))
			DumpScene();
		else if (!strcmp(events[i].what, "set"))
			g_unk0x00896c90[events[i].right] = events[i].down;
		else if (!strcmp(events[i].what, "place") && g_unk0x009ccb00) {
			g_unk0x009ccb00->unk0x0c.x = events[i].place[0];
			g_unk0x009ccb00->unk0x0c.y = events[i].place[1];
			g_unk0x009ccb00->unk0x0c.z = events[i].place[2];
		}
#ifndef PROBE
		else if (!strcmp(events[i].what, "story"))
			FUN_00404ba7(events[i].right);
#endif
		else if (!strcmp(events[i].what, "quit")) {
			fprintf(trace, "end\n");
			fclose(trace);
			// Not exit: tidying up is not what is tested here, and sometimes hangs in Wine.
			TerminateProcess(GetCurrentProcess(), 0);
		}
	}
	frame++;
	waits = 0;
	FindRandomEvent();
	return show;
}
