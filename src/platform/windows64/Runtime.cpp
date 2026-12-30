// What the 64-bit Windows program does differently from its runtime library, and the messages of the game.
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "Platform.h"

#ifdef _MSC_VER
// These are the real ones; the game calls ours by a macro (compat/visualc.h).
#undef malloc
#undef realloc
#define __real_malloc malloc
#define __real_realloc realloc
#define __wrap_malloc FilledMalloc
#define __wrap_realloc FilledRealloc
#else
typedef void (*Function)();

extern "C" {
// The constructors of the global objects, in the order of the linked files. The linker makes this list: -1, the functions, 0.
extern Function __CTOR_LIST__[];

// Runs before WinMain. The one of MinGW would call the constructors from the last to the first; Visual C++ does it from the first to the last.
void __main()
{
	static int done;
	int i;

	if (done)
		return;
	done = 1;
	for (i = 1; __CTOR_LIST__[i]; i++)
		__CTOR_LIST__[i]();
}

// The compiler calls this for a virtual function that has no body.
void __cxa_pure_virtual()
{
	abort();
}

void* __real_malloc(size_t size);
void* __real_realloc(void* p, size_t size);
void* __wrap_malloc(size_t size);
void* __wrap_realloc(void* old, size_t size);
}
#endif

// The original runs with the debug heap, which fills new memory with 0xcd, and it reads some of that memory without having set it.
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

void OutputDebugString(LPCSTR text)
{
	SDL_Log("%s", text);
}

int MessageBox(HWND, LPCSTR text, LPCSTR title, UINT type)
{
	SDL_Log("%s: %s", title ? title : "", text ? text : "");
	// Nobody could close it in a test.
	if (!IsTestMode())
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title ? title : "LEGO Island 2", text ? text : "", NULL);
	return type & MB_YESNO ? IDNO : IDOK;
}
