// No assert names this file.
#include <math.h>
#include <stddef.h>
#include "Common/Z21FSH/c_hdrs/Bertha.h"
#include "Common/Z21FSH/c_hdrs/FSwitch.h"
#include "Common/Z21FSH/c_hdrs/Fishing.h"
#include "Common/Z21FSH/c_hdrs/Shoal.h"
#include "SDAnim.h"
#include "Common/Z21FSH/c_hdrs/unk0081b930.h"
#include "unk00401a20.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk00881810.h"
#include "maths.h"
#include "unset.h"

#define FAR_AWAY 99999.0f

float g_unk0x0094be14 = FAR_AWAY;
struct sUnk0081bd1e* g_unk0x05d516e4;

// Lets the nearest fish swim to the hook and bite.
// Unused space: 4 bytes, here unused.
// FUNCTION: ISLAND2 0x0081b930
void FUN_0081b930()
{
	float angle;
	float dist;
	float unused;
	struct Vector3 d;

	if (g_unk0x05d51570 && g_unk0x05d51570->unk0x98 == 0) {
		if (g_unk0x05d51570->unk0xe4 == 0 && g_unk0x05d516e4) {
			if (g_unk0x05d516e4->unk0x84 == 0) {
				g_unk0x05d516e4->unk0x84 = 1;
				d.x = g_unk0x05d51570->unk0x60.x - g_unk0x05d516e4->unk0x00.x;
				d.y = g_unk0x05d51570->unk0x60.y - g_unk0x05d516e4->unk0x00.y;
				d.z = g_unk0x05d51570->unk0x60.z - g_unk0x05d516e4->unk0x00.z;
				g_unk0x05d516e4->unk0x88.x = d.x * 0.02;
				g_unk0x05d516e4->unk0x88.y = d.y * 0.02;
				g_unk0x05d516e4->unk0x88.z = d.z * 0.02;
				g_unk0x05d516e4->unk0x80 = 50;
				d.x = g_unk0x05d51570->unk0x60.x - g_unk0x05d516e4->unk0x00.x;
				d.y = g_unk0x05d51570->unk0x60.y - g_unk0x05d516e4->unk0x00.y;
				d.z = g_unk0x05d51570->unk0x60.z - g_unk0x05d516e4->unk0x00.z;
				d.y = 0.0f;
				dist = FUN_008818a7(&d);
				angle = (float) atan2(d.x, d.z);
				g_unk0x05d516e4->unk0xb0 = (angle - g_unk0x05d516e4->unk0x18.y) * 0.04f;
			} else if (g_unk0x05d516e4->unk0x80 > 0) {
				if (g_unk0x05d516e4->unk0x80 > 25)
					g_unk0x05d516e4->unk0x18.y += PER_FRAME(g_unk0x05d516e4->unk0xb0);
				g_unk0x05d516e4->unk0x00.x += g_unk0x05d516e4->unk0x88.x;
				g_unk0x05d516e4->unk0x00.y += g_unk0x05d516e4->unk0x88.y;
				g_unk0x05d516e4->unk0x00.z += g_unk0x05d516e4->unk0x88.z;
				g_unk0x05d516e4->unk0x80--;
			} else {
				FUN_0080a3f9("FSH4", 1, 30, 0, 320, 180);
				FUN_00429ff0(g_unk0x05d5159c, &g_unk0x05d51570->unk0x60.x);
				g_unk0x05d51570->unk0x98 = 1;
				g_unk0x05d516e4->unk0xb8 = 1;
				g_unk0x05d516e4->unk0x6c = 60.0f;
				g_unk0x05d51570->unk0xe8 = g_unk0x05d516e4;
				g_unk0x05d51570->unk0xe8->unk0x48 = g_unk0x05d51570->unk0xe8->unk0x00;
				g_unk0x05d51570->unk0xe8->unk0x70 = FAR_AWAY;
			}
		} else if (g_unk0x0094be14 < 8.0f) {
			FUN_0080a3f9("FSH4", 1, 30, 0, 320, 180);
			FUN_00429ff0(g_unk0x05d5159c, &g_unk0x05d51570->unk0x60.x);
			g_unk0x05d51570->unk0x98 = 1;
			g_unk0x05d516e4->unk0xb8 = 1;
			g_unk0x05d516e4->unk0x6c = 30.0f;
			g_unk0x05d51570->unk0xe8 = g_unk0x05d516e4;
			g_unk0x05d51570->unk0xe8->unk0x48 = g_unk0x05d51570->unk0xe8->unk0x00;
			g_unk0x05d51570->unk0xe8->unk0x70 = FAR_AWAY;
		}
	}
	g_unk0x0094be14 = FAR_AWAY;
	g_unk0x05d516e4 = NULL;
}

// Moves one fish: along the path b, or on the line of the fishing rod.
// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x0081bd1e
void FUN_0081bd1e(struct sUnk0081bd1e* a, struct sUnk0080b680* b, struct sUnk00401b8e* c, struct Matrix4* d)
{
	struct Vector3 pos;
	struct Vector3 drift;
	float bend;
	struct Vector3 dir;
	struct Vector3 up;
	struct Vector3 delta;
	float h;
	struct Vector3 side;
	float wave;
	struct Vector3 camera = UNSET_VECTOR;
	float dist = UNSET_FLOAT;
	float scale;

	up.x = 0.0f;
	up.y = 1.0f;
	up.z = 0.0f;
	if (g_unk0x05d51570) {
		COPY_POSITION(camera, g_unk0x05d51570->unk0xc4);
	}
	if (a->unk0xb4) {
		if (g_unk0x05d51570->unk0x98 == 2)
			a->unk0xb4 = 0;
		else {
			a->unk0xa0 += PER_FRAME(a->unk0xa4);
			bend = SCALED_SIN(a->unk0xa0) * (a->unk0xa8 * 1.0f);
			wave = SCALED_SIN(a->unk0xa0 * 2.0f) * (a->unk0x94 * 1.0f);
			dir.x = bend * a->unk0x24.x;
			dir.y = bend * a->unk0x24.y;
			dir.z = bend * a->unk0x24.z;
			drift.x = wave * a->unk0x30.x;
			drift.y = wave * a->unk0x30.y;
			drift.z = wave * a->unk0x30.z;
			if (a->unk0xa4 > PI * 2.0f)
				a->unk0xa4 -= PI * 2.0f;
			pos.x = dir.x + a->unk0x00.x;
			pos.y = dir.y + a->unk0x00.y;
			pos.z = dir.z + a->unk0x00.z;
			pos.x += drift.x;
			pos.y += drift.y;
			pos.z += drift.z;
			if (g_unk0x00975e7c & 8) {
				a->unk0x00.x += a->unk0x30.x;
				a->unk0x00.y += a->unk0x30.y;
				a->unk0x00.z += a->unk0x30.z;
			}
			a->unk0x48 = pos;
			bend = SCALED_COS(a->unk0xa0) * (a->unk0xa8 * 1.0f);
			wave = SCALED_COS(a->unk0xa0 * 2.0f) * (a->unk0x94 * 1.0f);
			dir.x = bend * a->unk0x24.x;
			dir.y = bend * a->unk0x24.y;
			dir.z = bend * a->unk0x24.z;
			drift.x = wave * a->unk0x30.x;
			drift.y = wave * a->unk0x30.y;
			drift.z = wave * a->unk0x30.z;
			dir.x += drift.x;
			dir.y += drift.y;
			dir.z += drift.z;
			FUN_00881810(&dir);
			side.x = up.y * dir.z - up.z * dir.y;
			side.y = up.z * dir.x - up.x * dir.z;
			side.z = up.x * dir.y - up.y * dir.x;
			FUN_00881810(&side);
			d->m[2][0] = dir.x;
			d->m[2][1] = dir.y;
			d->m[2][2] = dir.z;
			d->m[1][0] = up.x;
			d->m[1][1] = up.y;
			d->m[1][2] = up.z;
			d->m[0][0] = side.x;
			d->m[0][1] = side.y;
			d->m[0][2] = side.z;
			d->y = pos.y;
			d->x = pos.x;
			d->z = pos.z;
			dir.x = a->unk0x48.x - camera.x;
			dir.y = a->unk0x48.y - camera.y;
			dir.z = a->unk0x48.z - camera.z;
			a->unk0x70 = (float) sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
			bend = a->unk0x70 * 0.015625f;
			wave = a->unk0x70 * 0.0625f;
			a->unk0xa8 = SCALED(a->unk0xac, bend);
			a->unk0x94 = SCALED(a->unk0xac, wave);
			if (a->unk0x98 > 2.0f)
				a->unk0x98 -= PER_FRAME(0.01f);
		}
	} else {
		if (a->unk0x84 == 0) {
			a->unk0x64 = SCALED_SIN(a->unk0x54) * 0.8f + a->unk0x00.y;
			a->unk0x54 += PER_FRAME(a->unk0x58);
			if (a->unk0x64 > -0.5f)
				a->unk0x64 = -0.5f;
			side.x = b->unk0x2c.x - a->unk0x00.x;
			side.y = b->unk0x2c.y - a->unk0x00.y;
			side.z = b->unk0x2c.z - a->unk0x00.z;
			side.y = 0.0f;
			dist = FUN_008818a7(&side);
			if (dist > 6.0f) {
				h = (float) atan2(side.x, side.z);
				scale = PER_FRAME(a->unk0x68);
				if (dist < 12.0f)
					a->unk0x18.y += (h - a->unk0x18.y) * scale;
				else
					a->unk0x18.y = h;
			}
		}
		FUN_004221e4(d, a->unk0x18.x, a->unk0x18.y, a->unk0x18.z, a->unk0x00.x, a->unk0x64, a->unk0x00.z);
		COPY_ROW(a->unk0x0c, *d, 2);
		scale = PER_FRAME(a->unk0x60);
		if (dist > 4.0f) {
			a->unk0x0c.x = scale * a->unk0x0c.x;
			a->unk0x0c.y = scale * a->unk0x0c.y;
			a->unk0x0c.z = scale * a->unk0x0c.z;
		} else {
			a->unk0x0c.z = 0.0f;
			a->unk0x0c.y = 0.0f;
			a->unk0x0c.x = 0.0f;
		}
		a->unk0x00.x += a->unk0x0c.x;
		a->unk0x00.y += a->unk0x0c.y;
		a->unk0x00.z += a->unk0x0c.z;
		if (a->unk0xb8)
			a->unk0x48 = a->unk0x00;
	}
	if (g_unk0x05d51570) {
		if (a->unk0xb8) {
			if (g_unk0x05d51570->unk0x84 == 11) {
				a->unk0xb8 = 0;
				a->unk0xb4 = 1;
				g_unk0x05d51570->unk0xe8 = a;
				a->unk0x48 = a->unk0x00;
				g_unk0x05d51570->unk0x60 = a->unk0x48;
				COPY_POSITION(camera, g_unk0x05d51570->unk0xc4);
				dir.x = camera.x - g_unk0x05d51570->unk0x60.x;
				dir.y = camera.y - g_unk0x05d51570->unk0x60.y;
				dir.z = camera.z - g_unk0x05d51570->unk0x60.z;
				a->unk0x24.x = dir.y * up.z - dir.z * up.y;
				a->unk0x24.y = dir.z * up.x - dir.x * up.z;
				a->unk0x24.z = dir.x * up.y - dir.y * up.x;
				FUN_00881810(&a->unk0x24);
				a->unk0xa4 = 0.1f;
				a->unk0x30.x = dir.x * 0.01f;
				a->unk0x30.y = dir.y * 0.01f;
				a->unk0x30.z = dir.z * 0.01f;
			} else {
				a->unk0x6c -= PER_FRAME(1.0f);
				if (a->unk0x6c <= 0.0f) {
					a->unk0xb8 = 0;
					a->unk0x84 = 0;
					g_unk0x05d51570->unk0x98 = 2;
				}
			}
		}
		if (g_unk0x05d51570->unk0x98 == 0 && g_unk0x05d51570->unk0x84 == 8) {
			delta.x = a->unk0x00.x - g_unk0x05d51570->unk0x60.x;
			delta.y = a->unk0x00.y - g_unk0x05d51570->unk0x60.y;
			delta.z = a->unk0x00.z - g_unk0x05d51570->unk0x60.z;
			dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
			dist /= 1.0f + g_unk0x05d51570->unk0xb4;
			if (dist < g_unk0x0094be14) {
				g_unk0x0094be14 = dist;
				g_unk0x05d516e4 = a;
			}
		}
	}
}
