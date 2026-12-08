/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 32/124 (11 words differ).
 *
 * The countdown and status temporaries use different registers, shifting the final poll-result scheduling.
 * 1/1 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01E9C0B0 nonmatching/pal/net/func_01E9C0B0.c --diff
 */
#include "common.h"

extern s32 func_00155FE0(void *request, s32 mode);

/* Waits for the request to report completion. */
s32 func_01E9C0B0(void *request)
{
    s32 status;
    s32 delay; s32 finished = 1; s32 result;

    goto poll;
retry:
    do {
        delay -= 4;
    } while (delay != -1);
poll:
    status = func_00155FE0(request, 0);
    if (status < 0) {
        result = -0x21C; goto done;
    }
    delay = 0xFFFF;
    if (status != finished) {
        goto retry;
    }
    result = 0;
 done:
    return result;
}
