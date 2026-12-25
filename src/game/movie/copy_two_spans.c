/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B1590 (NTSC-U func_003B13F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void libc_memcpy();
/* Copies two source spans into two destination spans. Returns the number of bytes copied, or 0
   when the destination is too small. */
s32 copy_two_spans(u8 *dest1, s32 dest1_size, u8 *dest2, s32 dest2_size, u8 *source1, s32 source1_size, u8 *source2, s32 source2_size) {
    s32 d;
    if (dest1_size + dest2_size < source1_size + source2_size) return 0;
    if (source1_size >= dest1_size) {
        d = dest1_size - source1_size;
        libc_memcpy(dest1, source1, dest1_size);
        libc_memcpy(dest2, source1 + dest1_size, source1_size - dest1_size);
        libc_memcpy(dest2 + source1_size - dest1_size, source2, source2_size);
    } else {
        d = dest1_size - source1_size;
        if (source2_size >= d) {
            libc_memcpy(dest1, source1, source1_size);
            libc_memcpy(dest1 + source1_size, source2, d);
            libc_memcpy(dest2, source2 + dest1_size - source1_size, source2_size - d);
        } else {
            libc_memcpy(dest1, source1, source1_size);
            libc_memcpy(dest1 + source1_size, source2, source2_size);
        }
    }
    return source1_size + source2_size;
}
