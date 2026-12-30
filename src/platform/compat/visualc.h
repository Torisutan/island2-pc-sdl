// Included before every file of the game, but not in the 32-bit Windows program (CMakeLists.txt): what Visual C++ has without a header or in another one.
#ifndef COMPAT_VISUALC_H
#define COMPAT_VISUALC_H

// Without the functions for floats that the C++ headers of Linux add: sin(x) with a float has to be the one for doubles, as on Windows.
#define _GLIBCXX_INCLUDE_NEXT_C_HEADERS
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wctype.h>
#ifndef _MSC_VER
#include <strings.h>
#include <unistd.h>

#undef __cdecl
#define __cdecl
#undef __stdcall
#define __stdcall
#define __int64 long long
#endif
static_assert(sizeof(sin(1.0f)) == sizeof(double), "math.h must not have functions for floats");
// Of rand in src/platform/Random.cpp.
#undef RAND_MAX
#define RAND_MAX 0x7fff

#ifndef _WIN32
inline int stricmp(const char* a, const char* b) { return strcasecmp(a, b); }
inline int strnicmp(const char* a, const char* b, size_t size) { return strncasecmp(a, b, size); }
inline int _stricmp(const char* a, const char* b) { return strcasecmp(a, b); }
inline int _strnicmp(const char* a, const char* b, size_t size) { return strncasecmp(a, b, size); }
inline int _isnan(double value) { return value != value; }
inline int _rmdir(const char* name) { return rmdir(name); }
inline void _assert(const char* text, const char* file, int line) { fprintf(stderr, "%s:%d: %s\n", file, line, text); abort(); }
#else
// The runtime library of Windows has them all.
#include <assert.h>
#include <direct.h>
#include <float.h>
#ifdef _MSC_VER
// Only the one for wide characters is there.
inline void _assert(const char* text, const char* file, int line) { fprintf(stderr, "%s:%d: %s\n", file, line, text); abort(); }
#endif
#endif

#ifdef _MSC_VER
// src/platform/windows64/Runtime.cpp and src/platform/Random.cpp. With the other compilers the linker puts them in the place of the usual ones.
void* FilledMalloc(size_t size);
void* FilledRealloc(void* old, size_t size);
int OriginalRand();
void OriginalSrand(unsigned int seed);
#define malloc(size) FilledMalloc(size)
#define realloc(old, size) FilledRealloc(old, size)
#define rand() OriginalRand()
#define srand(seed) OriginalSrand(seed)
#endif

// Macros in Visual C++, with the same answer for equal numbers.
template <class T> inline T min(T a, T b) { return a < b ? a : b; }
template <class T> inline T max(T a, T b) { return a > b ? a : b; }

#endif
