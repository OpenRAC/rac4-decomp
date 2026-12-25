/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed_c(s32, s32, s32);

/* XORs each word in [address, end) with 0xA95128C3. Words whose offset from base is in the skip
   list are left as they are. Returns 0. */
s32 dnas_word_xor_a95128c3(s32 address, s32 end, s32 base, s32 skip_count, s32 skip_offsets) {
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed_c(address - base, skip_count, skip_offsets) > 0) {
            *(s32 *)address = *(s32 *)address ^ 0xA95128C3;
        }
    }
    return 0;
}
