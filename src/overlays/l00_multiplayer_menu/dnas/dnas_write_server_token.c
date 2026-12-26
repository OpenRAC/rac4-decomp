/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B4420 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

extern u8 dnas_server_token[];

/* Put the server token into the outgoing header at dst. Return 32. */
s32 dnas_write_server_token(u8 *dst) {
    u8 *src;
    u32 i;

    DNAS_BEGIN(func_L00_004F0220, 0, func_L00_004F9150);
    src = dnas_server_token;
    for (i = 0; i < 0x20; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L00_004F0220, 0, func_L00_004F9150);
    return 0x20;
}
