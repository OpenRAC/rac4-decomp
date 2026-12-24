/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/loader.h"

extern s32 loader_putc_raw(s32);

/* Sends one character to the serial port, a line feed as carriage return and line feed. */
void loader_putc(s32 c) {
    if (c == '\n') {
        loader_putc_raw('\r');
        loader_putc_raw('\n');
    } else {
        loader_putc_raw(c);
    }
}
