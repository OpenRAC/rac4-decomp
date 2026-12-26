/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 state; char _p4[0x10]; s32 first_queue[4]; s32 second_queue[4]; } NetConnection;
s32 net_queue_set_size(s32 *arg0, u32 arg1);
/* Passes size `size` to `net_queue_set_size` for one of a connection's two queues (which: 0 or 1). Returns
   2 for a zero size or unknown queue. */
s32 net_connection_set_queue_size(s32 endpoint, NetConnection *connection, s32 which, u32 size) {
    if (endpoint == 0) {
        return 0xD2F2;
    }
    if (connection == 0) {
        return 0xD2F3;
    }
    if (connection->state == 0) {
        return 0xD2F3;
    }
    if (size == 0) {
        return 2;
    }
    if (which == 0) {
        return net_queue_set_size(connection->first_queue, size);
    }
    if (which == 1) {
        return net_queue_set_size(connection->second_queue, size);
    }
    return 2;
}
