// No assert names this file.
#include <stdio.h>

#include "Platform.h"
#include "unk00403e10.h"

// The game's settings.

#define SETTINGS_FILE "_data\\Settings.set"
// The original has c:\windows\temp for it.
#define SETTINGS_FILE2 "Settings.set"

// GLOBAL: ISLAND2 0x00975a30
int g_unk0x00975a30[23];

// FUNCTION: ISLAND2 0x00403e10
void FUN_00403e10()
{
	FILE* f;
	int* setting;

	f = PlatformOpen(SETTINGS_FILE, "rb");
	if (!f) {
		setting = FUN_004040cc(0);
		*setting = 80;
		setting = FUN_004040cc(1);
		*setting = 80;
		setting = FUN_004040cc(22);
		*setting = 80;
		setting = FUN_004040cc(2);
		*setting = 1;
		setting = FUN_004040cc(3);
		*setting = 1;
		setting = FUN_004040cc(4);
		*setting = 0x100c8;
		setting = FUN_004040cc(5);
		*setting = 0x100d0;
		setting = FUN_004040cc(6);
		*setting = 0x100cb;
		setting = FUN_004040cc(7);
		*setting = 0x100cd;
		setting = FUN_004040cc(8);
		*setting = 0x1001d;
		setting = FUN_004040cc(9);
		*setting = 0x10038;
		setting = FUN_004040cc(10);
		*setting = 0x1002a;
		setting = FUN_004040cc(11);
		*setting = 0x10039;
		setting = FUN_004040cc(12);
		*setting = 0x10056;
		setting = FUN_004040cc(13);
		*setting = 0x1002c;
		setting = FUN_004040cc(14);
		*setting = 0x1002d;
		setting = FUN_004040cc(15);
		*setting = 0x1002e;
		setting = FUN_004040cc(16);
		*setting = 0x1001c;
		setting = FUN_004040cc(17);
		*setting = 0x10053;
		setting = FUN_004040cc(18);
		*setting = 1;
		setting = FUN_004040cc(19);
		*setting = 1;
		setting = FUN_004040cc(20);
		*setting = 45;
		setting = FUN_004040cc(21);
		*setting = 50;
		FUN_004040ef();
	}
	else {
		fread(g_unk0x00975a30, sizeof(int), 23, f);
		fclose(f);
		f = PlatformOpen(SETTINGS_FILE, "ab");
		if (!f) {
			f = PlatformOpenUserFile(SETTINGS_FILE2, "rb");
			if (!f)
				return;
			fread(g_unk0x00975a30, sizeof(int), 23, f);
		}
		fclose(f);
	}
}

// FUNCTION: ISLAND2 0x004040cc
int* FUN_004040cc(int a)
{
	if (a < 0)
		return 0;
	if (a >= 23)
		return 0;
	return &g_unk0x00975a30[a];
}

// FUNCTION: ISLAND2 0x004040ef
void FUN_004040ef()
{
	FILE* f;

	f = PlatformOpen(SETTINGS_FILE, "wb");
	if (!f)
		f = PlatformOpenUserFile(SETTINGS_FILE2, "wb");
	if (!f)
		return;
	fwrite(g_unk0x00975a30, sizeof(int), 23, f);
	fclose(f);
}
