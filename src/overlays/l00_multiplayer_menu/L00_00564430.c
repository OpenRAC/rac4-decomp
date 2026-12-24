/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern s32 func_L00_00566188(s32, s32, s32);

s32 func_L00_00564430(s32 word, s32 end, s32 base, s32 count, s32 skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (func_L00_00566188(word - base, count, skip) > 0) {
            value = *(s32 *)word;
            *(s32 *)word = ((value << 16) & 0xFF0000) | ((value >> 8) & 0xFF) | ((value << 8) & 0xFF000000) | ((value >> 16) & 0xFF00);
        }
    }
    return 0;
}
