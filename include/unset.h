// What the original finds in a local variable that was never set. It was built with /GZ, which fills all of them with the byte 0xcc when a
// function begins. Only for variables that can really be read before they are set.
#ifndef UNSET_H
#define UNSET_H

#define UNSET_INT ((int) 0xcccccccc)
#define UNSET_CHAR 0xcc
#define UNSET_FLOAT -107374176.0f
#define UNSET_VECTOR {UNSET_FLOAT, UNSET_FLOAT, UNSET_FLOAT}

#endif
