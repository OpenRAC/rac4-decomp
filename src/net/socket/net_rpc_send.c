/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } P_10;
extern s32 net_rpc_call(void *, s32, void *, s32, s32);
extern s32 net_rpc_copy_in(void *, P_10 *, s32, s32, s32);
/* Sends bytes on a socket (RPC command 5) with flags and an optional in-out value. Returns the
   reply word or a negative error. */
s32 net_rpc_send(void *client, P_10 *packet, s32 socket, s32 data, s32 size, s32 *value, s32 flags) {
    s32 r;
    packet->f0 = socket;
    if (value != 0) {
        packet->f4 = *value;
    } else {
        packet->f4 = 0;
    }
    packet->fC = flags;
    packet->f8 = size;
    r = net_rpc_copy_in(client, packet, 4, data, size);
    if (r < 0) {
        return r;
    }
    if (net_rpc_call(client, 5, packet, size + 16, 8) < 0) {
        return -0x21E;
    }
    if (value != 0) {
        *value = packet->f4;
    }
    return packet->f0;
}
