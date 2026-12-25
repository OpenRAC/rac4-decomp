/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121760 (NTSC-U func_00121760, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 serial_putchar_output();
extern s32 kprintf_format();
extern s32 disable_interrupts();
extern s32 enable_interrupts();
/* Prints a formatted message on the serial console with interrupts disabled. */
void boot_serial_printf(char *fmt, ...) {
    s32 cnt;
    s32 s;
    char *ap;
    cnt = 0;
    s = disable_interrupts();
    ap = (char *)__builtin_next_arg(fmt) - 0x38;
    kprintf_format(serial_putchar_output, &cnt, 0xFFFFFFFF, fmt, ap);
    if (s != 0) {
        enable_interrupts();
    }
}
