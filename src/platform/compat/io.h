// The game includes it and uses nothing of it. Other headers of Windows need theirs.
#if defined(_MSC_VER)
#include <../ucrt/io.h>
#elif defined(_WIN32)
#include_next <io.h>
#else
#include <windows.h>
#endif
