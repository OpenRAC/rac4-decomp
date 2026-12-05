/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 1/116 (1 word differs). Looks up the entry and copies its 64-byte name. The branch at +0x20 uses beql
 * in place of retail beq.
 * Reproduce: python3 tools/check_func.py --version pal func_01EB3628 nonmatching/pal/net/func_01EB3628.c
 * --diff
 */
#include "common.h"

struct Type1;
extern struct Type1 *func_01EA90F0(s32 id);
extern s32 func_01EB2EE0(s32 id);
extern void *func_0011A370(void *dst, const void *src, s32 n);
extern void *func_0011A518(void *p, s32 fill, s32 n);

/* Copy the 0x40-byte name of the looked-up entry into DST, or clear DST when the
   lookup fails. */
s32 func_01EB3628(s32 a0, s32 a1, char *dst)
{
    char *p = (char *)func_01EA90F0(a0);

    if (dst != 0) {
        if (p != 0 && func_01EB2EE0(*(s32 *)(p + 0x2C)) == 0) {
            func_0011A370(dst, *(const void **)(p + 0x2C), 0x40);
            return 0;
        }
        func_0011A518(dst, 0, 0x40);
    }
    return -1;
}
