// Lies next to ms\Graphics\c_src\Effects.c or ms\Graphics\c_src\ModelIni.cpp. Can hold parts of that, or files without a name.
#include "Platform.h"
#include "ModelIni.h"
#include "unk00404fb0.h"
#include "unk00868f30.h"

#define NUM_CORNERS 4

// The vertex where an edge leaves the screen.
struct sUnk00868f30 g_unk0x05de1c50;

// Cuts a rectangle off at the edges of the screen; gives how many vertices are left. The second array is for the steps between.
// FUNCTION: ISLAND2 0x00868f30
int FUN_00868f30(struct sUnk00868f30* a, struct sUnk00868f30* b)
{
	int side = PlatformSide(g_unk0x00976090.x2 - g_unk0x00976090.x1);
	float left = (float) (g_unk0x00976090.x1 - side);
	float top = (float) g_unk0x00976090.y1;
	float right = (float) (g_unk0x00976090.x2 + side);
	float bottom = (float) g_unk0x00976090.y2;
	struct sUnk00868f30* from;
	struct sUnk00868f30* to;
	int n;
	int count;
	int i;

	to = a;
	count = 0;
	for (i = 0; i < NUM_CORNERS; i++) {
		from = to;
		if (i == NUM_CORNERS - 1)
			to = a;
		else
			to = &a[i + 1];
		if (from->unk0x00 >= left) {
			b[count] = *from;
			count++;
			if (to->unk0x00 < left) {
				b[count] = *FUN_008692a0(from, to, left);
				count++;
			}
		} else if (to->unk0x00 >= left) {
			b[count] = *FUN_008692a0(from, to, left);
			count++;
		}
	}
	if (count < 3)
		return 0;
	n = count;
	to = b;
	count = 0;
	for (i = 0; i < n; i++) {
		from = to;
		if (i == n - 1)
			to = b;
		else
			to = &b[i + 1];
		if (from->unk0x00 <= right) {
			a[count] = *from;
			count++;
			if (to->unk0x00 > right) {
				a[count] = *FUN_008692a0(from, to, right);
				count++;
			}
		} else if (to->unk0x00 <= right) {
			a[count] = *FUN_008692a0(from, to, right);
			count++;
		}
	}
	if (count < 3)
		return 0;
	n = count;
	to = a;
	count = 0;
	for (i = 0; i < n; i++) {
		from = to;
		if (i == n - 1)
			to = a;
		else
			to = &a[i + 1];
		if (from->unk0x04 >= top) {
			b[count] = *from;
			count++;
			if (to->unk0x04 < top) {
				b[count] = *FUN_00869330(from, to, top);
				count++;
			}
		} else if (to->unk0x04 >= top) {
			b[count] = *FUN_00869330(from, to, top);
			count++;
		}
	}
	if (count < 3)
		return 0;
	n = count;
	to = b;
	count = 0;
	for (i = 0; i < n; i++) {
		from = to;
		if (i == n - 1)
			to = b;
		else
			to = &b[i + 1];
		if (from->unk0x04 <= bottom) {
			a[count] = *from;
			count++;
			if (to->unk0x04 > bottom) {
				a[count] = *FUN_00869330(from, to, bottom);
				count++;
			}
		} else if (to->unk0x04 <= bottom) {
			a[count] = *FUN_00869330(from, to, bottom);
			count++;
		}
	}
	if (count < 3)
		return 0;
	return count;
}

// Gives the vertex at which an edge crosses a vertical line.
// FUNCTION: ISLAND2 0x008692a0
struct sUnk00868f30* FUN_008692a0(struct sUnk00868f30* a, struct sUnk00868f30* b, float x)
{
	float t = (x - a->unk0x00) / (b->unk0x00 - a->unk0x00);

	g_unk0x05de1c50.unk0x00 = x;
	g_unk0x05de1c50.unk0x04 = (b->unk0x04 - a->unk0x04) * t + a->unk0x04;
	g_unk0x05de1c50.unk0x08 = (b->unk0x08 - a->unk0x08) * t + a->unk0x08;
	g_unk0x05de1c50.unk0x0c = (b->unk0x0c - a->unk0x0c) * t + a->unk0x0c;
	g_unk0x05de1c50.unk0x14 = (b->unk0x14 - a->unk0x14) * t + a->unk0x14;
	g_unk0x05de1c50.unk0x18 = (b->unk0x18 - a->unk0x18) * t + a->unk0x18;
	g_unk0x05de1c50.unk0x10 = a->unk0x10;
	return &g_unk0x05de1c50;
}

// Gives the vertex at which an edge crosses a horizontal line.
// FUNCTION: ISLAND2 0x00869330
struct sUnk00868f30* FUN_00869330(struct sUnk00868f30* a, struct sUnk00868f30* b, float y)
{
	float t = (y - a->unk0x04) / (b->unk0x04 - a->unk0x04);

	g_unk0x05de1c50.unk0x04 = y;
	g_unk0x05de1c50.unk0x00 = (b->unk0x00 - a->unk0x00) * t + a->unk0x00;
	g_unk0x05de1c50.unk0x0c = (b->unk0x0c - a->unk0x0c) * t + a->unk0x0c;
	g_unk0x05de1c50.unk0x08 = (b->unk0x08 - a->unk0x08) * t + a->unk0x08;
	g_unk0x05de1c50.unk0x14 = (b->unk0x14 - a->unk0x14) * t + a->unk0x14;
	g_unk0x05de1c50.unk0x18 = (b->unk0x18 - a->unk0x18) * t + a->unk0x18;
	g_unk0x05de1c50.unk0x10 = a->unk0x10;
	return &g_unk0x05de1c50;
}

// FUNCTION: ISLAND2 0x008693c0
cUnk8620c0::cUnk8620c0()
{
	FUN_00869a80();
}
