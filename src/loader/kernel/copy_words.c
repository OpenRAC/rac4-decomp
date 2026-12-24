/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/loader.h"

/* Copies n bytes, rounded down to whole words. */
s32 loader_copy_words(u32 *dst, u32 *src, u32 n) {
    u32 i;

    n >>= 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}
