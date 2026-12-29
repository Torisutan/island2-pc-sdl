// No assert names this file.
#include <math.h>
#include <stdlib.h>
#include <time.h>

#include "Platform.h"
#include "SDError.h"
#include "unk00420990.h"

// FUNCTION: ISLAND2 0x00420990
void FUN_00420990(int a)
{
	if (a == 0)
		FUN_00420a5b();
	else
		srand(a);
}

// FUNCTION: ISLAND2 0x004209ae
float FUN_004209ae(float a)
{
	float f;
	if (a > 0.0f) {
		f = (float) rand() / RAND_MAX * a;
		return f;
	}
	return 0.0f;
}

// FUNCTION: ISLAND2 0x004209e7
float FUN_004209e7(float a)
{
	float f;
	if (a < 0.0f)
		DEBUG_BREAK();
	f = sqrt(a);
	return f;
}

// FUNCTION: ISLAND2 0x00420a1a
float FUN_00420a1a(float a)
{
	float f = fabs(a);
	return f;
}

// FUNCTION: ISLAND2 0x00420a36
float FUN_00420a36(float a, float b)
{
	float f = pow(a, b);
	return f;
}

// FUNCTION: ISLAND2 0x00420a5b
void FUN_00420a5b()
{
	int seed = PlatformSeed();
	srand(seed);
}
