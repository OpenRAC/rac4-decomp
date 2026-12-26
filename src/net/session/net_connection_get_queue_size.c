/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 state; char _p4[0x10]; s32 first_queue_size; char _p18[0xC]; s32 second_queue_size; } NetConnection;
/* Writes the first word of one of a connected connection's two queues (which: 0 or 1), probably
   its size, to *out_size. */
s32 net_connection_get_queue_size(s32 endpoint, NetConnection *connection, s32 which, s32 *out_size) {
    *out_size = 0;
    if (endpoint == 0) {
        return 0xD2F2;
    }
    if (connection == 0) {
        return 0xD2F3;
    }
    if (connection->state != 0xD) {
        return 0xD2F3;
    }
    if (which == 0) {
        *out_size = connection->first_queue_size;
        return 0;
    }
    if (which == 1) {
        *out_size = connection->second_queue_size;
        return 0;
    }
    return 2;
}
