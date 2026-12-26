/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B4700 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

extern u8 dnas_challenge_body[];

/* Copy the 288-byte challenge from src into the session and return 288. */
s32 dnas_read_challenge_body(u8 *src) {
    u8 *dst;
    u32 i;

    DNAS_BEGIN(func_L00_004F0500, 0, func_L00_004F9150);
    dst = dnas_challenge_body;
    for (i = 0; i < 0x120; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L00_004F0500, 0, func_L00_004F9150);
    return 0x120;
}
