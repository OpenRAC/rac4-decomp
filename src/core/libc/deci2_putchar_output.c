/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 deci2Putchar(s32);

/* Output callback that sends a non-zero character to the DECI2 debug console. Always returns 1. */
s32 deci2_putchar_output(s32 a0, s32 a1, s32 ch) {
    if (ch != 0) {
        deci2Putchar(ch);
    }
    return 1;
}
