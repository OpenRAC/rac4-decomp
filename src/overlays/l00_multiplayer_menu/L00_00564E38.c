/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern s32 func_L00_00566188(s32, s32, s32);

s32 func_L00_00564E38(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    s32 value;
    s32 cycled, rotated;

    for (; word < end; word += 4) {
        if (func_L00_00566188(word - base, count, skip) > 0) {
            value = *(s32 *)word ^ 0x09F8ED17;
            cycled = ((value >> 8) & 0xFFFFFF) | ((value << 24) & 0xFF000000);
            rotated = ((cycled >> 13) & 0x7FFFF) | ((cycled << 19) & 0xFFF80000);
            *(s32 *)word = (((rotated << 8) & 0xFF00) | ((rotated >> 8) & 0xFF0000)) | (((rotated >> 16) & 0xFF) | ((rotated << 16) & 0xFF000000));
        }
    }
    return 0;
}
