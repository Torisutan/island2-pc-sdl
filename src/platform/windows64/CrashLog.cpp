// Writes crash.log when the program crashes: the reason, and the functions that were being called. tools/crashlog.sh names them.
#include <windows.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>

#include "CrashLog.h"
#include "Platform.h"

static void WriteAddress(FILE* file, DWORD64 address)
{
	MEMORY_BASIC_INFORMATION memory;
	char name[MAX_PATH];
	char* p;

	if (!VirtualQuery((void*) address, &memory, sizeof(memory)) || !GetModuleFileNameA((HMODULE) memory.AllocationBase, name, sizeof(name))) {
		fprintf(file, "%016llx ?\n", address);
		return;
	}
	p = strrchr(name, '\\');
	fprintf(file, "%016llx %s+%llx\n", address, p ? p + 1 : name, address - (DWORD64) memory.AllocationBase);
}

// Every function describes in the program how to get to its caller.
static void WriteCalls(FILE* file, CONTEXT context)
{
	int i;

	fprintf(file, "calls:\n");
	for (i = 0; i < 64 && context.Rip; i++) {
		DWORD64 base;
		DWORD64 before = context.Rsp;
		RUNTIME_FUNCTION* function = RtlLookupFunctionEntry(context.Rip, &base, NULL);

		WriteAddress(file, context.Rip);
		if (function) {
			void* handler;
			DWORD64 frame;

			RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, context.Rip, function, &context, &handler, &frame, NULL);
		}
		else {
			// A function that calls nothing and has no description, or a jump to nowhere.
			if (IsBadReadPtr((void*) context.Rsp, 8))
				break;
			context.Rip = *(DWORD64*) context.Rsp;
			context.Rsp += 8;
		}
		if (context.Rsp <= before)
			break;
	}
}

static LONG WINAPI Crashed(EXCEPTION_POINTERS* exception)
{
	const EXCEPTION_RECORD* record = exception->ExceptionRecord;
	FILE* file = PlatformOpen("crash.log", "w");

	if (file) {
		fprintf(file, "exception %08lx, address %llx\n", record->ExceptionCode, record->NumberParameters > 1 ? record->ExceptionInformation[1] : 0);
		WriteCalls(file, *exception->ContextRecord);
		fclose(file);
	}
	return EXCEPTION_EXECUTE_HANDLER;
}

static void Aborted(int)
{
	FILE* file = PlatformOpen("crash.log", "w");
	CONTEXT context;

	if (file) {
		RtlCaptureContext(&context);
		fprintf(file, "abort\n");
		WriteCalls(file, context);
		fclose(file);
	}
	ExitProcess(3);
}

void StartCrashLog()
{
	// For a crash because the stack is full.
	ULONG size = 65536;

	PlatformRemove("crash.log");
	SetThreadStackGuarantee(&size);
	SetUnhandledExceptionFilter(Crashed);
	signal(SIGABRT, Aborted);
}
