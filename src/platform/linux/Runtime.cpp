// Starts the game outside Windows, and does what its Visual C++ runtime did.
#include <windows.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR commandLine, int show);

int main(int argc, char** argv)
{
	// WinMain has room for 256 characters, too.
	static char line[256];
	int i;

	for (i = 1; i < argc; i++) {
		if (strlen(line) + strlen(argv[i]) + 2 > sizeof(line)) {
			fprintf(stderr, "too many options\n");
			return 2;
		}
		if (i > 1)
			strcat(line, " ");
		strcat(line, argv[i]);
	}
	return WinMain(NULL, NULL, line, 1);
}

void OutputDebugString(LPCSTR text)
{
	fputs(text, stderr);
}

int MessageBox(HWND, LPCSTR text, LPCSTR title, UINT type)
{
	fprintf(stderr, "%s: %s\n", title ? title : "", text ? text : "");
	return type & MB_YESNO ? IDNO : IDOK;
}

// The original runs with the debug heap, which fills new memory with 0xcd, and it reads some of that memory without having set it.
extern "C" {
void* __real_malloc(size_t size);
void* __real_realloc(void* p, size_t size);
void* __wrap_malloc(size_t size);
void* __wrap_realloc(void* old, size_t size);

void* __wrap_malloc(size_t size)
{
	void* p = __real_malloc(size);

	if (p)
		memset(p, 0xcd, malloc_usable_size(p));
	return p;
}

void* __wrap_realloc(void* old, size_t size)
{
	size_t before = old ? malloc_usable_size(old) : 0;
	char* p = (char*) __real_realloc(old, size);
	size_t after = p ? malloc_usable_size(p) : 0;

	if (after > before)
		memset(p + before, 0xcd, after - before);
	return p;
}
}
