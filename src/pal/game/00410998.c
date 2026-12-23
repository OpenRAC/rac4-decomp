/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00512E18. */
#include "common.h"

typedef struct { s32 unk0; s32 unk4; unsigned long *unk8; } S;
extern void func_00410468(s32 *);
extern s32 func_004105C0__pal(s32, S *);
extern s32 func_00410CF8__pal(s32, S *, s32, s32, s32);
extern void func_00410478(S *);

s32 func_00410998__pal(s32 a0, s32 a1, s32 a2, s32 a3) {
    S s;
    s32 r;
    func_00410468((s32 *)&s);
    do {
        r = func_004105C0__pal(1, &s);
        if (r != 0) break;
        *s.unk8 = 1;
        s.unk4 = 1;
        r = func_00410CF8__pal(a0, &s, a1, a2, a3);
    } while (0);
    func_00410478(&s);
    return r;
}
