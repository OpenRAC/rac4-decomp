/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BEDE8 (src/levels/39_multiplayer_menu/L39_004BECF0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 (*D_L39_0046481C)(s32 *, s32, s32, char *, s32) __attribute__((section(".data")));

extern s32 crypto_mem_check_mode __attribute__((section(".data")));

/* OpenSSL's CRYPTO_mem_ctrl */
s32 CRYPTO_mem_ctrl(s32 mode) {
    s32 ret = crypto_mem_check_mode;

    switch (mode) {
    case 1:
        crypto_mem_check_mode |= 1;
        break;
    case 0:
        crypto_mem_check_mode &= ~1;
        break;
    case 3:
        crypto_mem_check_mode &= ~2;
        break;
    case 2:
        if (crypto_mem_check_mode & 1) {
            crypto_mem_check_mode |= 2;
        }
        break;
    case 8:
        ret = crypto_mem_check_mode;
        break;
    default:
        break;
    }
    return ret;
}
