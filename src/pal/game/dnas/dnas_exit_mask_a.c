/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed_c(s32 arg0, s32 arg1, s32 arg2);

/* XORs each word in [start, end) with 0x09F8ED17 when `dnas_offset_not_listed_c` says so. */
s32 dnas_exit_mask_a(s32 start, s32 end, s32 base, s32 count, s32 offsets) {
    s32 cursor;

    cursor = start;
    if (cursor < end) {
        do {
            if (dnas_offset_not_listed_c(cursor - base, count, offsets) > 0) {
                *(s32 *)cursor = *(s32 *)cursor ^ 0x09F8ED17;
            }
            cursor += 4;
        } while (cursor < end);
    }
    return 0;
}
