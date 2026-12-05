/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CA000). */
typedef void (*Fn_004CA000)();
typedef struct Type2 {
    char p0[0x10C];
    s32 f10C;
    s8 f110;
    s8 f111;
} Type2;
typedef struct Type3 {
    char p0[0x7C];
    Fn_004CA000 f7C;
    Fn_004CA000 f80;
    s32 f84;
} Type3;
typedef struct Type4 {
    char p0[0x10];
    s32 f10;
    char p14[4];
    s32 f18;
    char p1C[0x38];
    Type2 *f54;
    char p58[0x68];
    Fn_004CA000 fC0;
    Fn_004CA000 fC4;
    s32 fC8;
    char pCC[0x10];
    Type3 *fDC;
    s32 fE0;
} Type4;
extern s64 func_L00_00516C48(s32, s32, s32, s32);
extern s32 func_L00_004F7260(s32);

s32 func_L00_00505E00(void *arg0) {
    Type4 *s = arg0;
    s32 ret;
    Fn_004CA000 fn;
    s32 arg = 0;

    s->f54->f10C = 0;
    ret = func_L00_00505168(arg0, 0x15, (s32)&s->f54->f110, 2);
    if (ret <= 0) {
        s->f54->f10C = 1;
    } else {
        if (s->f54->f110 == 2) {
            func_L00_00516C48(s->f10, 0xB, 0, 0);
        }
        if (s->fE0 != 0) {
            s->f18 = 2;
            if ((s32)func_L00_00516C48(s->f10, 0xB, 0, 0) < 0) {
                if (func_L00_004F7260(s->f10) != 0) {
                    s->f54->f10C = 1;
                }
                return -1;
            }
            s->f18 = 1;
        }
        if (s->fC0 != 0) {
            fn = s->fC0;
        } else {
            fn = s->fDC->f7C;
        }
        if (fn != 0) {
            fn(s, 0x4008, (s->f54->f110 << 8) | s->f54->f111);
        }
        fn = 0;
        if (s->fC4 != 0) {
            fn = s->fC4;
            arg = s->fC8;
        } else if (s->fDC->f80 != 0) {
            arg = s->fDC->f84;
            fn = s->fDC->f80;
        }
        if (fn != 0) {
            fn(s, 0x4008, (s->f54->f110 << 8) | s->f54->f111, arg);
        }
    }
    return ret;
}
