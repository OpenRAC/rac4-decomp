/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 serialPutchar(s32);

/* Output callback that sends a non-zero character to the serial console. Always returns 1. */
s32 serial_putchar_output(s32 a0, s32 a1, s32 ch) {
    if (ch != 0) {
        serialPutchar(ch);
    }
    return 1;
}
