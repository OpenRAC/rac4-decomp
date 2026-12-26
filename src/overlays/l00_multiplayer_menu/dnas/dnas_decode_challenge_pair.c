/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D2710 (src/levels/39_multiplayer_menu/L39_004D2710.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_des_decrypt_menu(s32, s32, s32, s32);

/* Decode two blocks from input into output using key. Return 1 or
 * -1. */
s32 dnas_decode_challenge_pair(s32 key, s32 input, s32 output) {
    s32 ret = -1;

    DNAS_BEGIN(func_L00_0050E510, 0, func_L00_005336A0);
    if (dnas_des_decrypt_menu(input, key, output, 2) >= 0) {
        ret = 1;
    }
    DNAS_END(func_L00_0050E510, 0, func_L00_005336A0);
    return ret;
}
