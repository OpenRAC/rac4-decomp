/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed_c(s32, s32, s32);

/* Rotates each word in [cursor, end) by 13 bits when `dnas_offset_not_listed_c` accepts its address. */
s32 dnas_exit_rotate_bits(s32 cursor, s32 end, s32 base, s32 count, s32 offsets) {
    for (; cursor < end; cursor += 4) {
        if (dnas_offset_not_listed_c(cursor - base, count, offsets) > 0) {
            s32 value = *(s32 *)cursor;
            *(s32 *)cursor = ((value << 13) & -0x2000) | ((u32)value >> 19);
        }
    }
    return 0;
}
