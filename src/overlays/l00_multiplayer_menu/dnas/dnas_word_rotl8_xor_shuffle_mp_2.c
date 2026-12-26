/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Cycle left a byte, mask and shuffle each word before end, except at the offsets from base that the list names; return zero. */
s32 dnas_word_rotl8_xor_shuffle_mp_2(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    u32 value;
    s32 mixed;

    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_mp_2(word - base, count, skip) > 0) {
            value = *(u32 *)word;
            mixed = ((value << 8) & 0xFFFFFF00) | (value >> 24);
            mixed ^= 0xA95128C3;
            *(s32 *)word = ((mixed << 16) & 0xFF0000) | ((mixed >> 8) & 0xFF) | ((mixed << 8) & 0xFF000000) | ((mixed >> 16) & 0xFF00);
        }
    }
    return 0;
}
