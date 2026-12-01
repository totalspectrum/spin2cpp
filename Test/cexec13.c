//
// a conditional write is no definition of its register for the CORDIC
// reordering: where it does not run, the register keeps the value it had
// before, so a block holding one may not move down past code that sets
// that register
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

int cs = 7;
static int gv = 71;
static int e = 119;

static int mx(int a, int b) { return a > b ? a : b; }

// inlined on both sides of the multiplication below
int f(int p) __attribute__((inline)) {
    int rv = 0;
    if (p <= p) {
        rv = ((56 ^ ((((p | p)) | ((78 ^ p))))));
    } else {
        rv = p;
    }
    return rv;
}

// main is optimized as at -O1 whatever the command line asks: at -O2 the
// maximum and the multiplication's operand get registers of their own here
void main() __attribute__(opt(1)) {
    // the maximum is a compare and two conditional moves into one register,
    // which the multiplication's operand is computed in next
    int d = mx(gv << (81 / f(e)), 69);
    int t1 = f(56744 * f(cs));
    printf("d %d t1 %d\n", d, t1);
    myexit(0);
}
