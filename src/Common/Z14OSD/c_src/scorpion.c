#include <math.h>
#include <string.h>

#include "compiler.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGMFIG.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008765e0.h"

#include "Common/Z14OSD/c_hdrs/scorpion.h"
#include "Common/Z14OSD/c_hdrs/unk006011e0.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z14OSD\\c_src\\scorpion.c"

struct sUnk0041af55 g_unk0x008e7bd8 = {FUN_00602d20, FUN_00603881, FUN_00603a16, FUN_0060389b, FUN_006038fc, FUN_006038d7};
struct sUnk0041af55 g_unk0x008e7bf0 = {FUN_00603a46, FUN_00603ad9, FUN_00603c07, FUN_00603af3, FUN_00603b54, FUN_00603b2f};

// The scorpion walks about, and turns to the player and stings when he is near.
// FUNCTION: ISLAND2 0x00602d20
int FUN_00602d20(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00602d20* pThis = (struct sUnk00602d20*) b;
	struct Vector3 dir;
	struct Vector3 below;
	float sqDist;
	struct Vector3 above;
	int done;
	int res;
	struct Vector3 v = UNSET_VECTOR;
	float angleDiff;
	float face;
	float frames;
	float distance;
	float value;

	if (!(pThis->unk0x24 & 0x10)) {
		res = FUN_0087ba30(a, &value, 64.0f, DEGREES(50));
		if (res && res != 4) {
			pThis->unk0x24 = 0x10;
			FUN_00429ff0(g_unk0x05d4daa4, &a->unk0x0c.x);
			pThis->unk0x20 = 0.0f;
			FUN_004232a3(a->unk0x08, 1, 0.0f);
			done = 0;
		}
		else
			done = FUN_0042336a(a->unk0x08, 1.0f);
	}
	else
		done = FUN_0042336a(a->unk0x08, 1.0f);
	switch (pThis->unk0x24) {
	case 1:
	case 0x11:
		if (a->unk0x60 & 1) {
			if (strncmp(a->unk0x00, "SCR0", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da6c, &a->unk0x0c.x);
			if (strncmp(a->unk0x00, "SCR1", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da64, &a->unk0x0c.x);
			if (strncmp(a->unk0x00, "SCR2", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da68, &a->unk0x0c.x);
			if (strncmp(a->unk0x00, "SCR3", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da7c, &a->unk0x0c.x);
			if (strncmp(a->unk0x00, "SCR5", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da70, &a->unk0x0c.x);
			if (strncmp(a->unk0x00, "SCR6", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da74, &a->unk0x0c.x);
			if (strncmp(a->unk0x00, "SCR6", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da74, &a->unk0x0c.x);
			if (strncmp(a->unk0x00, "SCR7", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da84, &a->unk0x0c.x);
			if (strncmp(a->unk0x00, "SCR8", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da88, &a->unk0x0c.x);
			if (strncmp(a->unk0x00, "SCR9", 4) == 0)
				FUN_00429ff0(g_unk0x05d4da80, &a->unk0x0c.x);
		}
		if (done) {
			pThis->unk0x20 -= 1.0f;
			if (pThis->unk0x20 < 0.0f) {
				pThis->unk0x24 = 2;
				pThis->unk0x20 = FUN_004209ae(90.0f) + 30.0f;
			}
		}
		COPY_ROW(dir, a->unk0x0c, 2);
		dir.x *= -0.2f;
		dir.y *= -0.2f;
		dir.z *= -0.2f;
		a->unk0x0c.x += dir.x;
		a->unk0x0c.y += dir.y;
		a->unk0x0c.z += dir.z;
		above.x = above.z = below.x = below.z = 0.0f;
		below.y = -28.0f;
		above.y = 12.0f;
		FUN_008765f4(c, &above, &below, 1, 0x110);
		break;
	case 0x10:
		if (done) {
			pThis->unk0x24 = 0x11;
			FUN_004232a3(a->unk0x08, 2, 0.0f);
			pThis->unk0x20 = -1.0f;
		}
		else {
			frames = FUN_0042333f(a->unk0x08);
			if (frames < 15.0f) {
				v.x = g_unk0x009ccb00->unk0x0c.x - a->unk0x0c.x;
				v.y = g_unk0x009ccb00->unk0x0c.y - a->unk0x0c.y;
				v.z = g_unk0x009ccb00->unk0x0c.z - a->unk0x0c.z;
				face = (float) atan2(v.x, v.z);
				pThis->unk0x28 = face;
				if (face < -PI)
					face += 2 * PI;
				else if (face > PI)
					face -= 2 * PI;
			}
			else
				face = pThis->unk0x28;
			angleDiff = a->unk0x50 - face;
			if (angleDiff < -PI)
				angleDiff += 2 * PI;
			else if (angleDiff > PI)
				angleDiff -= 2 * PI;
			if (((float) fabs(angleDiff)) < DEGREES(10))
				a->unk0x50 = face;
			else if (angleDiff > 0.0f)
				a->unk0x50 -= DEGREES(10);
			else
				a->unk0x50 += DEGREES(10);
			if (face < -PI)
				face += 2 * PI;
			else if (face > PI)
				face -= 2 * PI;
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, PI + a->unk0x50, 0.0f);
			if (frames < 15.0f) {
				if (frames > 6.0f) {
					if (frames > 12.0f) {
						v.x = g_unk0x009ccb00->unk0x0c.x - a->unk0x0c.x;
						v.y = g_unk0x009ccb00->unk0x0c.y - a->unk0x0c.y;
						v.z = g_unk0x009ccb00->unk0x0c.z - a->unk0x0c.z;
						sqDist = v.x * v.x + v.y * v.y + v.z * v.z;
						if (sqDist <= 4.0f) {
							FUN_00429ff0(g_unk0x05d4daa0, &a->unk0x0c.x);
							FUN_0042a1a0(g_unk0x05d4da90);
							FUN_0041153b(94, 32);
							pThis->unk0x20 = -1.0f;
							pThis->unk0x28 += PI;
							if (pThis->unk0x28 < -PI)
								pThis->unk0x28 += 2 * PI;
							else if (pThis->unk0x28 > PI)
								pThis->unk0x28 -= 2 * PI;
						}
					}
					dir.x = (float) sin(face);
					dir.y = 0.0f;
					dir.z = (float) cos(face);
					dir.x *= 0.8f;
					dir.y *= 0.8f;
					dir.z *= 0.8f;
					sqDist = v.x * v.x + v.y * v.y + v.z * v.z;
					if (sqDist > 2.56f) {
						a->unk0x0c.x += dir.x;
						a->unk0x0c.y += dir.y;
						a->unk0x0c.z += dir.z;
					}
					else if (sqDist < 1.0f) {
						a->unk0x0c.x -= dir.x;
						a->unk0x0c.y -= dir.y;
						a->unk0x0c.z -= dir.z;
					}
				}
			}
			else if (frames > 20.0f) {
				dir.x = (float) sin(face);
				dir.y = 0.0f;
				dir.z = (float) cos(face);
				dir.x *= 0.2f;
				dir.y *= 0.2f;
				dir.z *= 0.2f;
				a->unk0x0c.x += dir.x;
				a->unk0x0c.y += dir.y;
				a->unk0x0c.z += dir.z;
			}
			break;
		}
		FALLTHROUGH;
	case 2:
		pThis->unk0x20 -= PER_FRAME(1.0f);
		if (pThis->unk0x20 < 0.0f) {
			pThis->unk0x20 = FUN_004209ae(5.0f);
			pThis->unk0x24 = 1;
			v.x = pThis->unk0x14.x - a->unk0x0c.x;
			v.y = pThis->unk0x14.y - a->unk0x0c.y;
			v.z = pThis->unk0x14.z - a->unk0x0c.z;
			distance = v.x * v.x + v.y * v.y + v.z * v.z;
			if (distance < 576.0f) {
				v.x = g_unk0x009ccb00->unk0x0c.x - a->unk0x0c.x;
				v.y = g_unk0x009ccb00->unk0x0c.y - a->unk0x0c.y;
				v.z = g_unk0x009ccb00->unk0x0c.z - a->unk0x0c.z;
				a->unk0x50 = ((float) atan2(v.x, v.z)) + PI;
				pThis->unk0x20 = 5.0f;
				if (a->unk0x50 < -PI)
					a->unk0x50 += 2 * PI;
				else if (a->unk0x50 > PI)
					a->unk0x50 -= 2 * PI;
			}
			else if (distance < 576.0f)
				a->unk0x50 += (FUN_004209ae(DEGREES(9)) - DEGREES(4.5f)) * 10.0f;
			else {
				face = (float) atan2(v.x, v.z);
				if (face < -PI)
					face += 2 * PI;
				else if (face > PI)
					face -= 2 * PI;
				angleDiff = a->unk0x50 - face;
				if (angleDiff < -PI)
					angleDiff += 2 * PI;
				else if (angleDiff > PI)
					angleDiff -= 2 * PI;
				if (angleDiff > 0.0f)
					a->unk0x50 -= FUN_004209ae(DEGREES(4.5f)) * 10.0f;
				else
					a->unk0x50 += FUN_004209ae(DEGREES(4.5f)) * 10.0f;
			}
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, PI + a->unk0x50, 0.0f);
		}
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00603881
int FUN_00603881(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00602d20* pThis = (struct sUnk00602d20*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0060389b
int FUN_0060389b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00602d20* pThis = (struct sUnk00602d20*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x006038d7
int FUN_006038d7(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00602d20* pThis = (struct sUnk00602d20*) a;

	*b = &pThis->unk0x20;
	return SAVED_SIZE(struct sUnk00602d20, unk0x20);
}

// FUNCTION: ISLAND2 0x006038fc
int FUN_006038fc(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00602d20* pThis = (struct sUnk00602d20*) a;

	memcpy(&pThis->unk0x20, b, SAVED_SIZE(struct sUnk00602d20, unk0x20));
	return 1;
}

// FUNCTION: ISLAND2 0x00603935
struct sUnk0041abfe* FUN_00603935(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00602d20* pThis;

	if (!c) {
		pThis = (struct sUnk00602d20*) FUN_0041c028(sizeof(struct sUnk00602d20), 1, FILE_NAME, 462);
		pThis->unk0x00.unk0x04 = &g_unk0x008e7bd8;
	}
	else
		pThis = (struct sUnk00602d20*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x24 = 1;
	pThis->unk0x20 = FUN_004209ae(3.0f);
	COPY_POSITION(pThis->unk0x14, a);
	FUN_004232a3(a->unk0x08, 2, 0.0f);
	FUN_0042b150(a, 255, 1);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00603a16
int FUN_00603a16(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00602d20* pThis = (struct sUnk00602d20*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00603a46
int FUN_00603a46(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00603a46* pThis = (struct sUnk00603a46*) b;
	int done;

	if (g_unk0x009ccafc != pThis->unk0x00.unk0x08)
		FUN_004232a3(a->unk0x08, 112, 0.0f);
	else {
		done = FUN_0042336a(a->unk0x08, 1.0f);
		if (done) {
			FUN_0041158c(94, 32);
			FUN_004232a3(a->unk0x08, g_unk0x009749b8, 0.0f);
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00603ad9
int FUN_00603ad9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00603a46* pThis = (struct sUnk00603a46*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00603af3
int FUN_00603af3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00603a46* pThis = (struct sUnk00603a46*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00603b2f
int FUN_00603b2f(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00603a46* pThis = (struct sUnk00603a46*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk00603a46, unk0x18);
}

// FUNCTION: ISLAND2 0x00603b54
int FUN_00603b54(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00603a46* pThis = (struct sUnk00603a46*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk00603a46, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00603b8d
struct sUnk0041abfe* FUN_00603b8d(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00603a46* pThis;

	if (!c) {
		pThis = (struct sUnk00603a46*) FUN_0041c028(sizeof(struct sUnk00603a46), 1, FILE_NAME, 753);
		pThis->unk0x00.unk0x04 = &g_unk0x008e7bf0;
	}
	else
		pThis = (struct sUnk00603a46*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00603c07
int FUN_00603c07(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00603a46* pThis = (struct sUnk00603a46*) b;

	FUN_0041c050(b);
	return 1;
}
