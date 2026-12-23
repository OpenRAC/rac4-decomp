/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004BDE20 (src/levels/39_multiplayer_menu/L39_004BD5B8.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_L00_00565110(s32, s32, s32);

/* Rotate eligible words right by 13 up to end using the base-relative
 * skip list. Return zero. */
s32 func_L00_00565B90(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    for (; word < end; word += 4) {
        if (func_L00_00565110(word - base, count, skip) > 0) {
            *(s32 *)word = ((*(s32 *)word >> 13) & 0x7FFFF) | ((*(s32 *)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}
