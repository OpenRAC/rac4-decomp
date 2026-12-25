/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_apply_timeouts(s32, s32, s32);
s32 dme_map_transport_error(s32);
s32 dme_lock(void);
s32 dme_unlock(void);

/* Applies send and receive timeouts to a connection. Runs under the DME lock and returns the
   lock error if taking or releasing it fails. */
s32 dme_set_timeouts(s32 connection, s32 send_timeout, s32 receive_timeout)
{
    s32 r;
    s32 result;

    r = dme_map_transport_error(dme_lock());
    if (r != 0) {
        return r;
    }
    result = dme_apply_timeouts(connection, send_timeout, receive_timeout);
    r = dme_map_transport_error(dme_unlock());
    if (r != 0) {
        return r;
    }
    return result;
}
