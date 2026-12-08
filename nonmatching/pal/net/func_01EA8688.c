/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 8/152 (2 words differ).
 *
 * The final offset increment and the load of the bounds status appear in the opposite order.
 * 1/1 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EA8688 nonmatching/pal/net/func_01EA8688.c --diff
 */
#include "common.h"

extern s32 func_01EA9800(u8 *src, u8 *dest);

/* Advances over length-prefixed fields and the terminating five-byte record. */
s32 func_01EA8688(void *unused, u8 *data, u32 size, u32 *offset)
{
    u8 length = 0;
    u32 next;
    s32 result;

    do {
        func_01EA9800(data + *offset, &length);
        if (length == 0) {
            goto terminator;
        }
        next = *offset + (length + 1);
        *offset = next;
    } while (size >= next);
    return 0xC35A;

terminator:
    next = *offset + 5;
    *offset = next;
    result = 0xC35A;
    if (size >= next) {
        result = 0;
    }
    return result;
}
