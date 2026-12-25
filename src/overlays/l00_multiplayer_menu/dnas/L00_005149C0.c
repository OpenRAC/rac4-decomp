/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D8BC0 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9150(s32, s32, s32, u32);

extern s32 dnas_header_compare(u8 *left, u8 *right, u32 length);
extern u8 D_00498C38[];

/* Compare the first two header bytes with the session pair. Return zero
 * for a match or -1. */
s32 func_L00_005149C0(s32 header) {
    s32 ret;

    DNAS_BEGIN(func_L00_005149C0, 0, func_L00_004F9150);
    ret = dnas_header_compare((u8 *)header, D_00498C38, 2) ? -1 : 0;
    DNAS_END(func_L00_005149C0, 0, func_L00_004F9150);
    return ret;
}
