/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* C adapted from rac3-decomp func_L39_004E43F0 */

/* Strips type-2 padding from a block: copies the bytes after the zero separator. */
s32 func_L00_005201F0(u8 *arg0, s32 *arg1, u8 *arg2, s32 arg3, s32 arg4) {
    s32 i;
    u8 *p;
    u8 *end;

    if (arg3 >= arg4 || arg3 < 10) {
        goto err;
    }
    p = arg2;
    end = arg2 + arg3;
    if (*p != 2) {
        goto err;
    }
    for (i = 1; i < arg3; i++) {
        if (p[i] == 0) {
            break;
        }
    }
    if (i < 9 || i == arg3) {
        goto err;
    }
    p = &arg2[i + 1];
    *arg1 = end - p;
    while (p != end) {
        *arg0++ = *p++;
    }
    return 0;
err:
    return 2;
}
