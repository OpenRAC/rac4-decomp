#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004D1480). */
extern s32 func_L00_00532C18(s32, s32 *, s32 *, s32, s32, s32);
extern void func_003FD538(s32 *);

s32 func_L00_0055A7F8(s32 a0) {
    s32 buf[4];
    s32 v;
    s32 r;

    do {
        r = func_L00_00532C18(a0, buf, &v, 0, 0, 0);
    } while (0);
    func_003FD538(&a0);
    return r;
}
