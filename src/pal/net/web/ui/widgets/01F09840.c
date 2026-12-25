/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type2;

typedef struct {
    char pad0[0x8B84];
    s32 f8B84;
    s32 f8B88;
    s32 f8B8C;
    Type2 f8B90;
    Type2 f8BA8;
} Type1;

extern char D_0019E4F0[];
extern void assert_fail(char *, s32);
extern void func_01F093F0__pal(Type1 *, Type2 *);

/* Commits t0 bytes written at a3 to one of the two sub-records, flushing it when it is full and both are idle. */
void func_01F09840__pal(Type1 *a0, s32 a1, Type2 *a2, s32 a3, s32 t0) {
    s32 ge;

    if (a2 != &a0->f8B90 && a2 != &a0->f8BA8) {
        assert_fail(D_0019E4F0, 0x322);
    }
    if (a3 != a2->f8 + a2->f4) {
        assert_fail(D_0019E4F0, 0x323);
    }
    a0->f8B8C += t0;
    a2->f4 += t0;
    if (a2->f0 < a2->f4) {
        assert_fail(D_0019E4F0, 0x329);
    }
    ge = a2->f4 >= a2->f0;
    if (ge != 0 && a0->f8B90.fC == 0 && a0->f8BA8.fC == 0) {
        func_01F093F0__pal(a0, a2);
    }
}
