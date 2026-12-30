// Writes crash.log when the program crashes: the signal, and the functions that were being called. tools/crashlog.sh names them.
#include <execinfo.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "CrashLog.h"

static void Crashed(int number, siginfo_t* info, void*)
{
	void* calls[64];
	char line[80];
	int file = open("crash.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);

	if (file >= 0) {
		int length = snprintf(line, sizeof(line), "signal %d, address %p\ncalls:\n", number, number == SIGABRT ? NULL : info->si_addr);

		if (write(file, line, length) == length)
			backtrace_symbols_fd(calls, backtrace(calls, 64), file);
		close(file);
	}
	_exit(3);
}

void StartCrashLog()
{
	remove("crash.log");
	// The address sanitizer has a report of its own.
#if !__has_feature(address_sanitizer)
	static const int signals[] = {SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGABRT};
	// For a crash because the stack is full.
	static char stack[65536];
	stack_t other;
	struct sigaction action;
	void* first[1];
	unsigned int i;

	// The first call loads a library, which must not happen after the crash.
	backtrace(first, 1);
	memset(&other, 0, sizeof(other));
	other.ss_sp = stack;
	other.ss_size = sizeof(stack);
	sigaltstack(&other, NULL);
	memset(&action, 0, sizeof(action));
	action.sa_sigaction = Crashed;
	action.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_RESETHAND;
	for (i = 0; i < sizeof(signals) / sizeof(signals[0]); i++)
		sigaction(signals[i], &action, NULL);
#endif
}
