// What the runtime and import libraries of Wine lack when Clang builds the game for 32-bit Windows.
// All GUIDs of the DirectX headers are defined here: the libraries dxguid and strmiids of Wine lack those of DirectMusic.
#define INITGUID
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <dmksctrl.h>
#include <dmusici.h>
#include <dshow.h>
#include <stdlib.h>

typedef void (*Function)();

// The constructors of the global objects, in the order of the linked files. The linker makes this list: -1, the functions, 0.
extern "C" Function __CTOR_LIST__[];

// Runs before WinMain. The one of Wine would call the constructors from the last to the first; Visual C++ does it from the first to the last.
extern "C" void __main()
{
	int i;

	for (i = 1; __CTOR_LIST__[i]; i++)
		__CTOR_LIST__[i]();
}

// The original runs with the debug heap, which fills new memory with 0xcd, and it reads some of that memory without having set it.
extern "C" {
void* __real_malloc(size_t size);
void* __real_realloc(void* p, size_t size);
__declspec(dllimport) size_t __cdecl _msize(void* p);

void* __wrap_malloc(size_t size)
{
	void* p = __real_malloc(size);

	if (p)
		memset(p, 0xcd, size);
	return p;
}

void* __wrap_realloc(void* old, size_t size)
{
	size_t before = old ? _msize(old) : 0;
	char* p = (char*) __real_realloc(old, size);

	if (p && size > before)
		memset(p + before, 0xcd, size - before);
	return p;
}
}
