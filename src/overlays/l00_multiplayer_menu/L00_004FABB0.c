/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BEDB0 (src/levels/39_multiplayer_menu/L39_004BECF0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 (*D_L39_0046481C)(s32 *, s32, s32, char *, s32) __attribute__((section(".data")));

extern s32 func_00127360(void);
extern s64 (*D_00498E20)(void) __attribute__((section(".data")));

s64 func_L00_004FABB0(void) {
    s64 ret;

    if (D_00498E20 == 0) {
        ret = func_00127360();
    } else {
        ret = D_00498E20();
    }
    return ret;
}
