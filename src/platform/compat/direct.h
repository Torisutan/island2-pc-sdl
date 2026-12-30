#ifndef COMPAT_DIRECT_H
#define COMPAT_DIRECT_H

#ifdef _WIN32
#include_next <direct.h>
#else
#include <sys/stat.h>
#include <unistd.h>

inline char* _getcwd(char* name, int size) { return getcwd(name, size); }
inline int _chdir(const char* name) { return chdir(name); }
inline int _mkdir(const char* name) { return mkdir(name, 0777); }
#endif

#endif
