/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp(s32, s32, s32);

/* Permutes the bytes of every word from address to end (byte 0 moves to 1, 1 to 3, 2 to 0, 3 to 2),
   skipping offsets in the list. Returns 0. */
s32 dnas_word_unshuffle_mp(s32 address, s32 end, s32 base, s32 count, s32 excluded) {
    s32 value;

    for (; address < end; address += 4) {
        if (dnas_offset_not_listed_mp(address - base, count, excluded) > 0) {
            value = *(s32 *)address;
            *(s32 *)address = (((value << 8) & 0xFF00) | ((value >> 8) & 0xFF0000)) | (((value >> 16) & 0xFF) | ((value << 16) & 0xFF000000));
        }
    }
    return 0;
}
