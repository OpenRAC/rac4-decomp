/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_offset_not_listed(s32 offset, s32 count, s32 *offsets);

/* Reorders the bytes of each word in the range that is not on the skip list. */
s32 dnas_word_shuffle_range(s32 word, s32 end, s32 base, s32 count, s32 skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (dnas_offset_not_listed(word - base, count, (s32 *)skip) > 0) {
            value = *(s32 *)word;
            *(s32 *)word = ((value << 16) & 0xFF0000) | ((value >> 8) & 0xFF) | ((value << 8) & 0xFF000000) | ((value >> 16) & 0xFF00);
        }
    }
    return 0;
}
