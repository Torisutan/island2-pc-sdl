#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/BrickBot.h"
#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "compiler.h"
#include "DrawHUD.h"
#include "FileLayout.h"
#include "Manager.h"
#include "Pizza.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041aa00.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk00426290.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk008765e0.h"
#include "unk00881810.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\BrickBot.c"

float g_unk0x05d4a370;
int g_unk0x05d4a374;
int g_unk0x008b9d70 = 289;
float g_unk0x008b9da8 = 4.0f;
short g_unk0x008b9de0[8] = { 369, 370, 371, 372, 373, 374, 375 };
struct sUnk0041af55 g_unk0x008b9d78 = {FUN_004cb510, FUN_004cb916, FUN_004cc4f7, FUN_004cc233, FUN_004cc329, FUN_004cc24d};
struct sUnk0041af55 g_unk0x008b9d90 = {FUN_004cc527, FUN_004ccbe7, FUN_004ccf99, FUN_004ccd7b, FUN_004ccddc, FUN_004ccdb7};
struct sUnk0041af55 g_unk0x008b9db0 = {FUN_004ccfc9, 0, FUN_004cd211, 0, FUN_004cd123, FUN_004cd0fe};
struct sUnk0041af55 g_unk0x008b9dc8 = {FUN_004cd241, FUN_004ce152, FUN_004ce384, FUN_004ce19e, FUN_004ce1ff, FUN_004ce1da};

// FUNCTION: ISLAND2 0x004cb510
int FUN_004cb510(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004cb510* pThis = (struct sUnk004cb510*) b;
	int mask;
	struct Vector3 place;
	struct Vector3 offset;
	int loop;

	if (pThis->unk0x94)
		mask = FUN_0086d603(pThis->unk0x94->unk0x5c);
	else
		return 0;
	if (mask & 0x4000) {
		FUN_0086d549(pThis->unk0x94->unk0x5c, 0x2000000, 2);
		return 0;
	}
	if (!(mask & 0x2000000))
		FUN_0086d549(pThis->unk0x94->unk0x5c, 0x2000000, 0);
	if (b->unk0x08 != g_unk0x009ccafc) {
		FUN_0044731d(c->unk0x10, a);
		pThis->unk0xac = 0;
	}
	if (pThis->unk0x18 == 3) {
		*(struct Vector3*) &a->unk0x4c = *(struct Vector3*) &pThis->unk0x94->unk0x4c;
		a->unk0x0c = pThis->unk0x94->unk0x0c;
		a->unk0x0c.y += 4.0f;
	}
	else {
		FUN_00426290(a->unk0x04, 14);
		COPY_ROW(offset, pThis->unk0x94->unk0x0c, 2);
		offset.x *= -pThis->unk0x14;
		offset.y *= -pThis->unk0x14;
		offset.z *= -pThis->unk0x14;
		COPY_POSITION(place, pThis->unk0x94);
		place.x += offset.x;
		place.y += offset.y;
		place.z += offset.z;
		if (b->unk0x08 != g_unk0x009ccafc) {
			pThis->unk0x98 = 4;
			for (loop = 0; loop < 5; loop++) {
				pThis->unk0x1c[loop] = place;
				pThis->unk0x58[loop] = *(struct Vector3*) &pThis->unk0x94->unk0x4c;
			}
			loop = 0;
		}
		else {
			pThis->unk0x98++;
			if (pThis->unk0x98 >= 5) {
				pThis->unk0x98 = 0;
				loop = 1;
			}
			else {
				loop = pThis->unk0x98 + 1;
				if (loop >= 5)
					loop = 0;
			}
			pThis->unk0x1c[pThis->unk0x98] = place;
			pThis->unk0x58[pThis->unk0x98] = *(struct Vector3*) &pThis->unk0x94->unk0x4c;
		}
		FUN_00421f40(&a->unk0x0c, pThis->unk0x58[loop].x, pThis->unk0x58[loop].y, pThis->unk0x58[loop].z);
		a->unk0x50 = pThis->unk0x58[loop].y;
		COPY_VECTOR(a->unk0x0c, pThis->unk0x1c[loop]);
	}
	FUN_0044714a(FUN_0086d63c(pThis->unk0x94->unk0x5c), c->unk0x10, pThis->unk0x14);
	FUN_00447139(c->unk0x10, a);
	FUN_004465cf(c->unk0x10, 1, 2);
	return 1;
}

// Evidence: the goto shows as a jump that stands on its own behind the return, and the empty branch as an extra jmp.
// FUNCTION: ISLAND2 0x004cb916
int FUN_004cb916(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cb510* pThis = (struct sUnk004cb510*) b;
	int found = UNSET_INT;
	float rnd;
	float length;
	int current;
	int bDone;
	int anim = UNSET_INT;
	float turn;
	float time;

	FUN_0041153b(pThis->unk0x00.unk0x00, 131072);
	if (!(a->unk0x60 & 1)) {
		turn = FUN_0042333f(pThis->unk0x94->unk0x08);
		pThis->unk0xb8 = turn;
		pThis->unk0xb0 = -1;
		pThis->unk0xb4 = -1;
		return 1;
	}
	switch (pThis->unk0xac) {
	case 1:
		turn = FUN_0042333f(pThis->unk0x94->unk0x08);
		if (turn < 2.0f) {
			if (pThis->unk0x18 == 3) {
			}
			else if (pThis->unk0x00.unk0x0c & 1 && !(pThis->unk0x00.unk0x0e & 1))
				found = 1;
			else {
				rnd = FUN_004209ae(10.0f);
				if (rnd > 5.0f)
					found = 1;
				else
					found = 0;
			}
			if (found) {
				pThis->unk0xac = 2;
				FUN_004232a3(a->unk0x08, 254, turn);
				turn = FUN_0042333f(a->unk0x08);
				pThis->unk0xb4 = -1;
				pThis->unk0xbc = 0;
			}
			else {
				pThis->unk0xac = 3;
				FUN_004232a3(a->unk0x08, g_unk0x008b9d70, turn);
				pThis->unk0xac = 0;
			}
		}
		else
			goto normal;
		break;
	case 2:
		turn = FUN_0042333f(pThis->unk0x94->unk0x08);
		bDone = FUN_00423474(a->unk0x08, 1.0f, 0);
		turn = FUN_0042333f(a->unk0x08);
		pThis->unk0xbc++;
		if (bDone) {
			turn = FUN_0042333f(a->unk0x08);
			pThis->unk0xac = 0;
			FUN_0086d549(pThis->unk0x94->unk0x5c, 2, 0);
			pThis->unk0xa8 = 0.0f;
		}
		break;
	case 3:
		bDone = FUN_00423474(a->unk0x08, 1.0f, 0);
		time = FUN_0042333f(a->unk0x08);
		if (bDone) {
			if (pThis->unk0x00.unk0x0c == pThis->unk0x00.unk0x0e)
				FUN_0041158c(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
			else
				FUN_0041153b(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
		}
		else if (time >= g_unk0x05d4a370) {
			FUN_0086d549(pThis->unk0x94->unk0x5c, 4, 0);
			FUN_0086d549(pThis->unk0x94->unk0x5c, 0x2000000, 2);
		}
		break;
	default:
normal:
		current = FUN_0042332b(pThis->unk0x94->unk0x08);
		anim = FUN_0042332b(a->unk0x08);
		if (anim != pThis->unk0xb4)
			pThis->unk0xb0 = -1;
		else if (anim == 291)
			pThis->unk0xb0 = -1;
		if (pThis->unk0xb0 == -1) {
			turn = FUN_0042333f(pThis->unk0x94->unk0x08);
			anim = FUN_004cbfd4(current, pThis);
			pThis->unk0xb4 = anim;
			pThis->unk0xb8 = turn;
			time = turn;
			FUN_004232a3(a->unk0x08, anim, pThis->unk0xb8);
			pThis->unk0xb0 = current;
		}
		else if (current != pThis->unk0xb0) {
			length = FUN_00423353(a->unk0x08);
			time = FUN_0042333f(a->unk0x08);
			if (length - 2.0f > time)
				FUN_0042324d(a->unk0x08, time + 2.0f);
			else {
				FUN_0042324d(a->unk0x08, length - 1.0f);
				anim = FUN_004cbfd4(current, pThis);
				pThis->unk0xb4 = anim;
				FUN_004232a3(a->unk0x08, anim, 0.0f);
				pThis->unk0xb0 = current;
			}
			pThis->unk0xb8 = FUN_0042333f(a->unk0x08);
		}
		else {
			turn = FUN_0042333f(pThis->unk0x94->unk0x08);
			if (turn < pThis->unk0xb8) {
				bDone = FUN_0042336a(a->unk0x08, 1.0f);
				time = FUN_0042333f(a->unk0x08);
			}
			else {
				if (turn - 2.0f > pThis->unk0xb8)
					time = pThis->unk0xb8 + 2.0f;
				else
					time = turn;
				FUN_0042324d(a->unk0x08, time);
			}
			pThis->unk0xb8 = time;
		}
		length = FUN_00423353(a->unk0x08);
		if (time >= length) {
			pThis->unk0xb8 = FUN_0042333f(pThis->unk0x94->unk0x08);
			FUN_0042324d(a->unk0x08, length - 1.0f);
		}
		pThis->unk0xa8 += PER_FRAME(1.0f);
		if (pThis->unk0xa8 > 360.0f) {
			if ((current == 13 || current == 115) && pThis->unk0x18 != 3) {
				pThis->unk0xac = 1;
				pThis->unk0xa8 = -1000.0f;
			}
			else
				pThis->unk0xa8 = FUN_004209ae(120.0f);
		}
		break;
	}
	if (anim == 41 && pThis->unk0x18 == 3)
		a->unk0x0c.y -= 0.5f;
	return 1;
}

// Unproven: the case labels inside the two tests; the tables of the original lead there.
// FUNCTION: ISLAND2 0x004cbfd4
int FUN_004cbfd4(int a, struct sUnk004cb510* b)
{
	if (b->unk0x18 == 3) {
		switch (a) {
		case 116:
			return 116;
		case 120:
		case 130:
			return 120;
		case 113:
		case 121:
		case 133:
			return 291;
		}
		return 41;
	}
	switch (a) {
	case 13:
	case 115:
		if (b->unk0x18 == 1) {
		FALLTHROUGH;
	case 275:
			return 141;
		}
		if (b->unk0x18 == 2) {
		FALLTHROUGH;
	case 141:
			return 142;
		}
		FALLTHROUGH;
	case 142:
		return 275;
	case 133:
		return 291;
	case 116:
		if (b->unk0x18 == 1) {
		FALLTHROUGH;
	case 144:
			return 145;
		}
		FALLTHROUGH;
	case 145:
		return 144;
	}
	return a;
}

// FUNCTION: ISLAND2 0x004cc233
int FUN_004cc233(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004cb510* pThis = (struct sUnk004cb510*) b;

	return 1;
}

static const struct FilePart saved004cb510[] = {
	FILE_PART(0x1c, struct sUnk004cb510, unk0x1c),
	FILE_POINTER(0x94, struct sUnk004cb510, unk0x94)
};

// FUNCTION: ISLAND2 0x004cc24d
int FUN_004cc24d(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004cb510* pThis = (struct sUnk004cb510*) a;

	if (!*b)
		return -1;
	else {
		int n;
		char name[4];
		int total;
		char* out;

		out = (char*) *b;
		name[0] = 0;
		name[1] = 0;
		name[2] = 0;
		name[3] = 0;
		total = 0;
		n = 164;
		WriteLayout(out, pThis, 0xc0, saved004cb510, PART_COUNT(saved004cb510));
		total += n;
		out += n;
		n = 4;
		if (!pThis->unk0x94)
			memcpy(out, name, n);
		else
			memcpy(out, pThis->unk0x94, n);
		total += n;
		return total;
	}
}

// FUNCTION: ISLAND2 0x004cc329
int FUN_004cc329(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004cb510* pThis = (struct sUnk004cb510*) a;
	char name[8];
	int part;
	int length;
	char* source;

	source = (char*) b;
	length = 0;
	part = 164;
	LoadLayout(pThis, source, 0xc0, saved004cb510, PART_COUNT(saved004cb510));
	length += part;
	source += part;
	part = 4;
	memcpy(name, source, part);
	length += part;
	pThis->unk0x94 = FUN_00413999(name);
	return 1;
}

// FUNCTION: ISLAND2 0x004cc3d5
struct sUnk0041abfe* FUN_004cc3d5(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004cc3d5* pData = (struct sUnk004cc3d5*) b;
	struct sUnk004cb510* pThis;

	if (!c) {
		pThis = (struct sUnk004cb510*) FUN_0041c028(sizeof(struct sUnk004cb510), 1, FILE_NAME, 653);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9d78;
	}
	else
		pThis = (struct sUnk004cb510*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x94 = pData->unk0x00;
	pThis->unk0x98 = 0;
	pThis->unk0x14 = pData->unk0x04 * 8.0f;
	pThis->unk0xa8 = 0.0f;
	pThis->unk0xb0 = -1;
	pThis->unk0xb8 = 0.0f;
	pThis->unk0xac = 0;
	if (pData->unk0x08 > 0)
		pThis->unk0x18 = pData->unk0x08;
	else {
		pThis->unk0x18 = g_unk0x05d4a374;
		g_unk0x05d4a374++;
		if (g_unk0x05d4a374 > 2)
			g_unk0x05d4a374 = 0;
	}
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004cc4f7
int FUN_004cc4f7(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cb510* pThis = (struct sUnk004cb510*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004cc527
int FUN_004cc527(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004cc527* pThis = (struct sUnk004cc527*) b;
	int ended;
	int type;

	type = FUN_00411495(88);
	if (pThis->unk0x22) {
		if (pThis->unk0x22 == -1) {
			FUN_004114b7(pThis->unk0x00.unk0x00, 16384);
			FUN_00433730(pThis->unk0x18, 1, 1, 1);
			FUN_00433730(pThis->unk0x14, 1, 1, 1);
			a->unk0x60 &= ~2;
			pThis->unk0x20 = 0;
		}
		else {
			pThis->unk0x1c -= PER_FRAME(0.2f);
			if (pThis->unk0x1c <= 0.0f) {
				pThis->unk0x22 = -1;
				FUN_004114b7(pThis->unk0x00.unk0x00, 16384);
				FUN_00433730(pThis->unk0x18, 1, 1, 1);
				FUN_00433730(pThis->unk0x14, 1, 1, 1);
				pThis->unk0x20 = 0;
			}
			else
				FUN_00422342(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z, pThis->unk0x1c, pThis->unk0x1c, pThis->unk0x1c);
		}
		return 1;
	}
	if (d & 0x1000000) {
		pThis->unk0x26 = -1;
		d |= 0x3000;
	}
	else {
		if (!(d & 0x4020000) && !(d & 0x3000)) {
			if (pThis->unk0x2a) {
				if (FUN_0042336a(a->unk0x08, 1.0f)) {
					pThis->unk0x2a = 0;
					pThis->unk0x2c = 60.0f;
					return 0;
				}
				return 1;
			}
			if (type > 51) {
				if (pThis->unk0x2c > 0.0f)
					pThis->unk0x2c -= PER_FRAME(1.0f);
				if (d & 0x200 && pThis->unk0x2c <= 0.0f) {
					pThis->unk0x2a = 1;
					FUN_004232a3(a->unk0x08, 112, 0.0f);
					return 1;
				}
			}
			return 0;
		}
		if (type > 51)
			return 0;
	}
	if (!(d & 0x1000)) {
		if (pThis->unk0x22 < 0) {
			FUN_004114b7(pThis->unk0x00.unk0x00, 0);
			a->unk0x60 &= ~2;
			c->unk0x0c &= ~2;
			FUN_00433730(pThis->unk0x18, 1, 1, 1);
			FUN_00433730(pThis->unk0x14, 1, 1, 1);
			pThis->unk0x20 = 0;
		}
		return 0;
	}
	if (d & 0x10000) {
		pThis->unk0x24 = 0;
		pThis->unk0x26 = 3;
		FUN_0041158c(pThis->unk0x00.unk0x00, 0x10000);
	}
	else if (pThis->unk0x24) {
		if (d & 0x1000000) {
			pThis->unk0x26 = -1;
			pThis->unk0x24 = 0;
			FUN_0041158c(pThis->unk0x00.unk0x00, 0xfe);
			FUN_0041153b(pThis->unk0x00.unk0x00, 1);
		}
		else {
			if (d & 0x2000) {
				pThis->unk0x26 = FUN_00875c16(a);
				if (pThis->unk0x26) {
					pThis->unk0x24 = 0;
					FUN_0041158c(pThis->unk0x00.unk0x00, 0xfe);
					FUN_0041153b(pThis->unk0x00.unk0x00, 1);
					FUN_00429ff0(g_unk0x05d49e30, &a->unk0x0c.x);
				}
				if (pThis->unk0x28 > 2) {
					FUN_0041153b(pThis->unk0x28, 1);
					FUN_0087b811(a, 1, 0);
					FUN_0041158c(pThis->unk0x28, 0x20000);
				}
				return 1;
			}
			FUN_0041158c(pThis->unk0x00.unk0x00, 0x1000);
			return 0;
		}
	}
	if (pThis->unk0x25) {
		FUN_004336d0(pThis->unk0x18, &a->unk0x0c);
		FUN_00433730(pThis->unk0x18, 2, 1, 1);
		a->unk0x60 &= ~0x40;
		if (pThis->unk0x26 == 1) {
			FUN_004232a3(a->unk0x08, 148, 0.0f);
			pThis->unk0x20 = 5;
		}
		else if (pThis->unk0x26 == 2) {
			FUN_004232a3(a->unk0x08, 207, 0.0f);
			pThis->unk0x20 = 5;
		}
		else {
			FUN_004232a3(a->unk0x08, 149, 0.0f);
			pThis->unk0x20 = 4;
		}
		pThis->unk0x25 = 0;
	}
	else if (pThis->unk0x20) {
		FUN_008765e0(c);
		if (d & 0x2000) {
			pThis->unk0x26 = FUN_00875c16(a);
			if (pThis->unk0x26)
				pThis->unk0x20 = 5;
		}
		ended = FUN_0042336a(a->unk0x08, 1.0f);
		if (ended == 1 || ended == 2) {
			if (pThis->unk0x20 == 5) {
				FUN_004232a3(a->unk0x08, 149, 0.0f);
				pThis->unk0x20--;
			}
			else {
				pThis->unk0x20--;
				if (!pThis->unk0x20)
					FUN_004232a3(a->unk0x08, 283, 0.0f);
			}
		}
	}
	else {
		ended = FUN_0042336a(a->unk0x08, 1.0f);
		if (ended == 1 || ended == 2) {
			a->unk0x60 |= 0x40;
			FUN_00447346(c->unk0x10, a);
			FUN_0041158c(pThis->unk0x00.unk0x00, 0x1000);
			FUN_0041158c(pThis->unk0x00.unk0x00, 0x1000000);
			FUN_00433730(pThis->unk0x18, 1, 1, 1);
			pThis->unk0x24 = 1;
			pThis->unk0x25 = 1;
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004ccbe7
int FUN_004ccbe7(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cc527* pThis = (struct sUnk004cc527*) b;
	struct sUnk0044406e* actor;

	if (!(a->unk0x60 & 1))
		return 1;
	if (pThis->unk0x22)
		return 1;
	actor = a->unk0x5c;
	if (actor->unk0x18 < g_unk0x008b9da8) {
		pThis->unk0x22 = 10;
		pThis->unk0x1c = 0.9f;
		FUN_004114ea(82, 1);
		FUN_004114ea(166, 1000);
		FUN_004114ea(18, 1000);
		FUN_0042a1a0(g_unk0x05de1ce0);
		FUN_004336d0(pThis->unk0x14, &a->unk0x0c);
		FUN_00433730(pThis->unk0x14, 2, 1, 1);
		switch (a->unk0x00[2]) {
		case 89:
			FUN_0041153b(142, 1);
			break;
		case 82:
			FUN_0041153b(142, 2);
			break;
		case 71:
			FUN_0041153b(142, 4);
			break;
		case 66:
			FUN_0041153b(142, 8);
			break;
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004ccd7b
int FUN_004ccd7b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004cc527* pThis = (struct sUnk004cc527*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004ccdb7
int FUN_004ccdb7(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004cc527* pThis = (struct sUnk004cc527*) a;

	*b = &pThis->unk0x1c;
	return SAVED_TO(0x30, 0x1c);
}

// FUNCTION: ISLAND2 0x004ccddc
int FUN_004ccddc(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004cc527* pThis = (struct sUnk004cc527*) a;

	memcpy(&pThis->unk0x1c, b, SAVED_TO(0x30, 0x1c));
	if (pThis->unk0x20 && pThis->unk0x22 != -1)
		FUN_00433730(pThis->unk0x18, 2, 1, 1);
	return 1;
}

// FUNCTION: ISLAND2 0x004cce41
struct sUnk0041abfe* FUN_004cce41(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004cce41* pData = (struct sUnk004cce41*) b;
	struct sUnk004cc527* pThis;
	struct sUnk0044406e* actor;

	actor = a->unk0x5c;
	if (!c) {
		pThis = (struct sUnk004cc527*) FUN_0041c028(sizeof(struct sUnk004cc527), 1, FILE_NAME, 1208);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9d90;
	}
	else
		pThis = (struct sUnk004cc527*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = 0;
	pThis->unk0x00.unk0x0e = 0;
	pThis->unk0x14 = FUN_004335f0("Explode01.par", &a->unk0x0c, 0.0f, 4.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
	pThis->unk0x18 = FUN_00433660("swirl01.swl", &a->unk0x0c, 0.0f, 3.2f, -2.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
	pThis->unk0x22 = 0;
	FUN_004465cf(actor->unk0x10, 1, 2);
	pThis->unk0x24 = 1;
	pThis->unk0x25 = 1;
	pThis->unk0x2a = 0;
	pThis->unk0x2c = 0.0f;
	pThis->unk0x28 = pData->unk0x00;
	if (pThis->unk0x28 > 1)
		FUN_0041153b(pThis->unk0x28, 131072);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004ccf99
int FUN_004ccf99(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cc527* pThis = (struct sUnk004cc527*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004ccfc9
int FUN_004ccfc9(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004ccfc9* pThis = (struct sUnk004ccfc9*) b;
	int which;
	int mask;
	struct sUnk004cb510* bot;
	struct sUnk00401b8e* other;
	struct sUnk0041abfe* node;

	pThis->unk0x18 -= PER_FRAME(1.0f);
	if (pThis->unk0x18 <= 0.0f) {
		which = (int) FUN_004209ae(6.0f);
		FUN_00426290(a->unk0x04, which);
		pThis->unk0x18 = 6.0f;
	}
	if (FUN_00446ba4(c->unk0x10)) {
		other = FUN_00446bc9(c->unk0x10);
		if (other) {
			mask = FUN_0086d603(other->unk0x5c);
			if (!(mask & 0x2000000)) {
				node = c->unk0x00;
				while (node) {
					if (node->unk0x04 == &g_unk0x008b9d78 && node->unk0x0c != 1) {
						bot = (struct sUnk004cb510*) node;
						bot->unk0x94 = other;
						FUN_0041153b(node->unk0x00, 8);
						break;
					}
					node = node->unk0x10;
				}
			}
		}
	}
	return 0;
}

// FUNCTION: ISLAND2 0x004cd0fe
int FUN_004cd0fe(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004ccfc9* pThis = (struct sUnk004ccfc9*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk004ccfc9, unk0x18);
}

// FUNCTION: ISLAND2 0x004cd123
int FUN_004cd123(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004ccfc9* pThis = (struct sUnk004ccfc9*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk004ccfc9, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x004cd15c
struct sUnk0041abfe* FUN_004cd15c(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004cd15c* pData = (struct sUnk004cd15c*) b;
	struct sUnk004ccfc9* pThis;
	int state;

	if (!c) {
		pThis = (struct sUnk004ccfc9*) FUN_0041c028(sizeof(struct sUnk004ccfc9), 1, FILE_NAME, 1585);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9db0;
	}
	else
		pThis = (struct sUnk004ccfc9*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	state = FUN_00411495(d);
	if (!(state & 0x4000))
		FUN_004114b7(d, 0);
	pThis->unk0x18 = 6.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004cd211
int FUN_004cd211(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004ccfc9* pThis = (struct sUnk004ccfc9*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004cd241
int FUN_004cd241(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004cd241* pThis = (struct sUnk004cd241*) b;
	struct Vector3 vNext;
	int swap;
	struct Vector3 normal;
	struct Vector3 vTo;
	float ownAngle;
	int n;
	float angleOld;
	struct Vector3 there;
	struct Vector3 pos;
	float step;
	struct Vector3 middle;
	float dirAngle;
	float quarter;
	float radius;
	float fYaw;
	int index;
	struct Vector3 ray;
	float angleNext;
	int prev;
	struct Vector3 delta;
	float distPrev;
	struct Vector3 from;
	float distNext;
	struct Vector3 to;
	struct Vector3 away;

	if (pThis->unk0x2c > 90.0f)
		return 1;
	if (g_unk0x009ccafc != pThis->unk0x00.unk0x08) {
		switch (pThis->unk0x24) {
		case 0:
			FUN_004232a3(a->unk0x08, 180, 0.0f);
			break;
		case 1:
			FUN_004232a3(a->unk0x08, 144, 0.0f);
			break;
		default:
			FUN_004232a3(a->unk0x08, pThis->unk0x20, 0.0f);
			break;
		}
		if (g_unk0x009ccafc < 10 || FUN_00411495(88) == 54) {
			if (pThis->unk0x14 > 0)
				FUN_00447297(c->unk0x10, a, pThis->unk0x14);
			else
				FUN_00447297(c->unk0x10, a, g_unk0x008b9de0[pThis->unk0x2a]);
		}
	}
	FUN_00446771(c->unk0x10, &radius);
	radius *= 8.0f;
	switch (pThis->unk0x24) {
	case 1:
		if (FUN_0042336a(a->unk0x08, 1.0f)) {
			pThis->unk0x24 = 0;
			FUN_004232a3(a->unk0x08, 180, 0.0f);
		}
		else
			break;
		FALLTHROUGH;
	case 0:
		if (!pThis->unk0x1c)
			pThis->unk0x1c = g_unk0x009ccb00;
		COPY_POSITION(to, pThis->unk0x1c);
		COPY_POSITION(there, a);
		if (pThis->unk0x14 < 0)
			FUN_004478a9(1, g_unk0x008b9de0[pThis->unk0x2a], &middle);
		else
			FUN_004478a9(1, pThis->unk0x14, &middle);
		vTo.x = to.x - there.x;
		vTo.y = to.y - there.y;
		vTo.z = to.z - there.z;
		vTo.y = 0.0f;
		step = vTo.x * vTo.x + vTo.y * vTo.y + vTo.z * vTo.z;
		if (pThis->unk0x14 == -2)
			swap = 0;
		else {
			pThis->unk0x30 += PER_FRAME(1.0f);
			if (pThis->unk0x30 > 300.0f) {
				swap = 1;
				pThis->unk0x30 = 0.0f;
			}
			else
				swap = 0;
		}
		if (!swap) {
			pos.x = to.x - middle.x;
			pos.y = to.y - middle.y;
			pos.z = to.z - middle.z;
			away.x = middle.x - there.x;
			away.y = middle.y - there.y;
			away.z = middle.z - there.z;
			dirAngle = atan2(pos.x, pos.z);
			if (dirAngle < -PI)
				dirAngle += 2 * PI;
			else if (dirAngle > PI)
				dirAngle -= 2 * PI;
			ownAngle = atan2(away.x, away.z);
			if (ownAngle < -PI)
				ownAngle += 2 * PI;
			else if (ownAngle > PI)
				ownAngle -= 2 * PI;
			fYaw = ownAngle - dirAngle;
			if (fYaw < -PI)
				fYaw += 2 * PI;
			else if (fYaw > PI)
				fYaw -= 2 * PI;
			if (fYaw < -DEGREES(10))
				quarter = -PI / 2;
			else if (fYaw > DEGREES(10))
				quarter = PI / 2;
			else
				quarter = 0.0f;
			if (quarter != 0.0f || pThis->unk0x00.unk0x08 != g_unk0x009ccafc) {
				if (quarter == 0.0f)
					a->unk0x50 = ownAngle + PI / 2;
				else
					a->unk0x50 = ownAngle + quarter;
				FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
			}
			if (quarter != 0.0f) {
				FUN_008765e0(c);
				COPY_ROW(delta, a->unk0x0c, 2);
				delta.x *= PER_FRAME(0.2f);
				delta.y *= PER_FRAME(0.2f);
				delta.z *= PER_FRAME(0.2f);
				a->unk0x0c.x += delta.x;
				a->unk0x0c.y += delta.y;
				a->unk0x0c.z += delta.z;
				away.x = a->unk0x0c.x - middle.x;
				away.y = a->unk0x0c.y - middle.y;
				away.z = a->unk0x0c.z - middle.z;
				FUN_00881810(&away);
				pThis->unk0x38.x = away.x * radius;
				pThis->unk0x38.y = away.y * radius;
				pThis->unk0x38.z = away.z * radius;
				a->unk0x0c.x = middle.x + pThis->unk0x38.x;
				a->unk0x0c.y = middle.y + pThis->unk0x38.y;
				a->unk0x0c.z = middle.z + pThis->unk0x38.z;
				FUN_0042336a(a->unk0x08, 1.0f);
				pThis->unk0x34 = 0.0f;
			}
			else {
				pThis->unk0x34 += PER_FRAME(1.0f);
				if (pThis->unk0x34 > 90.0f && pThis->unk0x14 == -1) {
					pThis->unk0x24 = 1;
					pThis->unk0x34 = 0.0f;
					FUN_004232a3(a->unk0x08, 144, 0.0f);
					FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
				}
			}
		}
		else if (pThis->unk0x14 < 0) {
			index = pThis->unk0x2a + 1;
			if (index >= 7)
				index = 0;
			prev = pThis->unk0x2a - 1;
			if (prev < 0)
				prev = 6;
			FUN_004478a9(1, g_unk0x008b9de0[index], &vNext);
			FUN_004478a9(1, g_unk0x008b9de0[prev], &from);
			ray.x = to.x - vNext.x;
			ray.y = to.y - vNext.y;
			ray.z = to.z - vNext.z;
			normal.x = to.x - from.x;
			normal.y = to.y - from.y;
			normal.z = to.z - from.z;
			distNext = ray.x * ray.x + ray.y * ray.y + ray.z * ray.z;
			distPrev = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
			pThis->unk0x28 = pThis->unk0x2a;
			if (distNext < distPrev)
				pThis->unk0x2a = prev;
			else
				pThis->unk0x2a = index;
			FUN_004232a3(a->unk0x08, pThis->unk0x20, 0.0f);
			pThis->unk0x24 = 3;
			FUN_004468e4(c->unk0x10, g_unk0x008b9de0[pThis->unk0x2a], 0);
		}
		else {
			if (pThis->unk0x16)
				FUN_004b82e0(a, pThis->unk0x1a, pThis->unk0x16, pThis->unk0x18);
			pThis->unk0x30 = 0.0f;
		}
		break;
	case 3:
		FUN_008765e0(c);
		COPY_POSITION(there, a);
		FUN_004478a9(1, g_unk0x008b9de0[pThis->unk0x28], &middle);
		FUN_004478a9(1, g_unk0x008b9de0[pThis->unk0x2a], &vNext);
		ray.x = vNext.x - there.x;
		ray.y = vNext.y - there.y;
		ray.z = vNext.z - there.z;
		angleNext = atan2(ray.x, ray.z);
		if (angleNext < -PI)
			angleNext += 2 * PI;
		else if (angleNext > PI)
			angleNext -= 2 * PI;
		away.x = middle.x - there.x;
		away.y = middle.y - there.y;
		away.z = middle.z - there.z;
		angleOld = atan2(away.x, away.z);
		if (angleOld < -PI)
			angleOld += 2 * PI;
		else if (angleOld > PI)
			angleOld -= 2 * PI;
		fYaw = angleNext - angleOld;
		if (fYaw < -PI)
			fYaw += 2 * PI;
		else if (fYaw > PI)
			fYaw -= 2 * PI;
		if ((float) fabs(fYaw) < PI / 2) {
			a->unk0x50 = angleNext;
			pThis->unk0x24 = 2;
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
			COPY_ROW(away, a->unk0x0c, 0);
			pThis->unk0x38.x = away.x * radius;
			pThis->unk0x38.y = away.y * radius;
			pThis->unk0x38.z = away.z * radius;
			COPY_ROW(delta, a->unk0x0c, 2);
			delta.x *= PER_FRAME(0.4f);
			delta.y *= PER_FRAME(0.4f);
			delta.z *= PER_FRAME(0.4f);
			a->unk0x0c.x += delta.x;
			a->unk0x0c.y += delta.y;
			a->unk0x0c.z += delta.z;
		}
		else {
			if (fYaw < 0.0f)
				a->unk0x50 = angleOld + PI / 2;
			else
				a->unk0x50 = angleOld - PI / 2;
			FUN_008765e0(c);
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
			COPY_ROW(delta, a->unk0x0c, 2);
			delta.x *= PER_FRAME(0.2f);
			delta.y *= PER_FRAME(0.2f);
			delta.z *= PER_FRAME(0.2f);
			a->unk0x0c.x += delta.x;
			a->unk0x0c.y += delta.y;
			a->unk0x0c.z += delta.z;
			away.x = a->unk0x0c.x - middle.x;
			away.y = a->unk0x0c.y - middle.y;
			away.z = a->unk0x0c.z - middle.z;
			FUN_00881810(&away);
			pThis->unk0x38.x = away.x * radius;
			pThis->unk0x38.y = away.y * radius;
			pThis->unk0x38.z = away.z * radius;
			a->unk0x0c.x = middle.x + pThis->unk0x38.x;
			a->unk0x0c.y = middle.y + pThis->unk0x38.y;
			a->unk0x0c.z = middle.z + pThis->unk0x38.z;
			FUN_0042336a(a->unk0x08, 1.0f);
		}
		break;
	case 2:
		FUN_008765e0(c);
		n = FUN_00447390(c->unk0x10, &a->unk0x0c.position, &a->unk0x50, &distNext);
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		if (n == -1) {
			FUN_004232a3(a->unk0x08, 180, 0.0f);
			pThis->unk0x24 = 0;
			pThis->unk0x34 = 0.0f;
			FUN_00447297(c->unk0x10, a, g_unk0x008b9de0[pThis->unk0x2a]);
		}
		else {
			COPY_ROW(delta, a->unk0x0c, 2);
			delta.x *= PER_FRAME(0.4f);
			delta.y *= PER_FRAME(0.4f);
			delta.z *= PER_FRAME(0.4f);
			a->unk0x0c.x += delta.x;
			a->unk0x0c.y += delta.y;
			a->unk0x0c.z += delta.z;
			FUN_0042336a(a->unk0x08, 1.0f);
		}
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004ce152
int FUN_004ce152(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cd241* pThis = (struct sUnk004cd241*) b;

	if (a->unk0x60 & 1)
		pThis->unk0x2c = 0.0f;
	else
		pThis->unk0x2c += PER_FRAME(1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x004ce19e
int FUN_004ce19e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004cd241* pThis = (struct sUnk004cd241*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004ce1da
int FUN_004ce1da(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004cd241* pThis = (struct sUnk004cd241*) a;

	*b = &pThis->unk0x24;
	return SAVED_TO(0x44, 0x24);
}

// FUNCTION: ISLAND2 0x004ce1ff
int FUN_004ce1ff(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004cd241* pThis = (struct sUnk004cd241*) a;

	memcpy(&pThis->unk0x24, b, SAVED_TO(0x44, 0x24));
	return 1;
}

// FUNCTION: ISLAND2 0x004ce238
struct sUnk0041abfe* FUN_004ce238(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004ce238* pData = (struct sUnk004ce238*) b;
	struct sUnk004cd241* pThis;
	struct sUnk0044406e* actor;

	if (!c) {
		pThis = (struct sUnk004cd241*) FUN_0041c028(sizeof(struct sUnk004cd241), 1, FILE_NAME, 2191);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9dc8;
	}
	else
		pThis = (struct sUnk004cd241*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x30 = 0.0f;
	pThis->unk0x2a = 0;
	pThis->unk0x2c = 0.0f;
	pThis->unk0x24 = 0;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x14 = pData->unk0x04;
	pThis->unk0x16 = pData->unk0x06;
	pThis->unk0x18 = pData->unk0x08;
	pThis->unk0x1a = pData->unk0x0a;
	pThis->unk0x1c = pData->unk0x0c;
	actor = a->unk0x5c;
	if (pData->unk0x00)
		pThis->unk0x20 = pData->unk0x00;
	else
		pThis->unk0x20 = 218;
	if (pThis->unk0x14 <= 0)
		FUN_00447297(actor->unk0x10, a, g_unk0x008b9de0[pThis->unk0x2a]);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004ce384
int FUN_004ce384(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cd241* pThis = (struct sUnk004cd241*) b;

	FUN_0041c050(b);
	return 1;
}
