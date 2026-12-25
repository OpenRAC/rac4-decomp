/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed_c(s32, s32, s32);

// XOR each word from cursor up to end with a key, where the callee says the word is in range.
s32 dnas_exit_mask_b(s32 cursor, s32 end, s32 base, s32 count, s32 offsets) {
    for (; cursor < end; cursor += 4) {
        if (dnas_offset_not_listed_c(cursor - base, count, offsets) > 0) {
            *(s32 *)cursor = *(s32 *)cursor ^ 0xA95128C3;
        }
    }
    return 0;
}
