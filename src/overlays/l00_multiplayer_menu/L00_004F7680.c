/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BB880). */
extern s32 D_004667F8[];
extern void func_0011A518(void *, s32, s32);

void func_L00_004F7680(void) {
    func_0011A518(D_004667F8, 0, 0xE8);
}
