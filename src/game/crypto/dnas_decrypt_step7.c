/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_offset_not_listed_b(s32 offset, s32 count, s32 *offsets);

/* Unscrambles each word in the range that is not on the skip list: XOR, two rotates, byte shuffle. */
s32 dnas_decrypt_step7(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    s32 value;
    s32 cycled, rotated;

    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_b(word - base, count, (s32 *)skip) > 0) {
            value = *(s32 *)word ^ 0x09F8ED17;
            cycled = ((value >> 8) & 0xFFFFFF) | ((value << 24) & 0xFF000000);
            rotated = ((cycled >> 13) & 0x7FFFF) | ((cycled << 19) & 0xFFF80000);
            *(s32 *)word = (((rotated << 8) & 0xFF00) | ((rotated >> 8) & 0xFF0000)) | (((rotated >> 16) & 0xFF) | ((rotated << 16) & 0xFF000000));
        }
    }
    return 0;
}
