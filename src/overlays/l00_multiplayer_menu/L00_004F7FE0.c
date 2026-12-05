/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BC1E0). */
extern s32 D_00466884[];
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

s32 func_L00_004F7FE0(void *a, void *b, void *c, void *d) {
    if (D_00466884[0] != 0) {
        return ((s32 (*)(void *, void *, void *, void *))D_00466884[0])(a, b, c, d);
    }
    func_L00_004F84C8(26, 143, 14, 0, 0);
}
