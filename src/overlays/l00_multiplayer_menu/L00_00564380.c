/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern s32 func_L00_00566188(s32, s32, s32);

s32 func_L00_00564380(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (func_L00_00566188(word - base, count, skip) > 0) {
            *(u32 *)word = ((*(u32 *)word << 8) & 0xFFFFFF00) | ((*(u32 *)word >> 24) & 0xFF);
        }
        word += 4;
    }
    return 0;
}
