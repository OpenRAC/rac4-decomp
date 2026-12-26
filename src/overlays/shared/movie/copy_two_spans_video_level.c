/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/frontbin/3B11D8.c (func_003B11D8). */
extern void libc_memcpy();
/* Copies two source spans into two destination spans, filling the first destination first.
   Returns the number of bytes copied, or 0 when they do not fit. */
s32 copy_two_spans_video_level(u8 *dst1, s32 dst1_size, u8 *dst2, s32 dst2_size, u8 *src1, s32 len1, u8 *src2, s32 len2) {
    s32 room;
    if (dst1_size + dst2_size < len1 + len2) return 0;
    if (len1 >= dst1_size) {
        room = dst1_size - len1;
        libc_memcpy(dst1, src1, dst1_size);
        libc_memcpy(dst2, src1 + dst1_size, len1 - dst1_size);
        libc_memcpy(dst2 + len1 - dst1_size, src2, len2);
    } else {
        room = dst1_size - len1;
        if (len2 >= room) {
            libc_memcpy(dst1, src1, len1);
            libc_memcpy(dst1 + len1, src2, room);
            libc_memcpy(dst2, src2 + dst1_size - len1, len2 - room);
        } else {
            libc_memcpy(dst1, src1, len1);
            libc_memcpy(dst1 + len1, src2, len2);
        }
    }
    return len1 + len2;
}
