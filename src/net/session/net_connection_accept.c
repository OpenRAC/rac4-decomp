/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_conn_queue_handshake(s32 a, s32 *b);

/* Accepts an incoming connection (state 8 to 9) and sends the handshake reply. Returns 2, 0xD2F3
   or 0xD2F4 for bad arguments or state, 0xD2F7 when sending fails. */
s32 net_connection_accept(s32 endpoint, s32 *connection) {
    s32 result;

    if (endpoint == 0) {
        return 2;
    }
    if (connection == 0) {
        return 0xD2F3;
    }
    if (*connection != 8) {
        return 0xD2F4;
    }
    *connection = 9;
    result = net_conn_queue_handshake(endpoint, connection);
    if (result != 0) {
        *connection = 7;
        return 0xD2F7;
    }
    return result;
}
