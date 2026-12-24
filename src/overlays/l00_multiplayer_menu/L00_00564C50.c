/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern s32 func_L00_00566188(s32, s32, s32);

s32 func_L00_00564C50(s32 word, s32 end, s32 base, s32 count, s32 skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (func_L00_00566188(word - base, count, skip) > 0) {
            value = *(s32 *)word ^ 0x9F8ED17;
            *(s32 *)word = ((value >> 13) & 0x7FFFF) | ((value << 19) & 0xFFF80000);
        }
    }
    return 0;
}
