/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* Copies whole words; the size is in bytes. Returns 0. */
s32 func_0012D4F0(u32 *to, u32 *from, u32 size) {
    u32 i;

    size >>= 2;
    for (i = 0; i < size; i++) {
        *to++ = *from++;
    }
    return 0;
}
