#include <crtdbg.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#include "SDError.h"
#include "SDMem2.h"
#include "unk00411490.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sdlib\\c_src\\SDMem2.cpp"

// Written behind every block to notice writes past its end.
#define GUARD 0xbadfebad

// The size is any number, so the guard can be at an odd address.
static void SetGuard(char* p)
{
	unsigned int guard = GUARD;

	memcpy(p, &guard, sizeof(guard));
}

static unsigned int GetGuard(const char* p)
{
	unsigned int guard;

	memcpy(&guard, p, sizeof(guard));
	return guard;
}

struct sUnk0041bc25 {
	char* unk0x00;
	int unk0x04;
	int unk0x08;
	int unk0x0c;
	int unk0x10;
	int unk0x14;
	char unk0x18[124];
	struct sUnk0041bc25* unk0x94;
	int unk0x98; // the time, as time_t of Visual C++ 6: 4 bytes, also behind the memory
};

// GLOBAL: ISLAND2 0x0089da8c
int g_unk0x0089da8c = -1;
// GLOBAL: ISLAND2 0x0089da90
int g_unk0x0089da90 = 1;

// GLOBAL: ISLAND2 0x009ccb60
char g_unk0x009ccb60[32];
// GLOBAL: ISLAND2 0x009ccb80
int g_unk0x009ccb80;
// GLOBAL: ISLAND2 0x009ccb84
int g_unk0x009ccb84;
// GLOBAL: ISLAND2 0x009ccb88
int g_unk0x009ccb88;
// GLOBAL: ISLAND2 0x009ccb8c
int g_unk0x009ccb8c;
// GLOBAL: ISLAND2 0x009ccb94
char* g_unk0x009ccb94;
// GLOBAL: ISLAND2 0x009ccb98
char* g_unk0x009ccb98;
// GLOBAL: ISLAND2 0x009ccb9c
char* g_unk0x009ccb9c;
// GLOBAL: ISLAND2 0x009ccba4
char* g_unk0x009ccba4;
// GLOBAL: ISLAND2 0x009ccba8
char* g_unk0x009ccba8;
// GLOBAL: ISLAND2 0x009ccbac
char* g_unk0x009ccbac;
// GLOBAL: ISLAND2 0x009ccbb0
char* g_unk0x009ccbb0;
// GLOBAL: ISLAND2 0x009ccbb4
int g_unk0x009ccbb4[4];
// GLOBAL: ISLAND2 0x009ccbc4
struct sUnk0041bc25* g_unk0x009ccbc4[4];
// GLOBAL: ISLAND2 0x009ccbd4
struct sUnk0041bc25* g_unk0x009ccbd4[4];
// GLOBAL: ISLAND2 0x009ccbe4
int g_unk0x009ccbe4;
// GLOBAL: ISLAND2 0x009ccbe8
int g_unk0x009ccbe8[5];
// GLOBAL: ISLAND2 0x009ccbfc
int g_unk0x009ccbfc[5];

// FUNCTION: ISLAND2 0x0041bb00
char* FUN_0041bb00(int size)
{
	char string[36];

	g_unk0x009ccb60[0] = 0;
	if (size > 1024 * 1024) {
		sprintf(string, "%dM ", size / (1024 * 1024));
		strcat(g_unk0x009ccb60, string);
		size -= size / (1024 * 1024) * 1024 * 1024;
	}
	if (size > 1024) {
		sprintf(string, "%dK ", size / 1024);
		strcat(g_unk0x009ccb60, string);
		size -= size / 1024 * 1024;
	}
	sprintf(string, "%d", size);
	strcat(g_unk0x009ccb60, string);
	return g_unk0x009ccb60;
}

// FUNCTION: ISLAND2 0x0041bbe9
int FUN_0041bbe9(int a)
{
	_CrtMemState state;
	MEMORYSTATUS status;

	GlobalMemoryStatus(&status);
	_CrtMemCheckpoint(&state);
	return state.lTotalCount;
}

// FUNCTION: ISLAND2 0x0041bc0c
void FUN_0041bc0c()
{
	g_unk0x009ccb80 = 0;
	g_unk0x009ccb84 = 0;
}

// FUNCTION: ISLAND2 0x0041bc25
void FUN_0041bc25(char* a, int size, int heap, char* name, int line)
{
	struct sUnk0041bc25* p = (struct sUnk0041bc25*) malloc(sizeof(struct sUnk0041bc25));

	if (!p)
		return;
	if (g_unk0x009ccbe4 == g_unk0x0089da8c)
		DEBUG_BREAK();
	p->unk0x00 = a;
	p->unk0x0c = g_unk0x009ccbe4;
	g_unk0x009ccbe4++;
	p->unk0x08 = heap;
	p->unk0x04 = size;
	p->unk0x10 = line;
	p->unk0x14 = FUN_00411495(89);
	strcpy(p->unk0x18, name);
	p->unk0x98 = (int) time(0);
	*(int*) (a + size) = p->unk0x98;
	if (g_unk0x009ccbb4[heap] == 1) {
		g_unk0x009ccbc4[heap] = g_unk0x009ccbd4[heap];
		g_unk0x009ccbb4[heap] = 0;
	}
	p->unk0x94 = g_unk0x009ccbd4[heap];
	g_unk0x009ccbd4[heap] = p;
}

// FUNCTION: ISLAND2 0x0041bd2f
void FUN_0041bd2f(struct sUnk0041bc25* a)
{
	if (!a)
		return;
	FUN_0041bd2f(a->unk0x94);
	free(a);
}

// FUNCTION: ISLAND2 0x0041bd5a
struct sUnk0041bc25* FUN_0041bd5a(struct sUnk0041bc25* a, char* b)
{
	struct sUnk0041bc25* next = 0;

	if (a->unk0x00 == b)
		next = a->unk0x94;
	else if (a->unk0x94)
		next = FUN_0041bd5a(a->unk0x94, b);
	free(a);
	return next;
}

// FUNCTION: ISLAND2 0x0041bdb5
int FUN_0041bdb5(int a)
{
	if (g_unk0x009ccb80 && !a)
		return 0;
	if (!g_unk0x009ccb80 && a == 1)
		return 0;
	return 1;
}

// FUNCTION: ISLAND2 0x0041bde5
char* FUN_0041bde5(int size)
{
	char* p = g_unk0x009ccb94;

	g_unk0x009ccb94 += size;
	g_unk0x009ccb98 += size;
	if (g_unk0x009ccb9c < g_unk0x009ccb98) {
		SDERROR_ASSERT(0, FILE_NAME, 320, ("Tried to alloc a memory block of size: %d in the Game Section\nWe are allocing too much or\n"
			"we need to increase MemSize(%d)\nor decrease MemLoadingBaySize(%d) (See SDMem2.cpp)", size, 4 * 1024 * 1024, 1024 * 1024));
		return 0;
	}
	return p;
}

// FUNCTION: ISLAND2 0x0041be62
char* FUN_0041be62(int size)
{
	char* p = g_unk0x009ccb98;

	g_unk0x009ccb98 += size;
	if (g_unk0x009ccbac < g_unk0x009ccb98) {
		SDERROR_ASSERT(0, FILE_NAME, 336, ("Tried to alloc a memory block of size: %d in the Sub Game Section\nWe are allocing too much or\n"
			"we need to increase MemSize(%d)\nor decrease MemLoadingBaySize(%d) (See SDMem2.cpp)", size, 4 * 1024 * 1024, 1024 * 1024));
		return 0;
	}
	return p;
}

// FUNCTION: ISLAND2 0x0041bed1
char* FUN_0041bed1(int size)
{
	char* p;

	g_unk0x009ccba8 -= size;
	p = g_unk0x009ccba8;
	if (g_unk0x009ccba4 > g_unk0x009ccba8) {
		SDERROR_ASSERT(0, FILE_NAME, 353, ("Tried to alloc a memory block of size: %d in the Frame Section\nWe are allocing too much or\n"
			"we need to increase MemSize(%d)\nor increase MemLoadingBaySize(%d) (See SDMem2.cpp)", size, 4 * 1024 * 1024, 1024 * 1024));
		return 0;
	}
	return p;
}

// FUNCTION: ISLAND2 0x0041bf3f
char* FUN_0041bf3f(int size)
{
	char* p = g_unk0x009ccba4;

	g_unk0x009ccba4 += size;
	if (g_unk0x009ccba8 < g_unk0x009ccba4) {
		g_unk0x009ccba4 -= size;
		return 0;
	}
	return p;
}

// FUNCTION: ISLAND2 0x0041bf80
char* FUN_0041bf80(int size)
{
	char* p;

	g_unk0x009ccb9c -= size;
	p = g_unk0x009ccb9c;
	if (g_unk0x009ccb98 > g_unk0x009ccb9c) {
		SDERROR_ASSERT(0, FILE_NAME, 383, ("Tried to alloc a memory block of size: %d in the Transient Section\nWe are allocing too much or\n"
			"we need to increase MemSize(%d)\nor change MemLoadingBaySize(%d) (See SDMem2.cpp)", size, 4 * 1024 * 1024, 1024 * 1024));
		return 0;
	}
	return p;
}

// FUNCTION: ISLAND2 0x0041bfee
char* FUN_0041bfee(int size, int heap)
{
	char* p = 0;

	if (!size)
		return 0;
	p = (char*) malloc(size + 4);
	SetGuard(p + size);
	return p;
}

// FUNCTION: ISLAND2 0x0041c028
void* FUN_0041c028(int size, int heap, const char* file, int line)
{
	void* p = FUN_0041bfee(size, heap);

	if (!p)
		return 0;
	return p;
}

// FUNCTION: ISLAND2 0x0041c050
void FUN_0041c050(void* p)
{
	free(p);
}

// FUNCTION: ISLAND2 0x0041c061
void* FUN_0041c061(void* p, int size, int heap)
{
	char* mem;

	if (!p)
		return FUN_0041c028(size, heap, FILE_NAME, 478);
	mem = (char*) realloc(p, size + 4);
	SetGuard(mem + size);
	return mem;
}

// FUNCTION: ISLAND2 0x0041c0b0
void* FUN_0041c0b0(void* p, int size, int heap, const char* file, int line)
{
	char* mem;

	if (!p)
		return FUN_0041c028(size, heap, file, line);
	mem = (char*) realloc(p, size + 4);
	SetGuard(mem + size);
	return mem;
}

// Unproven: the empty if. A test of two loaded values stood there and what it did was compiled out; which two is a guess.
// FUNCTION: ISLAND2 0x0041c0fd
void FUN_0041c0fd(struct sUnk0041bc25* a, int b, int heap)
{
	if (!a)
		return;
	while (a != g_unk0x009ccbc4[heap]) {
		if (a->unk0x0c != -1) {
			_CrtIsValidPointer(a->unk0x00, a->unk0x04, TRUE);
			if (GetGuard(a->unk0x00 + a->unk0x04) != GUARD && (int) GetGuard(a->unk0x00 + a->unk0x04) != a->unk0x98)
				g_unk0x0089da90 = 0;
			if (a->unk0x08 != heap) {
			}
			g_unk0x009ccb88 += a->unk0x04;
		}
		g_unk0x009ccb8c++;
		a = a->unk0x94;
	}
}

// FUNCTION: ISLAND2 0x0041c1a7
void FUN_0041c1a7(int heap, int b)
{
	struct sUnk0041bc25* p = g_unk0x009ccbd4[heap];

	if (b) {
		g_unk0x009ccbc4[heap] = 0;
		g_unk0x009ccbb4[heap] = 0;
	}
	else
		g_unk0x009ccbb4[heap] = 1;
}

// FUNCTION: ISLAND2 0x0041c1ee
void FUN_0041c1ee(int a)
{
	int bytes = 0;
	int count = 0;
	int i;

	_CrtCheckMemory();
	for (i = 0; i < 4; i++) {
		if (a > 3) {
			int cur = i;
		}
		g_unk0x009ccb88 = 0;
		g_unk0x009ccb8c = 0;
		FUN_0041c0fd(g_unk0x009ccbd4[i], a, i);
		if (g_unk0x009ccb88 > g_unk0x009ccbe8[i]) {
			g_unk0x009ccbe8[i] = g_unk0x009ccb88;
			g_unk0x009ccbfc[i] = g_unk0x009ccb8c;
		}
		bytes += g_unk0x009ccb88;
		count += g_unk0x009ccb8c;
	}
	if (a >= 3 && bytes > g_unk0x009ccbe8[4]) {
		g_unk0x009ccbe8[4] = bytes;
		g_unk0x009ccbfc[4] = count;
	}
	if (!g_unk0x0089da90)
		SDERROR_ASSERT(0, FILE_NAME, 667, ("Error in the memory system! (see log)\n"));
	if (a >= 3)
		FUN_0041bbe9(0);
}

// FUNCTION: ISLAND2 0x0041c318
int FUN_0041c318()
{
	return 0;
}

// Evidence: the exe has the text of this assert, but no code uses it.
// FUNCTION: ISLAND2 0x0041c31f
void FUN_0041c31f(char* mark)
{
	return;
	if (mark != g_unk0x009ccbb0)
		SDERROR_ASSERT(0, FILE_NAME, 685, ("This is not the mark you are looking for!\n"
			"You must return the mark returned by the matching MarkTransientBlock."));
	FUN_0041c1ee(3);
	g_unk0x009ccba4 = g_unk0x009ccbb0;
	g_unk0x009ccbb0 = *(char**) g_unk0x009ccbb0;
}

// FUNCTION: ISLAND2 0x0041c350
int FUN_0041c350()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0041c357
void FUN_0041c357()
{
}

// FUNCTION: ISLAND2 0x0041c35c
void FUN_0041c35c(int a)
{
	g_unk0x009ccb80 = a;
	g_unk0x009ccb84 = a;
}

// FUNCTION: ISLAND2 0x0041c372
void FUN_0041c372()
{
	g_unk0x009ccb80 = g_unk0x009ccb84 = 0;
}

// FUNCTION: ISLAND2 0x0041c38b
void FUN_0041c38b()
{
	g_unk0x009ccb80 = g_unk0x009ccb84 = 0;
}

// FUNCTION: ISLAND2 0x0041c3a4
void FUN_0041c3a4()
{
	g_unk0x009ccb80 = g_unk0x009ccb84 = 1;
}

// Unproven: the condition of the breakpoint, which follows a return and left no code, and the unused variable (4 bytes).
// FUNCTION: ISLAND2 0x0041c3bd
void FUN_0041c3bd(int heap)
{
	struct sUnk0041bc25* cur;
	struct sUnk0041bc25* next;
	int left;

	FUN_0041c1ee(heap);
	cur = g_unk0x009ccbd4[heap];
	while (cur) {
		next = cur->unk0x94;
		free(cur);
		cur = next;
	}
	g_unk0x009ccbd4[heap] = 0;
	return;
	if (g_unk0x009ccbd4[heap])
		DEBUG_BREAK();
	FUN_0041c38b();
	FUN_0041bd2f(g_unk0x009ccbd4[heap]);
	g_unk0x009ccbd4[heap] = 0;
}

// FUNCTION: ISLAND2 0x0041c443
void FUN_0041c443()
{
	FUN_0041c1ee(4);
}

// FUNCTION: ISLAND2 0x0041c452
void* operator new(size_t size)
{
	return FUN_0041bfee(size, 1);
}

// FUNCTION: ISLAND2 0x0041c465
void* operator new[](size_t size)
{
	return FUN_0041bfee(size, 1);
}

// FUNCTION: ISLAND2 0x0041c478
void* operator new(size_t size, const char* file, int line)
{
	void* p = FUN_0041bfee(size, 1);
	return p;
}

// FUNCTION: ISLAND2 0x0041c494
void* operator new[](size_t size, const char* file, int line)
{
	void* p = FUN_0041bfee(size, 1);
	return p;
}

// FUNCTION: ISLAND2 0x0041c4b0
void operator delete(void* p)
{
	FUN_0041c050(p);
}

// FUNCTION: ISLAND2 0x0041c4c1
void operator delete[](void* p)
{
	FUN_0041c050(p);
}

// FUNCTION: ISLAND2 0x0041c4d2
void operator delete(void* p, const char* file, int line)
{
	FUN_0041c050(p);
}

// FUNCTION: ISLAND2 0x0041c4e3
void operator delete[](void* p, const char* file, int line)
{
	FUN_0041c050(p);
}
