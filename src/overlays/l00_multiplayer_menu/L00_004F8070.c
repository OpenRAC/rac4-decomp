/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BC270). */
extern s32 D_0046688C[];
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

void func_L00_004F8070(void *a) {
    if (D_0046688C[0] != 0) {
        ((void (*)(void *))D_0046688C[0])(a);
    } else {
        func_L00_004F84C8(26, 137, 14, 0, 0);
    }
}
