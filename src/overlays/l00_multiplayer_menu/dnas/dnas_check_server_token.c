/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D8E10 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

extern s32 dnas_header_compare(u8 *left, u8 *right, u32 length);
extern u8 dnas_server_token[];

/* Compare the header token with the saved session token. Return zero for a
 * match or -1. */
s32 dnas_check_server_token(s32 header) {
    u8 *token = (u8 *)header + 4;
    s32 ret;

    DNAS_BEGIN(func_L00_00514C10, 0, func_L00_004F9150);
    ret = dnas_header_compare(token, dnas_server_token, 0x20) ? -1 : 0;
    DNAS_END(func_L00_00514C10, 0, func_L00_004F9150);
    return ret;
}
