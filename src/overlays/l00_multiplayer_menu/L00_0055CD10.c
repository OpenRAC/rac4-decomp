/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern s32 func_L00_00565110(s32, s32, s32);

/* Rotate eligible words left by 13 before end. Skip listed offsets from
 * base and return zero. */
s32 func_L00_0055CD10(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (func_L00_00565110(word - base, count, skip) > 0) {
            *(u32 *)word = ((*(u32 *)word << 13) & 0xFFFFE000) | ((*(u32 *)word >> 19) & 0x1FFF);
        }
        word += 4;
    }
    return 0;
}
