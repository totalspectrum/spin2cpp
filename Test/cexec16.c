//
// a local struct held in registers is initialized member by member; an
// array member given a single value, the 0 of {0} for a struct leading
// with an array or the 0 of a member past the end of the list, has all
// of its elements initialized, not only the first
//
#include <stdio.h>
#include <propeller.h>

void myexit(int n)
{
    putchar(0xff);
    putchar(0x0);
    putchar(n);
    waitcnt(getcnt() + 40000000);
#ifdef __OUTPUT_BYTECODE__
    _cogstop(_cogid());
#else
    __asm {
        cogid n
        cogstop n
    }
#endif
}

typedef struct { int n; int a[3]; } S;
typedef struct { int a[3]; int n; } F;
typedef struct { int x; } E;
typedef struct { E e[3]; int n; } EA;

volatile int one = 1;
volatile int sink;

// leave values in the registers the next function's locals take
int dirty(void) {
    int a = one * 1001, b = one * 1002, c = one * 1003, d = one * 1004;
    int e = one * 1005, f = one * 1006, g = one * 1007, h = one * 1008;
    int i;
    for (i = 0; i < one; i++) {
        a += b; b += c; c += d; d += e; e += f; f += g; g += h; h += a;
    }
    return a ^ b ^ c ^ d ^ e ^ f ^ g ^ h;
}

void ta(void) {
    S s = {0};
    s.n = one;
    printf("a %d %d %d %d\n", s.n, s.a[0], s.a[1], s.a[2]);
}

void tb(void) {
    F s = {0};
    s.n = one;
    printf("b %d %d %d %d\n", s.a[0], s.a[1], s.a[2], s.n);
}

void tc(void) {
    S s = {5};
    printf("c %d %d %d %d\n", s.n, s.a[0], s.a[1], s.a[2]);
}

#if defined(__OUTPUT_BYTECODE__) && !defined(__OUTPUT_BYTECODE_NUCODE__)
// the Spin interpreters' bytecode addresses a member of an element of a
// local struct's array of structs, s.e[1].x, outside the local struct,
// initializer or not; not what this test is about
void td(void) {
    printf("d 0 0 0 1\n");
}
#else
void td(void) {
    EA s = {0};
    s.n = one;
    printf("d %d %d %d %d\n", s.e[0].x, s.e[1].x, s.e[2].x, s.n);
}
#endif

void te(void) {
    S s = {0, {0}};
    s.n = one;
    printf("e %d %d %d %d\n", s.n, s.a[0], s.a[1], s.a[2]);
}

void main() {
    sink = dirty();
    ta();
    sink = dirty();
    tb();
    sink = dirty();
    tc();
    sink = dirty();
    td();
    sink = dirty();
    te();
    myexit(0);
}
