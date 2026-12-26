/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CF758 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

/* Compare length bytes of left and right in order. Return -1, zero or 1. */
s32 dnas_compare_bytes_protected(u8 *left, u8 *right, u32 length) {
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L00_0050F820, 0, func_L00_005336A0);
    for (i = 0; i < length; i++) {
        if (left[i] < right[i]) {
            ret = -1;
            goto out;
        }
        if (left[i] > right[i]) {
            ret = 1;
            goto out;
        }
    }
    ret = 0;
out:
    DNAS_END(func_L00_0050F820, 0, func_L00_005336A0);
    return ret;
}
