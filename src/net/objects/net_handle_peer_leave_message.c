/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern void net_remove_peer(s32, s32);

/* Treats client `client` as gone by running the departure handler on it. Returns 1. */
s32 net_handle_peer_leave_message(s32 conn, s32 a1, s32 client) {
    net_remove_peer(conn, client);
    return 1;
}
