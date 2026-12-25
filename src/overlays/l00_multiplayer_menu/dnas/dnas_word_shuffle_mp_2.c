/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Permutes the bytes of every word from word to end (byte 0 moves to 2, 1 to 0, 2 to 3, 3 to 1).
   Words whose offset from base is in the skip list are left alone. Returns 0. */
s32 dnas_word_shuffle_mp_2(s32 address, s32 end, s32 base, s32 count, s32 excluded) {
    s32 value;

    for (; address < end; address += 4) {
        if (dnas_offset_not_listed_mp_2(address - base, count, excluded) > 0) {
            value = *(s32 *)address;
            *(s32 *)address = ((value << 16) & 0xFF0000) | ((value >> 8) & 0xFF) | ((value << 8) & 0xFF000000) | ((value >> 16) & 0xFF00);
        }
    }
    return 0;
}
