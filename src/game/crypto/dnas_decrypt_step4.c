/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_offset_not_listed_b(s32 offset, s32 count, s32 *offsets);

/* Undo the byte permutation of each word before end, except at the offsets from base that the list names; return zero. */
s32 dnas_decrypt_step4(s32 word, s32 end, s32 base, s32 count, s32 *skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_b(word - base, count, skip) > 0) {
            value = *(s32 *)word;
            *(s32 *)word = (((value << 8) & 0xFF00) | ((value >> 8) & 0xFF0000)) | (((value >> 16) & 0xFF) | ((value << 16) & 0xFF000000));
        }
    }
    return 0;
}
