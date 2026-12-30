// No assert names this file.
#include "Collision.h"
#include "notset.h"
#include "SDAnim.h"
#include "unk00401a20.h"
#include "unk008765e0.h"
#include "unk008819f0.h"
#include "unk00881b60.h"
#include "unset.h"

// GLOBAL: ISLAND2 0x00974c4c
int g_unk0x00974c4c = 67;
int g_unk0x05de1e10;

// FUNCTION: ISLAND2 0x008765e0
void FUN_008765e0(struct sUnk0044406e* a)
{
	a->unk0x14 |= 0x10;
}

// FUNCTION: ISLAND2 0x008765f4
void FUN_008765f4(struct sUnk0044406e* a, struct Vector3* b, struct Vector3* c, int d, int e)
{
	g_unk0x05de1e10 = 1;
	a->unk0x20.unk0x44 = 0;
	a->unk0x20.unk0x24 = 0.0f;
	a->unk0x20.unk0x28 = 0.1f;
	a->unk0x20.unk0x18 = *c;
	a->unk0x20.unk0x00 = *b;
	a->unk0x20.unk0x2c = d;
	a->unk0x20.unk0x3c = e | 0x1003;
	if (a->unk0x20.unk0x40 < 0.0f)
		a->unk0x20.unk0x40 = 32.0f;
}

// FUNCTION: ISLAND2 0x00876688
void FUN_00876688(struct sUnk0044406e* a, struct Vector3* b, struct Vector3* c, int d, int e)
{
	g_unk0x05de1e10 = 1;
	a->unk0x20.unk0x44 = 0;
	a->unk0x20.unk0x24 = 0.0f;
	a->unk0x20.unk0x28 = 0.1f;
	a->unk0x20.unk0x18 = *c;
	a->unk0x20.unk0x00 = *b;
	a->unk0x20.unk0x2c = d;
	a->unk0x20.unk0x3c = e | 8;
	if (a->unk0x20.unk0x40 < 0.0f)
		a->unk0x20.unk0x40 = 32.0f;
}

// FUNCTION: ISLAND2 0x00876719
void FUN_00876719(struct sUnk0044406e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, int e, float f, float g, int h)
{
	g_unk0x05de1e10 = 1;
	a->unk0x20.unk0x44 = 0;
	a->unk0x20.unk0x24 = g;
	a->unk0x20.unk0x28 = f;
	a->unk0x20.unk0x18 = *c;
	a->unk0x20.unk0x00 = *b;
	a->unk0x20.unk0x2c = e;
	a->unk0x20.unk0x3c = h;
	if (a->unk0x20.unk0x40 < 0.0f)
		a->unk0x20.unk0x40 = 32.0f;
	if (a->unk0x20.unk0x3c & 4)
		a->unk0x20.unk0x30 = *d;
}

// Unproven: the empty if. The registers show a test there; without flag 8 the two vectors are not set.
// FUNCTION: ISLAND2 0x008767cb
intptr_t FUN_008767cb(struct sUnk0044406e* a, struct Vector3* b, struct Vector3* c)
{
	if (!(a->unk0x20.unk0x3c & 8)) {
	}
	*b = a->unk0x20.unk0x18;
	*c = a->unk0x20.unk0x0c;
	return a->unk0x20.unk0x44;
}

// FUNCTION: ISLAND2 0x00876808
intptr_t FUN_00876808(struct sUnk0044406e* a)
{
	return a->unk0x20.unk0x44;
}

// FUNCTION: ISLAND2 0x00876813
void FUN_00876813(struct sUnk00401b8e* a, int b)
{
	int i;
	struct sUnk0044406e* info;
	struct sUnk00876813* check;
	int skip;
	int found;
	struct Vector3 hitPos = UNSET_VECTOR;
	struct Vector3 norm = UNSET_VECTOR;
	float level;

	if (!g_unk0x05de1e10)
		return;
	for (i = 0; i < b; i++) {
		info = a[i].unk0x5c;
		if (!info)
			continue;
		if (!(info->unk0x0c & 2)) {
			info->unk0x20.unk0x44 = 0;
			continue;
		}
		if (!info->unk0x20.unk0x2c) {
			info->unk0x20.unk0x44 = 0;
			continue;
		}
		check = &info->unk0x20;
		if (i == g_unk0x00974c4c)
			found = 1;
		if ((check->unk0x3c & 0x2000) && !(info->unk0x14 & 0x10)) {
			check->unk0x2c = 0;
			check->unk0x44 = NOT_SET;
			continue;
		}
		if ((check->unk0x3c & 0x4000) && !(a[i].unk0x60 & 1)) {
			check->unk0x2c = 0;
			check->unk0x44 = NOT_SET;
			continue;
		}
		skip = check->unk0x3c & 0xe00;
		if ((check->unk0x3c & 0x8000) && info->unk0x18 > info->unk0x1c)
			skip = 0x400;
		if (skip & 0x400) {
			check->unk0x40 += PER_FRAME(1.0f);
			if (check->unk0x40 < 8.0f) {
				check->unk0x2c = 0;
				check->unk0x44 = NOT_SET;
				continue;
			}
			check->unk0x40 = 0.0f;
		}
		else if (skip & 0x200) {
			check->unk0x40 += PER_FRAME(1.0f);
			if (check->unk0x40 < 4.0f) {
				check->unk0x2c = 0;
				check->unk0x44 = NOT_SET;
				continue;
			}
			check->unk0x40 = 0.0f;
		}
		if (check->unk0x3c & 1) {
			check->unk0x00.x = a[i].unk0x0c.x + check->unk0x00.x;
			check->unk0x00.y = a[i].unk0x0c.y + check->unk0x00.y;
			check->unk0x00.z = a[i].unk0x0c.z + check->unk0x00.z;
		}
		found = 0;
		level = -1.0e38f;
		if (check->unk0x3c & 0x10) {
			check->unk0x0c = check->unk0x00;
			level = FUN_00881a12(&check->unk0x00, 4.0f);
			if (level > -1.0e38f) {
				if (level - check->unk0x00.y > check->unk0x18.y) {
					check->unk0x0c.y = level;
					check->unk0x18.y = level - check->unk0x00.y;
					found = 1;
				}
				hitPos = check->unk0x0c;
			}
		}
		if (check->unk0x3c & 0x20) {
			check->unk0x0c = check->unk0x00;
			level = FUN_00881b65(&check->unk0x00, 4.0f, (int*) (intptr_t) check->unk0x2c);
			if (level > -1.0e38f) {
				if (level - check->unk0x00.y > check->unk0x18.y) {
					check->unk0x0c.y = level;
					check->unk0x18.y = level - check->unk0x00.y;
					found = 1;
				}
				hitPos = check->unk0x0c;
			}
			check->unk0x2c = 3;
		}
		if (!(check->unk0x3c & 0x40)) {
			g_unk0x009d0cf4 = 1;
			if (check->unk0x3c & 0x30)
				check->unk0x44 = (intptr_t) FUN_00428a60(&a[i], &check->unk0x00, &check->unk0x18, &norm, &hitPos, check->unk0x2c);
			else
				check->unk0x44 = (intptr_t) FUN_00428210(&a[i], &check->unk0x00, &check->unk0x18, &norm, &hitPos, check->unk0x2c, check->unk0x28, check->unk0x24);
			if (check->unk0x44) {
				if ((check->unk0x3c & 0x1000) && (((struct sUnk00401b8e*) check->unk0x44)->unk0x60 & 0x40) && found) {
					check->unk0x44 = 0;
					hitPos = check->unk0x0c;
				}
				else
					found = 1;
			}
		}
		check->unk0x2c = 0;
		if (found) {
			if (!check->unk0x44)
				check->unk0x44 = 1;
			if (check->unk0x3c & 4) {
				hitPos.x += check->unk0x30.x;
				hitPos.y += check->unk0x30.y;
				hitPos.z += check->unk0x30.z;
			}
			if (check->unk0x3c & 8) {
				check->unk0x18 = norm;
				check->unk0x0c = hitPos;
			}
			if (check->unk0x3c & 2) {
				if (check->unk0x3c & 0x1000)
					a[i].unk0x0c.y = hitPos.y;
				else {
					COPY_VECTOR(a[i].unk0x0c, hitPos);
				}
			}
		}
	}
}
