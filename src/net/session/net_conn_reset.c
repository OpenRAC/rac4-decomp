/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_queue_free_all(void *);

/* Sets the connection's state to 2 and empties the queues at +0x14 and +0x24, unless the state
   is already 5. Returns 0, or 0xD2F3 without a connection. */
s32 net_conn_reset(void *connection) {
    s32 result;

    result = 0xD2F3;
    if (connection != NULL) {
        if (*(s32 *)connection != 5) {
            *(s32 *)connection = 2;
            net_queue_free_all((char *)connection + 0x14);
            net_queue_free_all((char *)connection + 0x24);
        }
        result = 0;
    }
    return result;
}
