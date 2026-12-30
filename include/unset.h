// What the original finds in a local variable that was never set. It was built with /GZ, which fills all of them with the byte 0xcc when a
// function begins. For variables that can be read before they are set, or that a
// compiler takes for such.
#ifndef UNSET_H
#define UNSET_H

#include <string.h>

#define UNSET_INT ((int) 0xcccccccc)
#define UNSET_CHAR 0xcc
#define UNSET_FLOAT -107374176.0f
#define UNSET_VECTOR {UNSET_FLOAT, UNSET_FLOAT, UNSET_FLOAT}
#define UNSET_STRUCT(variable) memset((void*) &(variable), 0xcc, sizeof(variable))

#endif
