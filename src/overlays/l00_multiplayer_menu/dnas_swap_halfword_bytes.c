#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004B5938). */
u32 dnas_swap_halfword_bytes(u32 x) {
    u32 t;
    u32 r;
    if ((s32)x < 0) {
        r = (x << 8) & 0xFF00;
    } else {
        r = (x << 8) & 0xFF00;
    }
    t = x >> 8;
    if ((s32)x < 0) {
        t &= 0xFF;
    } else {
        t &= 0xFF;
    }
    return r | t;
}
