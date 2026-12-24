/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00405CF8(s32 offset, s32 count, s32 *offsets);

/* XOR a mask into each word before end, except at the offsets from base that the list names; return zero. */
s32 func_00403988(s32 word, s32 end, s32 base, s32 count, s32 *skip)
{
    for (; word < end; word += 4) {
        if (func_00405CF8(word - base, count, skip) > 0) {
            *(u32 *)word ^= 0x09F8ED17;
        }
    }
    return 0;
}
