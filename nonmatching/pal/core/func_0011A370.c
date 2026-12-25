/* cflags: -G0 */
/* PAL near miss. SIZE ours 168 / disc 172.
 * Check: python3 tools/check_func.py --version pal func_0011A370 nonmatching/pal/core/func_0011A370.c --diff */
#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

#define UNALIGNED(x, y) (((s32)(x) & 15) | ((s32)(y) & 15))
#define TOO_SMALL(n) ((n) < 32)

void *func_0011A370(void *dst0, const void *src0, u32 len0)
{
    char *dst = dst0;
    const char *src = src0;
    Quadword *aligned_dst;
    const Quadword *aligned_src;
    u64 *long_dst;
    const u64 *long_src;
    u32 len = len0;

    if (!TOO_SMALL(len) && !UNALIGNED(src, dst)) {
        aligned_dst = (Quadword *)dst;
        aligned_src = (const Quadword *)src;
        while (len >= 32) {
            *aligned_dst++ = *aligned_src++;
            *aligned_dst++ = *aligned_src++;
            len -= 32;
        }
        long_dst = (u64 *)aligned_dst;
        long_src = (const u64 *)aligned_src;
        while (len >= 8) {
            *long_dst++ = *long_src++;
            len -= 8;
        }
        dst = (char *)long_dst;
        src = (const char *)long_src;
    }
    while ((s32)--len != -1)
        *dst++ = *src++;
    return dst0;
}
