/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. SIZE ours 212 / disc 204.
 *
 * The retry countdown uses a different decrement and exit branch. The launch call target matches.
 * 1/1 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01E9BFE0 nonmatching/pal/net/func_01E9BFE0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x24];
    s32 completed;
} NetDmaRequest;

extern s32 func_00155E10(NetDmaRequest *, u32, s32, s32, void *, void *);

/* Submits the aligned request and retries while completion is pending. */
s32 func_01E9BFE0(NetDmaRequest *request, s32 length, void *input, void *output)
{
    s32 delay;
    s32 status;
    s32 result = -0x21F;

    if (length < 0x100) {
        return result;
    }
    if (length != (s32)(((u32)length + 0x3F) & ~0x3FU)) {
        return result;
    }
    goto submit;

retry:
    delay = 0xFFFF;
    do {
        delay -= 4;
    } while (delay != -1);

submit:
    status = func_00155E10(request, 0x80001201U, 0, length, input, output);
    if (status < 0) {
        return -0x21C;
    }
    if (request->completed == 0) {
        goto retry;
    }
    return 0;
}
