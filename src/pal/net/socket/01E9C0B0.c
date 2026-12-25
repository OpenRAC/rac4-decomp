/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00155FE0(void *request, s32 mode);

/* Waits for the request to report completion. */
s32 func_01E9C0B0__pal(void *request)
{
    s32 status;
    s32 delay;
    s32 finished = 1;
    s32 end;

    goto poll;
retry:
    do {
        delay -= 4;
    } while (delay != end);
poll:
    status = func_00155FE0(request, 0);
    if (status < 0) {
        return -0x21C;
    }
    end = -1;
    delay = 0xFFFF;
    if (status != finished) {
        goto retry;
    }
    return 0;
}
