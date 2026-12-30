#ifndef FILELAYOUT_H
#define FILELAYOUT_H

#include <stddef.h>

// The files of the game, and its saves, hold structures as a program with 32 bits has them in memory. Where pointers are larger, members lie elsewhere.
// A list of parts tells where. A part goes on up to the next one, and a pointer takes 4 bytes in the file.
struct FilePart {
	int file; // the offset in the file, which is that in the name of the member
	int memory;
	int pointer;
};

#define FILE_PART(offset, type, member) {offset, (int) offsetof(type, member), 0}
#define FILE_POINTER(offset, type, member) {offset, (int) offsetof(type, member), 1}
#define PART_COUNT(parts) ((int) (sizeof(parts) / sizeof((parts)[0])))

// The bytes from the offset of the first part to end. Return how many these are in the file.
// A pointer in a file is a number, such as an offset. It is read as such.
int ReadLayout(void* memory, const void* file, int end, const struct FilePart* parts, int count);
int WriteLayout(void* file, const void* memory, int end, const struct FilePart* parts, int count);
// For saves: a pointer that the save has becomes NULL if it was, and else stays what it is. The old address means nothing any more.
int LoadLayout(void* memory, const void* file, int end, const struct FilePart* parts, int count);

#endif
