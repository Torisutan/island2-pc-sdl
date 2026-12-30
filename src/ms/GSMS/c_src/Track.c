#include "F_CurveMgr.h"
#include "GSMS_MI.h"
#include "SDMem2.h"
#include "Track.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\GSMS\\c_src\\Track.c"

struct sUnk00425c70* g_unk0x05de2134;
int g_unk0x05de2138;

// Makes a curve from the positions of an animation.
// FUNCTION: ISLAND2 0x008824f0
int FUN_008824f0(const char* name)
{
	struct Vector3* points;
	int i;

	g_unk0x05de2134 = FUN_00425c70(name);
	points = (struct Vector3*) FUN_0041c028(g_unk0x05de2134->unk0x04 * sizeof(struct Vector3), 1, FILE_NAME, 34);
	for (i = 0; i < g_unk0x05de2134->unk0x04; i++) {
		points[i].x = g_unk0x05de2134->unk0x00[i].x;
		points[i].y = g_unk0x05de2134->unk0x00[i].y;
		points[i].z = g_unk0x05de2134->unk0x00[i].z;
	}
	g_unk0x05de2138 = FUN_00881e20(points, g_unk0x05de2134->unk0x04, 0, 1);
	FUN_00425c50(g_unk0x05de2134);
	FUN_00882390(g_unk0x05de2138);
	FUN_0041c050(points);
	return g_unk0x05de2138;
}
