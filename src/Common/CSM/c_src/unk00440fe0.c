// No assert names this file.
#include <stdio.h>
#include <string.h>

#include "Manager.h"
#include "TDict.h"
#include "unk00404210.h"
#include "unk00411490.h"
#include "unk00440fe0.h"

void* g_unk0x0097a368;
// GLOBAL: ISLAND2 0x05d3f51c
char g_unk0x05d3f51c[20];
// GLOBAL: ISLAND2 0x05d3f530
char g_unk0x05d3f530[20];
void* g_unk0x05d3f544;
// GLOBAL: ISLAND2 0x05d3f548
char g_unk0x05d3f548[1024];
// GLOBAL: ISLAND2 0x05d3f948
char g_unk0x05d3f948[1024];
// GLOBAL: ISLAND2 0x05d3fd48
int g_unk0x05d3fd48;
// GLOBAL: ISLAND2 0x05d3fd4c
int g_unk0x05d3fd4c;

// FUNCTION: ISLAND2 0x00440fe0
void FUN_00440fe0(int count)
{
	FUN_0043d71c(count);
}

// FUNCTION: ISLAND2 0x00440ff1
void FUN_00440ff1()
{
	FUN_0043d520();
	FUN_00440c95(g_unk0x05d3f544);
	g_unk0x05d3f544 = 0;
	FUN_00440c95(g_unk0x0097a368);
	g_unk0x0097a368 = 0;
	g_unk0x05d3fd48 = 0;
}

// FUNCTION: ISLAND2 0x00441036
void FUN_00441036(const char* a, const char* b)
{
	strcpy(g_unk0x05d3f51c, a);
	strcpy(g_unk0x05d3f530, b);
	g_unk0x05d3fd48 = 1;
}

// FUNCTION: ISLAND2 0x00441067
void FUN_00441067(int index, const char* name, const char* messages)
{
	if (!g_unk0x05d3fd48)
		return;
	sprintf(g_unk0x05d3f548, "%s%s/cutscene/%s.txt", g_unk0x00975d38, g_unk0x05d3f51c, name);
	sprintf(g_unk0x05d3f948, "%s/messages/%s/%s/%s.str", g_unk0x00975d38, g_unk0x05d3f530, "English", messages);
	FUN_0043d828(index, g_unk0x05d3f548, g_unk0x05d3f948);
}

// FUNCTION: ISLAND2 0x004410d2
void FUN_004410d2()
{
	FUN_0043dc20();
}

// FUNCTION: ISLAND2 0x004410dc
void FUN_004410dc(int index)
{
	if (FUN_00411495(11))
		return;
	FUN_0043d9e5(index);
}

// FUNCTION: ISLAND2 0x004410fd
void FUN_004410fd()
{
}

// FUNCTION: ISLAND2 0x00441102
int FUN_00441102()
{
	if (g_unk0x05d3fd4c)
		return 1;
	return FUN_0043dbf5();
}

// FUNCTION: ISLAND2 0x0044111c
int FUN_0044111c()
{
	return FUN_0043dc09();
}

// FUNCTION: ISLAND2 0x00441126
int FUN_00441126(int a)
{
	g_unk0x05d3fd4c = a;
	return g_unk0x05d3fd4c;
}
