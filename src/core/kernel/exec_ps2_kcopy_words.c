/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124430 (NTSC-U func_00124430, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* Copies the whole 32-bit words of an n-byte block from src to dst and returns 0. */
s32 exec_ps2_kcopy_words(s32 *dst, s32 *src, u32 n) {
    u32 i = 0;
    n >>= 2;
    if (n != 0) {
        do {
            s32 v = src[0];
            i++;
            src++;
            dst[0] = v;
            dst++;
        } while (i < n);
    }
    return 0;
}
