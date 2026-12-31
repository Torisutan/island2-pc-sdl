// Finds the folder of the game, before anything else is read or written.
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#include <wchar.h>
#else
#include <unistd.h>
#endif

#include "Platform.h"

#define A_FILE_OF_THE_GAME "_data\\BrickMorph.bob"
// The room that the game has for its options.
#define MAX_OPTIONS 256

// The name is in UTF-8, as SDL gives it.
static int Enter(const char* folder)
{
#ifdef _WIN32
	wchar_t* wide = (wchar_t*) (void*) SDL_iconv_string("UTF-16LE", "UTF-8", folder, strlen(folder) + 1);
	int done = wide && !_wchdir(wide);

	SDL_free(wide);
	return done;
#else
	return !chdir(folder);
#endif
}

static int IsGameFolder(const char* folder)
{
	return Enter(folder) && PlatformExists(A_FILE_OF_THE_GAME);
}

// Takes an option such as /game:<folder> out of the others. A folder with spaces stands in quotes: "/game:C:\My Games" or /game:"C:\My Games".
static char* TakeOption(char* commandLine, const char* option)
{
	char* start = commandLine;
	char* from;
	char* to;
	char* folder;
	int quoted;

	for (;; start++) {
		start = strchr(start, '/');
		if (!start)
			return NULL;
		if (!SDL_strncasecmp(start, option, strlen(option)) && (start == commandLine || strchr(" \t\"", start[-1])))
			break;
	}
	from = start + strlen(option);
	quoted = start > commandLine && start[-1] == '"';
	if (quoted)
		start--;
	else if (*from == '"') {
		quoted = 1;
		from++;
	}
	to = from + strcspn(from, quoted ? "\"" : " \t");
#ifdef _WIN32
	// WinMain gets its options in the code page of the system.
	{
		char* wide = (char*) malloc((size_t) (to - from) * sizeof(wchar_t) + sizeof(wchar_t));
		size_t length = 0;

		if (!wide)
			return NULL;
		for (const char* p = from; p < to;) {
			wchar_t letter = 0;
			int size = mbtowc(&letter, p, (size_t) (to - p));

			if (size <= 0) {
				letter = (wchar_t) (unsigned char) *p;
				size = 1;
			}
			memcpy(wide + length, &letter, sizeof(letter));
			length += sizeof(letter);
			p += size;
		}
		memset(wide + length, 0, sizeof(wchar_t));
		folder = SDL_iconv_string("UTF-8", "UTF-16LE", wide, length + sizeof(wchar_t));
		free(wide);
	}
#else
	folder = SDL_strndup(from, (size_t) (to - from));
#endif
	if (quoted && *to)
		to++;
	memmove(start, to, strlen(to) + 1);
	return folder;
}

// The folder for what the game writes: that of the option, or that of RecompLauncher. Returns 0 if there is none.
static int UseDataFolder(const char* option, const char* before)
{
	const char* folder = option ? option : SDL_getenv("RECOMPLAUNCHER_DATA");
	char* whole = NULL;
	char text[2048];

	if (!folder || (!option && !*folder))
		return 0;
	// The current folder becomes another one.
	if (before && *folder && *folder != '/' && *folder != '\\' && folder[1] != ':') {
		SDL_asprintf(&whole, "%s%s", before, folder);
		folder = whole;
	}
	if (!folder || !PlatformSetDataFolder(folder)) {
		snprintf(text, sizeof(text), "This folder for saved games and settings cannot be used:\n%s", folder ? folder : "");
		PlatformFail(text);
	}
	SDL_free(whole);
	return 1;
}

// A part of our folder in the documents, or NULL.
static char* InDocuments(const char* part)
{
	char* folder = NULL;
#ifndef ISLAND2_DIRECTX
	const char* documents = SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS);

	if (IsTestMode())
		return NULL;
	if (!documents)
		documents = SDL_GetUserFolder(SDL_FOLDER_HOME);
	if (documents && SDL_asprintf(&folder, "%sGames/LEGO Island 2%s", documents, part) < 0)
		folder = NULL;
#else
	(void) part;
#endif
	return folder;
}

// Otherwise it is one in the documents, beside that of racers2-pc-sdl. A test, and the program with DirectX that others are compared with, use the places of the
// original; so does everybody else if the folder cannot be made.
static void UseDocuments()
{
	char* folder = InDocuments("");

	if (folder)
		PlatformSetDataFolder(folder);
	SDL_free(folder);
}

// A package of the system cannot be beside the game. For that the game, or a link to it, can be in the folder Game there.
static int IsInDocuments()
{
	char* folder = InDocuments("/Game");
	int found = folder && IsGameFolder(folder);

	SDL_free(folder);
	return found;
}

void PlatformEnterGameFolder(char* commandLine)
{
	char* option = TakeOption(commandLine, "/game:");
	char* data = TakeOption(commandLine, "/data:");
	const char* image = SDL_getenv("APPIMAGE");
	const char* program = SDL_GetBasePath();
	char* before = SDL_GetCurrentDirectory();
	char text[2048];
	int hasData;

	// A test shows no messages that somebody would have to close.
	if (strstr(commandLine, "/test:"))
		SetTestMode();
	hasData = UseDataFolder(data, before);
	if (strlen(commandLine) >= MAX_OPTIONS)
		PlatformFail("There are too many options.");
	if (option) {
		if (!IsGameFolder(option)) {
			snprintf(text, sizeof(text), "This is not the folder of LEGO Island 2, it has no _data/BrickMorph.bob:\n%s", option);
			PlatformFailWith(text, PLATFORM_NO_GAME);
		}
	}
	else {
		int found = 0;

		// An AppImage shows its content as a folder of its own; the game is beside the file.
		if (image && strrchr(image, '/')) {
			char* beside = SDL_strndup(image, (size_t) (strrchr(image, '/') - image + 1));

			found = beside && IsGameFolder(beside);
			SDL_free(beside);
		}
		if (!found && !(program && IsGameFolder(program)) && !(before && IsGameFolder(before)) && !IsInDocuments()) {
			snprintf(text, sizeof(text),
				"The files of LEGO Island 2 are missing. Put this program into the folder of the installed game, the one with the folder _data, "
				"put the game or a link to it into Documents/Games/LEGO Island 2/Game, or start the program with the option\n/game:<folder>");
			PlatformFailWith(text, PLATFORM_NO_GAME);
		}
	}
	if (!hasData)
		UseDocuments();
	SDL_free(option);
	SDL_free(data);
	SDL_free(before);
}
