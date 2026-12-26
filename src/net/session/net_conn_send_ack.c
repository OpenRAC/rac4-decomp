/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_packet_get_sequence(s32);
s32 net_connection_add_ack(s32, s32, s32);

/* Sends an acknowledgement carrying the packet's sequence number on the connection. */
s32 net_conn_send_ack(s32 transport, s32 connection, s32 packet) {
    return net_connection_add_ack(transport, connection, net_packet_get_sequence(packet));
}
