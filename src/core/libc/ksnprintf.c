/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121718 (NTSC-U func_00121718, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 kprintf_format(void *, void *, s32, s32, void *);
extern void kprintf_string_putc(void);

/* Formats into a buffer of limited size, like snprintf, and returns the number of characters
   counted. */
s32 ksnprintf(s32 buffer, s32 size, s32 format, ...) {
    return kprintf_format(kprintf_string_putc, &buffer, size, format, (char *)__builtin_next_arg(format) - 0x28);
}
