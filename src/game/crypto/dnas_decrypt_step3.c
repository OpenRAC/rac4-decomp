/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_offset_not_listed_b(s32 offset, s32 count, s32 *offsets);

/* Cycle each word right by one byte before end, except at the offsets from base that the list names; return zero. */
s32 dnas_decrypt_step3(s32 word, s32 end, s32 base, s32 count, s32 *skip)
{
    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_b(word - base, count, skip) > 0) {
            *(s32 *)word = ((*(s32 *)word >> 8) & 0xFFFFFF) | ((*(s32 *)word << 24) & 0xFF000000);
        }
    }
    return 0;
}
