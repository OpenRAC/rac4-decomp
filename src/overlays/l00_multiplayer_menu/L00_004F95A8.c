/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_0051E198(s32, s32, s32);

/* Cycle eligible words left by one byte up to end using the base-relative
 * skip list. Return zero. */
s32 func_L00_004F95A8(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (func_L00_0051E198(word - base, count, skip) > 0) {
            *(u32 *)word = ((*(u32 *)word << 8) & 0xFFFFFF00) | ((*(u32 *)word >> 24) & 0xFF);
        }
        word += 4;
    }
    return 0;
}
