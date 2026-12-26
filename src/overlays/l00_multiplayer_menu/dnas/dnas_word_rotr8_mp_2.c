/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Cycle each word right by one byte before end, except at the offsets from base that the list names; return zero. */
s32 dnas_word_rotr8_mp_2(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_mp_2(word - base, count, skip) > 0) {
            *(s32 *)word = ((*(s32 *)word >> 8) & 0xFFFFFF) | ((*(s32 *)word << 24) & 0xFF000000);
        }
    }
    return 0;
}
