//
// an array member of a local struct held in registers, past the struct's
// first long and indexed by a variable, is read and written at the member's
// own registers, not at the struct's first one plus the index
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

typedef struct { int w; int v[3]; } S;
typedef struct { float w; float v[3]; } Q;

static int pick(int i) { return i; }

void main() {
    int i;
    S a = {7, {10, 20, 30}};
    for (i = 0; i < 3; i++) {
        printf("%d ", a.v[i]);
    }
    printf("\n");
    S b = {7, {0, 0, 0}};
    for (i = 0; i < 3; i++) {
        b.v[i] = 10 * (i + 1);
    }
    printf("%d %d %d %d\n", b.w, b.v[0], b.v[1], b.v[2]);
    Q q = {1, {0, 0, 0}};
    int bad = 0;
    for (i = 0; i < 3; i++) {
        if (q.v[i] != 0) {
            bad++;
        }
    }
    printf("%d %d\n", bad, a.v[pick(2)]);
    myexit(0);
}
