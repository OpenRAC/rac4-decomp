/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 socket; s32 in_out_value; s32 length; s32 flags; } SocketTransferPacket;
extern s32 net_rpc_call(void *, s32, void *, s32, s32);
extern s32 net_rpc_copy_out(void *, s32, SocketTransferPacket *, s32, s32);
/* Reads up to the requested number of bytes from a socket (RPC command 4) into the buffer, with
   flags and an optional in-out value. Returns the byte count or a negative error. */
s32 net_rpc_receive(void *client, SocketTransferPacket *packet, s32 socket, s32 buffer, s32 length, s32 *value, s32 flags) {
    s32 r;
    packet->socket = socket;
    if (value != 0) {
        packet->in_out_value = *value;
    } else {
        packet->in_out_value = 0;
    }
    packet->flags = flags;
    packet->length = length;
    if (net_rpc_call(client, 4, packet, 16, length + 8) < 0) {
        return -0x21E;
    }
    if (packet->socket < 0) {
        return packet->socket;
    }
    if (value != 0) {
        *value = packet->in_out_value;
    }
    r = net_rpc_copy_out(client, buffer, packet, 2, packet->socket);
    if (r >= 0) {
        r = packet->socket;
    }
    return r;
}
