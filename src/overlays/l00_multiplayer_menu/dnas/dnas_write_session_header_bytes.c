/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B4AA0 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

extern u8 dnas_session_header_bytes[];

/* Copy the two session bytes into the request header at dst and return
 * 2. */
s32 dnas_write_session_header_bytes(u8 *dst) {
    u8 *src;
    s32 i;

    DNAS_BEGIN(func_L00_004F08A0, 0, func_L00_004F9150);
    src = dnas_session_header_bytes;
    for (i = 0; i < 2; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L00_004F08A0, 0, func_L00_004F9150);
    return 2;
}
