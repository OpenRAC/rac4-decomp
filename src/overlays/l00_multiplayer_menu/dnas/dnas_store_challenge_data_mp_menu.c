/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B4310 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

extern u8 dnas_challenge_data_buffer[];

/* Copy the 64 KiB input from src into session storage. Return its size in
 * bytes. */
s32 dnas_store_challenge_data_mp_menu(u8 *src) {
    u8 *dst = dnas_challenge_data_buffer;
    u32 i;

    DNAS_BEGIN(func_L00_004F0110, 0, func_L00_004F9150);
    for (i = 0; i < 0x10000; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L00_004F0110, 0, func_L00_004F9150);
    return 0x10000;
}
