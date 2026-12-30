#include <stdio.h>
#include <string.h>

#include "PCDBG_File.h"
#include "SDSplit.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sdlib\\c_src\\SDSplit.cpp"

// FUNCTION: ISLAND2 0x00420620
int FUN_00420620(char* a, char** args, int* argc, const char* separators)
{
	int sepLen;
	unsigned char last = 1;
	int i, j;
	int len;
	unsigned char bSep;

	len = strlen(a);
	sepLen = strlen(separators);
	*argc = 0;
	args[0] = a;
	for (i = 0; i < len; i++) {
		bSep = 0;
		for (j = 0; j < sepLen; j++) {
			if (a[i] == separators[j])
				bSep = 1;
		}
		if (bSep && !last) {
			a[i] = 0;
			last = 1;
		}
		if (!bSep && last) {
			args[*argc] = &a[i];
			*argc = *argc + 1;
			last = 0;
		}
	}
	return *argc;
}

// FUNCTION: ISLAND2 0x00420722
int FUN_00420722(char* a, char** args, int* argc)
{
	return FUN_00420620(a, args, argc, " \n\r\t,");
}

// FUNCTION: ISLAND2 0x00420740
void FUN_00420740(char* a, struct sUnk00420740* b)
{
	b->unk0x00 = 0;
	b->unk0x04 = 0;
	b->unk0x08 = 0;
	if (!a)
		return;
	b->unk0x00 = a;
	b->unk0x04 = strrchr(a, '\\');
	b->unk0x08 = strrchr(a, '.');
	if (b->unk0x04) {
		*b->unk0x04 = 0;
		b->unk0x04++;
	}
	else {
		b->unk0x04 = b->unk0x00;
		b->unk0x00 = 0;
	}
	if (b->unk0x08) {
		if (b->unk0x08[-1] == '.')
			b->unk0x08 = 0;
		else {
			*b->unk0x08 = 0;
			b->unk0x08++;
		}
	}
}

// FUNCTION: ISLAND2 0x00420810
int FUN_00420810(char* name, char* header, void (*callback)(char** args, int argc, void* d), void* d)
{
	int argc;
	char string[256];
	char* argv[32];
	FILE* fp;

	if (!callback)
		return 0;
	fp = FUN_0041db33(name, "r", FILE_NAME, 83);
	if (!fp)
		return 0;
	if (header) {
		fgets(string, 256, FUN_0041d5bd(fp));
		if (memcmp(string, header, strlen(header))) {
			memcpy(header, string, strlen(header));
			FUN_0041dbd9(fp, FILE_NAME, 93);
			return 0;
		}
	}
	while (!FUN_0041da95(fp)) {
		if (!fgets(string, 256, FUN_0041d5bd(fp)))
			break;
		FUN_00420722(string, argv, &argc);
		if (argc < 1)
			continue;
		callback(argv, argc, d);
	}
	FUN_0041dbd9(fp, FILE_NAME, 107);
	return 1;
}
