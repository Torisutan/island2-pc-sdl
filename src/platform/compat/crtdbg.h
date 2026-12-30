// The debug heap of Visual C++. The game asks it for numbers that nothing uses.
#ifndef COMPAT_CRTDBG_H
#define COMPAT_CRTDBG_H

typedef struct _CrtMemState {
	int lTotalCount;
} _CrtMemState;

inline void _CrtMemCheckpoint(_CrtMemState* state) { state->lTotalCount = 0; }
inline int _CrtMemDifference(_CrtMemState*, const _CrtMemState*, const _CrtMemState*) { return 0; }
inline int _CrtDumpMemoryLeaks() { return 0; }
inline int _CrtCheckMemory() { return 1; }
inline int _CrtIsValidPointer(const void*, unsigned int, int) { return 1; }

#endif
