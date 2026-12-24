/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern s32 func_00406640(s32 offset, s32 count, s32 *offsets);

/* Rotates each word in the range that is not on the skip list left by one byte. */
s32 func_003FC2E0(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (func_00406640(word - base, count, (s32 *)skip) > 0) {
            *(u32 *)word = ((*(u32 *)word << 8) & 0xFFFFFF00) | ((*(u32 *)word >> 24) & 0xFF);
        }
        word += 4;
    }
    return 0;
}
