/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 6/64 (2 words differ).
 * First differing words at +0x0, +0x4.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_0012D4E8__pal nonmatching/pal/core/func_0012D4E8.c --diff
 */
#include "common.h"
s32 func_0012D4E8__pal(u32 *dst, const u32 *src, u32 n) {
    u32 i;
    if (n < sizeof(*src))
        goto done;
    n >>= 2;
    if (n) {
        i = 0;
        do {
            u32 word = *src++;
            i++;
            *dst++ = word;
        } while (i < n);
    }
done:
    return 0;
}
