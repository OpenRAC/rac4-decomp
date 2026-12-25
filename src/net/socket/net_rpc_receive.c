/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } P_10;
extern s32 net_rpc_call(void *, s32, void *, s32, s32);
extern s32 net_rpc_copy_out(void *, s32, P_10 *, s32, s32);
/* Reads up to the requested number of bytes from a socket (RPC command 4) into the buffer, with
   flags and an optional in-out value. Returns the byte count or a negative error. */
s32 net_rpc_receive(void *client, P_10 *packet, s32 socket, s32 buffer, s32 length, s32 *value, s32 flags) {
    s32 r;
    packet->f0 = socket;
    if (value != 0) {
        packet->f4 = *value;
    } else {
        packet->f4 = 0;
    }
    packet->fC = flags;
    packet->f8 = length;
    if (net_rpc_call(client, 4, packet, 16, length + 8) < 0) {
        return -0x21E;
    }
    if (packet->f0 < 0) {
        return packet->f0;
    }
    if (value != 0) {
        *value = packet->f4;
    }
    r = net_rpc_copy_out(client, buffer, packet, 2, packet->f0);
    if (r >= 0) {
        r = packet->f0;
    }
    return r;
}
