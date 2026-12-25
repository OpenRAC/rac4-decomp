/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121620 (NTSC-U func_00121620, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* Output callback that appends a character to a bounded string, forcing a 0 into the last slot.
   Returns 0 for a character code above 255, else 1. */
s32 kprintf_string_putc(char **cursor, s32 *remaining, s32 ch) {
    char *dst;
    if (*remaining == 0) {
        return 1;
    }
    if (ch < 0x100) {
        if (*remaining == 1) {
            ch = 0;
        }
        dst = *cursor;
        *dst = ch;
        dst++;
        *cursor = dst;
        *remaining = *remaining - 1;
        return 1;
    }
    *(*cursor) = 0;
    return 0;
}
