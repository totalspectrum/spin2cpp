//
// a cast that is the whole value of a return statement of a 64 bit
// function, widening or between 64 bit types, returns both longs; so
// does such a cast of a shift, which the compiler used to refuse
//
#include <stdio.h>
#include <stdint.h>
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

volatile uint64_t ua = 0x10, ub = 0x20;
volatile int64_t x = 0x0123456789abcdefLL, y = 0x1000000000LL;
volatile int32_t k = -7;
volatile uint32_t u = 0xfffffff0, h = 0x12345678;

void show(const char *what, int64_t v)
{
    printf("%s %08x %08x\n", what, (unsigned)(v >> 32), (unsigned)v);
}

int64_t widen(int32_t s) { return (int64_t)s; }
int64_t widenu(uint32_t s) { return (int64_t)s; }
int64_t sdiff(uint64_t a, uint64_t b) { return (int64_t)(a - b); }
uint64_t usum(int64_t a, int64_t b) { return (uint64_t)(a + b); }
int64_t high(uint32_t s) { return (int64_t)((uint64_t)s << 32); }

void main()
{
    show("a", widen(k));
    show("b", widenu(u));
    show("c", sdiff(ua, ub));
    show("d", usum(x, y));
    show("e", high(h));
    myexit(0);
}
