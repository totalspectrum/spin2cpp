//
// an AND after a shift by a constant must be kept unless its mask covers
// every bit the shift can leave set: after a shift right by N those are
// the low 32-N bits, and so they are after a shift left and an arithmetic
// shift right by N (a sign extension of the low 32-N bits)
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

volatile uint32_t in = 0xdeadbeef;
volatile uint32_t top = 0x80000000;

void main() {
    uint32_t x = in, t = top;
    // the mask lacks a bit the shift leaves: the AND must stay
    printf("%u ", (unsigned)((x >> 30) & 1u));
    printf("%u ", (unsigned)((x >> 28) & 7u));
    printf("%u ", (unsigned)((x >> 24) & 0x7fu));
    printf("%u ", (unsigned)((x >> 22) & 0x1ffu));
    printf("%u ", (unsigned)((t >> 31) & 2u));
    printf("%u ", (unsigned)((t >> 31) & 0u));
    printf("%u ", (unsigned)((x >> 20) & 0x17ffu));
    printf("%u\n", (unsigned)((t >> 29) & 5u));
    // the mask covers every bit the shift leaves: the AND may go
    printf("%u ", (unsigned)((x >> 30) & 3u));
    printf("%u ", (unsigned)((t >> 31) & 1u));
    printf("%u ", (unsigned)((x >> 28) & 15u));
    printf("%u\n", (unsigned)((x >> 20) & 0x7ffu));
    // a sign extension of a byte before an AND of more than its 8 bits
#if defined(__OUTPUT_BYTECODE__) && !defined(__OUTPUT_BYTECODE_NUCODE__)
    // the Spin interpreters' bytecode does not take casts that change size
    int8_t sb = x;
    uint16_t sh = sb;
    int32_t sw = sb;
    printf("%u ", (unsigned)sh);
    printf("%u\n", (unsigned)(sw & 0x1ff));
#else
    printf("%u ", (unsigned)(uint16_t)(int8_t)x);
    printf("%u\n", (unsigned)((int32_t)(int8_t)x & 0x1ff));
#endif
    myexit(0);
}
