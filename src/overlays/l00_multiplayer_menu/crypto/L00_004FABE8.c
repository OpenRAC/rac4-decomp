/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BEDE8 (src/levels/39_multiplayer_menu/L39_004BECF0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 (*D_L39_0046481C)(s32 *, s32, s32, char *, s32) __attribute__((section(".data")));

extern s32 D_00498E98 __attribute__((section(".data")));

/* OpenSSL's CRYPTO_mem_ctrl */
s32 func_L00_004FABE8(s32 mode) {
    s32 ret = D_00498E98;

    switch (mode) {
    case 1:
        D_00498E98 |= 1;
        break;
    case 0:
        D_00498E98 &= ~1;
        break;
    case 3:
        D_00498E98 &= ~2;
        break;
    case 2:
        if (D_00498E98 & 1) {
            D_00498E98 |= 2;
        }
        break;
    case 8:
        ret = D_00498E98;
        break;
    default:
        break;
    }
    return ret;
}
