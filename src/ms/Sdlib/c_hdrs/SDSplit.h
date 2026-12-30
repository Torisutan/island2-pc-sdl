#ifndef SDSPLIT_H
#define SDSPLIT_H

struct sUnk00420740 {
	char* unk0x00;
	char* unk0x04;
	char* unk0x08;
};

int FUN_00420620(char* a, char** args, int* argc, const char* separators);
int FUN_00420722(char* a, char** args, int* argc);
void FUN_00420740(char* a, struct sUnk00420740* b);
int FUN_00420810(char* name, char* header, void (*callback)(char** args, int argc, void* d), void* d);

#endif
