#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "FileLayout.h"
#include "Platform.h"
#include "notset.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "SDSplit.h"
#include "ms/Main/c_hdrs/unk00404210.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sdlib\\c_src\\PCDBG_File.c"

// Reads files from packed archives. Entries are marked "FILE" or "DIRY"; an open file in an archive has the mark "BOBF".

struct sUnk0041ca44 {
	int unk0x00;                       // mark
	int unk0x04;                       // size of the file, or number of entries in the directory
	union {
		int unk0x08;                   // position of the file
		struct sUnk0041ca44* entries;  // of the directory
	};
	char* unk0x0c;                     // name
};

struct sUnk0041c50d {
	struct sUnk0041ca44* unk0x00;
	int unk0x04;
	char* unk0x08;
	int unk0x0c;
	FILE* unk0x10;
	struct sUnk0041c50d* unk0x14;
	char* unk0x18[32];
	int unk0x98;
};

struct sUnk0041c8f5 {
	int unk0x00;
	int unk0x04;
	struct sUnk0041ca44* unk0x08;
	struct sUnk0041c50d* unk0x0c;
};

struct sUnk0041caf4 {
	struct sUnk0041ca44* unk0x00;
	char unk0x04[32];
	int unk0x24;
	struct sUnk0041c50d* unk0x28;
};

struct sUnk0041db33 {
	FILE* unk0x00;
	int unk0x04;
	int unk0x08;
	char unk0x0c[128];
	struct sUnk0041db33* unk0x8c;
};

// GLOBAL: ISLAND2 0x0089dfdc
int g_unk0x0089dfdc = 1;
// GLOBAL: ISLAND2 0x009ccc10
int g_unk0x009ccc10;
// GLOBAL: ISLAND2 0x009ccc14
int g_unk0x009ccc14;
// GLOBAL: ISLAND2 0x009ccc18
int g_unk0x009ccc18;
// GLOBAL: ISLAND2 0x009ccc1c
unsigned char g_unk0x009ccc1c;
// GLOBAL: ISLAND2 0x009ccc20
struct sUnk0041c50d* g_unk0x009ccc20;
// GLOBAL: ISLAND2 0x009ccc24
struct sUnk0041c8f5* g_unk0x009ccc24;
// GLOBAL: ISLAND2 0x009ccc28
struct sUnk0041db33* g_unk0x009ccc28;

// FUNCTION: ISLAND2 0x0041c500
void FUN_0041c500(int a)
{
	g_unk0x0089dfdc = a;
}

// At its end the directory of an archive says where its entries and their names are. In the file an entry has the position of its name.
#define ENTRY_SIZE 16

static const struct FilePart entryParts[] = {
	FILE_PART(0, struct sUnk0041ca44, unk0x00),
	FILE_POINTER(0x08, struct sUnk0041ca44, entries),
	FILE_POINTER(0x0c, struct sUnk0041ca44, unk0x0c)
};

// FUNCTION: ISLAND2 0x0041c50d
intptr_t FUN_0041c50d(const char* a)
{
	struct sUnk0041c50d* arc = (struct sUnk0041c50d*) FUN_0041c028(sizeof(struct sUnk0041c50d), g_unk0x0089dfdc, FILE_NAME, 84);
	FILE* f;
	int i;
	int entries, names;
	char data[ENTRY_SIZE];
	char name[256];

	if (!g_unk0x009ccc1c) {
		memcpy(&g_unk0x009ccc14, "FILE", 4);
		memcpy(&g_unk0x009ccc18, "DIRY", 4);
		memcpy(&g_unk0x009ccc10, "BOBF", 4);
		g_unk0x009ccc1c = 1;
	}
	if (!arc)
		return NOT_SET;
	arc->unk0x10 = PlatformOpen(a, "rb");
	if (!arc->unk0x10) {
		FUN_0041c050(arc);
		return NOT_SET;
	}
	strcpy(name, a);
	i = strlen(name);
	name[i - 1] = 'd';
	f = PlatformOpen(name, "rb");
	if (!f) {
		fclose(arc->unk0x10);
		FUN_0041c050(arc);
		return NOT_SET;
	}
	fseek(f, -16, SEEK_END);
	fread(&entries, 4, 1, f);
	fread(&arc->unk0x04, 4, 1, f);
	fread(&names, 4, 1, f);
	fread(&arc->unk0x0c, 4, 1, f);
	fseek(f, names, SEEK_SET);
	arc->unk0x08 = (char*) FUN_0041c028(arc->unk0x0c, g_unk0x0089dfdc, FILE_NAME, 122);
	fread(arc->unk0x08, 1, arc->unk0x0c, f);
	fseek(f, entries, SEEK_SET);
	arc->unk0x00 = (struct sUnk0041ca44*) FUN_0041c028(arc->unk0x04 * sizeof(struct sUnk0041ca44), g_unk0x0089dfdc, FILE_NAME, 127);
	for (i = 0; i < arc->unk0x04; i++) {
		fread(data, ENTRY_SIZE, 1, f);
		ReadLayout(&arc->unk0x00[i], data, ENTRY_SIZE, entryParts, PART_COUNT(entryParts));
	}
	fclose(f);
	for (i = 0; i < arc->unk0x04; i++) {
		if (arc->unk0x00[i].unk0x00 == g_unk0x009ccc14)
			arc->unk0x00[i].unk0x0c = arc->unk0x08 + (intptr_t) arc->unk0x00[i].unk0x0c;
		else if (arc->unk0x00[i].unk0x00 == g_unk0x009ccc18) {
			arc->unk0x00[i].entries = arc->unk0x00 + arc->unk0x00[i].unk0x08;
			arc->unk0x00[i].unk0x0c = arc->unk0x08 + (intptr_t) arc->unk0x00[i].unk0x0c;
		}
		else {
			FUN_0041c050(arc->unk0x08);
			FUN_0041c050(arc->unk0x00);
			FUN_0041c050(arc);
			return NOT_SET;
		}
	}
	FUN_00420620(arc->unk0x08, arc->unk0x18, &arc->unk0x98, "\\/");
	arc->unk0x14 = g_unk0x009ccc20;
	g_unk0x009ccc20 = arc;
	return (intptr_t) arc;
}

// FUNCTION: ISLAND2 0x0041c84a
void FUN_0041c84a(intptr_t a)
{
	struct sUnk0041c50d* prev = g_unk0x009ccc20;
	struct sUnk0041c50d* arc = (struct sUnk0041c50d*) a;

	if (!a)
		return;
	if (a == NOT_SET)
		return;
	if (g_unk0x009ccc20 == arc)
		g_unk0x009ccc20 = arc->unk0x14;
	else {
		for (prev = g_unk0x009ccc20; prev->unk0x14; prev = prev->unk0x14) {
			if (prev->unk0x14 == arc)
				break;
		}
	}
	fclose(arc->unk0x10);
	FUN_0041c050(arc->unk0x08);
	FUN_0041c050(arc->unk0x00);
	FUN_0041c050(arc);
}

// FUNCTION: ISLAND2 0x0041c8f5
struct sUnk0041c8f5* FUN_0041c8f5(struct sUnk0041c50d* arc, struct sUnk0041ca44* entry)
{
	struct sUnk0041c8f5* h = (struct sUnk0041c8f5*) FUN_0041c028(sizeof(struct sUnk0041c8f5), 1, FILE_NAME, 189);
	if (h) {
		h->unk0x0c = arc;
		h->unk0x08 = entry;
		h->unk0x04 = h->unk0x08->unk0x08;
		h->unk0x00 = g_unk0x009ccc10;
		if (g_unk0x009ccc24)
			g_unk0x009ccc24->unk0x04 = ftell(g_unk0x009ccc24->unk0x0c->unk0x10);
		g_unk0x009ccc24 = h;
		fseek(arc->unk0x10, h->unk0x04, SEEK_SET);
	}
	return h;
}

// FUNCTION: ISLAND2 0x0041c992
struct sUnk0041c8f5* FUN_0041c992(struct sUnk0041c50d* arc, struct sUnk0041ca44* entry, char** args, int argc, int count)
{
	struct sUnk0041c8f5* h;
	if (argc < 1)
		return 0;
	if (count < 1)
		return 0;
	if (!stricmp(entry->unk0x0c, args[0])) {
		if (entry->unk0x00 == g_unk0x009ccc14)
			return FUN_0041c8f5(arc, entry);
		h = FUN_0041c992(arc, entry->entries, args + 1, argc - 1, entry->unk0x04);
		if (h)
			return h;
	}
	return FUN_0041c992(arc, entry + 1, args, argc, count - 1);
}

// FUNCTION: ISLAND2 0x0041ca44
int FUN_0041ca44(struct sUnk0041c50d* arc, struct sUnk0041ca44* entry, char** args, int argc, int count)
{
	int res;
	if (argc < 1)
		return -1;
	if (count < 1)
		return -1;
	if (!stricmp(entry->unk0x0c, args[0])) {
		if (argc == 1)
			return 0;
		if (entry->unk0x00 == g_unk0x009ccc14)
			return -1;
		res = FUN_0041ca44(arc, entry->entries, args + 1, argc - 1, entry->unk0x04);
		if (!res)
			return 0;
	}
	return FUN_0041ca44(arc, entry + 1, args, argc, count - 1);
}

// FUNCTION: ISLAND2 0x0041caf4
struct sUnk0041caf4* FUN_0041caf4(struct sUnk0041ca44* entry, struct sUnk0041c50d* arc)
{
	struct sUnk0041caf4* find = (struct sUnk0041caf4*) FUN_0041c028(sizeof(struct sUnk0041caf4), 1, FILE_NAME, 263);
	find->unk0x28 = arc;
	find->unk0x24 = 0;
	find->unk0x00 = entry;
	return find;
}

// FUNCTION: ISLAND2 0x0041cb33
struct sUnk0041caf4* FUN_0041cb33(struct sUnk0041c50d* arc, struct sUnk0041ca44* entry, char** args, int argc, int count)
{
	struct sUnk0041caf4* find;
	if (argc < 1)
		return 0;
	if (count < 1)
		return 0;
	if (!stricmp(entry->unk0x0c, args[0])) {
		if (entry->unk0x00 == g_unk0x009ccc14)
			return 0;
		if (argc == 1)
			return FUN_0041caf4(entry, arc);
		find = FUN_0041cb33(arc, entry->entries, args + 1, argc - 1, entry->unk0x04);
		if (find)
			return find;
	}
	return FUN_0041cb33(arc, entry + 1, args, argc, count - 1);
}

// The program names the folder of its texts "English". In editions for other languages that folder is "Data", and so it is in their programs.
// Writes the other name and returns 1 if there is one.
static int OtherLanguage(char* out, const char* name)
{
	static const char english[] = "english";
	const int length = sizeof(english) - 1;
	const char* p;

	for (p = name; *p; p++) {
		if ((*p == '/' || *p == '\\') && !strnicmp(p + 1, english, length) && (p[1 + length] == '/' || p[1 + length] == '\\')) {
			sprintf(out, "%.*sData%s", (int) (p + 1 - name), name, p + 1 + length);
			return 1;
		}
	}
	return 0;
}

// For files that are not opened here: changes the name to the other folder if the file is only there.
void UseLanguageFolder(char* name)
{
	char other[256];

	if (!PlatformExists(name) && OtherLanguage(other, name) && PlatformExists(other))
		strcpy(name, other);
}

// Whether the game files are those of the edition that was decompiled. The programs of the editions differ in a few places.
int IsEnglishEdition()
{
	static int english = -1;
	char name[256];

	if (english < 0) {
		sprintf(name, "%ssounds/speech/English", g_unk0x00975d38);
		english = PlatformExists(name);
	}
	return english;
}

// FUNCTION: ISLAND2 0x0041cbef
FILE* FUN_0041cbef(const char* name, const char* mode)
{
	int pos = 0;
	struct sUnk0041c8f5* cur;
	FILE* fp;
	char fullpath[256];
	char* cwdparts[32];
	char buffer[256];
	int i;
	int ndirs;
	int argc;
	struct sUnk0041c50d* arc;
	char* args[32];

	if (!g_unk0x009ccc1c) {
		memcpy(&g_unk0x009ccc14, "FILE", 4);
		memcpy(&g_unk0x009ccc18, "DIRY", 4);
		memcpy(&g_unk0x009ccc10, "BOBF", 4);
		g_unk0x009ccc1c = 1;
	}
	fp = PlatformOpen(name, mode);
	if (fp)
		return fp;
	if (mode[0] != 'r' && mode[0] != 'R')
		return 0;
	if (mode[1] == '+')
		return 0;
	strcpy(buffer, g_unk0x00975d38);
	FUN_00420620(buffer, cwdparts, &ndirs, "\\/");
	ndirs--;
	strcpy(fullpath, name);
	FUN_00420620(fullpath, args, &argc, "\\/");
	if (args[0][1] == ':') {
		if (argc < ndirs)
			return 0;
		for (pos = 0; pos < ndirs; pos++) {
			if (stricmp(cwdparts[pos], args[pos]))
				return 0;
		}
	}
	for (arc = g_unk0x009ccc20; arc; arc = arc->unk0x14) {
		if (argc - pos <= arc->unk0x98)
			continue;
		for (i = 0; i < arc->unk0x98; i++) {
			if (stricmp(arc->unk0x18[i], args[pos + i]))
				break;
		}
		if (i == arc->unk0x98) {
			cur = FUN_0041c992(arc, arc->unk0x00->entries, &args[pos] + i, argc - pos - i, arc->unk0x00->unk0x04);
			if (cur)
				return (FILE*) cur;
		}
	}
	if (OtherLanguage(fullpath, name))
		return FUN_0041cbef(fullpath, mode);
	return 0;
}

// FUNCTION: ISLAND2 0x0041cec4
int FUN_0041cec4(char* name, int mode)
{
	int pos = 0;
	char fullpath[256];
	char* cwdparts[32];
	char buffer[256];
	int i;
	int res;
	int ndirs;
	int argc;
	struct sUnk0041c50d* arc;
	char* args[32];

	if (!g_unk0x009ccc1c) {
		memcpy(&g_unk0x009ccc14, "FILE", 4);
		memcpy(&g_unk0x009ccc18, "DIRY", 4);
		memcpy(&g_unk0x009ccc10, "BOBF", 4);
		g_unk0x009ccc1c = 1;
	}
	if (PlatformExists(name))
		return 0;
	strcpy(buffer, g_unk0x00975d38);
	FUN_00420620(buffer, cwdparts, &ndirs, "\\/");
	ndirs--;
	strcpy(fullpath, name);
	FUN_00420620(fullpath, args, &argc, "\\/");
	if (args[0][1] == ':') {
		if (argc < ndirs)
			return -1;
		for (pos = 0; pos < ndirs; pos++) {
			if (stricmp(cwdparts[pos], args[pos]))
				return -1;
		}
	}
	for (arc = g_unk0x009ccc20; arc; arc = arc->unk0x14) {
		if (argc - pos < arc->unk0x98)
			continue;
		for (i = 0; i < arc->unk0x98; i++) {
			if (stricmp(arc->unk0x18[i], args[pos + i]))
				break;
		}
		if (argc - pos == arc->unk0x98)
			return 0;
		if (i == arc->unk0x98) {
			res = FUN_0041ca44(arc, arc->unk0x00->entries, &args[pos] + i, argc - pos - i, arc->unk0x00->unk0x04);
			if (!res)
				return res;
		}
	}
	if (OtherLanguage(fullpath, name))
		return FUN_0041cec4(fullpath, mode);
	return -1;
}

// FUNCTION: ISLAND2 0x0041d19a
intptr_t FUN_0041d19a(intptr_t a, char* name)
{
	struct sUnk0041caf4* p = (struct sUnk0041caf4*) a;
	int i;
	if (!a)
		return 0;
	for (i = p->unk0x24; i < p->unk0x00->unk0x04; i++) {
		if (!stricmp(p->unk0x00->entries[i].unk0x0c + strlen(p->unk0x00->entries[i].unk0x0c) - strlen(p->unk0x04), p->unk0x04)) {
			p->unk0x24 = i + 1;
			strcpy(name, p->unk0x00->entries[i].unk0x0c);
			return a;
		}
	}
	FUN_0041c050(p);
	return 0;
}

// FUNCTION: ISLAND2 0x0041d281
intptr_t FUN_0041d281(char* name, const char* extension, char* c)
{
	int pos = 0;
	char fullpath[256];
	char* cwdparts[32];
	char buffer[256];
	int i;
	struct sUnk0041caf4* find;
	int ndirs;
	int argc;
	struct sUnk0041c50d* arc;
	char* args[32];

	if (!g_unk0x009ccc1c) {
		memcpy(&g_unk0x009ccc14, "FILE", 4);
		memcpy(&g_unk0x009ccc18, "DIRY", 4);
		memcpy(&g_unk0x009ccc10, "BOBF", 4);
		g_unk0x009ccc1c = 1;
	}
	strcpy(buffer, g_unk0x00975d38);
	FUN_00420620(buffer, cwdparts, &ndirs, "\\/");
	ndirs--;
	strcpy(fullpath, name);
	FUN_00420620(fullpath, args, &argc, "\\/");
	if (args[0][1] == ':') {
		if (argc < ndirs)
			return 0;
		for (pos = 0; pos < ndirs; pos++) {
			if (stricmp(cwdparts[pos], args[pos]))
				return 0;
		}
	}
	for (arc = g_unk0x009ccc20; arc; arc = arc->unk0x14) {
		if (argc - pos < arc->unk0x98)
			continue;
		for (i = 0; i < arc->unk0x98; i++) {
			if (stricmp(arc->unk0x18[i], args[pos + i]))
				break;
		}
		if (argc - pos == arc->unk0x98)
			return 0;
		if (i == arc->unk0x98) {
			find = FUN_0041cb33(arc, arc->unk0x00->entries, &args[pos] + i, argc - pos - i, arc->unk0x00->unk0x04);
			if (find) {
				strcpy(find->unk0x04, extension);
				return FUN_0041d19a((intptr_t) find, c);
			}
		}
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0041d544
void FUN_0041d544(FILE* fp)
{
	struct sUnk0041c8f5* h = (struct sUnk0041c8f5*) fp;
	if (!fp)
		return;
	if (h->unk0x00 != g_unk0x009ccc10) {
		fclose(fp);
		return;
	}
	if (g_unk0x009ccc24)
		g_unk0x009ccc24->unk0x04 = ftell(g_unk0x009ccc24->unk0x0c->unk0x10);
	if (g_unk0x009ccc24 == h)
		g_unk0x009ccc24 = 0;
	FUN_0041c050(h);
}

// FUNCTION: ISLAND2 0x0041d5bd
FILE* FUN_0041d5bd(FILE* fp)
{
	struct sUnk0041c8f5* h = (struct sUnk0041c8f5*) fp;
	if (!fp || h->unk0x00 != g_unk0x009ccc10)
		return fp;
	if (g_unk0x009ccc24)
		g_unk0x009ccc24->unk0x04 = ftell(g_unk0x009ccc24->unk0x0c->unk0x10);
	if (g_unk0x009ccc24 != h)
		g_unk0x009ccc24 = h;
	fseek(h->unk0x0c->unk0x10, h->unk0x04, SEEK_SET);
	return h->unk0x0c->unk0x10;
}

// FUNCTION: ISLAND2 0x0041d640
size_t FUN_0041d640(void* b, size_t size, size_t count, FILE* fp)
{
	int left;
	int nRead;
	struct sUnk0041c8f5* h = (struct sUnk0041c8f5*) fp;
	if (!fp || h->unk0x00 != g_unk0x009ccc10)
		return fread(b, size, count, fp);
	if (g_unk0x009ccc24)
		g_unk0x009ccc24->unk0x04 = ftell(g_unk0x009ccc24->unk0x0c->unk0x10);
	if (g_unk0x009ccc24 != h)
		g_unk0x009ccc24 = h;
	left = h->unk0x08->unk0x08 + h->unk0x08->unk0x04 - h->unk0x04;
	if (size > (size_t) left)
		return 0;
	while (size * count > (size_t) left)
		count--;
	fseek(h->unk0x0c->unk0x10, h->unk0x04, SEEK_SET);
	nRead = fread(b, size, count, h->unk0x0c->unk0x10);
	h->unk0x04 = ftell(h->unk0x0c->unk0x10);
	return nRead;
}

// FUNCTION: ISLAND2 0x0041d74f
int FUN_0041d74f(struct sUnk0041c8f5* h)
{
	int c = fgetc(h->unk0x0c->unk0x10);
	if (c == EOF)
		return c;
	if (h->unk0x04 + 1 > h->unk0x08->unk0x08 + h->unk0x08->unk0x04)
		return EOF;
	h->unk0x04++;
	return c;
}

// FUNCTION: ISLAND2 0x0041d7ad
int FUN_0041d7ad(FILE* fp)
{
	struct sUnk0041c8f5* h = (struct sUnk0041c8f5*) fp;
	if (!fp || h->unk0x00 != g_unk0x009ccc10)
		return fgetc(fp);
	if (g_unk0x009ccc24)
		g_unk0x009ccc24->unk0x04 = ftell(g_unk0x009ccc24->unk0x0c->unk0x10);
	if (g_unk0x009ccc24 != h)
		g_unk0x009ccc24 = h;
	return FUN_0041d74f(h);
}

// FUNCTION: ISLAND2 0x0041d822
char* FUN_0041d822(char* string, int n, FILE* fp)
{
	int ch;
	int i;
	struct sUnk0041c8f5* h = (struct sUnk0041c8f5*) fp;
	if (!fp || h->unk0x00 != g_unk0x009ccc10)
		return fgets(string, n, fp);
	if (g_unk0x009ccc24)
		g_unk0x009ccc24->unk0x04 = ftell(g_unk0x009ccc24->unk0x0c->unk0x10);
	if (g_unk0x009ccc24 != h)
		g_unk0x009ccc24 = h;
	if (!string)
		return 0;
	for (i = 0; i < n; i++) {
		ch = FUN_0041d74f(h);
		if (ch == EOF) {
			if (i == 0)
				return 0;
			string[i] = 0;
			return string;
		}
		string[i] = ch;
	}
	string[i] = 0;
	return string;
}

// FUNCTION: ISLAND2 0x0041d901
long FUN_0041d901(FILE* fp)
{
	struct sUnk0041c8f5* h = (struct sUnk0041c8f5*) fp;
	if (!fp || h->unk0x00 != g_unk0x009ccc10)
		return ftell(fp);
	if (g_unk0x009ccc24)
		g_unk0x009ccc24->unk0x04 = ftell(g_unk0x009ccc24->unk0x0c->unk0x10);
	if (g_unk0x009ccc24 != h)
		g_unk0x009ccc24 = h;
	fseek(h->unk0x0c->unk0x10, h->unk0x04, SEEK_SET);
	return h->unk0x04 - h->unk0x08->unk0x08;
}

// FUNCTION: ISLAND2 0x0041d994
int FUN_0041d994(FILE* fp, long offset, int origin)
{
	struct sUnk0041c8f5* h = (struct sUnk0041c8f5*) fp;
	if (!fp || h->unk0x00 != g_unk0x009ccc10)
		return fseek(fp, offset, origin);
	if (g_unk0x009ccc24)
		g_unk0x009ccc24->unk0x04 = ftell(g_unk0x009ccc24->unk0x0c->unk0x10);
	if (g_unk0x009ccc24 != h)
		g_unk0x009ccc24 = h;
	switch (origin) {
	case SEEK_SET:
		return fseek(h->unk0x0c->unk0x10, h->unk0x08->unk0x08 + offset, SEEK_SET);
	case SEEK_CUR:
		return fseek(h->unk0x0c->unk0x10, h->unk0x04 + offset, SEEK_SET);
	case SEEK_END:
		return fseek(h->unk0x0c->unk0x10, h->unk0x08->unk0x08 + h->unk0x08->unk0x04 + offset, SEEK_SET);
	}
	return -1;
}

// FUNCTION: ISLAND2 0x0041da95
int FUN_0041da95(FILE* fp)
{
	struct sUnk0041c8f5* h = (struct sUnk0041c8f5*) fp;
	if (!fp || h->unk0x00 != g_unk0x009ccc10)
		return feof(fp);
	if (g_unk0x009ccc24)
		g_unk0x009ccc24->unk0x04 = ftell(g_unk0x009ccc24->unk0x0c->unk0x10);
	if (g_unk0x009ccc24 != h)
		g_unk0x009ccc24 = h;
	fseek(h->unk0x0c->unk0x10, h->unk0x04, SEEK_SET);
	return h->unk0x04 >= h->unk0x08->unk0x08 + h->unk0x08->unk0x04;
}

// FUNCTION: ISLAND2 0x0041db33
FILE* FUN_0041db33(const char* name, const char* mode, const char* file, int line)
{
	FILE* fp;
	char string[128];
	struct sUnk0041db33* p;

	fp = FUN_0041cbef(name, mode);
	if (!fp) {
		sprintf(string, "File not found: %s", name);
		return 0;
	}
	p = (struct sUnk0041db33*) malloc(sizeof(struct sUnk0041db33));
	p->unk0x00 = fp;
	p->unk0x08 = line;
	p->unk0x04 = 1;
	strcpy(p->unk0x0c, file);
	p->unk0x8c = g_unk0x009ccc28;
	g_unk0x009ccc28 = p;
	return fp;
}

// Evidence: the extra jmp of an empty branch, for a file that is closed already.
// FUNCTION: ISLAND2 0x0041dbd9
void FUN_0041dbd9(FILE* fp, const char* file, int line)
{
	int found = 0;
	struct sUnk0041db33* p;

	for (p = g_unk0x009ccc28; !found && p; p = p->unk0x8c) {
		if (p->unk0x00 == fp) {
			found = 1;
			if (!p->unk0x04) {
			}
			else {
				FUN_0041d544(p->unk0x00);
				p->unk0x04 = 0;
			}
		}
	}
	if (!found)
		FUN_0041d544(fp);
}

// Unproven: the empty if in the first loop. A test there is certain, what it reported was compiled out.
// FUNCTION: ISLAND2 0x0041dc54
void FUN_0041dc54()
{
	struct sUnk0041db33* p;
	struct sUnk0041db33* next;

	for (p = g_unk0x009ccc28; p; p = p->unk0x8c) {
		if (p->unk0x04) {
		}
	}
	p = g_unk0x009ccc28;
	while (p) {
		next = p->unk0x8c;
		free(p);
		p = next;
	}
	g_unk0x009ccc28 = 0;
}
