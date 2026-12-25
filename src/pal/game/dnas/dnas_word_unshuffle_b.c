/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BDFA0. */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed(s32, s32, s32);

/* Undoes the byte shuffle of each word in [address, end). Words whose offset from base is in the
   skip list are left as they are. Returns 0. */
s32 dnas_word_unshuffle_b(s32 address, s32 end, s32 base, s32 skip_count, s32 skip_offsets) {
    s32 word;

    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, skip_count, skip_offsets) > 0) {
            word = *(s32 *)address;
            *(s32 *)address = (((word << 8) & 0xFF00) | ((word >> 8) & 0xFF0000)) | (((word >> 16) & 0xFF) | ((word << 16) & 0xFF000000));
        }
    }
    return 0;
}
