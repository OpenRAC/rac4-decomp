/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 socket; s32 in_out_value; s32 length; s32 flags; } SocketTransferPacket;
extern s32 net_rpc_call(void *, s32, void *, s32, s32);
extern s32 net_rpc_copy_in(void *, SocketTransferPacket *, s32, s32, s32);
/* Sends bytes on a socket (RPC command 5) with flags and an optional in-out value. Returns the
   reply word or a negative error. */
s32 net_rpc_send(void *client, SocketTransferPacket *packet, s32 socket, s32 data, s32 size, s32 *value, s32 flags) {
    s32 r;
    packet->socket = socket;
    if (value != 0) {
        packet->in_out_value = *value;
    } else {
        packet->in_out_value = 0;
    }
    packet->flags = flags;
    packet->length = size;
    r = net_rpc_copy_in(client, packet, 4, data, size);
    if (r < 0) {
        return r;
    }
    if (net_rpc_call(client, 5, packet, size + 16, 8) < 0) {
        return -0x21E;
    }
    if (value != 0) {
        *value = packet->in_out_value;
    }
    return packet->socket;
}
