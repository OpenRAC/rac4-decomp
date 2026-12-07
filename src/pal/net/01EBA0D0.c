/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x20]; s32 f20; char _p24[0x2C]; } Row;
typedef struct {
    char _p0[0x184];
    Row *f184;
    char _p188[0x14];
    u16 f19C;
    char _p19E[2];
    u16 f1A0;
    char _p1A2[0x22];
    s32 f1C4;
    char _p1C8[0x4C];
    void (*f214)(s32, s32, s32);
    s32 f218;
} Type1;

extern void func_01EB9880(Type1 *, s32 *, u16 *);

/* In state 8 or 9, marks row idx done and counts it off; when none is left, notifies the callback and clears every row's mark. */
s32 func_01EBA0D0(Type1 *arg0, u16 idx) {
    u16 sp0;
    s32 sp4;
    u32 i;

    sp4 = 0;
    sp0 = 0xFFFE;
    func_01EB9880(arg0, &sp4, &sp0);
    if ((u32)(sp4 - 8) < 2) {
        arg0->f184[idx].f20 = 1;
        arg0->f1A0--;
        if (arg0->f1A0 == 0) {
            arg0->f214(1, 1, arg0->f218);
            arg0->f1C4 = 1;
            for (i = 0; i < arg0->f19C; i++) {
                arg0->f184[i].f20 = 0;
            }
        }
    }
    return 0;
}
