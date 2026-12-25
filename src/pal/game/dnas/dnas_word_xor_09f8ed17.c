/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed_c(s32 arg0, s32 arg1, s32 arg2);

/* XORs each word in [address, end) with 0x09F8ED17. Words whose offset from base is in the skip
   list are left as they are. Returns 0. */
s32 dnas_word_xor_09f8ed17(s32 address, s32 end, s32 base, s32 skip_count, s32 skip_offsets) {
    s32 cursor;

    cursor = address;
    if (cursor < end) {
        do {
            if (dnas_offset_not_listed_c(cursor - base, skip_count, skip_offsets) > 0) {
                *(s32 *)cursor = *(s32 *)cursor ^ 0x09F8ED17;
            }
            cursor += 4;
        } while (cursor < end);
    }
    return 0;
}
