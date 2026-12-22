/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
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
extern void func_01F0C090(char *, s32);

static inline void func_01F097B0_reset(Type2 *p) {
    p->f4 = 0;
    p->fC = 0;
    p->f10 = 0;
    p->f14 = -1;
}

/* Stores two arguments, resets two sub-records, reports when the second argument is zero. */
s32 func_01F097B0__pal(Type1 *a0, s32 a1, s32 a2, s32 a3, s32 t0) {
    a0->f8B84 = a3;
    a0->f8B88 = t0;
    a0->f8B8C = 0;
    func_01F097B0_reset(&a0->f8B90);
    func_01F097B0_reset(&a0->f8BA8);
    if (t0 == 0) {
        func_01F0C090(D_0019E4F0, 0x309);
    }
    return 1;
}
