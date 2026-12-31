#include <string.h>

#include "Platform.h"
#include "Restored.h"
#include "SDText.h"
#include "unk00411490.h"
#include "unk0041dcc0.h"

#define MAX_TALK 8
// Steps between two lines of RestoredSay.
#define PAUSE 150

static char message[128];
static int messageFont;
static int messageY;
static int messageSteps;

static int talk[MAX_TALK];
static char talkKeys[MAX_TALK][16];
static int numTalk;
static int speaks;
static int rest;
static int turn;
static int place = -1;

static int Number(struct sUnk00421226* texts, const char* key)
{
	int number;

	FUN_00421c4d(texts, key, &number);
	return number;
}

static void Speak(int number, const char* key)
{
	if (number < 0)
		return;
	FUN_0041dd01(number, -1);
	speaks = 1;
	TestModeNote("says", key);
}

void RestoredMessage(struct sUnk00421226* texts, int font, const char* key, int y, int steps)
{
	if (!PlatformRestores())
		return;
	// The text is in memory of the zone.
	strncpy(message, FUN_00421888(texts, key), sizeof(message) - 1);
	messageFont = font;
	messageY = y;
	messageSteps = steps;
	TestModeNote("shows", key);
}

void RestoredSay(struct sUnk00421226* texts, const char* const* keys, int count)
{
	const char* key;

	if (!PlatformRestores() || g_unk0x009ccc30 || g_unk0x009ccc34 || numTalk || rest)
		return;
	// In turn, as the random numbers of the game must stay the same.
	key = keys[turn++ % count];
	Speak(Number(texts, key), key);
	rest = PAUSE;
}

void RestoredSayFrom(const char* file, const char* const* keys, int count)
{
	struct sUnk00421226* texts;

	if (!PlatformRestores() || g_unk0x009ccc30 || g_unk0x009ccc34 || numTalk || rest)
		return;
	texts = FUN_00421226(file);
	if (!texts)
		return;
	RestoredSay(texts, keys, count);
	FUN_004216f7(texts);
}

void RestoredTalk(struct sUnk00421226* texts, const char* const* keys, int count)
{
	int i;

	if (!PlatformRestores())
		return;
	for (i = 0; i < count && numTalk < MAX_TALK; i++) {
		talk[numTalk] = Number(texts, keys[i]);
		strncpy(talkKeys[numTalk], keys[i], sizeof(talkKeys[0]) - 1);
		numTalk++;
	}
}

int RestoredSpeaks()
{
	return speaks;
}

void RestoredStop()
{
	numTalk = 0;
	speaks = 0;
}

void RestoredStep()
{
	int number;
	char key[16];

	if (!PlatformRestores())
		return;
	if (place != FUN_00411495(89)) {
		// The font and the texts of the last zone are gone.
		place = FUN_00411495(89);
		messageSteps = 0;
		numTalk = 0;
	}
	if (messageSteps > 0) {
		messageSteps--;
		FUN_00421cc4(0, messageFont, message, 1, 0, 320, (unsigned short) messageY, 36);
	}
	if (rest > 0)
		rest--;
	if (g_unk0x009ccc30 || g_unk0x009ccc34)
		return;
	speaks = 0;
	if (numTalk) {
		number = talk[0];
		strcpy(key, talkKeys[0]);
		numTalk--;
		memmove(talk, talk + 1, (size_t) numTalk * sizeof(talk[0]));
		memmove(talkKeys, talkKeys + 1, (size_t) numTalk * sizeof(talkKeys[0]));
		Speak(number, key);
	}
}
