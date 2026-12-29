// Tests src/platform/sdl/File.cpp without the game, in a new folder that is the current one. tools/filetest.sh starts it.
#include <stdio.h>
#include <string.h>

#include "Platform.h"

static int failed;

static void Check(int right, const char* what)
{
	printf("%s: %s\n", right ? "ok" : "WRONG", what);
	failed |= !right;
}

static int Contains(const char* name, const char* text)
{
	char line[64] = "";
	FILE* file = PlatformOpen(name, "rb");

	if (!file)
		return 0;
	fgets(line, sizeof(line), file);
	fclose(file);
	return !strcmp(line, text);
}

static void Write(const char* name, const char* text)
{
	FILE* file = PlatformOpen(name, "wb");

	Check(file != NULL, name);
	if (file) {
		fputs(text, file);
		fclose(file);
	}
}

// The script has made _data/Sounds/Speech/One.WAV with the text one, and some files in _data/fx.
int main()
{
	struct PlatformSearch* search;
	const char* name;
	char names[256] = "";

	Check(Contains("_data/Sounds/Speech/One.WAV", "one"), "the exact name");
	Check(Contains("_DATA\\sounds\\SPEECH\\one.wav", "one"), "other case and \\");
	Check(Contains("_Data\\sounds//speech\\ONE.wav", "one"), "two separators");
	Check(Contains("_data\\..\\_DATA\\Sounds\\speech\\one.wav", "one"), "..");
	Check(PlatformExists("_Data\\SOUNDS"), "a folder exists");
	Check(PlatformExists("_Data\\SOUNDS\\"), "a folder with \\ behind it exists");
	Check(!PlatformExists("_data\\sounds\\two.wav"), "a missing file");
	Check(!PlatformExists("_data\\nothing\\two.wav"), "a missing folder");
	Check(!PlatformExists("_data\\sounds\\speech\\one.wa"), "the beginning of a name");
	Check(!PlatformExists(""), "no name");
	Check(!PlatformOpen("_data\\nothing\\new.txt", "wb"), "no new file in a missing folder");
	Write("_DATA\\New.Txt", "new");
	Check(Contains("_data/new.txt", "new"), "a new file");
	Write("_data\\NEW.TXT", "again");
	Check(Contains("_data/New.Txt", "again"), "the same file, not a second one");
	Write("Game.log", "log");
	search = PlatformStartSearch("_DATA\\FX\\", "app");
	while ((name = PlatformNextFile(search))) {
		strcat(names, name);
		strcat(names, " ");
	}
	PlatformEndSearch(search);
	Check(!strcmp(names, "a.app B.APP c.app "), "search, sorted");
	search = PlatformStartSearch("_data\\nothing\\", "app");
	Check(!PlatformNextFile(search), "search in a missing folder");
	PlatformEndSearch(search);
	return failed;
}
