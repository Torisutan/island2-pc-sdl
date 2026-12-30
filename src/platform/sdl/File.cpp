// Files. The game names them as Windows does: with \ or / between the folders, and without regard to upper and lower case.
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

#define MAX_NAME 1024

struct Lookup {
	const char* wanted;
	char* found;
};

static SDL_EnumerationResult SDLCALL SameName(void* data, const char*, const char* name)
{
	struct Lookup* lookup = (struct Lookup*) data;

	if (SDL_strcasecmp(name, lookup->wanted))
		return SDL_ENUM_CONTINUE;
	// As long as the wanted name, but for special letters.
	if (strlen(name) == strlen(lookup->wanted))
		strcpy(lookup->found, name);
	return SDL_ENUM_SUCCESS;
}

// Changes the name to that of a file which is there and differs only in upper and lower case. What is not there keeps the name it was asked for,
// so that it can be made. Returns 0 if a folder on the way is missing or the name is too long.
static int FindName(char* path, const char* name)
{
	int length = (int) strlen(name);
	char* part = path;
	char* end;
	char separator;
	int i;

	if (length >= MAX_NAME)
		return 0;
	for (i = 0; i <= length; i++)
		path[i] = name[i] == '\\' ? '/' : name[i];
	if (SDL_GetPathInfo(path, NULL))
		return 1;
	while (*part == '/')
		part++;
	for (;; part = end + 1) {
		end = part + strcspn(part, "/");
		separator = *end;
		*end = 0;
		if (*part && !SDL_GetPathInfo(path, NULL)) {
			struct Lookup lookup;
			char wanted[MAX_NAME];
			char first = *part;

			strcpy(wanted, part);
			lookup.wanted = wanted;
			lookup.found = part;
			*part = 0;
			// SDL adds a / to the folder itself.
			SDL_EnumerateDirectory(part == path ? "." : path, SameName, &lookup);
			if (!*part)
				*part = first;
			if (separator && !SDL_GetPathInfo(path, NULL))
				return 0;
		}
		*end = separator;
		if (!separator)
			return 1;
	}
}

FILE* PlatformOpen(const char* name, const char* mode)
{
#ifdef _WIN32
	return fopen(name, mode);
#else
	char path[MAX_NAME];

	return FindName(path, name) ? fopen(path, mode) : NULL;
#endif
}

int PlatformExists(const char* name)
{
	char path[MAX_NAME];

	return FindName(path, name) && SDL_GetPathInfo(path, NULL);
}

FILE* PlatformOpenUserFile(const char* name, const char* mode)
{
	char path[MAX_NAME];
	char* folder = SDL_GetPrefPath(NULL, "island2-pc-sdl");
	FILE* file = NULL;

	if (folder && snprintf(path, sizeof(path), "%s%s", folder, name) < (int) sizeof(path))
		file = fopen(path, mode);
	SDL_free(folder);
	return file;
}

struct PlatformSearch {
	char** names;
	int count;
	int next;
};

static int SDLCALL CompareNames(const void* a, const void* b)
{
	return SDL_strcasecmp(*(char* const*) a, *(char* const*) b);
}

struct PlatformSearch* PlatformStartSearch(const char* folder, const char* extension)
{
	struct PlatformSearch* search = (struct PlatformSearch*) calloc(1, sizeof(struct PlatformSearch));
	char path[MAX_NAME];
	char pattern[32];

	snprintf(pattern, sizeof(pattern), "*.%s", extension);
	if (search && FindName(path, folder)) {
		search->names = SDL_GlobDirectory(path, pattern, SDL_GLOB_CASEINSENSITIVE, &search->count);
		// Linux gives them in any order, but the game numbers what it reads.
		if (search->names)
			SDL_qsort(search->names, (size_t) search->count, sizeof(char*), CompareNames);
		else
			search->count = 0;
	}
	return search;
}

const char* PlatformNextFile(struct PlatformSearch* search)
{
	while (search && search->next < search->count) {
		const char* name = search->names[search->next++];

		// SDL looks into the folders in this one too.
		if (!strchr(name, '/') && !strchr(name, '\\'))
			return name;
	}
	return NULL;
}

void PlatformEndSearch(struct PlatformSearch* search)
{
	if (search)
		SDL_free(search->names);
	free(search);
}

void PlatformEnterGameFolder()
{
	const char* folder = SDL_GetBasePath();

	if (!folder)
		return;
#ifdef _WIN32
	Uint16* wide = (Uint16*) (void*) SDL_iconv_string("UTF-16LE", "UTF-8", folder, strlen(folder) + 1);

	if (wide)
		_wchdir((const wchar_t*) wide);
	SDL_free(wide);
#else
	if (chdir(folder))
		SDL_Log("cannot enter %s", folder);
#endif
}
