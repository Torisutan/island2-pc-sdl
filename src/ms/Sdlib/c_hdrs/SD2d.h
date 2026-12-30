#ifndef SD2D_H
#define SD2D_H

// A rectangle on the screen.
struct sUnk00424245 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
	int unk0x0c;
};

// What a rectangle is filled with; -1 for none.
struct sUnk0040e260 {
	int unk0x00;
	int unk0x04;
};

int FUN_00423e60();
void FUN_00423e67(struct sUnk00424245* a, int b, struct sUnk0040e260* c);
void FUN_00424245(struct sUnk00424245* a, int b, struct sUnk0040e260* c);
void FUN_0042430f();
int FUN_0042438f(char* a);
void FUN_00424486();
void FUN_0042448b(int a);
void FUN_00424763();
void FUN_00424768();
void FUN_0042476d();
void FUN_00424772();
int FUN_00424777();
int FUN_0042477e();
int FUN_00424785();
int FUN_0042478c();
void FUN_00424794(void* a, struct sUnk0040e260* b);
void FUN_004247f2();
void FUN_004247f7();
void FUN_004247fc();
void FUN_00424801();
void FUN_00424806();
void FUN_0042480b();
void FUN_00424810();
void FUN_00424815();
void FUN_0042481a();
void FUN_0042481f();
void FUN_00424824();
int FUN_00424829();
int FUN_00424830();
void FUN_00424837();
void FUN_0042483c();
void FUN_00424841();
void FUN_00424846();
void FUN_0042484b();
void FUN_00424850();
int FUN_00424855(char* a);
void FUN_00424866();
void FUN_00424870();
int FUN_00424875();
void FUN_0042487c();
void FUN_00424881();
int FUN_00424886(const char* a);
void FUN_00424897(int a);
void FUN_004248a1();
int FUN_004249ab(const char* a, int b);
int FUN_004249d0(int a);
int FUN_004249e1(int a, int b, int c, const char* d, int e, int f);
int FUN_00424ab7(int a, int b, int c, const char* d, int e, int f);
void FUN_00424b88();
void FUN_00424b8d();
int FUN_00424b92();
int FUN_00424b99();
void FUN_00424ba0();
int FUN_00424ba5(char* a, int* b);
int FUN_00424bac(int a, int b, int c, const char* d, int e, int f);
void FUN_00424c65(char* a, int b, int* c, int* d);

#endif
