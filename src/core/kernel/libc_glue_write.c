/* cflags: @ee29 -O2 -G0 */
/* Adapted from public Lombyte write (0cf08ef3), with destinations verified against Deadlocked. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
extern s32 tty_initialized;

/*
 * Derived from newlib, which is distributed under permissive BSD-style
 * terms. See THIRD_PARTY_NOTICES.md for the public reference and its attribution.
 */

/* Source: newlib. */

extern s32 console_open(void);
extern s32 console_send(s8 *, s32);

s32 libc_glue_write(s32 fd, s8 *source_buffer, s32 byte_count) {
    register s8 *tty_arg = source_buffer;
    if ((u32)(fd - 1) < 2U) {
        if (tty_initialized == 0) {
            if (console_open() != 0) {
                tty_initialized = 1;
                goto block_4;
            }
            goto block_5;
        }
    block_4:
        return console_send(tty_arg, byte_count);
    }
block_5:
    return -1;
}
