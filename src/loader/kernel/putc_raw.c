/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/loader.h"

/* Waits until the serial port has room, then sends one character. */
s32 loader_putc_raw(s32 c) {
    while (*(volatile u32 *)0x1000F130 & 0x8000) {
    }
    *(volatile u8 *)0x1000F180 = c;
    return c;
}
