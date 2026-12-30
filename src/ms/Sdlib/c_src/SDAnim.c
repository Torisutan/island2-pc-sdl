#include <direct.h>
#include <math.h>
#include <stddef.h>
#include <string.h>

#include "PCDBG_File.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00421f40.h"
#include "unk00424d80.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sdlib\\c_src\\SDAnim.c"

// One frame: where the root is, and the rotation of each bone. The file has only as many rotations as there are bones.
struct sUnk009ce258 {
	struct Vector3 unk0x00;
	struct sUnk00424d80 unk0x0c[86];
};

// An animation. The bones, sUnk00423587, follow the last frame.
struct sUnk0042336a {
	int unk0x00; // flags; 0x10 repeats
	int unk0x04; // how many bones
	int unk0x08; // how many frames
	char unk0x0c[1]; // the frames
};

struct sUnk00423587 {
	struct Vector3 unk0x00;
	int unk0x0c; // the bone it hangs on
};

// The animations of a file.
struct sUnk00422dff {
	int unk0x00;
	struct sUnk0042336a* unk0x04[1];
};

// An animation that plays.
struct sUnk004230e2 {
	int unk0x00;
	int unk0x04; // flags; 1 for matrices of its own, 2 for no blending between frames
	struct sUnk0042336a* unk0x08;
	int unk0x0c; // its number in unk0x1c
	float unk0x10; // the frame
	int unk0x14; // how many bones
	struct sUnk00423587* unk0x18;
	struct sUnk00422dff* unk0x1c;
	struct Matrix4* unk0x20;
};

float g_unk0x008a0850 = 1.0f;
int g_unk0x008a0858 = -1;
// GLOBAL: ISLAND2 0x009ce258
struct sUnk009ce258 g_unk0x009ce258;
// The matrices that all share, and whose they are at the moment.
// GLOBAL: ISLAND2 0x009ce7d0
struct sUnk004230e2* g_unk0x009ce7d0;
// GLOBAL: ISLAND2 0x009ce7d4
int g_unk0x009ce7d4;
// GLOBAL: ISLAND2 0x009ce7d8
struct Matrix4* g_unk0x009ce7d8;
// GLOBAL: ISLAND2 0x009ce7dc
int g_unk0x009ce7dc;

float g_unk0x008a0854 = 1.0f;

// An animation that does not repeat stops at its length, one behind the last frame, and the original reads on there.
static int FrameInside(struct sUnk0042336a* anim, int frame)
{
	return frame >= anim->unk0x08 && anim->unk0x08 > 0 ? anim->unk0x08 - 1 : frame;
}

// FUNCTION: ISLAND2 0x00422d50
void FUN_00422d50(int a)
{
	if (a)
		g_unk0x008a0858 = -1;
	else
		g_unk0x008a0858 = 1;
}

// FUNCTION: ISLAND2 0x00422d71
int FUN_00422d71(int a)
{
	int res;

	g_unk0x009ce7d8 = (struct Matrix4*) FUN_0041c028(a * sizeof(struct Matrix4), 1, FILE_NAME, 65);
	if (g_unk0x009ce7d8) {
		g_unk0x009ce7d4 = a;
		g_unk0x009ce7dc = 0;
		g_unk0x009ce7d0 = 0;
		res = 1;
	} else
		res = 0;
	return res;
}

// FUNCTION: ISLAND2 0x00422dcf
void FUN_00422dcf()
{
	if (g_unk0x009ce7d8) {
		FUN_0041c050(g_unk0x009ce7d8);
		g_unk0x009ce7d8 = 0;
		g_unk0x009ce7d4 = 0;
	}
}

// FUNCTION: ISLAND2 0x00422dff
void* FUN_00422dff(const char* name)
{
	int idx;
	struct sUnk00422dff* p;
	char type[4];
	struct sUnk00422dff* res;
	int total;
	int dataSize;
	int tableSize;
	int offset;
	char* data;
	int n;
	FILE* fp;

	res = 0;
	fp = FUN_0041db33(name, "rb", FILE_NAME, 121);
	if (fp) {
		FUN_0041d640(type, 1, 4, fp);
		if (memcmp(type, "ABLK", 4) == 0) {
			FUN_0041d640(&total, 4, 1, fp);
			p = (struct sUnk00422dff*) FUN_0041c028(offsetof(struct sUnk00422dff, unk0x04) + total * sizeof(struct sUnk0042336a*), 1, FILE_NAME, 129);
			if (p) {
				p->unk0x00 = total;
				for (idx = 0; idx < total; idx++) {
					FUN_0041d640(type, 1, 4, fp);
					if (memcmp(type, "ASKL", 4) != 0 && memcmp(type, "ANIM", 4) != 0) {
						// Evidence: the extra jmp of an empty branch. Perhaps a report of an unknown type stood here.
					} else {
						FUN_0041d640(&dataSize, 4, 1, fp);
						p->unk0x04[idx] = (struct sUnk0042336a*) FUN_0041c028(dataSize, 1, FILE_NAME, 140);
						if (p->unk0x04[idx])
							FUN_0041d640(p->unk0x04[idx], dataSize, 1, fp);
					}
				}
				res = p;
			}
		} else {
			FUN_0041d994(fp, 0, SEEK_END);
			dataSize = FUN_0041d901(fp);
			FUN_0041d994(fp, 0, SEEK_SET);
			FUN_0041d640(&total, 4, 1, fp);
			FUN_0041d994(fp, 0, SEEK_SET);
			// The file has the number of animations and where each is. The pointers to them stand before the whole of it.
			tableSize = offsetof(struct sUnk00422dff, unk0x04) + total * sizeof(struct sUnk0042336a*);
			p = (struct sUnk00422dff*) FUN_0041c028(tableSize + dataSize, 1, FILE_NAME, 152);
			if (p) {
				data = (char*) p + tableSize;
				FUN_0041d640(data, dataSize, 1, fp);
				p->unk0x00 = total;
				for (n = 0; n < total; n++) {
					memcpy(&offset, data + (n + 1) * sizeof(int), sizeof(int));
					p->unk0x04[n] = (struct sUnk0042336a*) (data + offset);
				}
				res = p;
			}
		}
		FUN_0041dbd9(fp, FILE_NAME, 173);
	}
	return res;
}

// FUNCTION: ISLAND2 0x0042308f
void FUN_0042308f(void* a)
{
	struct sUnk00422dff* p = (struct sUnk00422dff*) a;
	int i;

	if (p) {
		for (i = 0; i < p->unk0x00; i++)
			FUN_0041c050(p->unk0x04[i]);
		FUN_0041c050(p);
	}
}

// FUNCTION: ISLAND2 0x004230e2
void* FUN_004230e2(void* a, int b)
{
	struct sUnk00422dff* anims = (struct sUnk00422dff*) a;
	struct sUnk004230e2* retval = 0;
	int numBones = 0;
	struct sUnk004230e2* inst;
	struct sUnk0042336a* cur;
	char* parents;

	if (!anims)
		return 0;
	if (!anims->unk0x04[0])
		return 0;
	inst = (struct sUnk004230e2*) FUN_0041c028(sizeof(struct sUnk004230e2), 1, FILE_NAME, 212);
	if (inst) {
		inst->unk0x04 = b;
		inst->unk0x08 = anims->unk0x04[0];
		inst->unk0x0c = 0;
		inst->unk0x10 = 0;
		if (anims->unk0x04[0]) {
			cur = anims->unk0x04[0];
			numBones = cur->unk0x04;
			parents = (char*) cur;
			parents += offsetof(struct sUnk0042336a, unk0x0c);
			parents += cur->unk0x08 * (cur->unk0x04 * sizeof(struct sUnk00424d80) + sizeof(struct Vector3));
			inst->unk0x14 = numBones;
			inst->unk0x18 = (struct sUnk00423587*) parents;
		}
		inst->unk0x1c = anims;
		if ((b & 1) && numBones)
			inst->unk0x20 = (struct Matrix4*) FUN_0041c028(numBones * sizeof(struct Matrix4), 1, FILE_NAME, 242);
		else
			inst->unk0x20 = 0;
		retval = inst;
	}
	return retval;
}

// FUNCTION: ISLAND2 0x00423211
void FUN_00423211(void* a)
{
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;

	if (inst) {
		if (inst->unk0x04 & 1)
			FUN_0041c050(inst->unk0x20);
		FUN_0041c050(inst);
	}
}

// FUNCTION: ISLAND2 0x0042324d
int FUN_0042324d(void* a, float b)
{
	int res = 0;
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;

	if (inst->unk0x08 && b >= 0.0f && inst->unk0x08->unk0x08 >= b) {
		inst->unk0x10 = b;
		res = 1;
	}
	return res;
}

// FUNCTION: ISLAND2 0x004232a3
int FUN_004232a3(void* a, int b, float c)
{
	int res = 0;
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;
	struct sUnk00422dff* anims = inst->unk0x1c;

	if (b >= 0 && b < anims->unk0x00) {
		inst->unk0x0c = b;
		inst->unk0x08 = anims->unk0x04[b];
		if (inst->unk0x08 && c >= 0.0f && inst->unk0x08->unk0x08 >= c) {
			inst->unk0x10 = c;
			res = 1;
		}
	}
	return res;
}

// FUNCTION: ISLAND2 0x0042332b
int FUN_0042332b(void* a)
{
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;

	return inst->unk0x0c;
}

// FUNCTION: ISLAND2 0x0042333f
float FUN_0042333f(void* a)
{
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;

	return inst->unk0x10;
}

// FUNCTION: ISLAND2 0x00423353
float FUN_00423353(void* a)
{
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;

	return inst->unk0x08->unk0x08;
}

// Plays on by b. Returns 1 if the animation began again, 2 if it ended.
// FUNCTION: ISLAND2 0x0042336a
int FUN_0042336a(void* a, float b)
{
	float length;
	int res = 0;
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;

	if (inst->unk0x08) {
		inst->unk0x10 += b * g_unk0x008a0850;
		length = inst->unk0x08->unk0x08;
		if (length < 1.0f)
			length = 1.0f;
		if (inst->unk0x08->unk0x00 & 0x10) {
			if (inst->unk0x10 >= length) {
				do {
					inst->unk0x10 -= length;
				} while (inst->unk0x10 >= length);
				res = 1;
			}
		} else if (length - 1.0f < inst->unk0x10) {
			if (length > 1.0f) {
				do {
					inst->unk0x10 -= length - 1.0f;
				} while (length - 1.0f < inst->unk0x10);
			} else
				inst->unk0x10 = 0;
			res = 2;
		}
	}
	return res;
}

// FUNCTION: ISLAND2 0x00423474
int FUN_00423474(void* a, float b, int c)
{
	float length;
	int res = 0;
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;

	if (inst->unk0x08) {
		inst->unk0x10 += b * g_unk0x008a0850;
		if (c & 0x10) {
			length = inst->unk0x08->unk0x08;
			if (inst->unk0x10 >= length) {
				do {
					inst->unk0x10 -= length;
				} while (inst->unk0x10 >= length);
				res = 1;
			}
		} else {
			length = inst->unk0x08->unk0x08;
			if (inst->unk0x10 > length) {
				inst->unk0x10 = length;
				res = 2;
			}
		}
	}
	return res;
}

// FUNCTION: ISLAND2 0x0042352a
int FUN_0042352a(void* a, float b)
{
	int res = 0;
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;
	float frame;
	float limit;

	if (inst->unk0x08) {
		frame = 1.0f + inst->unk0x10 + b * g_unk0x008a0850;
		limit = inst->unk0x08->unk0x08;
		if (frame > limit)
			res = 2;
	}
	return res;
}

// FUNCTION: ISLAND2 0x00423587
void FUN_00423587(struct Matrix4* a, struct sUnk009ce258* b, struct sUnk00423587* c, int d, struct Matrix4* e)
{
	struct Matrix4* p = a;
	struct sUnk00424d80* rot = b->unk0x0c;
	struct Matrix4 mtx;
	int i;

	FUN_004253dd(&mtx, rot);
	mtx.x = -b->unk0x00.x;
	mtx.y = b->unk0x00.y;
	mtx.z = b->unk0x00.z;
	FUN_004225e5(p, e, &mtx);
	for (i = 1; i < d; i++) {
		p++;
		c++;
		rot++;
		FUN_004253dd(&mtx, rot);
		mtx.x = g_unk0x008a0858 * c->unk0x00.x;
		mtx.y = c->unk0x00.y;
		mtx.z = c->unk0x00.z;
		FUN_004225e5(p, &a[c->unk0x0c], &mtx);
	}
}

// FUNCTION: ISLAND2 0x00423666
struct sUnk00423587* FUN_00423666(void* a)
{
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;

	return inst->unk0x18;
}

// Works out the matrices of all bones. Returns how many there are.
// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x0042367a
int FUN_0042367a(void* a, struct Matrix4* b)
{
	int size;
	int numBones = 0;
	struct sUnk004230e2* inst;
	struct sUnk0042336a* anim;
	struct sUnk009ce258* pose;
	struct sUnk009ce258* key0;
	float interp;
	struct Matrix4* mats;
	struct sUnk009ce258* key1;
	float temp;
	int frameNo;
	int i;
	struct sUnk00423587* skeleton;

	inst = (struct sUnk004230e2*) a;
	anim = inst->unk0x08;
	numBones = inst->unk0x14;
	mats = inst->unk0x20;
	if (!mats) {
		mats = g_unk0x009ce7d8;
		g_unk0x009ce7dc = inst->unk0x14;
		g_unk0x009ce7d0 = inst;
	}
	interp = inst->unk0x10;
	temp = floor(interp);
	frameNo = FrameInside(anim, temp);
	size = numBones * sizeof(struct sUnk00424d80) + sizeof(struct Vector3);
	key0 = (struct sUnk009ce258*) &anim->unk0x0c[frameNo * size];
	interp -= temp;
	if ((inst->unk0x04 & 2) || interp < 0.1f)
		pose = key0;
	else {
		key1 = (struct sUnk009ce258*) (frameNo + 1 < anim->unk0x08 ? (char*) key0 + size : anim->unk0x0c);
		pose = &g_unk0x009ce258;
		pose->unk0x00.x = (key1->unk0x00.x - key0->unk0x00.x) * interp + key0->unk0x00.x;
		pose->unk0x00.y = (key1->unk0x00.y - key0->unk0x00.y) * interp + key0->unk0x00.y;
		pose->unk0x00.z = (key1->unk0x00.z - key0->unk0x00.z) * interp + key0->unk0x00.z;
		FUN_004257b5(pose->unk0x0c, key0->unk0x0c, key1->unk0x0c, interp, anim->unk0x04);
	}
	skeleton = inst->unk0x18;
	FUN_00423587(mats, pose, skeleton, numBones, b);
	return numBones;
}

// FUNCTION: ISLAND2 0x0042380e
int FUN_0042380e(void* a)
{
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;

	return inst->unk0x14;
}

// FUNCTION: ISLAND2 0x00423822
struct Matrix4* FUN_00423822(void* a)
{
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;
	struct Matrix4* mats = inst->unk0x20;

	if (!mats && inst == g_unk0x009ce7d0)
		mats = g_unk0x009ce7d8;
	return mats;
}

// FUNCTION: ISLAND2 0x00423858
struct Matrix4* FUN_00423858(void* a, int b)
{
	struct sUnk004230e2* inst = (struct sUnk004230e2*) a;
	struct Matrix4* mats = inst->unk0x20;

	if (!mats) {
		if (inst == g_unk0x009ce7d0)
			mats = g_unk0x009ce7d8 + b;
		else
			mats = 0;
	} else
		mats += b;
	return mats;
}

// Works out the matrix of the bone d alone.
// FUNCTION: ISLAND2 0x004238af
struct Matrix4* FUN_004238af(struct Matrix4* a, struct sUnk009ce258* b, struct sUnk00423587* c, int d)
{
	struct Matrix4* ret = a;
	struct Matrix4* mats;
	struct Matrix4* to;
	struct Matrix4 local;
	struct sUnk00423587* pJoint;

	if (a) {
		mats = g_unk0x009ce7d8;
		g_unk0x009ce7dc = 0;
		g_unk0x009ce7d0 = 0;
		FUN_00422878(mats);
		while (d) {
			pJoint = &c[d];
			FUN_004253dd(&local, &b->unk0x0c[d]);
			local.x = -pJoint->unk0x00.x;
			local.y = pJoint->unk0x00.y;
			local.z = pJoint->unk0x00.z;
			to = mats;
			to++;
			FUN_004225e5(to, &local, mats);
			mats = to;
			d = pJoint->unk0x0c;
		}
		FUN_004253dd(&local, &b->unk0x0c[d]);
		local.x = -b->unk0x00.x;
		local.y = b->unk0x00.y;
		local.z = b->unk0x00.z;
		FUN_004225e5(a, &local, mats);
	}
	return ret;
}

// FUNCTION: ISLAND2 0x004239bd
int FUN_004239bd(struct Matrix4* a, void* b, int c)
{
	int size;
	int numBones = 0;
	struct sUnk004230e2* inst;
	struct sUnk0042336a* anim;
	struct sUnk009ce258* pose;
	struct sUnk009ce258* key0;
	float interp;
	struct sUnk009ce258* key1;
	float temp;
	int frameNo;
	struct sUnk00423587* skeleton;

	inst = (struct sUnk004230e2*) b;
	anim = inst->unk0x08;
	numBones = inst->unk0x14;
	if (c < 0 || c >= numBones)
		return 0;
	interp = inst->unk0x10;
	temp = floor(interp);
	frameNo = FrameInside(anim, temp);
	size = numBones * sizeof(struct sUnk00424d80) + sizeof(struct Vector3);
	key0 = (struct sUnk009ce258*) &anim->unk0x0c[frameNo * size];
	interp -= temp;
	if ((inst->unk0x04 & 2) || interp < 0.1f)
		pose = key0;
	else {
		key1 = (struct sUnk009ce258*) (frameNo + 1 < anim->unk0x08 ? (char*) key0 + size : anim->unk0x0c);
		pose = &g_unk0x009ce258;
		pose->unk0x00.x = (key1->unk0x00.x - key0->unk0x00.x) * interp + key0->unk0x00.x;
		pose->unk0x00.y = (key1->unk0x00.y - key0->unk0x00.y) * interp + key0->unk0x00.y;
		pose->unk0x00.z = (key1->unk0x00.z - key0->unk0x00.z) * interp + key0->unk0x00.z;
		FUN_004257b5(pose->unk0x0c, key0->unk0x0c, key1->unk0x0c, interp, anim->unk0x04);
	}
	skeleton = inst->unk0x18;
	FUN_004238af(a, pose, skeleton, c);
	return c;
}
