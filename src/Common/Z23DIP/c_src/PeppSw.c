#include <string.h>

#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z23DIP/c_hdrs/PeppSw.h"
#include "Common/Z23DIP/c_hdrs/unk00578600.h"
#include "Common/Z23DIP/c_hdrs/unk005b6fa0.h"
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
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"
#include "unk008819f0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z23DIP\\c_src\\PeppSw.c"

struct sUnk0041af55 g_unk0x008d26c8 = {FUN_00579180, FUN_00579611, FUN_00579d8c, FUN_00579c05, FUN_00579c66, FUN_00579c41};
struct sUnk0041af55 g_unk0x008d26e0 = {FUN_00579e03, FUN_00579f16, FUN_0057a076, FUN_00579f30, FUN_00579f91, FUN_00579f6c};
struct sUnk0041af55 g_unk0x008d26f8 = {FUN_0057a0a6, 0, FUN_0057a1ca, 0, 0, 0};
struct sUnk008d2710 g_unk0x008d2710[1] = {{-1, 0, 0}};
class cUnk860c80* g_unk0x05d4d374;

// Plays the sounds of the zone.
// FUNCTION: ISLAND2 0x00579180
int FUN_00579180(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	int kind;
	struct sUnk00579180* pThis = (struct sUnk00579180*) b;
	struct Vector3 pos;
	int anim;

	FUN_0042a1a0(g_unk0x05d4d34c);
	COPY_POSITION(pos, &g_unk0x00975e44[43]);
	FUN_00429ff0(g_unk0x05d4d348, &pos.x);
	if (pThis->unk0x20) {
		FUN_00429ff0(g_unk0x05d4d31c, &g_unk0x00975e44[12].unk0x0c.x);
		FUN_00429ff0(g_unk0x05d4d318, &g_unk0x00975e44[22].unk0x0c.x);
		anim = (int) FUN_0042333f(g_unk0x00975e44[11].unk0x08);
		if (anim <= 3)
			FUN_00429ff0(g_unk0x05d4d33c, &g_unk0x00975e44[11].unk0x0c.x);
		anim = (int) FUN_0042333f(g_unk0x00975e44[20].unk0x08);
		if (anim <= 3)
			FUN_00429ff0(g_unk0x05d4d344, &g_unk0x00975e44[11].unk0x0c.x);
		anim = (int) FUN_0042333f(g_unk0x00975e44[21].unk0x08);
		if (anim <= 3)
			FUN_00429ff0(g_unk0x05d4d328, &g_unk0x00975e44[11].unk0x0c.x);
		anim = (int) FUN_0042333f(g_unk0x00975e44[22].unk0x08);
		if (anim <= 3)
			FUN_00429ff0(g_unk0x05d4d32c, &g_unk0x00975e44[11].unk0x0c.x);
		anim = (int) FUN_0042333f(g_unk0x00975e44[23].unk0x08);
		if (anim <= 3)
			FUN_00429ff0(g_unk0x05d4d320, &g_unk0x00975e44[11].unk0x0c.x);
		anim = (int) FUN_0042333f(g_unk0x00975e44[29].unk0x08);
		if (anim <= 3)
			FUN_00429ff0(g_unk0x05d4d324, &g_unk0x00975e44[11].unk0x0c.x);
		anim = (int) FUN_0042333f(g_unk0x00975e44[30].unk0x08);
		if (anim <= 3)
			FUN_00429ff0(g_unk0x05d4d330, &g_unk0x00975e44[11].unk0x0c.x);
		kind = (int) FUN_004209ae(300.0f);
		if (kind >= 299)
			FUN_00429ff0(g_unk0x05d4d350, &g_unk0x00975e44[26].unk0x0c.x);
		else if (kind >= 298)
			FUN_00429ff0(g_unk0x05d4d354, &g_unk0x00975e44[26].unk0x0c.x);
		kind = (int) FUN_004209ae(60.0f);
		if (kind >= 50) {
			COPY_POSITION(pos, &g_unk0x00975e44[31]);
		}
		else if (kind >= 40) {
			COPY_POSITION(pos, &g_unk0x00975e44[32]);
		}
		else if (kind >= 30) {
			COPY_POSITION(pos, &g_unk0x00975e44[9]);
		}
		else if (kind >= 20) {
			COPY_POSITION(pos, &g_unk0x00975e44[18]);
		}
		else if (kind >= 10) {
			COPY_POSITION(pos, &g_unk0x00975e44[10]);
		}
		else {
			COPY_POSITION(pos, &g_unk0x00975e44[19]);
		}
		kind = (int) FUN_004209ae(300.0f);
		if (kind >= 299)
			FUN_00429ff0(g_unk0x05d4d338, &pos.x);
		else if (kind >= 298)
			FUN_00429ff0(g_unk0x05d4d340, &pos.x);
		else if (kind >= 297)
			FUN_00429ff0(g_unk0x05d4d334, &pos.x);
	}
	return 2;
}

// Moves the player by land and water.
// Unproven: case 8, which shows only as an entry of the jump table. An if without content gives that.
// FUNCTION: ISLAND2 0x00579611
int FUN_00579611(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00579180* pThis = (struct sUnk00579180*) b;
	unsigned char n;
	int status;
	float ground;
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
			FUN_004232a3(g_unk0x00975e44[28].unk0x08, 1, 0.0f);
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
			ground = FUN_00881a12(&a->unk0x0c.position, 4.0f);
			if (ground > -1e38f)
				a->unk0x0c.y = ground;
			else {
				COPY_VECTOR(a->unk0x0c, pThis->unk0x24);
			}
		}
		else if (g_unk0x009749b8 != 1 && g_unk0x009749b8 != 2 && g_unk0x009749b8 != 87 && g_unk0x009749b8 != 31 && g_unk0x009749b8 != 56 && FUN_0042332b(a->unk0x08) != 99 && FUN_0042332b(a->unk0x08) != 98) {
			COPY_POSITION(pThis->unk0x24, a);
		}
		break;
	case 2:
		ground = FUN_00881a12(&a->unk0x0c.position, 4.0f);
		if (ground > -1e38f)
			a->unk0x0c.y = ground;
		else {
			COPY_VECTOR(a->unk0x0c, pThis->unk0x24);
		}
		loop = 1;
		n = 37;
		break;
	case 4: {
		struct Vector3 pos;
		struct Vector3 dir;

		if ((g_unk0x00975e80 & 0x10 || status & 0x1000) && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 50) {
			loop = 1;
			n = 28;
			FUN_004232a3(g_unk0x00975e44[28].unk0x08, 2, 0.0f);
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
	case 8:
		if (n) {
		}
		break;
	}
	if (n) {
		g_unk0x009749b8 = n;
		FUN_004232a3(a->unk0x08, n, 0.0f);
	}
	if (loop)
		FUN_004114b7(pThis->unk0x00.unk0x00, loop | (status & 0x1000));
	if (pThis->unk0x18 != pThis->unk0x1c) {
		int i = pThis->unk0x18 - 3;

		FUN_00429f30(i);
		pThis->unk0x1c = pThis->unk0x18;
	}
	if (g_unk0x00975e80 & 0x10000)
		FUN_005b70a1(a);
	FUN_005b7136(a);
	return 1;
}

// FUNCTION: ISLAND2 0x00579c05
int FUN_00579c05(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00579180* pThis = (struct sUnk00579180*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00579c41
int FUN_00579c41(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00579180* pThis = (struct sUnk00579180*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x30, 0x18);
}

// FUNCTION: ISLAND2 0x00579c66
int FUN_00579c66(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00579180* pThis = (struct sUnk00579180*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x30, 0x18));
	FUN_005b6fa0();
	return 1;
}

// FUNCTION: ISLAND2 0x00579ca4
struct sUnk0041abfe* FUN_00579ca4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00579180* pThis;
	void* pData = b;
	int level;

	if (!c) {
		pThis = (struct sUnk00579180*) FUN_0041c028(sizeof(struct sUnk00579180), 1, FILE_NAME, 589);
		pThis->unk0x00.unk0x04 = &g_unk0x008d26c8;
	}
	else
		pThis = (struct sUnk00579180*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_005b6fc3(a);
	pThis->unk0x18 = 1;
	pThis->unk0x1c = 1;
	COPY_POSITION(pThis->unk0x24, a);
	level = FUN_00411495(88);
	if (level == 50)
		pThis->unk0x20 = 1;
	else
		pThis->unk0x20 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00579d8c
int FUN_00579d8c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00579180* pThis = (struct sUnk00579180*) b;

	FUN_005b715d(a);
	FUN_0042a1b0(g_unk0x05d4d34c);
	FUN_0042a0b0(g_unk0x05d4d348);
	FUN_0042a0b0(g_unk0x05d4d31c);
	FUN_0042a0b0(g_unk0x05d4d318);
	FUN_0041c050(b);
	return 1;
}

// Lifts the actor up and lets it fly away, faster and faster.
// FUNCTION: ISLAND2 0x00579e03
int FUN_00579e03(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00579e03* pThis = (struct sUnk00579e03*) b;

	if (!(a->unk0x60 & 2))
		return 0;
	if (FUN_00441102())
		return 0;
	if (pThis->unk0x14 + 56.0f > a->unk0x0c.y) {
		if (pThis->unk0x18 < 0.4f)
			pThis->unk0x18 += PER_FRAME(0.032f);
		a->unk0x0c.y += PER_FRAME(pThis->unk0x18);
	}
	else
		a->unk0x60 &= ~2;
	if (pThis->unk0x14 + 6.0f < a->unk0x0c.y) {
		if (pThis->unk0x1c < 0.4f)
			pThis->unk0x1c += PER_FRAME(0.032f);
		a->unk0x0c.z += PER_FRAME(pThis->unk0x1c);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00579f16
int FUN_00579f16(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00579e03* pThis = (struct sUnk00579e03*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00579f30
int FUN_00579f30(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00579e03* pThis = (struct sUnk00579e03*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00579f6c
int FUN_00579f6c(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00579e03* pThis = (struct sUnk00579e03*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x20, 0x18);
}

// FUNCTION: ISLAND2 0x00579f91
int FUN_00579f91(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00579e03* pThis = (struct sUnk00579e03*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x20, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00579fca
struct sUnk0041abfe* FUN_00579fca(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00579e03* pThis;
	void* pData = b;

	if (!c) {
		pThis = (struct sUnk00579e03*) FUN_0041c028(sizeof(struct sUnk00579e03), 1, FILE_NAME, 923);
		pThis->unk0x00.unk0x04 = &g_unk0x008d26e0;
	}
	else
		pThis = (struct sUnk00579e03*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	a->unk0x0c.y += 17.6f;
	pThis->unk0x14 = ACTOR_HEIGHT(a);
	pThis->unk0x18 = 0.0f;
	pThis->unk0x1c = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0057a076
int FUN_0057a076(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00579e03* pThis = (struct sUnk00579e03*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0057a0a6
int FUN_0057a0a6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0057a0a6* pThis = (struct sUnk0057a0a6*) b;
	int loop;
	int value;

	loop = 0;
	while (g_unk0x008d2710[loop].unk0x00 > 0) {
		value = FUN_00411495(g_unk0x008d2710[loop].unk0x00);
		switch (value) {
		case 1:
			FUN_004114b7(g_unk0x008d2710[loop].unk0x00, 2);
			break;
		case 8:
			FUN_004114b7(g_unk0x008d2710[loop].unk0x00, 2);
			break;
		}
		loop++;
	}
	return 2;
}

// FUNCTION: ISLAND2 0x0057a153
struct sUnk0041abfe* FUN_0057a153(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0057a0a6* pThis;

	if (!c) {
		pThis = (struct sUnk0057a0a6*) FUN_0041c028(sizeof(struct sUnk0057a0a6), 1, FILE_NAME, 1145);
		pThis->unk0x00.unk0x04 = &g_unk0x008d26f8;
	}
	else
		pThis = (struct sUnk0057a0a6*) c;
	pThis->unk0x00.unk0x00 = 2;
	pThis->unk0x00.unk0x0c = 1;
	pThis->unk0x00.unk0x0e = 1;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0057a1ca
int FUN_0057a1ca(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0057a0a6* pThis = (struct sUnk0057a0a6*) b;

	FUN_0041c050(b);
	return 1;
}
