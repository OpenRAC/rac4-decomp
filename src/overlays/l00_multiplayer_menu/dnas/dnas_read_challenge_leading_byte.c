/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B4620 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

extern u8 dnas_menu_challenge_leading_byte;

/* Save the optional leading challenge byte from src and return 1. */
s32 dnas_read_challenge_leading_byte(u8 *src) {
    DNAS_BEGIN(func_L00_004F0420, 0, func_L00_004F9150);
    dnas_menu_challenge_leading_byte = *src;
    DNAS_END(func_L00_004F0420, 0, func_L00_004F9150);
    return 1;
}
