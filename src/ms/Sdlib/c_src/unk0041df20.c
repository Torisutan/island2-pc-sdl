// No assert names this file.
#include <windows.h>

#include "Platform.h"
#include "ms/Graphics/c_hdrs/SDMode.h"
#include "unk0041df20.h"

// GLOBAL: ISLAND2 0x009ccc3c
DWORD g_unk0x009ccc3c;
// GLOBAL: ISLAND2 0x009ccc40
DWORD g_unk0x009ccc40;

// FUNCTION: ISLAND2 0x0041df20
void FUN_0041df20(int* a, int* b, int* c, int* d)
{
	FUN_00408890(a, b, c, d);
}

// FUNCTION: ISLAND2 0x0041df3d
int FUN_0041df3d()
{
	return 1;
}

// FUNCTION: ISLAND2 0x0041df47
void FUN_0041df47()
{
}

// FUNCTION: ISLAND2 0x0041df4c
void FUN_0041df4c()
{
}

// FUNCTION: ISLAND2 0x0041df51
void FUN_0041df51()
{
	TestModeZone();
	g_unk0x009ccc3c = PlatformTicks();
}

// FUNCTION: ISLAND2 0x0041df61
unsigned long FUN_0041df61()
{
	DWORD time = PlatformTicks();

	return time - g_unk0x009ccc3c;
}

// FUNCTION: ISLAND2 0x0041df7b
void FUN_0041df7b()
{
	g_unk0x009ccc40 = PlatformTicks();
}

// FUNCTION: ISLAND2 0x0041df8b
int FUN_0041df8b()
{
	DWORD time = PlatformTicks();

	// The original rounds only the product, which matters for large numbers.
	return (int) (float) ((double) (time - g_unk0x009ccc40) * 0.06f);
}

// FUNCTION: ISLAND2 0x0041dfbf
void FUN_0041dfbf()
{
}

// FUNCTION: ISLAND2 0x0041dfc4
void FUN_0041dfc4()
{
}

// FUNCTION: ISLAND2 0x0041dfc9
void FUN_0041dfc9()
{
}

// FUNCTION: ISLAND2 0x0041dfce
void FUN_0041dfce()
{
}

// FUNCTION: ISLAND2 0x0041dfd3
void FUN_0041dfd3()
{
}

// FUNCTION: ISLAND2 0x0041dfd8
void FUN_0041dfd8()
{
}

// FUNCTION: ISLAND2 0x0041dfdd
void FUN_0041dfdd()
{
	FUN_0040a510();
}

// FUNCTION: ISLAND2 0x0041dfe7
void FUN_0041dfe7()
{
}

// FUNCTION: ISLAND2 0x0041dfec
void FUN_0041dfec()
{
}

// FUNCTION: ISLAND2 0x0041dff1
void FUN_0041dff1()
{
}

// FUNCTION: ISLAND2 0x0041dff6
void FUN_0041dff6()
{
}

// FUNCTION: ISLAND2 0x0041dffb
void FUN_0041dffb()
{
}

// FUNCTION: ISLAND2 0x0041e000
void FUN_0041e000()
{
}

// FUNCTION: ISLAND2 0x0041e005
void FUN_0041e005()
{
}

// FUNCTION: ISLAND2 0x0041e00a
void FUN_0041e00a()
{
}

// FUNCTION: ISLAND2 0x0041e00f
int FUN_0041e00f()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041e016
void FUN_0041e016()
{
}

// FUNCTION: ISLAND2 0x0041e01b
int FUN_0041e01b()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041e022
void FUN_0041e022()
{
}

// FUNCTION: ISLAND2 0x0041e027
void FUN_0041e027()
{
}

// FUNCTION: ISLAND2 0x0041e02c
void FUN_0041e02c()
{
}

// FUNCTION: ISLAND2 0x0041e031
void FUN_0041e031()
{
}

// FUNCTION: ISLAND2 0x0041e036
void FUN_0041e036()
{
}

// FUNCTION: ISLAND2 0x0041e03b
void FUN_0041e03b()
{
}

// FUNCTION: ISLAND2 0x0041e040
void FUN_0041e040()
{
}

// FUNCTION: ISLAND2 0x0041e045
void FUN_0041e045()
{
}

// FUNCTION: ISLAND2 0x0041e04a
void FUN_0041e04a()
{
}
