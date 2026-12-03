//
// a SETQ the dead code keeps keeps the instruction it modifies: the block
// store an inlined call leaves in a dead branch was deleted and its SETQ
// kept, the function's last instruction, and the mark asked of the
// instruction after it read through a NULL pointer
//
#include <stdio.h>
#include <string.h>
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

unsigned char buf[16] = {7};
int n;

static int tracing(void) { return 0; }

// tracing() is inlined, so everything after the return is dead code, the
// memset's block store among it
void reset(void)
{
    if (!tracing())
        return;
    memset(buf, 0, sizeof(buf));
    n = 1;
}

void main()
{
    reset();
    printf("%d %d\n", buf[0], n);
    myexit(0);
}
