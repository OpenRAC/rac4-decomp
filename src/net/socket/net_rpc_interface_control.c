/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct { s32 interface_id; s32 operation; s32 size_address; } InterfaceControlPacket;
extern s32 net_rpc_copy_in(s32, InterfaceControlPacket *, s32, s32, s32 *);
extern s32 net_rpc_call(s32, s32, InterfaceControlPacket *, s32 *, s32 *);
extern s32 net_rpc_copy_out(s32, s32, InterfaceControlPacket *, s32, s32 *);
/* Issues operation on an interface (RPC command 9), exchanging size bytes through data. Returns
   the reply word or a negative error. */
s32 net_rpc_interface_control(s32 client, InterfaceControlPacket *packet, s32 interface_id, s32 operation, s32 data, s32 *size) {
    s32 r;
    packet->interface_id = interface_id;
    packet->operation = operation;
    packet->size_address = (s32)size;
    r = net_rpc_copy_in(client, packet, 3, data, size);
    if (r < 0) {
        return r;
    }
    if (net_rpc_call(client, 0x9, packet, size + 3, size + 3) < 0) {
        return -0x21E;
    }
    r = net_rpc_copy_out(client, data, packet, 3, size);
    if (r >= 0) {
        r = packet->interface_id;
    }
    return r;
}
