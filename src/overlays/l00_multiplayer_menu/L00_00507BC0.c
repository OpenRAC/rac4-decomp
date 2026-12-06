/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CBDC0). */
extern s32 func_L00_00500CE0();
extern s32 func_L00_00507818(void *, void *);

s32 func_L00_00507BC0(u8 *arg0) {
    if (*(s32 *)(arg0 + 0xB0) != 0 && !(*(s32 *)(arg0 + 0x2C) & 1)
        && (func_L00_00500CE0() & 0x3000) != func_L00_00500CE0(arg0)
        && !(func_L00_00500CE0(arg0) & 0x4000)
        && func_L00_00500CE0(arg0) != 3) {
        *(s32 *)(*(u8 **)(arg0 + 0xB0) + 0x8C) = 1;
        func_L00_00507818(*(void **)(arg0 + 0xDC), *(void **)(arg0 + 0xB0));
        return 1;
    }
    return 0;
}
