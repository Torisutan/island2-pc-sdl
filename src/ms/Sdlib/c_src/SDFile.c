#include <errno.h>
#include <stdio.h>

#include "PCDBG_File.h"
#include "SDFile.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sdlib\\c_src\\SDFile.c"

// FUNCTION: ISLAND2 0x00423b40
int FUN_00423b40(intptr_t handle, int offset, int origin)
{
	switch (origin) {
	case 0:
		FUN_0041d994((FILE*) handle, offset, SEEK_SET);
		break;
	case 1:
		FUN_0041d994((FILE*) handle, offset, SEEK_CUR);
		break;
	case 2:
		FUN_0041d994((FILE*) handle, offset, SEEK_END);
		break;
	}
	return FUN_0041d901((FILE*) handle);
}

// FUNCTION: ISLAND2 0x00423ba8
int FUN_00423ba8()
{
	return 1;
}

// FUNCTION: ISLAND2 0x00423bb2
void FUN_00423bb2()
{
}

// FUNCTION: ISLAND2 0x00423bb7
intptr_t FUN_00423bb7(const unsigned char* name)
{
	intptr_t handle;
	int len;
	char fullpath[256];

	if (name[0] == '.')
		sprintf(fullpath, "%s", name);
	else
		sprintf(fullpath, "%s%s", "", name);
	handle = (intptr_t) FUN_0041db33(fullpath, "rb", FILE_NAME, 138);
	if (!handle)
		return 0;
	len = FUN_00423b40(handle, 0, 2);
	if (!len)
		return 0;
	FUN_00423b40(handle, 0, 0);
	return handle;
}

// FUNCTION: ISLAND2 0x00423c62
intptr_t FUN_00423c62(const unsigned char* name)
{
	intptr_t handle;
	char fullpath[256];
	int error;

	if (name[0] == '.')
		sprintf(fullpath, "%s", name);
	else
		sprintf(fullpath, "%s%s", "", name);
	handle = (intptr_t) FUN_0041db33(fullpath, "wb", FILE_NAME, 187);
	if (!handle) {
		error = errno;
		return 0;
	}
	return handle;
}

// FUNCTION: ISLAND2 0x00423cec
int FUN_00423cec(const unsigned char* name)
{
	int len;
	char fullpath[256];
	FILE* fp;

	if (name[0] == '.')
		sprintf(fullpath, "%s", name);
	else
		sprintf(fullpath, "%s%s", "", name);
	fp = FUN_0041db33(fullpath, "rb", FILE_NAME, 234);
	if (fp) {
		len = FUN_00423b40((intptr_t) fp, 0, 2);
		FUN_0041dbd9(fp, FILE_NAME, 239);
		return len;
	}
	return -1;
}

// FUNCTION: ISLAND2 0x00423da0
int FUN_00423da0(intptr_t handle, void* b, int size)
{
	int n;
	if (handle) {
		n = FUN_0041d640(b, 1, size, (FILE*) handle);
		return n;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00423dce
int FUN_00423dce(intptr_t handle, void* b, int size)
{
	int n;
	if (handle) {
		n = fwrite(b, 1, size, (FILE*) handle);
		fflush((FILE*) handle);
		return n;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00423e08
int FUN_00423e08(intptr_t handle, int offset)
{
	if (handle) {
		FUN_00423b40(handle, offset, 1);
		return 1;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00423e2e
void FUN_00423e2e(intptr_t handle)
{
	if (handle)
		FUN_0041dbd9((FILE*) handle, FILE_NAME, 358);
}

// FUNCTION: ISLAND2 0x00423e4f
void FUN_00423e4f()
{
}
