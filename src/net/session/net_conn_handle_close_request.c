/* cflags: @ee296 -O2 -G0 */
#include "net_reply.h"
#include "names/net.h"

typedef struct { s32 state; } NetConnection;
extern void net_connection_check_duplicate(NetConnection *, s32, s32 *);
extern s32 net_conn_send_ack(s32, NetConnection *, s32);
/* Handles a packet on a connection: sends an acknowledgement for it and, in most states, first
   changes the state (13 becomes 4, others become 2). Returns 0xD2F3 without a connection. */
s32 net_conn_handle_close_request(s32 transport, s32 packet, NetConnection *connection) {
    s32 rejected = 0;
    if (connection == 0) {
        return 0xD2F3;
    }
    net_connection_check_duplicate(connection, packet, &rejected);
    if (rejected == 0) {
        if (connection->state == 13) {
            connection->state = 4;
            return net_conn_send_ack(transport, connection, packet);
        }
        if (connection->state == 5 || connection->state == 6) {
            return net_conn_send_ack(transport, connection, packet);
        }
        connection->state = 2;
        return net_conn_send_reset((s32 *)transport, (char *)connection);
    }
    return net_conn_send_ack(transport, connection, packet);
}
