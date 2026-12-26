/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B5200 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

/* Copy the fixed 128-byte field from src to dst and return 128. */
s32 dnas_write_fixed_block(u8 *dst, u8 *src) {
    u32 i;

    DNAS_BEGIN(func_L00_004F1000, 0, func_L00_004F9150);
    for (i = 0; i < 0x80; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L00_004F1000, 0, func_L00_004F9150);
    return 0x80;
}
