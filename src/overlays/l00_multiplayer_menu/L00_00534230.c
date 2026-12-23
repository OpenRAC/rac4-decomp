/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_00545C08(s32, s32, s32);

/* Cycle words right by one byte before end except at listed offsets from
 * base. Return zero. */
s32 func_L00_00534230(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    for (; word < end; word += 4) {
        if (func_L00_00545C08(word - base, count, skip) > 0) {
            *(s32 *)word = ((*(s32 *)word >> 8) & 0xFFFFFF) | ((*(s32 *)word << 24) & 0xFF000000);
        }
    }
    return 0;
}
