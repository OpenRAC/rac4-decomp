/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0012C868. */
#include "common.h"
#include "names/pal/core.h"

s32 kernel_copy_words(s32 *dst, s32 *src, u32 n) {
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
