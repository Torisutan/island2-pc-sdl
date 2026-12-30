#include <string.h>

#include "Collision.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z07CSI/c_hdrs/Control.h"
#include "Common/Z07CSI/c_hdrs/unk004d8da0.h"
#include "Common/Z07CSI/c_hdrs/unk005188b0.h"
#include "compiler.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "seabed.h"
#include "SGVehic.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008819f0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z07CSI\\c_src\\Control.c"

struct sUnk0041af55 g_unk0x008bacd0 = {FUN_004df8c0, FUN_004dfd6e, FUN_004e04af, 0, FUN_004e03eb, FUN_004e03c6};

// FUNCTION: ISLAND2 0x004df8c0
int FUN_004df8c0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004df8c0* pThis = (struct sUnk004df8c0*) b;

	if ((d & 0x401) == 0x401) {
		COPY_VECTOR(a->unk0x0c, pThis->unk0x18);
		FUN_004232a3(a->unk0x08, 27, 0.0f);
	}
	if (d & 1)
		a->unk0x60 |= 2;
	return 2;
}

// Looks for a free place beside, before or behind an actor. The rounds are never counted, so it only ends when it finds one.
// FUNCTION: ISLAND2 0x004df946
int FUN_004df946(struct sUnk00401b8e* a, struct Vector3* b, float c, int d)
{
	float step;
	struct Vector3 vSide;
	struct Vector3 ray;
	int floorType;
	float ground;
	int i;
	struct sUnk00401b8e* bHit;
	struct Vector3 ahead;
	struct Vector3 here;
	struct Vector3 vHit;
	struct Vector3 vNormal;

	i = 0;
	step = c;
	COPY_ROW(ahead, a->unk0x0c, 2);
	COPY_ROW(vSide, a->unk0x0c, 0);
	COPY_POSITION(here, a);
	ray.x = ray.z = 0.0f;
	ray.y = -88.0f;
	here.y += 80.0f;
	do {
		vSide.x *= -step;
		vSide.y *= -step;
		vSide.z *= -step;
		ahead.x *= step;
		ahead.y *= step;
		ahead.z *= step;
		b->x = here.x + vSide.x;
		b->y = here.y + vSide.y;
		b->z = here.z + vSide.z;
		ground = FUN_00881a12(b, 0.0f);
		if (ground >= g_unk0x05de1ca0) {
			floorType = FUN_00429560();
			if (floorType == 9) {
				b->y -= 36.0f;
				ground = FUN_00881a12(b, 0.0f);
			}
		}
		if (ground > g_unk0x05de1ca0) {
			g_unk0x009d0cf4 = 1;
			bHit = FUN_00428a60(a, b, &ray, &vNormal, &vHit, 3);
			if (!bHit) {
				b->y = ground;
				return 1;
			}
		}
		b->x = here.x - vSide.x;
		b->y = here.y - vSide.y;
		b->z = here.z - vSide.z;
		ground = FUN_00881a12(b, 0.0f);
		if (ground >= g_unk0x05de1ca0) {
			floorType = FUN_00429560();
			if (floorType == 9) {
				b->y -= 36.0f;
				ground = FUN_00881a12(b, 0.0f);
			}
		}
		if (ground > g_unk0x05de1ca0) {
			g_unk0x009d0cf4 = 1;
			bHit = FUN_00428a60(a, b, &ray, &vNormal, &vHit, 3);
			if (!bHit) {
				b->y = ground;
				return 1;
			}
		}
		b->x = here.x + ahead.x;
		b->y = here.y + ahead.y;
		b->z = here.z + ahead.z;
		ground = FUN_00881a12(b, 0.0f);
		if (ground >= g_unk0x05de1ca0) {
			floorType = FUN_00429560();
			if (floorType == 9) {
				b->y -= 36.0f;
				ground = FUN_00881a12(b, 0.0f);
			}
		}
		if (ground > g_unk0x05de1ca0) {
			g_unk0x009d0cf4 = 1;
			bHit = FUN_00428a60(a, b, &ray, &vNormal, &vHit, 3);
			if (!bHit) {
				b->y = ground;
				return 1;
			}
		}
		b->x = here.x - ahead.x;
		b->y = here.y - ahead.y;
		b->z = here.z - ahead.z;
		ground = FUN_00881a12(b, 0.0f);
		if (ground >= g_unk0x05de1ca0) {
			floorType = FUN_00429560();
			if (floorType == 9) {
				b->y -= 36.0f;
				ground = FUN_00881a12(b, 0.0f);
			}
		}
		if (ground > g_unk0x05de1ca0) {
			g_unk0x009d0cf4 = 1;
			bHit = FUN_00428a60(a, b, &ray, &vNormal, &vHit, 3);
			if (!bHit) {
				b->y = ground;
				return 1;
			}
		}
		step += c;
	} while (i < 3);
	FUN_004478a9(1, 114, b);
	return 1;
}

// FUNCTION: ISLAND2 0x004dfd6e
int FUN_004dfd6e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004df8c0* pThis = (struct sUnk004df8c0*) b;
	int status;
	int k;
	int nState;
	float ground;
	int i;
	struct Vector3 to;

	nState = FUN_00411495(88);
	status = FUN_00411495(pThis->unk0x00.unk0x00);
	i = 0;
	k = 0;
	if (g_unk0x00975e80 & 0x10000)
		FUN_00518d4f(a);
	FUN_00518de4(a);
	FUN_00429e70();
	FUN_00429ff0(g_unk0x05d4a3e8, &g_unk0x00975e44[12].unk0x0c.x);
	FUN_00429ff0(g_unk0x05d4a3ec, &g_unk0x00975e44[22].unk0x0c.x);
	if (FUN_00411495(88) == 17 && status != 8 && a->unk0x0c.x < -60.0f)
		FUN_004114b7(86, 2);
	switch (status & 0xfff) {
	case 0x401:
		i = 1;
		FALLTHROUGH;
	case 1:
		if (g_unk0x00975e80 & 0x10 && g_unk0x009749b8 != 1 && g_unk0x009749b8 != 2 && g_unk0x009749b8 != 87 && g_unk0x009749b8 != 31 && g_unk0x009749b8 != 56 && FUN_0042332b(a->unk0x08) != 99 && FUN_0042332b(a->unk0x08) != 98 && !g_unk0x05de1e80) {
			i = 4;
			k = 22;
			FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 1, 0.0f);
			g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 |= 2;
			FUN_0042a1a0(g_unk0x05de1d64);
		}
		else if (g_unk0x05de1e80) {
			if (g_unk0x05de1e80 == &g_unk0x00975e44[48]) {
				i = 16;
				k = 67;
			}
			else {
				i = 8;
				k = 67;
			}
		}
		ground = FUN_00881a12(&a->unk0x0c.position, 4.0f);
		ground = ACTOR_HEIGHT(a);
		if (ground <= g_unk0x05de1ca0) {
			i = 2;
			k = 21;
		}
		a->unk0x60 |= 2;
		g_unk0x00975e44[46].unk0x60 &= ~2;
		break;
	case 2:
		ground = ACTOR_HEIGHT(a);
		COPY_ROW(to, a->unk0x0c, 2);
		to.x += a->unk0x0c.x;
		to.y += a->unk0x0c.y;
		to.z += a->unk0x0c.z;
		to.y += 4.0f;
		ground = FUN_00881a12(&to, 4.0f);
		if (ground > g_unk0x05de1ca0) {
			i = 1;
			k = 37;
			FUN_0042a1a0(g_unk0x05de1d28);
		}
		break;
	case 4: {
		struct Vector3 pos;
		struct Vector3 dir;

		if ((g_unk0x00975e80 & 0x10 || status & 0x1000) && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 33) {
			i = 1;
			k = 28;
			FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 2, 0.0f);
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
		COPY_ROW(dir, a->unk0x0c, 2);
		dir.x *= 4.0f;
		dir.y *= 4.0f;
		dir.z *= 4.0f;
		COPY_POSITION(pos, a);
		pos.x += dir.x;
		pos.y += dir.y;
		pos.z += dir.z;
		if (FUN_00881a12(&pos, 4.0f) <= g_unk0x05de1ca0 && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 33) {
			i = 1;
			k = 28;
			FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 2, 0.0f);
		}
		break;
	}
	case 16:
		if (g_unk0x00975e80 & 0x10 && !(FUN_00411495(274) & 0x10) && FUN_004df946(a, &pThis->unk0x18, 4.0f, -1)) {
			g_unk0x05de1e80 = NULL;
			a->unk0x60 |= 2;
			g_unk0x00975e44[46].unk0x60 &= ~2;
			i = 0x401;
			k = 27;
		}
		break;
	}
	if (k) {
		g_unk0x009749b8 = k;
		FUN_004232a3(a->unk0x08, k, 0.0f);
	}
	if (i)
		FUN_004114b7(pThis->unk0x00.unk0x00, i | (status & 0x1000));
	return 1;
}

// FUNCTION: ISLAND2 0x004e038a
int FUN_004e038a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004df8c0* pThis = (struct sUnk004df8c0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004e03c6
int FUN_004e03c6(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004df8c0* pThis = (struct sUnk004df8c0*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk004df8c0, unk0x18);
}

// FUNCTION: ISLAND2 0x004e03eb
int FUN_004e03eb(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004df8c0* pThis = (struct sUnk004df8c0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk004df8c0, unk0x18));
	FUN_005188b0();
	return 1;
}

// FUNCTION: ISLAND2 0x004e0429
struct sUnk0041abfe* FUN_004e0429(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk004df8c0* pThis;

	if (!c) {
		pThis = (struct sUnk004df8c0*) FUN_0041c028(sizeof(struct sUnk004df8c0), 1, FILE_NAME, 626);
		pThis->unk0x00.unk0x04 = &g_unk0x008bacd0;
	}
	else
		pThis = (struct sUnk004df8c0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_005188d3(a);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004e04af
int FUN_004e04af(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004df8c0* pThis = (struct sUnk004df8c0*) b;

	FUN_00518e2d(a);
	FUN_0042a0b0(g_unk0x05d4a3e8);
	FUN_0042a0b0(g_unk0x05d4a3ec);
	FUN_0041c050(b);
	return 1;
}
