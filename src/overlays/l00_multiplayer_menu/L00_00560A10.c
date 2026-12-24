/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern s32 func_L00_00565110(s32, s32, s32);

s32 func_L00_00560A10(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (func_L00_00565110(word - base, count, skip) > 0) {
            *(s32 *)word ^= 0x9F8ED17;
        }
        word += 4;
    }
    return 0;
}
