#ifndef PLATFORM_H
#define PLATFORM_H

// What the game takes from outside: the time, the seed of its random numbers, the keys; and the end of its frames.
// In test mode (/test:<script>, see docs/TESTING.md) all of it is fixed, so that two runs are the same.

// Milliseconds, like GetTickCount.
unsigned long PlatformTicks();
// A fine clock and its steps per second, like QueryPerformanceCounter.
long long PlatformCounter();
long long PlatformCounterFrequency();
int PlatformSeed();
void PlatformSleep(int milliseconds);

// The zone given with /zone:<number>, to start there and not in the main menu; or -1.
int PlatformStartZone();

// Reads /test:<script> and /zone:<number> from the command line. The other functions work without it.
void StartTestMode(const char* commandLine);
int IsTestMode();
// Sets the bytes of the keys that the script holds down, numbered as DirectInput does.
void TestModeKeys(unsigned char* keys);
// Speech, for which the story waits, lasts as many frames as its length says (in milliseconds). The status is one of Miles: 4 plays, 2 is at the end.
void TestModeStartStream(void* stream, int length);
int TestModeStreamStatus(void* stream);
// What the next random number comes from (src/platform/Random.cpp), and to call for each number, with the frame pointer of the caller.
extern unsigned int g_randomState;
void TestModeRandom(void* const* frame);
// To call when a zone starts.
void TestModeZone();
// To call before a finished frame is shown. Returns whether it has to be shown.
int TestModeFrame();

#endif
