#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "SD2d.h"
#include "NewFont.h"
#include "PCDBG_File.h"
#include "SDFile.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00414d00.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sdlib\\c_src\\SDText.c"

// GLOBAL: ISLAND2 0x009cdda4
char g_unk0x009cdda4[1024];
// GLOBAL: ISLAND2 0x009ce1a4
char* g_unk0x009ce1a4;

// FUNCTION: ISLAND2 0x00421190
struct sUnk00421226* FUN_00421190(struct sUnk00421226* a, int b, int c)
{
	int size = sizeof(struct sUnk00421226) + c * sizeof(char*);

	FUN_004216f7(a);
	a = (struct sUnk00421226*) FUN_0041c028(size, 1, FILE_NAME, 83);
	if (a) {
		a->unk0x0c = (char*) FUN_0041c028(b, 1, FILE_NAME, 87);
		if (!a->unk0x0c) {
			FUN_0041c050(a);
			a = 0;
		} else {
			a->unk0x04 = c;
			a->unk0x00 = 0;
			a->unk0x08 = b;
		}
	}
	return a;
}

// FUNCTION: ISLAND2 0x00421226
struct sUnk00421226* FUN_00421226(const char* name)
{
	struct sUnk00421226* result;
	int fsize;
	char path[256];
	char* data;
	unsigned char* pStr;
	int state;
	int length;
	intptr_t fh;
	char** pp;
	int total;

	result = 0;
	if (name[strlen(name) - 4] != '.')
		sprintf(path, "%s%s", name, ".txt");
	else
		sprintf(path, "%s", name);
	fsize = FUN_00423cec((const unsigned char*) path);
	if (fsize > 0) {
		if (result) {
			data = result->unk0x0c;
			if (fsize > result->unk0x08)
				fsize = result->unk0x08;
		} else {
			data = (char*) FUN_0041c028(fsize + 1, 1, FILE_NAME, 144);
			memset(data, 0, fsize + 1);
		}
		if (data) {
			pStr = (unsigned char*) data;
			length = fsize;
			total = 0;
			state = 0;
			fh = FUN_00423bb7((const unsigned char*) path);
			if (fh) {
				if (FUN_00423da0(fh, data, fsize)) {
					while (length-- > 0) {
						if (state == 0) {
							switch (*pStr) {
							case '#':
								state = 1;
								break;
							case ':':
								state = 1;
								total++;
								break;
							}
						} else if (*pStr < ' ')
							state = 0;
						pStr++;
					}
					if (!result) {
						result = (struct sUnk00421226*) FUN_0041c028(sizeof(struct sUnk00421226) + total * sizeof(char*), 1, FILE_NAME, 185);
						memset(result, 0, sizeof(struct sUnk00421226) + total * sizeof(char*));
						if (result) {
							result->unk0x0c = 0;
							result->unk0x04 = total;
							result->unk0x0c = data;
							result->unk0x08 = fsize;
						}
					}
					if (result) {
						pp = result->unk0x10;
						total = 0;
						state = 0;
						pStr = (unsigned char*) data;
						length = fsize;
						if (!result->unk0x0c)
							result->unk0x0c = data;
						while (result->unk0x04 > total && length-- > 0) {
							switch (state) {
							case 0:
								if (*pStr == '#')
									state = 2;
								else if (*pStr >= ' ') {
									state = 1;
									*pp++ = (char*) pStr;
								}
								break;
							case 1:
								if (*pStr == ':') {
									*pStr = 0;
									total++;
									state = 2;
								} else if (*pStr < ' ') {
									pp--;
									state = 0;
								}
								break;
							case 2:
								if (*pStr < ' ') {
									*pStr = 0;
									state = 0;
								}
								break;
							}
							pStr++;
						}
						result->unk0x00 = total;
						result->unk0x10[total] = 0;
					} else
						FUN_0041c050(data);
				} else
					FUN_0041c050(data);
				FUN_00423e2e(fh);
			} else
				FUN_0041c050(data);
		}
	}
	FUN_00421673(result);
	return result;
}

// FUNCTION: ISLAND2 0x00421673
void FUN_00421673(struct sUnk00421226* a)
{
	int changed;
	char* tmp;
	char** pp;
	int n;

	if (a) {
		do {
			changed = 0;
			pp = a->unk0x10;
			n = a->unk0x00;
			while (--n > 0) {
				if (strcmp(pp[0], pp[1]) > 0) {
					tmp = pp[0];
					pp[0] = pp[1];
					pp[1] = tmp;
					changed = 1;
				}
				pp++;
			}
		} while (changed);
	}
}

// FUNCTION: ISLAND2 0x004216f7
void FUN_004216f7(struct sUnk00421226* a)
{
	if (a) {
		FUN_0041c050(a->unk0x0c);
		FUN_0041c050(a);
		a = 0;
	}
}

// FUNCTION: ISLAND2 0x00421724
int FUN_00421724(char* a, int b)
{
	if (a)
		return FUN_00424ba5(a, &b);
	return 0;
}

// FUNCTION: ISLAND2 0x00421743
int FUN_00421743(int a, char* b)
{
	return FUN_004249ab(b, a);
}

// FUNCTION: ISLAND2 0x00421758
int FUN_00421758(struct sUnk00421226* a, int b, char* c, ...)
{
	va_list args;
	char* str;

	if (b) {
		va_start(args, c);
		str = FUN_004218b9(a, c, args);
		va_end(args);
		return FUN_00421743(b, str);
	}
	return 0;
}

// Editions for other languages have another name for one of the messages. Returns 0 if the texts do not have that either.
static char* OtherName(struct sUnk00421226* a, const char* b)
{
	char* text;

	if (strcmp(b, "OPTIONS"))
		return 0;
	text = FUN_004217a0(a, "FEOPTION");
	return strcmp(text, "FEOPTION") ? text : 0;
}

// Finds the text of the message b, or b itself if there is none.
// FUNCTION: ISLAND2 0x004217a0
char* FUN_004217a0(struct sUnk00421226* a, const char* b)
{
	const unsigned char* p;
	int diff;
	char** list;
	int count;
	int middle;

	p = (const unsigned char*) b;
	if (a) {
		count = a->unk0x00;
		list = a->unk0x10;
		do {
			middle = count / 2;
			if (!list[middle]) {
				if (OtherName(a, b))
					return OtherName(a, b);
				g_unk0x009ce1a4 = const_cast<char*>((const char*) p);
				return g_unk0x009ce1a4;
			}
			diff = strcmp(list[middle], b);
			if (diff) {
				if (diff > 0)
					count = middle - 1;
				else {
					list = &list[middle + 1];
					count -= middle + 1;
				}
			} else {
				p = (unsigned char*) list[middle];
				while (*p++ >= ' ')
					;
				g_unk0x009ce1a4 = const_cast<char*>((const char*) p);
				return g_unk0x009ce1a4 + 4;
			}
		} while (count >= 0);
		if (OtherName(a, b))
			return OtherName(a, b);
	}
	g_unk0x009ce1a4 = const_cast<char*>((const char*) p);
	return g_unk0x009ce1a4;
}

// FUNCTION: ISLAND2 0x00421888
char* FUN_00421888(struct sUnk00421226* a, const char* b, ...)
{
	va_list args;
	char* str;

	va_start(args, b);
	str = FUN_004218b9(a, b, args);
	va_end(args);
	return str;
}

// In the German program there is one more character between the sign and the number of the value, which is not used.
static char* SkipSize(char* p, unsigned char sign)
{
	return !IsEnglishEdition() && (unsigned char) *p != sign ? p + 1 : p;
}

// FUNCTION: ISLAND2 0x004218b9
char* FUN_004218b9(struct sUnk00421226* a, const char* b, va_list c)
{
	char* dest = g_unk0x009cdda4;
	char* pStr;
	unsigned char ch;

	if (!b)
		return 0;
	pStr = FUN_004217a0(a, b);
	if (pStr) {
		while ((ch = *pStr) > 0x1f) {
			pStr++;
			if (ch > 0xdf)
				ch -= 0x20;
			switch (ch) {
			case '%':
				pStr = SkipSize(pStr, ch);
				FUN_00421ad5(c, "%d", &dest, ch, *pStr++);
				break;
			case '$':
				pStr = SkipSize(pStr, ch);
				FUN_00421ad5(c, "%s", &dest, ch, *pStr++);
				break;
			case '&':
				pStr = SkipSize(pStr, ch);
				FUN_00421ad5(c, "%x", &dest, ch, *pStr++);
				break;
			case '\\': {
				char esc = *pStr++;
				switch (esc) {
				case 't':
					*dest++ = '\t';
					break;
				case 'n':
					*dest++ = '\n';
					break;
				case '\\':
					*dest++ = '\\';
					break;
				}
				break;
			}
			default:
				*dest++ = ch;
				break;
			}
		}
		*dest = 0;
	} else
		strcpy(g_unk0x009cdda4, b);
	return g_unk0x009cdda4;
}

// FUNCTION: ISLAND2 0x00421ad5
void FUN_00421ad5(va_list a, const char* b, char** c, char d, char e)
{
	int skipped;

	if (e == d) {
		**c = d;
		(*c)++;
	} else {
		e -= '0';
		while (e-- > 0)
			skipped = va_arg(a, int);
		*c += sprintf(*c, b, va_arg(a, int));
	}
}

// FUNCTION: ISLAND2 0x00421b5e
void FUN_00421b5e(struct sUnk00421226* a, int b, int c, int d, int e, char* f, ...)
{
	va_list args;
	char* str;

	va_start(args, f);
	str = FUN_004218b9(a, f, args);
	va_end(args);
}

// FUNCTION: ISLAND2 0x00421b8c
void FUN_00421b8c(int a, int b, float c, float d, int e, char* f)
{
	int x;

	if (b && f) {
		if (e & 1) {
			if (e & 2)
				x = c - FUN_004249ab(f, b) / 2.0f;
			else
				x = c;
		} else {
			if (e & 2)
				x = c - FUN_004249ab(f, b);
			else
				x = c;
		}
		FUN_00424bac(b, 0, 0, f, x, d);
	}
}

// FUNCTION: ISLAND2 0x00421c4d
char* FUN_00421c4d(struct sUnk00421226* a, const char* b, int* c)
{
	char* str;
	char buf[5];

	str = FUN_004217a0(a, b);
	str = g_unk0x009ce1a4;
	if (isdigit(*str)) {
		memcpy(buf, str, 4);
		buf[4] = 0;
		*c = atoi(buf);
		str += 4;
	} else
		*c = -1;
	return str;
}

// Draws a message in lines of at most h characters.
// FUNCTION: ISLAND2 0x00421cc4
void FUN_00421cc4(struct sUnk00421226* a, int b, const char* c, unsigned char d, unsigned char e, unsigned short f, unsigned short g, unsigned char h)
{
	unsigned short idx;
	unsigned char finished;
	unsigned char row;
	char* str;
	unsigned short len;
	unsigned short height;
	unsigned short left;

	if (b == 1)
		h = (unsigned char) (int) (h * g_lineScale);
	// It cuts the text itself. Those that come without a table are in memory of the caller.
	if (!a)
		str = const_cast<char*>(c);
	else
		str = FUN_00421888(a, c);
	len = strlen(str);
	left = len;
	height = FUN_004249d0(b) - 8;
	finished = 0;
	row = 0;
	f = f * g_unk0x0089974c / 640;
	g = g * g_unk0x0089974c / 640;
	while (!finished) {
		if (left > h) {
			idx = h;
			while (str[idx] != ' ')
				idx--;
			str[idx] = 0;
			d = 0;
			if (d)
				FUN_00424bac(b, 0, e, str, f, g + row * height);
			else
				FUN_004249e1(b, 0, e, str, f, g + row * height);
			str = &str[idx + 1];
			left = strlen(str);
		} else {
			finished = 1;
			d = 0;
			if (d)
				FUN_00424bac(b, 0, e, str, f, g + row * height);
			else
				FUN_004249e1(b, 0, e, str, f, g + row * height);
		}
		row++;
	}
}
