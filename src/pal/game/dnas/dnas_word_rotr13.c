/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed_c(u32 offset, void *arg4, void *arg5);

/* Rotates each word in [start, end) right by 13 bits. Words whose offset from base is in the
   skip list are left as they are. Returns 0. */
s32 dnas_word_rotr13(u32 *start, u32 *end, u32 *base, void *skip_count, void *skip_offsets) {
    while ((s32)start < (s32)end) {
        if (dnas_offset_not_listed_c((u32)start - (u32)base, skip_count, skip_offsets) > 0) {
            u32 value = *start;
            *start = (((s32)value >> 13) & 0x7FFFF) | ((value << 19) & 0xFFF80000);
        }
        start++;
    }
    return 0;
}
