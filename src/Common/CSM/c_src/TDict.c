#include <ctype.h>
#include <string.h>

#include "SDMem2.h"
#include "TDict.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\COMMON\\CSM\\c_src\\TDict.c"

struct sUnk00440cc4 {
	const char* unk0x00;
	short unk0x04;
	unsigned char unk0x06;
	unsigned char unk0x07;
};

struct sUnk00440bf0 {
	unsigned short unk0x00;
	unsigned short unk0x02;
	struct sUnk00440cc4* unk0x04;
};

// FUNCTION: ISLAND2 0x00440bf0
void* FUN_00440bf0(int size)
{
	struct sUnk00440bf0* p;
	int i;

	size++;
	p = (struct sUnk00440bf0*) FUN_0041c028(sizeof(struct sUnk00440bf0), 1, FILE_NAME, 22);
	p->unk0x00 = 0;
	p->unk0x02 = size;
	p->unk0x04 = (struct sUnk00440cc4*) FUN_0041c028(p->unk0x02 * sizeof(struct sUnk00440cc4), 1, FILE_NAME, 29);
	for (i = 0; i < p->unk0x02; i++) {
		p->unk0x04[i].unk0x04 = -1;
		p->unk0x04[i].unk0x00 = 0;
	}
	return p;
}

// FUNCTION: ISLAND2 0x00440c95
void FUN_00440c95(void* dict)
{
	struct sUnk00440bf0* p = (struct sUnk00440bf0*) dict;

	if (p) {
		FUN_0041c050(p->unk0x04);
		FUN_0041c050(p);
	}
}

// Unproven: the empty if. A test of two loaded values stood there; the otherwise unused length suggests which.
// FUNCTION: ISLAND2 0x00440cc4
void FUN_00440cc4(void* dict, const char* name, short value)
{
	struct sUnk00440bf0* pDict = (struct sUnk00440bf0*) dict;
	char string[40];
	unsigned char stringLen;
	unsigned char check;
	unsigned char len;

	FUN_0042a870(5);
	if (pDict->unk0x00 + 1 >= pDict->unk0x02)
		return;
	len = strlen(name);
	stringLen = FUN_00440d86(string, name, &check);
	if (stringLen != len) {
	}
	pDict->unk0x04[pDict->unk0x00].unk0x04 = value;
	pDict->unk0x04[pDict->unk0x00].unk0x00 = name;
	pDict->unk0x04[pDict->unk0x00].unk0x06 = stringLen;
	pDict->unk0x04[pDict->unk0x00].unk0x07 = check;
	pDict->unk0x00++;
}

// FUNCTION: ISLAND2 0x00440d86
unsigned char FUN_00440d86(char* to, const char* from, unsigned char* check)
{
	unsigned char crc = 0;
	int i;

	for (i = 0; from[i]; i++) {
		to[i] = toupper(from[i]);
		crc ^= to[i];
		if (crc & 0x80)
			crc = crc << 1 | 1;
		else
			crc <<= 1;
	}
	*check = crc;
	return i;
}

// FUNCTION: ISLAND2 0x00440e14
int FUN_00440e14(void* dict, const char* name)
{
	char string[40];
	unsigned char stringLen;
	unsigned char check;
	struct sUnk00440bf0* pDict = (struct sUnk00440bf0*) dict;
	int i;

	if (!pDict)
		return -1;
	if (!name)
		return pDict->unk0x04[pDict->unk0x02 - 1].unk0x04;
	stringLen = FUN_00440d86(string, name, &check);
	for (i = 0; pDict->unk0x04[i].unk0x00; i++) {
		if (stringLen == pDict->unk0x04[i].unk0x06 && check == pDict->unk0x04[i].unk0x07 &&
			!FUN_00440f12(pDict->unk0x04[i].unk0x00, string, stringLen))
			return pDict->unk0x04[i].unk0x04;
	}
	return pDict->unk0x04[pDict->unk0x02 - 1].unk0x04;
}

// FUNCTION: ISLAND2 0x00440f12
int FUN_00440f12(const char* a, char* b, int n)
{
	int i;

	for (i = 0; i < n; i++) {
		if (toupper(a[i]) != b[i])
			return 1;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00440f5e
const char* FUN_00440f5e(void* dict, int value)
{
	struct sUnk00440bf0* p = (struct sUnk00440bf0*) dict;
	int i;

	for (i = 0; p->unk0x04[i].unk0x00; i++) {
		if (p->unk0x04[i].unk0x04 == value)
			return p->unk0x04[i].unk0x00;
	}
	return p->unk0x04[p->unk0x02 - 1].unk0x00;
}

// FUNCTION: ISLAND2 0x00440fc5
int FUN_00440fc5(void* dict)
{
	return ((struct sUnk00440bf0*) dict)->unk0x00;
}
