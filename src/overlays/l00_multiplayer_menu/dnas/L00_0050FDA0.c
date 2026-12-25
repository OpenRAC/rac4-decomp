/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D3FA0 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

/* Extract the format bits of input into out. Return zero for a supported type
 * or -1. */
s32 func_L00_0050FDA0(u8 *input, u8 *out) {
    s32 ret = -1;
    u8 type;

    DNAS_BEGIN(func_L00_0050FDA0, 0, func_L00_005336A0);
    type = input[0xFCA0] & 3;
    *out = type;
    if (type < 2) {
        ret = 0;
    }
    DNAS_END(func_L00_0050FDA0, 0, func_L00_005336A0);
    return ret;
}
