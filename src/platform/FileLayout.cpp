#include <stdint.h>
#include <string.h>

#include "FileLayout.h"

enum {
	READ,
	WRITE,
	LOAD
};

static int Convert(char* memory, char* file, int end, const struct FilePart* parts, int count, int how)
{
	int start = parts[0].file;
	int i;

	for (i = 0; i < count; i++) {
		int offset = parts[i].file;
		int next = i + 1 < count && parts[i + 1].file < end ? parts[i + 1].file : end;
		char* member = memory + parts[i].memory;

		if (offset >= end)
			break;
		if (parts[i].pointer) {
			uint32_t number;
			uintptr_t pointer;

			if (how == WRITE) {
				memcpy(&pointer, member, sizeof(pointer));
				number = (uint32_t) pointer;
				// It must not look like NULL.
				if (pointer && !number)
					number = 1;
				memcpy(file + offset - start, &number, sizeof(number));
			}
			else {
				memcpy(&number, file + offset - start, sizeof(number));
				pointer = number;
				if (how == READ || !number)
					memcpy(member, &pointer, sizeof(pointer));
			}
			offset += (int) sizeof(number);
			member += sizeof(pointer);
		}
		if (how == WRITE)
			memcpy(file + offset - start, member, (size_t) (next - offset));
		else
			memcpy(member, file + offset - start, (size_t) (next - offset));
	}
	return end - start;
}

int ReadLayout(void* memory, const void* file, int end, const struct FilePart* parts, int count)
{
	return Convert((char*) memory, const_cast<char*>((const char*) file), end, parts, count, READ);
}

int WriteLayout(void* file, const void* memory, int end, const struct FilePart* parts, int count)
{
	return Convert(const_cast<char*>((const char*) memory), (char*) file, end, parts, count, WRITE);
}

int LoadLayout(void* memory, const void* file, int end, const struct FilePart* parts, int count)
{
	return Convert((char*) memory, const_cast<char*>((const char*) file), end, parts, count, LOAD);
}
