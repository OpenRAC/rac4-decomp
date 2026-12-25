/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124D78 (NTSC-U func_00124D78, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* Copies n bytes from src to dst and returns 0. */
s32 exit_kCopy(u8 *dst, u8 *src, u32 n) {
    u32 i = 0;
    u32 more;
    if (n != 0) {
        do {
            u8 c = *src;
            i++;
            src++;
            more = i < n;
            *dst = c;
            dst++;
        } while (more);
    }
    return 0;
}
