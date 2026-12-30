#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <wctype.h>

#include "compiler.h"
#include "Convert.h"
#include "FileLayout.h"
#include "Manager.h"
#include "PCDBG_File.h"
#include "SDFile.h"
#include "SDMem2.h"
#include "SDSplit.h"
#include "TDict.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\COMMON\\CSM\\c_src\\Convert.c"

// Evidence: every command of FUN_0043ec96 stores the size and then writes with the same constant; a string has its length in front.
#define WRITE(handle, p, size) \
	g_unk0x05d3a400 = size; \
	FUN_00423dce(handle, p, size)

#define WRITE_STRING(handle, string) \
	g_unk0x05d3a400 = strlen(string) + 1; \
	FUN_00423dce(handle, &g_unk0x05d3a400, sizeof(int)); \
	FUN_00423dce(handle, string, g_unk0x05d3a400)

// Evidence: the fld and fstp of a plain copy in FUN_004407a2 show a macro with its value in parentheses.
#define AT_LEAST(a, b) ((a) < (b) ? (b) : (a))

// GLOBAL: ISLAND2 0x05d3a3f0
void* g_unk0x05d3a3f0;
// GLOBAL: ISLAND2 0x05d3a3f4
void* g_unk0x05d3a3f4;
// GLOBAL: ISLAND2 0x05d3a3f8
void* g_unk0x05d3a3f8;
// GLOBAL: ISLAND2 0x05d3a3fc
void* g_unk0x05d3a3fc;
// GLOBAL: ISLAND2 0x05d3a400
int g_unk0x05d3a400;
// GLOBAL: ISLAND2 0x05d3a404
int g_unk0x05d3a404;
// GLOBAL: ISLAND2 0x05d3a408
char g_unk0x05d3a408[256][80];
// GLOBAL: ISLAND2 0x05d3f408
void* g_unk0x05d3f408;
// GLOBAL: ISLAND2 0x05d3f40c
void* g_unk0x05d3f40c;
// GLOBAL: ISLAND2 0x05d3f410
void* g_unk0x05d3f410;
// GLOBAL: ISLAND2 0x05d3f414
char g_unk0x05d3f414[260];
// GLOBAL: ISLAND2 0x05d3f518
int g_unk0x05d3f518;

// The commands in a file: where their members are, and how large each kind is. The unions in MOVEPOSITION hold no pointer that comes from the file.
#define COMMAND struct sUnk0043e267
#define COMMAND_HEAD FILE_PART(0, COMMAND, unk0x00), FILE_POINTER(0x14, COMMAND, unk0x14)

static const struct FilePart plainCommand[] = {COMMAND_HEAD, FILE_PART(0x24, COMMAND, unk0x24)};
static const struct FilePart setCommand[] = {COMMAND_HEAD, FILE_PART(0x24, COMMAND, unk0x24Set), FILE_POINTER(0x28, COMMAND, unk0x24Set.unk0x04Actor)};
static const struct FilePart moveCommand[] = {COMMAND_HEAD, FILE_PART(0x24, COMMAND, unk0x24Move), FILE_POINTER(0x34, COMMAND, unk0x24Move.unk0x10),
	FILE_PART(0x38, COMMAND, unk0x24Move.unk0x14Waypoint)};
static const struct FilePart followCommand[] = {COMMAND_HEAD, FILE_POINTER(0x24, COMMAND, unk0x24Follow.unk0x00)};
static const struct FilePart textCommand[] = {COMMAND_HEAD, FILE_PART(0x24, COMMAND, unk0x24Text), FILE_POINTER(0x28, COMMAND, unk0x24Text.unk0x04)};
static const struct FilePart soundCommand[] = {COMMAND_HEAD, FILE_PART(0x24, COMMAND, unk0x24Sound), FILE_POINTER(0x30, COMMAND, unk0x24Sound.unk0x0cActor)};
static const struct FilePart attachCommand[] = {COMMAND_HEAD, FILE_POINTER(0x24, COMMAND, unk0x24Attach.unk0x00)};

#define PARTS(parts) parts, PART_COUNT(parts)

static const struct {
	int size;
	const struct FilePart* parts;
	int count;
} g_commands[] = {
	{0x28, PARTS(plainCommand)}, // SETVISIBILITY
	{0x30, PARTS(plainCommand)}, // SETANIM
	{0x3c, PARTS(textCommand)}, // SAYTEXT
	{0x38, PARTS(setCommand)}, // SETTARGET
	{0x70, PARTS(moveCommand)}, // MOVETARGET
	{0x38, PARTS(setCommand)}, // SETPOSITION
	{0x70, PARTS(moveCommand)}, // MOVEPOSITION
	{0x2c, PARTS(followCommand)}, // FOLLOW
	{0x2c, PARTS(plainCommand)}, // SETSWITCH
	{0x38, PARTS(soundCommand)}, // MIDI
	{0x28, PARTS(plainCommand)}, // SETMOVESPEED
	{0x28, PARTS(plainCommand)}, // SETTARGETSPEED
	{0x28, PARTS(plainCommand)}, // SETFOV
	{0x28, PARTS(plainCommand)}, // SETEXPRESSION
	{0x2c, PARTS(attachCommand)}, // ATTACH
	{0x28, PARTS(plainCommand)}, // ENABLEAI
};

// Reads a command whose kind, unk0x00, is known.
void ReadCommand(intptr_t handle, struct sUnk0043e267* command)
{
	char data[0x70];
	int kind = command->unk0x00;

	if (FUN_00423da0(handle, data, g_commands[kind].size) == g_commands[kind].size)
		ReadLayout(command, data, g_commands[kind].size, g_commands[kind].parts, g_commands[kind].count);
}

static void WriteCommand(intptr_t handle, struct sUnk0043e267* command)
{
	char data[0x70];
	int kind = command->unk0x00;

	WriteLayout(data, command, g_commands[kind].size, g_commands[kind].parts, g_commands[kind].count);
	WRITE(handle, data, g_commands[kind].size);
}

char* FUN_0043eb98(char* p, char* end);
char* FUN_0043ebd1(char* p, char* end);
char* FUN_0043ec13(char* p, char* end);
void FUN_0043ec96(char* buffer, int size, intptr_t handle);
unsigned char FUN_0043ff59(char* line, struct sUnk0043e267* command, char* string);
unsigned char FUN_00440058(char* line, struct sUnk0043e267* command, char* string);
unsigned char FUN_00440188(char* line, struct sUnk0043e267* command, char* string);
unsigned char FUN_00440337(char* line, struct sUnk0043e267* command);
unsigned char FUN_004403c8(char* line, struct sUnk0043e267* command, char* string);
unsigned char FUN_004404c3(char* line, struct sUnk0043e267* command, char* string);
unsigned char FUN_004405c0(char* line, struct sUnk0043e267* command, char* string);
unsigned char FUN_004406bb(char* line, struct sUnk0043e267* command);
unsigned char FUN_004407a2(char* line, struct sUnk0043e267* command);
unsigned char FUN_0044084a(char* line, struct sUnk0043e267* command);
unsigned char FUN_004408d8(char* line, struct sUnk0043e267* command, char* string);
unsigned char FUN_00440995(char* line, int a);
void FUN_00440adc(intptr_t handle);
void FUN_00440b88(char* line, const char* format, ...) LIKE_PRINTF(2, 3);

// FUNCTION: ISLAND2 0x0043e4f0
void FUN_0043e4f0()
{
	FUN_00440c95(g_unk0x05d3a3fc);
	FUN_00440c95(g_unk0x05d3f40c);
	FUN_00440c95(g_unk0x05d3a3f8);
	FUN_00440c95(g_unk0x05d3f410);
	FUN_00440c95(g_unk0x05d3a3f4);
	FUN_00440c95(g_unk0x05d3f408);
	FUN_00440c95(g_unk0x05d3a3f0);
}

// FUNCTION: ISLAND2 0x0043e55b
void FUN_0043e55b()
{
	g_unk0x05d3a3fc = FUN_00440bf0(17);
	FUN_00440cc4(g_unk0x05d3a3fc, "SETMOVESPEED", SETMOVESPEED);
	FUN_00440cc4(g_unk0x05d3a3fc, "SETTARGETSPEED", SETTARGETSPEED);
	FUN_00440cc4(g_unk0x05d3a3fc, "SETTARGET", SETTARGET);
	FUN_00440cc4(g_unk0x05d3a3fc, "MOVETARGET", MOVETARGET);
	FUN_00440cc4(g_unk0x05d3a3fc, "SETPOSITION", SETPOSITION);
	FUN_00440cc4(g_unk0x05d3a3fc, "MOVEPOSITION", MOVEPOSITION);
	FUN_00440cc4(g_unk0x05d3a3fc, "FOLLOW", FOLLOW);
	FUN_00440cc4(g_unk0x05d3a3fc, "SETVISIBILITY", SETVISIBILITY);
	FUN_00440cc4(g_unk0x05d3a3fc, "SETANIM", SETANIM);
	FUN_00440cc4(g_unk0x05d3a3fc, "SAYTEXT", SAYTEXT);
	FUN_00440cc4(g_unk0x05d3a3fc, "SETSWITCH", SETSWITCH);
	FUN_00440cc4(g_unk0x05d3a3fc, "WAV", MIDI);
	FUN_00440cc4(g_unk0x05d3a3fc, "MIDI", MIDI);
	FUN_00440cc4(g_unk0x05d3a3fc, "SETFOV", SETFOV);
	FUN_00440cc4(g_unk0x05d3a3fc, "SETEXPRESSION", SETEXPRESSION);
	FUN_00440cc4(g_unk0x05d3a3fc, "ATTACH", ATTACH);
	FUN_00440cc4(g_unk0x05d3a3fc, "ENABLEAI", ENABLEAI);
	g_unk0x05d3f40c = FUN_00440bf0(3);
	FUN_00440cc4(g_unk0x05d3f40c, "WAYPOINT", WAYPOINT);
	FUN_00440cc4(g_unk0x05d3f40c, "ACTOR", ACTOR);
	FUN_00440cc4(g_unk0x05d3f40c, "SPLINE", SPLINE);
	g_unk0x05d3a3f8 = FUN_00440bf0(2);
	FUN_00440cc4(g_unk0x05d3a3f8, "WAV", 0);
	FUN_00440cc4(g_unk0x05d3a3f8, "MIDI", 1);
	g_unk0x05d3f410 = FUN_00440bf0(3);
	FUN_00440cc4(g_unk0x05d3f410, "SLOW", 0);
	FUN_00440cc4(g_unk0x05d3f410, "MED", 1);
	FUN_00440cc4(g_unk0x05d3f410, "FAST", 2);
	g_unk0x05d3a3f4 = FUN_00440bf0(6);
	FUN_00440cc4(g_unk0x05d3a3f4, "HEAD", 0);
	FUN_00440cc4(g_unk0x05d3a3f4, "FRONT", 1);
	FUN_00440cc4(g_unk0x05d3a3f4, "BEHIND", 2);
	FUN_00440cc4(g_unk0x05d3a3f4, "LSIDE", 3);
	FUN_00440cc4(g_unk0x05d3a3f4, "RSIDE", 4);
	g_unk0x05d3f408 = FUN_00440bf0(6);
	FUN_00440cc4(g_unk0x05d3f408, "HAPPY", 10);
	FUN_00440cc4(g_unk0x05d3f408, "SAD", 12);
	FUN_00440cc4(g_unk0x05d3f408, "ANGRY", 11);
	FUN_00440cc4(g_unk0x05d3f408, "AFRAID", 13);
	FUN_00440cc4(g_unk0x05d3f408, "SPECIAL1", 14);
	FUN_00440cc4(g_unk0x05d3f408, "SPECIAL2", 15);
	g_unk0x05d3a3f0 = FUN_00440bf0(3);
	FUN_00440cc4(g_unk0x05d3a3f0, "GOB", 0);
	FUN_00440cc4(g_unk0x05d3a3f0, "RIGHTHAND", 14);
	FUN_00440cc4(g_unk0x05d3a3f0, "LEFTHAND", 16);
}

// Unproven: the cases of the last switch, which left no code.
// Evidence: goto. Each of these exits jumps through its own jump at the end of the function, in reverse order, as VC6 writes a forward goto.
// FUNCTION: ISLAND2 0x0043e916
intptr_t FUN_0043e916(char* name)
{
	char string[80];
	char title[80];
	int n;
	unsigned int length;
	intptr_t in;
	char* buffer = 0;
	int versionNumber;
	intptr_t output;
	FILE* fpIn;
	char* outData = 0;
	char* ext = 0;
	int error = 0;

	strcpy(g_unk0x05d3f414, name);
	in = FUN_00423bb7((const unsigned char*) name);
	if (!in)
		return in;
	length = FUN_00423cec((const unsigned char*) name);
	ext = strrchr(name, '.');
	sprintf(ext, ".cut");
	fpIn = FUN_0041db33(name, "rb", FILE_NAME, 228);
	if (fpIn) {
		FUN_0041dbd9(fpIn, FILE_NAME, 232);
		goto done;
	}
	output = FUN_00423c62((const unsigned char*) name);
	if (!output)
		goto done;
	FUN_0041dbd9(fpIn, FILE_NAME, 255);
	buffer = (char*) FUN_0041c028(length, 1, FILE_NAME, 259);
	memset(buffer, 0, length);
	FUN_00423da0(in, buffer, length);
	for (n = 0; (unsigned int) n < length; n++)
		buffer[n] = toupper(buffer[n]);
	n = sscanf(buffer, "%s%s%i", title, string, &versionNumber);
	if (n != 3) {
		error = 4;
		goto failed;
	}
	switch (versionNumber) {
	case 0:
		FUN_0043ec96(buffer, length, output);
		FUN_00440adc(output);
		break;
	default:
		error = 5;
		goto failed;
	}
	FUN_00423e2e(output);
	FUN_00423e2e(in);
	FUN_0041c050(buffer);
	FUN_0041c050(outData);
	return FUN_00423bb7((const unsigned char*) name);
done:
	FUN_00423e2e(in);
	return FUN_00423bb7((const unsigned char*) name);
failed:
	switch (error) {
	case 4:
		break;
	case 5:
		break;
	}
	FUN_00423e2e(in);
	FUN_00423e2e(output);
	FUN_0041c050(buffer);
	FUN_0041c050(outData);
	return 0;
}

// FUNCTION: ISLAND2 0x0043eb98
char* FUN_0043eb98(char* p, char* end)
{
	while ((iswspace(*p) || !*p) && p < end)
		p++;
	return p;
}

// FUNCTION: ISLAND2 0x0043ebd1
char* FUN_0043ebd1(char* p, char* end)
{
	while (!iswspace(*p) && p < end)
		p++;
	p = FUN_0043eb98(p, end);
	return p;
}

// FUNCTION: ISLAND2 0x0043ec13
char* FUN_0043ec13(char* p, char* end)
{
	while (*p && *p != '\r' && *p != '\n' && p < end)
		p++;
	p = FUN_0043eb98(p, end);
	if (*p == '/' && p + 1 < end && p[1] == '/')
		p = FUN_0043ec13(p, end);
	return p;
}

// FUNCTION: ISLAND2 0x0043ec96
void FUN_0043ec96(char* buffer, int size, intptr_t handle)
{
	char magic[80];
	int n;
	int error = 0;
	char* scriptEnd;
	char* cur;
	char word[80];
	struct sUnk0043e267 entry;
	int dataSize;
	int fixedDelay;
	int duration2;
	int nCommands;
	char actorName[80];
	char arg[260];
	int version;
	int lineCount;
	char sceneName[80];
	char heading[80];

	scriptEnd = buffer + size;
	n = sscanf(buffer, "%s", magic);
	buffer = FUN_0043ec13(buffer, scriptEnd);
	n = sscanf(buffer, "%s", heading);
	buffer = FUN_0043ebd1(buffer, scriptEnd);
	n = sscanf(buffer, "%i", &version);
	buffer = FUN_0043ec13(buffer, scriptEnd);
	n = sscanf(buffer, "%s", heading);
	buffer = FUN_0043ebd1(buffer, scriptEnd);
	n = sscanf(buffer, "%s", sceneName);
	buffer = FUN_0043ec13(buffer, scriptEnd);
	nCommands = 0;
	buffer = FUN_0043ec13(buffer, scriptEnd);
	cur = buffer;
	while (buffer < scriptEnd) {
		nCommands++;
		buffer = FUN_0043ec13(buffer, scriptEnd);
	}
	WRITE_STRING(handle, sceneName);
	dataSize = 4;
	FUN_00423dce(handle, &dataSize, sizeof(int));
	FUN_00423dce(handle, &nCommands, sizeof(int));
	buffer = cur;
	while (buffer < scriptEnd) {
		if (*buffer == '\n')
			*buffer = 0;
		if (*buffer == '\r')
			*buffer = 0;
		buffer++;
	}
	g_unk0x05d3f518 = 0;
	lineCount = 0;
	while (cur < scriptEnd) {
		n = sscanf(cur, "%hi %f %s %s", (short*) &entry.unk0x08, &entry.unk0x0c, actorName, word);
		if (n != 4) {
			cur = FUN_0043ec13(cur, scriptEnd);
			continue;
		}
		lineCount++;
		memset(&entry, 0, sizeof(entry));
		entry.unk0x00 = FUN_00440e14(g_unk0x05d3a3fc, word);
		entry.unk0x04 = 0;
		entry.unk0x14 = 0;
		entry.unk0x0a = 0;
		entry.unk0x10 = 0.0f;
		entry.unk0x20 = 0.0f;
		entry.unk0x18 = 0;
		switch (entry.unk0x00) {
		case SETPOSITION:
		case SETTARGET:
			if (FUN_00440058(cur, &entry, arg)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
				if (entry.unk0x24Set.unk0x00 == WAYPOINT) {
					WRITE_STRING(handle, arg);
				}
				else {
					WRITE(handle, arg, 4);
				}
			}
			break;
		case SETVISIBILITY:
			if (FUN_00440337(cur, &entry)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
			}
			break;
		case MOVETARGET:
		case MOVEPOSITION:
			if (FUN_00440188(cur, &entry, arg)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
				switch (entry.unk0x24Move.unk0x00) {
				case ACTOR:
					WRITE(handle, arg, 4);
					break;
				case SPLINE:
					WRITE_STRING(handle, arg);
					WRITE(handle, &g_unk0x05d3a404, sizeof(int));
					WRITE(handle, &g_unk0x05d3f518, sizeof(int));
					break;
				default:
					WRITE_STRING(handle, arg);
					break;
				}
			}
			break;
		case FOLLOW:
			if (FUN_004405c0(cur, &entry, arg)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
				WRITE(handle, arg, 4);
			}
			break;
		case SETANIM:
			if (FUN_004403c8(cur, &entry, arg)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
				WRITE_STRING(handle, arg);
			}
			break;
		case SAYTEXT:
			if (FUN_0043ff59(cur, &entry, arg)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
				WRITE_STRING(handle, arg);
			}
			break;
		case SETSWITCH:
			if (FUN_004404c3(cur, &entry, arg)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
				WRITE_STRING(handle, arg);
			}
			break;
		case MIDI:
			break;
		case SETMOVESPEED:
			if (FUN_004406bb(cur, &entry)) {
				entry.unk0x00 = SETMOVESPEED;
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
			}
			break;
		case SETTARGETSPEED:
			if (FUN_004406bb(cur, &entry)) {
				entry.unk0x00 = SETTARGETSPEED;
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
			}
			break;
		case SETFOV:
			if (FUN_004407a2(cur, &entry)) {
				entry.unk0x00 = SETFOV;
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
			}
			break;
		case SETEXPRESSION:
			if (FUN_0044084a(cur, &entry)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
			}
			break;
		case ATTACH:
			if (FUN_004408d8(cur, &entry, arg)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
				WRITE(handle, arg, 4);
			}
			break;
		case ENABLEAI:
			if (FUN_00440337(cur, &entry)) {
				WRITE(handle, &entry.unk0x00, sizeof(int));
				WRITE(handle, actorName, 4);
				WriteCommand(handle, &entry);
				fixedDelay = entry.unk0x1c * 4096.0f;
				duration2 = entry.unk0x20 * 4096.0f;
				WRITE(handle, &fixedDelay, sizeof(int));
				WRITE(handle, &duration2, sizeof(int));
			}
			break;
		}
		cur = FUN_0043ec13(cur, scriptEnd);
	}
}

// FUNCTION: ISLAND2 0x0043ff59
unsigned char FUN_0043ff59(char* line, struct sUnk0043e267* command, char* string)
{
	unsigned short numParams;
	char cmdName[80];
	char actorName[80];
	int sync;
	float time;

	numParams = sscanf(line, "%hi %f %s %s %s", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, string);
	if (numParams != 5)
		return 0;
	command->unk0x1c = command->unk0x0c;
	command->unk0x24Text.unk0x00 = strlen(string) + 1;
	numParams = sscanf(line, "%hi %f %s %s %s %i %f", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, string, &sync, &time);
	switch (numParams) {
	case 7:
		command->unk0x10 = time;
		command->unk0x20 = command->unk0x10;
		FALLTHROUGH;
	case 6:
		command->unk0x0a = sync;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00440058
unsigned char FUN_00440058(char* line, struct sUnk0043e267* command, char* string)
{
	int numParams;
	char cmdName[80];
	char side[80];
	char actorName[80];
	char type[80];

	numParams = sscanf(line, "%hi %f %s %s %s %s", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, type, string);
	if (numParams != 6) {
		FUN_00440b88(line, "Invalid number of parameters positioning/targeting CAMERA or ACTOR\n"
			"Expecting: sync delay cmra|actor SETPOSITION|SETTARGET waypoint|actor name\n");
		return 0;
	}
	command->unk0x1c = command->unk0x0c;
	command->unk0x24Set.unk0x00 = FUN_00440e14(g_unk0x05d3f40c, type);
	if (command->unk0x00 == SETPOSITION && command->unk0x24Set.unk0x00 == ACTOR) {
		numParams = sscanf(line, "%hi %f %s %s %s %s %s", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, type, string, side);
		if (numParams != 7) {
			FUN_00440b88(line, "Invalid number of parameters positioning CAMERA to an actor\n"
				"Expecting: sync delay cmra SETPOSITION actor name HEAD|LSIDE|RSIDE|INFRONT|BEHIND\n"
				"Using HEAD position\n[Continue] to continue parsing script");
			command->unk0x24Set.unk0x08 = 0;
		}
		else
			command->unk0x24Set.unk0x08 = FUN_00440e14(g_unk0x05d3a3f4, side);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00440188
unsigned char FUN_00440188(char* line, struct sUnk0043e267* command, char* string)
{
	unsigned short numParams;
	char cmdName[80];
	int extras = 0;
	char actorName[80];
	int sync;
	char type[80];
	float time;

	numParams = sscanf(line, "%hi %f %s %s %s", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, type);
	numParams = sscanf(line, "%hi %f %s %s %s %s", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, type, string);
	if (numParams != 6) {
		FUN_00440b88(line, "Invalid number of parameters for MOVEPOSITION|MOVETARGET\n"
			"Expecting: sync delay cmra MOVEPOSITION|MOVETARGET waypoint|actor|spline name\n");
		return 0;
	}
	command->unk0x1c = command->unk0x0c;
	command->unk0x24Move.unk0x00 = FUN_00440e14(g_unk0x05d3f40c, type);
	numParams = sscanf(line, "%hi %f %s %s %s %s %i %f", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, type, string, &sync, &time);
	switch (numParams) {
	case 8:
		command->unk0x10 = time;
		command->unk0x20 = command->unk0x10;
		extras++;
		FALLTHROUGH;
	case 7:
		command->unk0x0a = sync;
		extras++;
	}
	if (command->unk0x24Move.unk0x00 == SPLINE) {
		if (!FUN_00440995(line, extras))
			return 0;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00440337
unsigned char FUN_00440337(char* line, struct sUnk0043e267* command)
{
	char visibility[80];
	int numParams;
	char cmdName[80];
	char actorName[80];

	numParams = sscanf(line, "%hi %f %s %s %s", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, visibility);
	if (numParams != 5) {
		FUN_00440b88(line, "Invalid number of parameters for SETVISIBILITY/ENABLEAI\n"
			"Expecting: sync delay actor SETVISIBILITY/ENABLEAI true|false\n");
		return 0;
	}
	command->unk0x1c = command->unk0x0c;
	command->unk0x24 = !strnicmp(visibility, "true", 2);
	return 1;
}

// FUNCTION: ISLAND2 0x004403c8
unsigned char FUN_004403c8(char* line, struct sUnk0043e267* command, char* string)
{
	unsigned short numParams;
	char cmdName[80];
	char actorName[80];
	int sync;
	float time;

	numParams = sscanf(line, "%hi %f %s %s %s", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, string);
	if (numParams != 5) {
		FUN_00440b88(line, "Invalid number of parameters for SETANIN\nExpecting: sync delay actor SETANIM name\n");
		return 0;
	}
	command->unk0x1c = command->unk0x0c;
	numParams = sscanf(line, "%hi %f %s %s %s %i %f", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, string, &sync, &time);
	switch (numParams) {
	case 7:
		command->unk0x10 = time;
		command->unk0x20 = command->unk0x10;
		FALLTHROUGH;
	case 6:
		command->unk0x0a = sync;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004404c3
unsigned char FUN_004404c3(char* line, struct sUnk0043e267* command, char* string)
{
	int numParams;
	char cmdName[80];
	int id;
	char actorName[80];
	int sync;
	float time;

	numParams = sscanf(line, "%hi %f %s %s %s %i", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, string, &id);
	if (numParams != 6) {
		FUN_00440b88(line, "Invalid number of parameters for SETSWITCH\nExpecting: sync delay actor SETSWITCH value\n");
		return 0;
	}
	command->unk0x1c = command->unk0x0c;
	command->unk0x24Switch.unk0x04 = id;
	numParams = sscanf(line, "%hi %f %s %s %s %i %i %f", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, string, &id, &sync, &time);
	switch (numParams) {
	case 8:
		command->unk0x10 = time;
		command->unk0x20 = command->unk0x10;
		FALLTHROUGH;
	case 7:
		command->unk0x0a = sync;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004405c0
unsigned char FUN_004405c0(char* line, struct sUnk0043e267* command, char* string)
{
	unsigned short numParams;
	char cmdName[80];
	char actorName[80];
	int sync;
	float time;

	numParams = sscanf(line, "%hi %f %s %s %s", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, string);
	if (numParams != 5) {
		FUN_00440b88(line, "Invalid number of parameters for FOLLOW\nExpecting: sync delay actor FOLLOW actor\n");
		return 0;
	}
	command->unk0x1c = command->unk0x0c;
	numParams = sscanf(line, "%hi %f %s %s %s %i %f", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, string, &sync, &time);
	switch (numParams) {
	case 7:
		command->unk0x10 = time;
		command->unk0x20 = command->unk0x10;
		FALLTHROUGH;
	case 6:
		command->unk0x0a = sync;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004406bb
unsigned char FUN_004406bb(char* line, struct sUnk0043e267* command)
{
	char cmdName[80];
	unsigned char numParams;
	char actorName[80];

	numParams = sscanf(line, "%hi %f %s %s %hi %hi", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, (short*) &command->unk0x24Speed.unk0x00, (short*) &command->unk0x24Speed.unk0x02);
	if (numParams != 6) {
		FUN_00440b88(line, "Invalid number of parameters for SETMOVESPEED|SETTARGETSPEED\n"
			"Expecting: sync delay cmra SETMOVESPEED|SETTARGETSPEED topspeed acceleration\n");
		return 0;
	}
	command->unk0x24Speed.unk0x02 = AT_LEAST(command->unk0x24Speed.unk0x02, 1);
	command->unk0x24Speed.unk0x00 = AT_LEAST(command->unk0x24Speed.unk0x00, 1);
	command->unk0x1c = command->unk0x0c;
	return 1;
}

// FUNCTION: ISLAND2 0x004407a2
unsigned char FUN_004407a2(char* line, struct sUnk0043e267* command)
{
	char cmdName[80];
	unsigned char numParams;
	char actorName[80];

	numParams = sscanf(line, "%hi %f %s %s %f", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, &command->unk0x24Angle);
	if (numParams != 5) {
		FUN_00440b88(line, "Invalid number of parameters for SETFOV\nExpecting: sync delay cmra SETFOV angle\n");
		return 0;
	}
	command->unk0x24Angle = AT_LEAST(command->unk0x24Angle, 0.01f);
	command->unk0x1c = command->unk0x0c;
	return 1;
}

// FUNCTION: ISLAND2 0x0044084a
unsigned char FUN_0044084a(char* line, struct sUnk0043e267* command)
{
	char cmdName[80];
	unsigned char numParams;
	char actorName[80];

	numParams = sscanf(line, "%hi %f %s %s %hhi", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, (signed char*) &command->unk0x24Expression);
	if (numParams != 5) {
		FUN_00440b88(line, "Invalid number of parameters for SETEXPRESSION\n"
			"Expecting: sync delay actor SETEXPRESSION expression open|close\n");
		return 0;
	}
	if (command->unk0x24Expression < 0 || command->unk0x24Expression > 15)
		return 0;
	command->unk0x1c = command->unk0x0c;
	return 1;
}

// FUNCTION: ISLAND2 0x004408d8
unsigned char FUN_004408d8(char* line, struct sUnk0043e267* command, char* string)
{
	char cmdName[80];
	unsigned char numParams;
	char joint[80];
	char actorName[80];

	numParams = sscanf(line, "%hi %f %s %s %s %s", (short*) &command->unk0x08, &command->unk0x0c, actorName, cmdName, string, joint);
	if (numParams != 6) {
		FUN_00440b88(line, "Invalid number of parameters for ATTACH\nExpecting: sync delay actor ATTACH gobname bone\n");
		return 0;
	}
	command->unk0x24Attach.unk0x04 = FUN_00440e14(g_unk0x05d3a3f0, joint);
	if (command->unk0x24Attach.unk0x04 == -1) {
		FUN_00440b88(line, "Invalid bone %s for ATTACH\nExpecting: sync delay actor ATTACH gobname bone\n", joint);
		return 0;
	}
	command->unk0x1c = command->unk0x0c;
	return 1;
}

// FUNCTION: ISLAND2 0x00440995
unsigned char FUN_00440995(char* line, int a)
{
	int i;
	char* s;
	char* args[256];
	int argc;
	char buf[260];

	memset(buf, 0, sizeof(buf));
	strcpy(buf, line);
	s = buf;
	while (strnicmp(s, "PSXSPLINE", strlen("PSXSPLINE"))) {
		s++;
		if (!*s)
			return 0;
	}
	if (!*s)
		return 0;
	FUN_00420722(s, args, &argc);
	if (argc > 2) {
		g_unk0x05d3a404 = g_unk0x05d3f518;
		for (i = 0; i < argc - 1; i++)
			sprintf(g_unk0x05d3a408[g_unk0x05d3f518++], "%s", args[i + 1]);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00440adc
void FUN_00440adc(intptr_t handle)
{
	int i;
	int len;

	WRITE(handle, &g_unk0x05d3f518, sizeof(int));
	for (i = 0; i < g_unk0x05d3f518; i++) {
		len = strlen(g_unk0x05d3a408[i]);
		WRITE_STRING(handle, g_unk0x05d3a408[i]);
	}
}

// FUNCTION: ISLAND2 0x00440b88
void FUN_00440b88(char* line, const char* format, ...)
{
	char text[512];
	va_list args;
	char string[512];

	va_start(args, format);
	vsprintf(text, format, args);
	va_end(args);
	sprintf(string, "Error converting cut-scene %s\n%s\n%s", g_unk0x05d3f414, line, text);
}
