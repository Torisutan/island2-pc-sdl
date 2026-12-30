#include <string.h>

#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z16PYA/c_hdrs/PeppSw.h"
#include "Common/Z16PYA/c_hdrs/unk0062f570.h"
#include "Common/Z16PYA/c_hdrs/unk00651c10.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "seabed.h"
#include "SGVehic.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008819f0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z16PYA\\c_src\\PeppSw.c"

struct sUnk008ef348 g_unk0x008ef348[1] = {{-1, 0, 0}};
class cUnk860c80* g_unk0x05d4dafc;
struct sUnk0041af55 g_unk0x008ef318 = {FUN_0062ffa0, FUN_00630065, FUN_00630708, FUN_00630581, FUN_006305e2, FUN_006305bd};
struct sUnk0041af55 g_unk0x008ef330 = {FUN_00630744, 0, FUN_00630868, 0, 0, 0};

// FUNCTION: ISLAND2 0x0062ffa0
int FUN_0062ffa0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0062ffa0* pThis = (struct sUnk0062ffa0*) b;
	int loop;

	FUN_00429ff0(g_unk0x05d4daf4, &g_unk0x00975e44[23].unk0x0c.x);
	loop = (int) FUN_004209ae(FUN_0041df61()) % 2000;
	if (loop == 1367)
		FUN_0042a1a0(g_unk0x05d4dae4);
	else if (loop == 348)
		FUN_0042a1a0(g_unk0x05d4dae8);
	else if (loop == 679)
		FUN_0042a1a0(g_unk0x05d4daec);
	return 2;
}

// FUNCTION: ISLAND2 0x00630065
int FUN_00630065(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0062ffa0* pThis = (struct sUnk0062ffa0*) b;
	unsigned char n;
	int status;
	float ground;
	int i;
	int loop;
	struct Vector3 diff;

	n = 0;
	loop = 0;
	COPY_ROW(diff, a->unk0x0c, 2);
	diff.x *= 2.0f;
	diff.y *= 2.0f;
	diff.z *= 2.0f;
	status = FUN_00411495(pThis->unk0x00.unk0x00);
	switch (status & 0xfff) {
	case 1:
		if (g_unk0x00975e80 & 0x10 && g_unk0x009749b8 != 1 && g_unk0x009749b8 != 2 && g_unk0x009749b8 != 87 && g_unk0x009749b8 != 31 && g_unk0x009749b8 != 56 && FUN_0042332b(a->unk0x08) != 99 && FUN_0042332b(a->unk0x08) != 98) {
			loop = 4;
			n = 22;
			FUN_004232a3(g_unk0x00975e44[17].unk0x08, 1, 0.0f);
			g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 |= 2;
			FUN_0042a1a0(g_unk0x05de1d64);
		}
		else {
			int anim = FUN_0042332b(a->unk0x08);

			if (FUN_0042332b(a->unk0x08) == 36 || FUN_0042332b(a->unk0x08) == 63 || FUN_0042332b(a->unk0x08) == 64)
				pThis->unk0x18 = 2;
			else
				pThis->unk0x18 = 1;
		}
		ground = ACTOR_HEIGHT(a);
		if (ground <= g_unk0x05de1ca0) {
			loop = 2;
			n = 21;
		}
		break;
	case 2:
		ground = ACTOR_HEIGHT(a);
		COPY_ROW(diff, a->unk0x0c, 2);
		diff.x += a->unk0x0c.x;
		diff.y += a->unk0x0c.y;
		diff.z += a->unk0x0c.z;
		diff.y += 4.0f;
		ground = FUN_00881a12(&diff, 4.0f);
		if (ground > g_unk0x05de1ca0) {
			loop = 1;
			n = 37;
		}
		break;
	case 4: {
		struct Vector3 pos;
		struct Vector3 dir;

		if ((g_unk0x00975e80 & 0x10 || status & 0x1000) && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 50) {
			loop = 1;
			n = 28;
			FUN_004232a3(g_unk0x00975e44[17].unk0x08, 2, 0.0f);
			FUN_0042a1b0(g_unk0x05d50e9c);
			FUN_0042a1b0(g_unk0x05d50e8c);
			FUN_0042a1b0(g_unk0x05d50ea4);
			FUN_0042a1b0(g_unk0x05d50e88);
			FUN_0042a1b0(g_unk0x05d50e98);
			FUN_0042a1b0(g_unk0x05d50e94);
			FUN_0042a1b0(g_unk0x05d50e84);
			FUN_0042a1b0(g_unk0x05d50e90);
			FUN_0042a1a0(g_unk0x05de1d2c);
		}
		else
			pThis->unk0x18 = 3;
		COPY_ROW(dir, a->unk0x0c, 2);
		dir.x *= 4.0f;
		dir.y *= 4.0f;
		dir.z *= 4.0f;
		COPY_POSITION(pos, a);
		pos.x += dir.x;
		pos.y += dir.y;
		pos.z += dir.z;
		if (FUN_00881a12(&pos, 4.0f) <= g_unk0x05de1ca0 && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 33) {
			loop = 1;
			n = 28;
			FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 2, 0.0f);
		}
		break;
	}
	}
	if (n) {
		g_unk0x009749b8 = n;
		FUN_004232a3(a->unk0x08, n, 0.0f);
	}
	if (loop)
		FUN_004114b7(pThis->unk0x00.unk0x00, loop | (status & 0x1000));
	if (pThis->unk0x18 != pThis->unk0x1c) {
		i = pThis->unk0x18 - 3;
		FUN_00429f30(i);
		pThis->unk0x1c = pThis->unk0x18;
	}
	if (g_unk0x00975e80 & 0x10000)
		FUN_00652074(a);
	FUN_00652109(a);
	return 1;
}

// FUNCTION: ISLAND2 0x00630581
int FUN_00630581(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0062ffa0* pThis = (struct sUnk0062ffa0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x006305bd
int FUN_006305bd(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0062ffa0* pThis = (struct sUnk0062ffa0*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x38, 0x18);
}

// FUNCTION: ISLAND2 0x006305e2
int FUN_006305e2(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0062ffa0* pThis = (struct sUnk0062ffa0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x38, 0x18));
	FUN_00651c10();
	return 1;
}

// FUNCTION: ISLAND2 0x00630620
struct sUnk0041abfe* FUN_00630620(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0062ffa0* pThis;

	if (!c) {
		pThis = (struct sUnk0062ffa0*) FUN_0041c028(sizeof(struct sUnk0062ffa0), 1, FILE_NAME, 559);
		pThis->unk0x00.unk0x04 = &g_unk0x008ef318;
	}
	else
		pThis = (struct sUnk0062ffa0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	g_unk0x05d4dafc = FUN_00429eb0("ad1T");
	FUN_00651c33(a);
	pThis->unk0x18 = 1;
	pThis->unk0x1c = 1;
	pThis->unk0x20 = -1;
	pThis->unk0x24 = 0;
	pThis->unk0x28 = FUN_00429f90();
	pThis->unk0x30 = 0;
	pThis->unk0x34 = 0;
	pThis->unk0x2c = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00630708
int FUN_00630708(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0062ffa0* pThis = (struct sUnk0062ffa0*) b;

	FUN_00652130(a);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00630744
int FUN_00630744(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00630744* pThis = (struct sUnk00630744*) b;
	int loop;
	int value;

	loop = 0;
	while (g_unk0x008ef348[loop].unk0x00 > 0) {
		value = FUN_00411495(g_unk0x008ef348[loop].unk0x00);
		switch (value) {
		case 1:
			FUN_004114b7(g_unk0x008ef348[loop].unk0x00, 2);
			break;
		case 8:
			FUN_004114b7(g_unk0x008ef348[loop].unk0x00, 2);
			break;
		}
		loop++;
	}
	return 2;
}

// FUNCTION: ISLAND2 0x006307f1
struct sUnk0041abfe* FUN_006307f1(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00630744* pThis;

	if (!c) {
		pThis = (struct sUnk00630744*) FUN_0041c028(sizeof(struct sUnk00630744), 1, FILE_NAME, 799);
		pThis->unk0x00.unk0x04 = &g_unk0x008ef330;
	}
	else
		pThis = (struct sUnk00630744*) c;
	pThis->unk0x00.unk0x00 = 2;
	pThis->unk0x00.unk0x0c = 1;
	pThis->unk0x00.unk0x0e = 1;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00630868
int FUN_00630868(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00630744* pThis = (struct sUnk00630744*) b;

	FUN_0041c050(b);
	return 1;
}
