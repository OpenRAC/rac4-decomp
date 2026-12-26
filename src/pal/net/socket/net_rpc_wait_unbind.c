/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

extern s32 ring_rpc_unbind(void *request, s32 mode);

/* Waits for the request to report completion. */
s32 net_rpc_wait_unbind(void *request)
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
    status = ring_rpc_unbind(request, 0);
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
