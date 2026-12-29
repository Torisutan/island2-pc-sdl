#include <string.h>

#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "Common/Z02LGI/c_hdrs/Turn2Pep.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "Pizza.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGMFIG.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041aa00.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\Turn2Pep.c"

struct sUnk0041af55 g_unk0x008b9c30 = {FUN_004ca120, FUN_004ca537, FUN_004ca6ab, FUN_004ca551, FUN_004ca590, FUN_004ca56b};
struct sUnk0041af55 g_unk0x008b9c48 = {FUN_004ca6db, FUN_004cacc1, FUN_004cae92, FUN_004cacdb, FUN_004cad3c, FUN_004cad17};
struct sUnk0041af55 g_unk0x008b9c60 = {FUN_004caec2, 0, FUN_004cb020, 0, FUN_004caf4a, FUN_004caf25};

// FUNCTION: ISLAND2 0x004ca120
int FUN_004ca120(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004ca120* pThis = (struct sUnk004ca120*) b;
	int nIndex;
	int ok;
	int room;
	struct Vector3 dir;
	int bEnd;
	int found;
	int now;
	float tilt;
	float pitch;
	float height;
	int wanted;

	ok = 0;
	nIndex = 0;
	if (d & 0x200) {
		if (pThis->unk0x2c > 0.0f && !pThis->unk0x2a && pThis->unk0x1a) {
			pThis->unk0x2c -= PER_FRAME(1.0f);
			return 0;
		}
	}
	else
		pThis->unk0x2a = 0;
	if (b->unk0x08 != g_unk0x009ccafc) {
		if (pThis->unk0x30 > 0.0f && pThis->unk0x1a) {
			pThis->unk0x30 -= PER_FRAME(1.0f);
			return 0;
		}
		pThis->unk0x24 = a->unk0x50;
		FUN_00446b29(c->unk0x10);
		pThis->unk0x28 = 0;
		pThis->unk0x2c = 0.0f;
	}
	if (d & 0x800) {
		tilt = FUN_0042333f(a->unk0x08);
		if (tilt < 20.0f)
			ok = 1;
		else
			d |= 0x400;
	}
	if (!ok) {
		pitch = a->unk0x50;
		COPY_POSITION(dir, a);
		if ((!(d & 0x400) && d & 0x100 || pThis->unk0x2a && d & 0x200) && pThis->unk0x28) {
			FUN_00447612(c->unk0x10, pThis->unk0x24);
			nIndex = 1;
		}
		else {
			pThis->unk0x28 = 0;
			pThis->unk0x2a = 0;
			FUN_004473e9(c->unk0x10, pThis->unk0x20);
		}
		room = FUN_00447390(c->unk0x10, &dir, &pitch, &height);
		a->unk0x50 = pitch;
		if (nIndex && room == -3) {
			a->unk0x50 = pThis->unk0x24;
			pThis->unk0x2a = 0;
			FUN_0041158c(pThis->unk0x00.unk0x00, 0xb00);
		}
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	}
	if (b->unk0x08 == g_unk0x009ccafc) {
		bEnd = FUN_0042336a(a->unk0x08, 1.0f);
		if (bEnd) {
			if (!(d & 0x400) && d & 0x100)
				pThis->unk0x28 = 1;
			FUN_0042324d(a->unk0x08, 0.0f);
			ok = 1;
		}
		else
			ok = 0;
	}
	else {
		bEnd = 0;
		ok = 1;
	}
	if (ok) {
		now = FUN_0042332b(a->unk0x08);
		if (d & 0x800) {
			if (now == pThis->unk0x18) {
				FUN_0041158c(pThis->unk0x00.unk0x00, 0x800);
				found = 1;
			}
			else {
				wanted = pThis->unk0x18;
				found = 0;
			}
		}
		else
			found = 1;
		if (found) {
			if (d & 0x200 && !pThis->unk0x28) {
				if (now == pThis->unk0x14) {
					wanted = pThis->unk0x16;
					pThis->unk0x2c = 180.0f;
					pThis->unk0x2a = pThis->unk0x1a;
					pThis->unk0x28 = pThis->unk0x1a;
				}
				else
					wanted = pThis->unk0x14;
			}
			else
				wanted = pThis->unk0x16;
		}
		if (wanted != now)
			FUN_004232a3(a->unk0x08, wanted, 0.0f);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004ca537
int FUN_004ca537(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004ca120* pThis = (struct sUnk004ca120*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004ca551
int FUN_004ca551(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004ca120* pThis = (struct sUnk004ca120*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004ca56b
int FUN_004ca56b(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004ca120* pThis = (struct sUnk004ca120*) a;

	*b = &pThis->unk0x24;
	return SAVED_SIZE(struct sUnk004ca120, unk0x24);
}

// FUNCTION: ISLAND2 0x004ca590
int FUN_004ca590(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004ca120* pThis = (struct sUnk004ca120*) a;

	memcpy(&pThis->unk0x24, b, SAVED_SIZE(struct sUnk004ca120, unk0x24));
	return 1;
}

// FUNCTION: ISLAND2 0x004ca5c9
struct sUnk0041abfe* FUN_004ca5c9(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004ca5c9* pData = (struct sUnk004ca5c9*) b;
	struct sUnk004ca120* pThis;

	if (!c) {
		pThis = (struct sUnk004ca120*) FUN_0041c028(sizeof(struct sUnk004ca120), 1, FILE_NAME, 329);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9c30;
	}
	else
		pThis = (struct sUnk004ca120*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x16 = pData->unk0x04;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x18 = pData->unk0x08;
	pThis->unk0x20 = pData->unk0x10;
	if (FUN_00411495(89) == 6)
		pThis->unk0x1a = 0;
	else
		pThis->unk0x1a = 1;
	pThis->unk0x30 = 0.0f;
	pThis->unk0x2c = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004ca6ab
int FUN_004ca6ab(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004ca120* pThis = (struct sUnk004ca120*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004ca6db
int FUN_004ca6db(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004ca6db* pThis = (struct sUnk004ca6db*) b;
	int found;
	int bEnded;
	struct Vector3 from;
	int ended;
	float rate;
	float angle;
	float dist;
	int moved = UNSET_INT;
	float speed;

	found = 0;
	if (b->unk0x08 != g_unk0x009ccafc) {
		pThis->unk0x30 = a->unk0x50;
		FUN_00446b29(c->unk0x10);
		pThis->unk0x38 = 0;
		pThis->unk0x3a = pThis->unk0x28;
		if (pThis->unk0x14 > 0)
			FUN_004232a3(a->unk0x08, pThis->unk0x14, 0.0f);
		else
			FUN_004232a3(a->unk0x08, pThis->unk0x16, 0.0f);
		if (pThis->unk0x1a == -4) {
			dist = FUN_0042333f(pThis->unk0x1c->unk0x08);
			dist += pThis->unk0x20;
			rate = FUN_00423353(a->unk0x08);
			while (dist > rate)
				dist -= rate;
			if (dist < 0.0f)
				dist = 0.0f;
			FUN_0042324d(a->unk0x08, dist);
		}
	}
	angle = a->unk0x50;
	COPY_POSITION(from, a);
	if (pThis->unk0x38)
		FUN_00447612(c->unk0x10, pThis->unk0x30);
	else if (pThis->unk0x1c) {
		FUN_004473e9(c->unk0x10, pThis->unk0x1c);
		moved = 1;
	}
	else if (pThis->unk0x24 >= 0) {
		FUN_004474a2(c->unk0x10, FUN_004478d8(pThis->unk0x26, pThis->unk0x24));
		moved = 1;
	}
	else
		moved = 0;
	if (moved) {
		bEnded = FUN_00447390(c->unk0x10, &from, &angle, &speed);
		a->unk0x50 = angle;
	}
	else
		bEnded = -3;
	if (pThis->unk0x38) {
		if (bEnded == -3)
			found = 1;
		bEnded = FUN_0042336a(a->unk0x08, 1.0f);
	}
	else if (b->unk0x08 == g_unk0x009ccafc) {
		int finished = !pThis->unk0x3a && (d & pThis->unk0x2e) == pThis->unk0x2e ? 1 : 0;
		if (pThis->unk0x1a == -4) {
			dist = FUN_0042333f(pThis->unk0x1c->unk0x08);
			dist += pThis->unk0x20;
			rate = FUN_00423353(a->unk0x08);
			if (dist > rate) {
				if (pThis->unk0x14 > 0)
					FUN_004232a3(a->unk0x08, pThis->unk0x16, 0.0f);
				while (dist > rate)
					dist -= rate;
				if (dist < 0.0f)
					dist = 0.0f;
			}
			FUN_0042324d(a->unk0x08, dist);
		}
		else if (finished) {
			ended = FUN_00423474(a->unk0x08, 1.0f, 0);
			if (ended) {
				if (pThis->unk0x1a < 0) {
					found = 1;
					if (pThis->unk0x1a == -1)
						a->unk0x50 = pThis->unk0x30;
				}
				else if (!pThis->unk0x38) {
					if (pThis->unk0x1a >= 0) {
						pThis->unk0x38 = 1;
						FUN_004232a3(a->unk0x08, pThis->unk0x1a, 0.0f);
					}
					else
						found = 1;
				}
			}
		}
		else {
			bEnded = FUN_0042336a(a->unk0x08, 1.0f);
			if (bEnded) {
				int current = FUN_0042332b(a->unk0x08);
				if (current == pThis->unk0x16) {
					if (pThis->unk0x18 > 0) {
						pThis->unk0x34 += PER_FRAME(1.0f);
						if (pThis->unk0x34 > 30.0f)
							FUN_004232a3(a->unk0x08, pThis->unk0x18, 0.0f);
					}
				}
				else {
					if (current == pThis->unk0x14 && d & 0x8000 && g_unk0x05de207c)
						FUN_00875d62(g_unk0x05de207c->unk0x5c, a, 480.0f);
					FUN_004232a3(a->unk0x08, pThis->unk0x16, 0.0f);
					pThis->unk0x34 = 0.0f;
				}
				if (pThis->unk0x3a > 0) {
					pThis->unk0x3a--;
					if (!pThis->unk0x3a)
						FUN_004b82e0(a, pThis->unk0x2c, pThis->unk0x00.unk0x00, pThis->unk0x2a);
				}
			}
		}
	}
	if (found) {
		if (d & 0x8000) {
			if (g_unk0x05de207c)
				FUN_00875d62(g_unk0x05de207c->unk0x5c, a, 0.0f);
			FUN_0041158c(pThis->unk0x00.unk0x00, 0x8000);
		}
		if (pThis->unk0x00.unk0x0c == pThis->unk0x00.unk0x0e)
			FUN_0041158c(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
		else
			FUN_0041153b(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
	}
	FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	return 1;
}

// FUNCTION: ISLAND2 0x004cacc1
int FUN_004cacc1(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004ca6db* pThis = (struct sUnk004ca6db*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004cacdb
int FUN_004cacdb(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004ca6db* pThis = (struct sUnk004ca6db*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004cad17
int FUN_004cad17(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004ca6db* pThis = (struct sUnk004ca6db*) a;

	*b = &pThis->unk0x30;
	return SAVED_SIZE(struct sUnk004ca6db, unk0x30);
}

// FUNCTION: ISLAND2 0x004cad3c
int FUN_004cad3c(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004ca6db* pThis = (struct sUnk004ca6db*) a;

	memcpy(&pThis->unk0x30, b, SAVED_SIZE(struct sUnk004ca6db, unk0x30));
	return 1;
}

// FUNCTION: ISLAND2 0x004cad75
struct sUnk0041abfe* FUN_004cad75(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004cad75* pData = (struct sUnk004cad75*) b;
	struct sUnk004ca6db* pThis;

	if (!c) {
		pThis = (struct sUnk004ca6db*) FUN_0041c028(sizeof(struct sUnk004ca6db), 1, FILE_NAME, 794);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9c48;
	}
	else
		pThis = (struct sUnk004ca6db*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x16 = pData->unk0x02;
	pThis->unk0x18 = pData->unk0x04;
	pThis->unk0x1a = pData->unk0x06;
	pThis->unk0x1c = pData->unk0x08;
	pThis->unk0x24 = pData->unk0x0c;
	pThis->unk0x26 = pData->unk0x0e;
	pThis->unk0x2a = pData->unk0x14;
	pThis->unk0x2c = pData->unk0x16;
	pThis->unk0x2e = pData->unk0x18;
	pThis->unk0x28 = pData->unk0x1a;
	pThis->unk0x20 = pData->unk0x10;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004cae92
int FUN_004cae92(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004ca6db* pThis = (struct sUnk004ca6db*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004caec2
int FUN_004caec2(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004caec2* pThis = (struct sUnk004caec2*) b;
	int loop;

	if (pThis->unk0x1c == -1)
		return 0;
	loop = FUN_0041153b(pThis->unk0x18, pThis->unk0x14);
	if (pThis->unk0x1c == 1)
		pThis->unk0x1c = -1;
	return 0;
}

// FUNCTION: ISLAND2 0x004caf25
int FUN_004caf25(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004caec2* pThis = (struct sUnk004caec2*) a;

	*b = &pThis->unk0x1c;
	return SAVED_SIZE(struct sUnk004caec2, unk0x1c);
}

// FUNCTION: ISLAND2 0x004caf4a
int FUN_004caf4a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004caec2* pThis = (struct sUnk004caec2*) a;

	memcpy(&pThis->unk0x1c, b, SAVED_SIZE(struct sUnk004caec2, unk0x1c));
	return 1;
}

// FUNCTION: ISLAND2 0x004caf83
struct sUnk0041abfe* FUN_004caf83(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004caf83* pData = (struct sUnk004caf83*) b;
	struct sUnk004caec2* pThis;

	if (!c) {
		pThis = (struct sUnk004caec2*) FUN_0041c028(sizeof(struct sUnk004caec2), 1, FILE_NAME, 1034);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9c60;
	}
	else
		pThis = (struct sUnk004caec2*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = pData->unk0x04;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x1c = pData->unk0x08;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004cb020
int FUN_004cb020(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004caec2* pThis = (struct sUnk004caec2*) b;

	FUN_0041c050(b);
	return 1;
}
