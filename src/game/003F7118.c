#include "pal/menu_transfer.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004D1480). */
extern s32 func_003FF668(Request *, s32, s32 *, u32, s32, s32);

s32 func_003F7118(Request *a0) {
    s32 buf[4];
    s32 v;
    s32 r;

    do {
        r = func_003FF668(a0, (s32)buf, &v, 0, 0, 0);
    } while (0);
    func_003FD538(&a0);
    return r;
}
