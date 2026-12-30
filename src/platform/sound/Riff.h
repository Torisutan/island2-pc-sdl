#ifndef RIFF_H
#define RIFF_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Platform.h"

// Reads files made of chunks: DLS, and those of DirectMusic. The files are little-endian.

inline unsigned int U16(const unsigned char* bytes)
{
	return (unsigned int) (bytes[0] | bytes[1] << 8);
}

inline unsigned int U32(const unsigned char* bytes)
{
	return U16(bytes) | U16(bytes + 2) << 16;
}

// A piece of the file.
struct Chunk {
	const unsigned char* data;
	unsigned int size;
};

inline int Is(const char* name, const char* other)
{
	return !memcmp(name, other, 4);
}

// Goes through the chunks in a list. The name of a RIFF or LIST is the one inside. Returns 0 at the end.
inline int Next(struct Chunk* rest, char* name, struct Chunk* chunk)
{
	unsigned int size;

	if (rest->size < 8)
		return 0;
	size = U32(rest->data + 4);
	if (size > rest->size - 8)
		size = rest->size - 8;
	memcpy(name, rest->data, 4);
	chunk->data = rest->data + 8;
	chunk->size = size;
	if ((Is(name, "LIST") || Is(name, "RIFF")) && size >= 4) {
		memcpy(name, chunk->data, 4);
		chunk->data += 4;
		chunk->size -= 4;
	}
	size += size & 1;
	if (size > rest->size - 8)
		size = rest->size - 8;
	rest->data += 8 + size;
	rest->size -= 8 + size;
	return 1;
}

// The first chunk with this name; its data is NULL if there is none.
inline struct Chunk Find(struct Chunk rest, const char* wanted)
{
	struct Chunk chunk;
	char name[4];

	while (Next(&rest, name, &chunk)) {
		if (Is(name, wanted))
			return chunk;
	}
	chunk.data = NULL;
	chunk.size = 0;
	return chunk;
}

inline int Count(struct Chunk rest, const char* wanted)
{
	struct Chunk chunk;
	char name[4];
	int count = 0;

	while (Next(&rest, name, &chunk))
		count += Is(name, wanted);
	return count;
}

// The whole file, for free(). Returns NULL if it is missing or empty.
inline unsigned char* ReadFile(const char* path, unsigned int* size)
{
	FILE* file = PlatformOpen(path, "rb");
	unsigned char* data = NULL;
	long length;

	if (!file)
		return NULL;
	fseek(file, 0, SEEK_END);
	length = ftell(file);
	rewind(file);
	if (length > 0)
		data = (unsigned char*) malloc((size_t) length);
	if (data)
		*size = (unsigned int) fread(data, 1, (size_t) length, file);
	fclose(file);
	return data;
}

#endif
