#ifndef NOTSET_H
#define NOTSET_H

// Stands for a number, handle or pointer that is not there, such as an effect that is not loaded.
// Signed, so that it stays the same value in what holds a pointer (intptr_t) on systems with 64 bits.
#define NOT_SET ((int) 0xbabababa)

#endif
