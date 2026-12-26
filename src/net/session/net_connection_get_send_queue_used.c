/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern s32 net_pool_get_used_size(void *);
/* Returns the result of `net_pool_get_used_size` on the connection's queue at +0x14, or 2 without a
   connection. */
s32 net_connection_get_send_queue_used(u8 *connection) {
    if (connection == NULL) {
        return 2;
    }
    return net_pool_get_used_size(connection + 0x14);
}
