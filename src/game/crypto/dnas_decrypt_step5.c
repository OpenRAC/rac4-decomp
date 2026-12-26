/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_offset_not_listed_b(s32 offset, s32 count, s32 *offsets);

/* Unmask each word and rotate it right by 13 before end, except at the offsets from base that the list names; return zero. */
s32 dnas_decrypt_step5(s32 word, s32 end, s32 base, s32 count, s32 *skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_b(word - base, count, skip) > 0) {
            value = *(s32 *)word ^ 0x9F8ED17;
            *(s32 *)word = ((value >> 13) & 0x7FFFF) | ((value << 19) & 0xFFF80000);
        }
    }
    return 0;
}
