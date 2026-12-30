#include <string.h>

#include "GSMS_MI.h"
#include "PCDBG_File.h"
#include "SDAnim.h"
#include "SDGLIB_Interface.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "unattributed/opt/c_hdrs/unk0040a640.h"
#include "unattributed/opt/c_hdrs/unk0040f790.h"
#include "unattributed/opt/c_hdrs/unk0042a870.h"
#include "unattributed/opt/c_hdrs/unk008619c0.h"
#include "unattributed/opt/c_hdrs/unk00861e40.h"
#include "unattributed/opt/c_hdrs/unk00862050.h"
#include "unk00401a20.h"
#include "unk00421f40.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\GSMS\\c_src\\GSMS_MI.c"

// GLOBAL: ISLAND2 0x009d0c50
int g_unk0x009d0c50;

// FUNCTION: ISLAND2 0x00425810
void FUN_00425810(void* a, int b)
{
	struct sUnk00425a90* mi = (struct sUnk00425a90*) a;

	FUN_0042a870(2);
	if (mi->unk0x10)
		FUN_0041c050(mi->unk0x10);
	mi->unk0x10 = (struct sUnk00425bb0*) FUN_0041c028(b * sizeof(struct sUnk00425bb0), 1, FILE_NAME, 29);
	memset(mi->unk0x10, 0, b * sizeof(struct sUnk00425bb0));
	mi->unk0x04 = b;
	if (mi->unk0x0c)
		FUN_0041c050(mi->unk0x0c);
	mi->unk0x0c = (struct sUnk004258d0*) FUN_0041c028(10 * sizeof(struct sUnk004258d0), 1, FILE_NAME, 34);
	memset(mi->unk0x0c, 0, 10 * sizeof(struct sUnk004258d0));
}

// FUNCTION: ISLAND2 0x004258b0
void FUN_004258b0(struct sUnk00425a90* a, int b, struct Matrix4* c)
{
	a->unk0x0c[b].unk0x0c = c;
}

// FUNCTION: ISLAND2 0x004258d0
void FUN_004258d0(void* a, void* b, int c, int d)
{
	struct sUnk00425a90* mi = (struct sUnk00425a90*) a;

	mi->unk0x0c[d].unk0x08 = (struct sUnk00425a90*) b;
	mi->unk0x0c[d].unk0x04 = c;
	mi->unk0x0c[d].unk0x00 = 1;
	mi->unk0x0c[d].unk0x0c = 0;
}

// FUNCTION: ISLAND2 0x00425910
void FUN_00425910(struct sUnk00425a90* a, int b)
{
	a->unk0x0c[b].unk0x00 = 0;
}

// FUNCTION: ISLAND2 0x00425930
void FUN_00425930(struct sUnk00401b8e* a, struct sUnk00401b8e* b, int c, int d)
{
	FUN_004258d0(a->unk0x04, b->unk0x04, c, d);
	b->unk0x60 &= ~2;
}

// FUNCTION: ISLAND2 0x00425960
void FUN_00425960(struct sUnk00401b8e* a, struct sUnk00401b8e* b, int c)
{
	struct sUnk00425a90* mi = a->unk0x04;

	FUN_004225e5(&b->unk0x0c, &a->unk0x0c, FUN_00423858(a->unk0x08, mi->unk0x0c[c].unk0x04));
	b->unk0x04 = mi->unk0x0c[c].unk0x08;
	FUN_00425910(a->unk0x04, c);
	b->unk0x60 |= 2;
}

// FUNCTION: ISLAND2 0x004259c0
void FUN_004259c0(struct sUnk00425a90* a)
{
	memset(a->unk0x0c, 0, 10 * sizeof(struct sUnk004258d0));
}

// FUNCTION: ISLAND2 0x004259e0
int FUN_004259e0(struct sUnk00425a90* a)
{
	struct Matrix4* m;

	return FUN_008619c0(a->unk0x10->unk0x08, &m);
}

// FUNCTION: ISLAND2 0x00425a00
struct Matrix4* FUN_00425a00(struct sUnk00425a90* a, int b)
{
	struct Matrix4* m;

	if (b >= FUN_008619c0(a->unk0x10->unk0x08, &m))
		return 0;
	if (b < 0)
		return 0;
	return &m[b];
}

// FUNCTION: ISLAND2 0x00425a40
struct sUnk00425a90* FUN_00425a40(int a)
{
	struct sUnk00425a90* p = (struct sUnk00425a90*) FUN_0041c028(a * sizeof(struct sUnk00425a90), 1, FILE_NAME, 114);

	if (p)
		memset(p, 0, a * sizeof(struct sUnk00425a90));
	FUN_0042a870(5);
	return p;
}

// FUNCTION: ISLAND2 0x00425a90
struct sUnk00425a90* FUN_00425a90(struct sUnk00425a90* a, int b)
{
	return &a[b];
}

// FUNCTION: ISLAND2 0x00425aa0
void FUN_00425aa0(unsigned int a, struct sUnk00425a90* b)
{
	unsigned int i;

	if (!a)
		return;
	for (i = 0; i < a; i++) {
		FUN_0041c050(b[i].unk0x0c);
		FUN_0041c050(b[i].unk0x10);
		if (b[i].unk0x14)
			delete b[i].unk0x14;
	}
	FUN_0041c050(b);
}

// FUNCTION: ISLAND2 0x00425af0
void FUN_00425af0(struct sUnk00425a90* a, int b, void* c)
{
	a->unk0x10[b].unk0x08 = c;
}

// FUNCTION: ISLAND2 0x00425b10
void FUN_00425b10(struct sUnk00425a90* a, int b, int c)
{
	a->unk0x10[b].unk0x0c = c;
}

// FUNCTION: ISLAND2 0x00425b30
int FUN_00425b30(struct sUnk00425a90* a, int b)
{
	return a->unk0x10[b].unk0x0c;
}

// FUNCTION: ISLAND2 0x00425b50
void FUN_00425b50(struct sUnk00425a90* a, int b, int c)
{
	a->unk0x10[b].unk0x10 = c;
}

// FUNCTION: ISLAND2 0x00425b70
void FUN_00425b70(struct sUnk00425a90* a, int b)
{
	a->unk0x00 = b;
}

// FUNCTION: ISLAND2 0x00425b80
void FUN_00425b80(struct sUnk00425a90* a, int b, void* c, void* d)
{
	FUN_00861e40(a->unk0x10->unk0x08, b, c, d);
}

// FUNCTION: ISLAND2 0x00425bb0
void FUN_00425bb0(void* a, int b, void* c, int d, int e, float f, int g)
{
	struct sUnk00425a90* mi = (struct sUnk00425a90*) a;

	mi->unk0x10[b].unk0x08 = c;
	mi->unk0x10[b].unk0x04 = f;
	mi->unk0x10[b].unk0x0c = d;
	mi->unk0x10[b].unk0x10 = e;
	mi->unk0x00 = g;
	if (b)
		FUN_00861c90(mi->unk0x10[b].unk0x08, mi->unk0x10->unk0x08);
}

// FUNCTION: ISLAND2 0x00425c10
void FUN_00425c10(int a)
{
	FUN_0040a3a0(a);
}

// FUNCTION: ISLAND2 0x00425c20
void FUN_00425c20(float a)
{
	g_unk0x009d0c50 = (int) (a * 16.0f) < 16;
	FUN_0040a810(g_unk0x009d0c50, a);
}

// FUNCTION: ISLAND2 0x00425c50
void FUN_00425c50(struct sUnk00425c70* a)
{
	FUN_0041c050(a->unk0x00);
	FUN_0041c050(a);
}

// FUNCTION: ISLAND2 0x00425c70
struct sUnk00425c70* FUN_00425c70(const char* name)
{
	FILE* fp = FUN_0041db33(name, "rb", FILE_NAME, 229);
	struct sUnk00425c70* p;
	char id[4];
	float t[9];
	int i;

	if (!fp)
		return 0;
	FUN_0041d640(id, 1, 4, fp);
	if (memcmp(id, "MATA", 4)) {
		FUN_0041dbd9(fp, FILE_NAME, 239);
		return 0;
	}
	p = (struct sUnk00425c70*) FUN_0041c028(sizeof(struct sUnk00425c70), 1, FILE_NAME, 243);
	if (!p) {
		FUN_0041dbd9(fp, FILE_NAME, 246);
		return 0;
	}
	FUN_0041d640(&p->unk0x08, 4, 1, fp);
	FUN_0041d640(&p->unk0x04, 4, 1, fp);
	p->unk0x00 = (struct Matrix4*) FUN_0041c028(p->unk0x08 * p->unk0x04 * sizeof(struct Matrix4), 1, FILE_NAME, 253);
	for (i = 0; i < p->unk0x08 * p->unk0x04; i++) {
		FUN_0041d640(t, 4, 9, fp);
		FUN_00422342(&p->unk0x00[i], t[0], t[1], t[2], -t[3], t[4], t[5], t[6], t[7], t[8]);
	}
	FUN_0041dbd9(fp, FILE_NAME, 264);
	return p;
}

// FUNCTION: ISLAND2 0x00425de0
struct sUnk00425de0* FUN_00425de0(char* name)
{
	FILE* fp = FUN_0041db33(name, "rb", FILE_NAME, 274);
	struct sUnk00425de0* p;
	char id[4];
	int n;
	int i;

	if (!fp)
		return 0;
	FUN_0041d640(id, 1, 4, fp);
	if (memcmp(id, "MATA", 4)) {
		FUN_0041dbd9(fp, FILE_NAME, 284);
		return 0;
	}
	p = (struct sUnk00425de0*) FUN_0041c028(sizeof(struct sUnk00425de0), 1, FILE_NAME, 288);
	if (!p) {
		FUN_0041dbd9(fp, FILE_NAME, 290);
		return 0;
	}
	FUN_0041d640(&n, 4, 1, fp);
	FUN_0041d640(&p->unk0x00, 4, 1, fp);
	p->unk0x00--;
	if (n != 1) {
		FUN_0041c050(p);
		return 0;
	}
	p->unk0x04 = (struct sUnk00425f40*) FUN_0041c028(p->unk0x00 * sizeof(struct sUnk00425f40), 1, FILE_NAME, 304);
	for (i = 0; i < p->unk0x00; i++)
		FUN_0041d640(&p->unk0x04[i], 4, 9, fp);
	p->unk0x00--;
	FUN_0041dbd9(fp, FILE_NAME, 313);
	return p;
}

// FUNCTION: ISLAND2 0x00425f10
void FUN_00425f10(struct sUnk00425de0** a)
{
	if (*a) {
		FUN_0041c050((*a)->unk0x04);
		FUN_0041c050(*a);
	}
}

// Unproven: the structure. The frame of the function shows that the first number and the vectors lie in one of 52 bytes.
// FUNCTION: ISLAND2 0x00425f40
void FUN_00425f40(struct sUnk00425de0* a, struct Matrix4* b, float c)
{
	struct {
		int unk0x00; // the numbers of the two frames
		int unk0x04;
		struct sUnk00425f40* unk0x08;
		struct sUnk00425f40* unk0x0c;
		struct sUnk00425f40 unk0x10; // what lies between them
	} step;

	if (0.0f > c)
		c = 0.0f;
	else if (1.0f < c)
		c = 1.0f;
	c *= a->unk0x00;
	step.unk0x00 = (int) c;
	step.unk0x04 = step.unk0x00 + 1;
	if (step.unk0x04 >= a->unk0x00 - 1)
		step.unk0x04 = a->unk0x00 - 1;
	c -= step.unk0x00;
	step.unk0x0c = &a->unk0x04[step.unk0x04];
	step.unk0x08 = &a->unk0x04[step.unk0x00];
	step.unk0x10.unk0x0c.x = step.unk0x0c->unk0x0c.x - step.unk0x08->unk0x0c.x;
	step.unk0x10.unk0x0c.y = step.unk0x0c->unk0x0c.y - step.unk0x08->unk0x0c.y;
	step.unk0x10.unk0x0c.z = step.unk0x0c->unk0x0c.z - step.unk0x08->unk0x0c.z;
	step.unk0x10.unk0x00.x = step.unk0x0c->unk0x00.x - step.unk0x08->unk0x00.x;
	step.unk0x10.unk0x00.y = step.unk0x0c->unk0x00.y - step.unk0x08->unk0x00.y;
	step.unk0x10.unk0x00.z = step.unk0x0c->unk0x00.z - step.unk0x08->unk0x00.z;
	step.unk0x10.unk0x18.x = step.unk0x0c->unk0x18.x - step.unk0x08->unk0x18.x;
	step.unk0x10.unk0x18.y = step.unk0x0c->unk0x18.y - step.unk0x08->unk0x18.y;
	step.unk0x10.unk0x18.z = step.unk0x0c->unk0x18.z - step.unk0x08->unk0x18.z;
	step.unk0x10.unk0x0c.x *= c;
	step.unk0x10.unk0x0c.y *= c;
	step.unk0x10.unk0x0c.z *= c;
	step.unk0x10.unk0x00.x *= c;
	step.unk0x10.unk0x00.y *= c;
	step.unk0x10.unk0x00.z *= c;
	step.unk0x10.unk0x18.x *= c;
	step.unk0x10.unk0x18.y *= c;
	step.unk0x10.unk0x18.z *= c;
	step.unk0x10.unk0x0c.x += step.unk0x08->unk0x0c.x;
	step.unk0x10.unk0x0c.y += step.unk0x08->unk0x0c.y;
	step.unk0x10.unk0x0c.z += step.unk0x08->unk0x0c.z;
	step.unk0x10.unk0x00.x += step.unk0x08->unk0x00.x;
	step.unk0x10.unk0x00.y += step.unk0x08->unk0x00.y;
	step.unk0x10.unk0x00.z += step.unk0x08->unk0x00.z;
	step.unk0x10.unk0x18.x += step.unk0x08->unk0x18.x;
	step.unk0x10.unk0x18.y += step.unk0x08->unk0x18.y;
	step.unk0x10.unk0x18.z += step.unk0x08->unk0x18.z;
	FUN_00422342(b, step.unk0x10.unk0x00.x, step.unk0x10.unk0x00.y, step.unk0x10.unk0x00.z, -step.unk0x10.unk0x0c.x, step.unk0x10.unk0x0c.y, step.unk0x10.unk0x0c.z, step.unk0x10.unk0x18.x, step.unk0x10.unk0x18.y, step.unk0x10.unk0x18.z);
}

// FUNCTION: ISLAND2 0x00426100
void* FUN_00426100(struct sUnk00425a90* a, int b)
{
	return a->unk0x10[b].unk0x08;
}

// FUNCTION: ISLAND2 0x00426120
void* FUN_00426120(struct sUnk00425a90* a, int b)
{
	return (void*) (intptr_t) a->unk0x10[b].unk0x0c;
}

// FUNCTION: ISLAND2 0x00426140
void FUN_00426140(void* a, struct Matrix4* b, void* c, int d)
{
	FUN_00410e00(b);
	FUN_00861b10(a, c, d);
}

// FUNCTION: ISLAND2 0x00426170
void FUN_00426170(struct sUnk00425a90* a, int b, int c, int* d, int e)
{
	struct sUnk00425a90* p;

	if (b == -1) {
		p = a;
	}
	else {
		p = a->unk0x0c[b].unk0x08;
		if (!a->unk0x0c[b].unk0x00)
			return;
	}
	if ((unsigned int) c < p->unk0x04)
		return;
	if (a->unk0x14) {
		a->unk0x14->FUN_00861fb0(p, d);
		return;
	}
	if (e)
		a->unk0x14 = new (FILE_NAME, 419) cUnk88d968(p, d);
	else
		a->unk0x14 = new (FILE_NAME, 421) cUnk88d95c(p, d);
}
