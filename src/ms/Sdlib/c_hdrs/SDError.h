#ifndef SDERROR_H
#define SDERROR_H

#include "compiler.h"
#include "debugbreak.h"

// Reports an error and stops in the debugger if the user asks for it. message is a format and its values, in parentheses.
#define SDERROR_ASSERT(type, file, line, message) \
	if (FUN_00420db0(type, file, line, FUN_00420f76 message)) \
	DEBUG_BREAK()

int FUN_00420db0(int type, const char* file, int line, char* message);
char* FUN_00420f76(const char* format, ...) LIKE_PRINTF(1, 2);
void FUN_00420fa5(int a, char* format, ...) LIKE_PRINTF(2, 3);
void FUN_0042103c(int a);
void FUN_00421098();
void FUN_004210da();
void FUN_00421118();
void FUN_00421136(void (*a)());

#endif
