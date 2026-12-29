#include <string.h>

#include "Common/z08BKD/c_hdrs/CamBeh.h"
#include "Manager.h"
#include "SDMem2.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z08BKD\\c_src\\CamBeh.c"

int g_unk0x008c5f30 = 4;
struct sUnk008c5f38 g_unk0x008c5f38[4] = {{87.0f, 35.0f, 15.0f, 35.0f}, {70.0f, 18.0f, 0.0f, 25.0f}, {27.0f, 0.0f, 0.0f, 46.0f}, {-170.0f, -2.0f, 0.0f, 43.0f}};
float g_unk0x05d4c764;
struct sUnk0041af55 g_unk0x008c5f78 = {FUN_0052658e, FUN_005265e5, 0, 0, FUN_0052663e, FUN_00526619};

// FUNCTION: ISLAND2 0x00526390
void FUN_00526390(struct Vector3* a)
{
	float blend;
	float top;
	float below;
	float across;
	float topBlend = UNSET_FLOAT;
	int i;
	float shift;

	for (i = 0; i < g_unk0x008c5f30; i++) {
		if (a->y > g_unk0x008c5f38[i].unk0x00)
			break;
	}
	if (i && i != g_unk0x008c5f30) {
		blend = (a->y - g_unk0x008c5f38[i].unk0x00) / (g_unk0x008c5f38[i - 1].unk0x00 - g_unk0x008c5f38[i].unk0x00);
		below = g_unk0x008c5f38[i].unk0x04;
		top = g_unk0x008c5f38[i - 1].unk0x04;
		topBlend = blend;
		g_unk0x009ccb18.unk0x00.y = (top - below) * blend + below + a->y;
		below = g_unk0x008c5f38[i].unk0x08;
		top = g_unk0x008c5f38[i - 1].unk0x08;
		g_unk0x009ccb18.unk0x0c.y = (top - below) * blend + below + a->y;
		below = g_unk0x008c5f38[i].unk0x0c;
		top = g_unk0x008c5f38[i - 1].unk0x0c;
		g_unk0x009ccb18.unk0x00.z = (top - below) * blend + below + g_unk0x05d4c764;
	}
	else {
		g_unk0x009ccb18.unk0x00.y = a->y;
		g_unk0x009ccb18.unk0x00.z = 30.0f;
		g_unk0x009ccb18.unk0x0c.y = a->y;
	}
	across = a->x / 40.0f;
	shift = 15.0f * across;
	shift *= 0.3f;
	if (i == 1)
		shift *= 1.0f - topBlend;
	g_unk0x009ccb18.unk0x0c.x = shift + a->x;
	shift = 15.0f * across;
	if (i == 1)
		shift *= 1.0f - topBlend;
	g_unk0x009ccb18.unk0x00.x = a->x - shift;
	g_unk0x009ccb18.unk0x0c.z = a->z;
}

// FUNCTION: ISLAND2 0x0052658e
int FUN_0052658e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0052658e* pThis = (struct sUnk0052658e*) b;
	struct Vector3 pos;

	pos.x = a->unk0x0c.x;
	pos.y = a->unk0x0c.y;
	pos.z = a->unk0x0c.z;
	FUN_00526390(&pos);
	return 1;
}

// FUNCTION: ISLAND2 0x005265e5
int FUN_005265e5(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0052658e* pThis = (struct sUnk0052658e*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005265ff
int FUN_005265ff(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0052658e* pThis = (struct sUnk0052658e*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00526619
int FUN_00526619(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0052658e* pThis = (struct sUnk0052658e*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk0052658e, unk0x18);
}

// FUNCTION: ISLAND2 0x0052663e
int FUN_0052663e(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0052658e* pThis = (struct sUnk0052658e*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk0052658e, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00526677
struct sUnk0041abfe* FUN_00526677(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0052658e* pThis;

	if (!c) {
		pThis = (struct sUnk0052658e*) FUN_0041c028(sizeof(struct sUnk0052658e), 1, FILE_NAME, 413);
		pThis->unk0x00.unk0x04 = &g_unk0x008c5f78;
	}
	else
		pThis = (struct sUnk0052658e*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	g_unk0x009ccb08 = &a->unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	g_unk0x009ccb18.unk0x00.x = 0.0f;
	g_unk0x009ccb18.unk0x00.y = 60.0f;
	g_unk0x009ccb18.unk0x00.z = 40.0f;
	g_unk0x009ccb18.unk0x0c.x = 0.0f;
	g_unk0x009ccb18.unk0x0c.y = 60.0f;
	g_unk0x009ccb18.unk0x0c.z = 0.0f;
	pThis->unk0x18.x = 0.0f;
	pThis->unk0x18.y = DEGREES(120);
	pThis->unk0x18.z = DEGREES(240);
	pThis->unk0x24.x = 0.5f;
	pThis->unk0x24.y = 0.5f;
	pThis->unk0x24.z = 0.0f;
	pThis->unk0x30.x = 0.5f;
	pThis->unk0x30.y = -0.5f;
	pThis->unk0x30.z = 0.0f;
	pThis->unk0x3c.x = 0.75f;
	pThis->unk0x3c.y = 0.0f;
	pThis->unk0x3c.z = 0.0f;
	return &pThis->unk0x00;
}
