#include <malloc.h>
#include <stdio.h>
#include <string.h>

#include "GSMS_TXT.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "unattributed/opt/c_hdrs/unk0040e1c0.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\GSMS\\c_src\\GSMS_TXT.c"

// Reads the names of the textures of the texts and loads them.
// Unproven: that the number of texts and their types are one structure. As two locals they give other reloads of fp.
// FUNCTION: ISLAND2 0x0042b4d0
void FUN_0042b4d0(const char* a, const char* b)
{
	char string[128];
	struct {
		unsigned int size;
		char* types;
	} s;
	FILE* fp;
	unsigned int id;
	unsigned int i;
	char** names;

	sprintf(string, "%s%s", a, b);
	fp = FUN_0041db33(string, "rb", FILE_NAME, 54);
	if (!fp)
		return;
	while (1) {
		if (!FUN_0041d640(&id, 1, 4, fp))
			break;
		if (id == 'TXET') {
			FUN_0041d640(&s.size, 1, 4, fp);
			names = (char**) FUN_0041c028(s.size * sizeof(char*), 1, FILE_NAME, 66);
			s.types = (char*) FUN_0041c028(s.size, 1, FILE_NAME, 67);
			for (i = 0; i < s.size; i++) {
				FUN_0041d640(&s.types[i], 1, 1, fp);
				if (i < 10)
					sprintf(string, "%sText00%d.tga", a, i);
				else if (i < 100)
					sprintf(string, "%sText0%d.tga", a, i);
				else
					sprintf(string, "%sText%d.tga", a, i);
				names[i] = (char*) malloc(strlen(string) + 1);
				strcpy(names[i], string);
			}
			FUN_0040e200(s.size, names, s.types);
			for (i = 0; i < s.size; i++)
				FUN_0041c050(names[i]);
			FUN_0041c050(names);
			FUN_0041c050(s.types);
		}
	}
	FUN_0041dbd9(fp, FILE_NAME, 94);
}
