/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_offset_not_listed(s32 offset, s32 count, s32 *offsets);

/* Rotates each word in the range that is not on the skip list left by one byte. */
s32 dnas_word_rotl8_range(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (dnas_offset_not_listed(word - base, count, (s32 *)skip) > 0) {
            *(u32 *)word = ((*(u32 *)word << 8) & 0xFFFFFF00) | ((*(u32 *)word >> 24) & 0xFF);
        }
        word += 4;
    }
    return 0;
}
