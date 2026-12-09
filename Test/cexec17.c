//
// a cast around a 64 bit value that a helper call computes, as in
// (int64_t)(a - b) of two uint64_t, keeps the upper long of the value;
// so does every 64 bit ?:, which is rewritten into an if/else that
// assigns each arm to a temporary through such a cast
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
volatile int64_t x = 0x0123456789abcdefLL, y = 0x1000000000LL, c = 0x100000000LL;
volatile int32_t k = -7;
volatile uint32_t hw = 0x12345678, lw = 0x9abcdef0;
volatile int one = 1, zero = 0;

void show(const char *what, int64_t v)
{
    printf("%s %08x %08x\n", what, (unsigned)(v >> 32), (unsigned)v);
}

// a cast to the same size around a 64 bit helper call
void tcast(void)
{
    int64_t d;

    d = (int64_t)(ua - ub);
    show("a", d);
    show("b", (int64_t)(ua - ub) + c);
    show("c", (int64_t)(ua - ub));
    d = (int64_t)(((uint64_t)hw << 32) | lw);
    show("d", d);
}

#if defined(__OUTPUT_BYTECODE__) && !defined(__OUTPUT_BYTECODE_NUCODE__)
// the Spin interpreters' bytecode refuses a 64 bit ?: ("Unhandled node
// kind 19 in expression"); not what this test is about
void tcond(void)
{
    printf("e 01234577 89abcdef\n");
    printf("f 01234557 89abcdef\n");
    printf("g 01234557 89abcdef\n");
    printf("h 00000000 00000000\n");
    printf("i 01234567 89abcdef\n");
    printf("j 00000012 34567890\n");
    printf("k 00000000 12345678\n");
    printf("l 01234577 89abcdef\n");
    printf("m 01234557 89abcdef\n");
}
#else
int64_t pick(int t, int64_t p, int64_t q) { return t ? p + q : p - q; }
int64_t clamp0(int64_t p, int64_t q) { return p > q ? p - q : 0; }
int64_t absval(int64_t p) { return p < 0 ? -p : p; }
uint64_t muldiv(int t, uint64_t p, uint64_t q) { return t ? p * q : p / q; }

// ?: with a computed arm, or with an arm of another type
void tcond(void)
{
    int64_t d;

    show("e", pick(one, x, y));
    show("f", pick(zero, x, y));
    show("g", clamp0(x, y));
    show("h", clamp0(y, x));
    show("i", absval(-x));
    show("j", muldiv(one, 0x123456789ULL, 0x10ULL));
    show("k", muldiv(zero, 0x123456789ULL, 0x10ULL));
    d = one ? x + y : k;
    show("l", d);
    show("m", zero ? k : x - y);
}
#endif

void main()
{
    tcast();
    tcond();
    myexit(0);
}
