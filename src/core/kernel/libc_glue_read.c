/* cflags: @ee29 -O2 -G0 */
/* Adapted from public Lombyte read (0cf08ef3), with destinations verified against Deadlocked. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
extern s32 tty_initialized;

/*
 * Derived from newlib, which is distributed under permissive BSD-style
 * terms. See THIRD_PARTY_NOTICES.md for the public reference and its attribution.
 */

/* Source: newlib. */


extern s32 func_00128250(void);
extern s32 sceTtyRead(char *, s32);

s32 libc_glue_read(s32 file_descriptor, char *destination_buffer, s32 max_bytes) {
    if (file_descriptor == 0) {
        if (tty_initialized == 0) {
            if (func_00128250() != 0) {
                do {
                    tty_initialized = 1;
                } while (0);
                goto block_4;
            }
            goto block_5;
        }
    block_4:
        return sceTtyRead(destination_buffer, max_bytes);
    }
block_5:
    return -1;
}
