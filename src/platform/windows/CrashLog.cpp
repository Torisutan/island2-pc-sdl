// Writes crash.log when the program crashes: the reason, and the functions that were being called. tools/crashlog.sh names them.
#include <windows.h>
#include <stdio.h>
#include <signal.h>

#include "CrashLog.h"
#include "Platform.h"

static void WriteAddress(FILE* file, DWORD address)
{
	MEMORY_BASIC_INFORMATION memory;
	char name[MAX_PATH];
	char* p;

	if (!VirtualQuery((void*) address, &memory, sizeof(memory)) || !GetModuleFileNameA((HMODULE) memory.AllocationBase, name, sizeof(name))) {
		fprintf(file, "%08lx ?\n", address);
		return;
	}
	p = strrchr(name, '\\');
	fprintf(file, "%08lx %s+%lx\n", address, p ? p + 1 : name, address - (DWORD) memory.AllocationBase);
}

// Follows the frame pointers. Code without them, as in some DLLs, ends the list early; so the stack itself is searched as well.
static void WriteCalls(FILE* file, DWORD ip, DWORD bp, DWORD sp)
{
	DWORD* frame = (DWORD*) bp;
	DWORD* stack = (DWORD*) sp;
	DWORD base = (DWORD) GetModuleHandle(NULL);
	int i;

	fprintf(file, "calls:\n");
	WriteAddress(file, ip);
	for (i = 0; i < 40 && !IsBadReadPtr(frame, 8) && frame[1]; i++) {
		WriteAddress(file, frame[1]);
		if (frame[0] <= (DWORD) frame)
			break;
		frame = (DWORD*) frame[0];
	}
	fprintf(file, "addresses of this program on the stack:\n");
	for (i = 0; i < 600 && !IsBadReadPtr(stack + i, 4); i++) {
		if (stack[i] > base + 0x1000 && stack[i] < base + 0x5dc000)
			WriteAddress(file, stack[i]);
	}
}

static LONG WINAPI Crashed(EXCEPTION_POINTERS* exception)
{
	FILE* file = PlatformOpen("crash.log", "w");

	if (file) {
		fprintf(file, "exception %08lx, address %08lx\n", exception->ExceptionRecord->ExceptionCode,
			exception->ExceptionRecord->NumberParameters > 1 ? (DWORD) exception->ExceptionRecord->ExceptionInformation[1] : 0);
		WriteCalls(file, exception->ContextRecord->Eip, exception->ContextRecord->Ebp, exception->ContextRecord->Esp);
		fclose(file);
	}
	return EXCEPTION_EXECUTE_HANDLER;
}

static void Aborted(int)
{
	FILE* file = PlatformOpen("crash.log", "w");
	DWORD* frame = (DWORD*) __builtin_frame_address(0);

	if (file) {
		fprintf(file, "abort\n");
		WriteCalls(file, frame[1], frame[0], (DWORD) frame);
		fclose(file);
	}
	ExitProcess(3);
}

void StartCrashLog()
{
	PlatformRemove("crash.log");
	SetUnhandledExceptionFilter(Crashed);
	signal(SIGABRT, Aborted);
}
