/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Undo the byte permutation of each word before end, except at the offsets from base that the list names; return zero. */
s32 dnas_word_unshuffle_mp_2(s32 word, s32 end, s32 base, s32 count, s32 skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_mp_2(word - base, count, skip) > 0) {
            value = *(s32 *)word;
            *(s32 *)word = (((value << 8) & 0xFF00) | ((value >> 8) & 0xFF0000)) | (((value >> 16) & 0xFF) | ((value << 16) & 0xFF000000));
        }
    }
    return 0;
}
