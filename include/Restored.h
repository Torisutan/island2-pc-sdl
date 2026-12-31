#ifndef ISLAND2_RESTORED_H
#define ISLAND2_RESTORED_H

// Texts and speech of the game files that the original never uses. Nothing here does anything if PlatformRestores says no.
struct sUnk00421226;

// Shows a text of a zone for some steps, 30 are a second. A new one takes the place of the old one.
void RestoredMessage(struct sUnk00421226* texts, int font, const char* key, int y, int steps);
// Says one of the lines if nobody speaks and the last one of these was a while ago.
void RestoredSay(struct sUnk00421226* texts, const char* const* keys, int count);
// The same with lines of a file that no zone loads.
void RestoredSayFrom(const char* file, const char* const* keys, int count);
// Says the lines one after the other, the first one as soon as nobody speaks.
void RestoredTalk(struct sUnk00421226* texts, const char* const* keys, int count);

// For FUN_0041dd01, FUN_0041dd4e and FUN_0041ddd0.
int RestoredSpeaks();
void RestoredStep();
void RestoredStop();

#endif
