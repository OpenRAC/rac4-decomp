/* cflags: @ee296 -Os -G0 -Wa,-mips4 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern void func_0011A518(void *, s32, s32);
extern s32 func_01EFA794(void *, char *, s32 *, s32 *, s32 *);
extern void func_01EFA92C(u8 *p, s32 x, s32 *out);
extern s32 func_01EFA964(void *, s32);
extern f32 func_01EFB224(u8 *a0, s32 a1, u8 *a2, s32 a3, s32 a4);

typedef struct {
    u8 pad0[0x80];
    void **f80;
    u8 pad84[0x54];
    s32 fD8;
    u8 padDC[0x30];
    f32 f10C;
    f32 f110;
} Type1;

// Wraps a text string into lines by measuring tokens and emitting line breaks, returning the line count.
s32 func_01EFA604(Type1 *arg0, char *arg1, s32 *arg2) {
    s32 range[2];
    u8 buf[0x80];
    s32 lines;
    void *s6;
    s32 tok;
    f32 width;

    lines = 1;
    range[0] = 0;
    s6 = *arg0->f80;
    range[1] = 0;
    while ((tok = func_01EFA794(arg0, arg1, &range[0], &range[1], arg2)) > 0) {
        func_0011A518(buf, 0, 0x80);
        func_0011A370(buf, (u8 *)(arg1 + range[0]), range[1] - range[0]);
        buf[range[1] - range[0]] = 0;
        width = arg0->f10C + func_01EFB224((u8 *)arg0, (s32)s6, (u8 *)arg1, range[0], range[1]);
        if (width > arg0->f110) {
            func_01EFA92C((u8 *)arg0, range[0], arg2);
            if (func_01EFA964(arg0, *arg2) != 0) {
                lines++;
            } else {
                arg0->fD8 = *arg2;
                return lines;
            }
        } else if (tok == 2 || tok == 3) {
            if (func_01EFA964(arg0, *arg2) != 0) {
                if (tok != 3) {
                    (*arg2)++;
                }
                if (arg1[*arg2] != 0) {
                    lines++;
                }
            } else {
                arg0->fD8 = *arg2;
                return lines;
            }
        } else {
            arg0->f10C = width;
        }
    }
    arg0->fD8 = *arg2;
    return lines;
}
