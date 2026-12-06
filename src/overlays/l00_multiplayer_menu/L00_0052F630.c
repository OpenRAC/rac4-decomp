/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004F3830). */
typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    s32 f8;
    s32 pad_c;
    long f10;
    s32 f18;
    s32 f1c;
} Type2;

extern s32 func_L00_0051C858(s32);

Type2 *func_L00_0052F630(void) {
    Type2 *p = (Type2 *)func_L00_004FACD8(32);
    if (p == 0) {
        s32 err[12];
        err[11] = 0x56;
        func_L00_004F84C8(13, 208, 33, 0, 0);
        return 0;
    }
    p->f0 = func_L00_0051C858(0);
    p->f8 = func_L00_00536290(4);
    if (p->f8 == 0) {
        return 0;
    }
    p->f4 = 0;
    p->f6 = 0;
    p->f10 = 0;
    p->f18 = 0;
    p->f1c = 0;
    return p;
}
