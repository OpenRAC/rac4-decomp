/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_offset_not_listed_b(s32 offset, s32 count, s32 *offsets);

/* Unscrambles each word in the range that is not on the skip list: byte shuffle, XOR, rotate. */
s32 dnas_decrypt_step6(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    s32 value;
    s32 shuffled;

    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_b(word - base, count, (s32 *)skip) > 0) {
            value = *(s32 *)word;
            shuffled = (((value << 8) & 0xFF00) | ((value >> 8) & 0xFF0000)) | (((value >> 16) & 0xFF) | ((value << 16) & 0xFF000000));
            shuffled ^= 0xA95128C3;
            *(s32 *)word = ((shuffled >> 8) & 0xFFFFFF) | ((shuffled << 24) & 0xFF000000);
        }
    }
    return 0;
}
