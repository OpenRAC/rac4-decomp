/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct { s32 id; s32 option; s32 size_address; } Type1;
extern s32 net_rpc_copy_in(s32, Type1 *, s32, s32, s32 *);
extern s32 net_rpc_call(s32, s32, Type1 *, s32 *, s32 *);
extern s32 net_rpc_copy_out(s32, s32, Type1 *, s32, s32 *);
/* Issues RPC command 0x13 with an id, an option and a data block of size bytes, and copies the
   block back. Returns the reply word or a negative error. */
s32 net_rpc_socket_control(s32 client, Type1 *packet, s32 id, s32 option, s32 data, s32 *size) {
    s32 r;
    packet->id = id;
    packet->option = option;
    packet->size_address = (s32)size;
    r = net_rpc_copy_in(client, packet, 3, data, size);
    if (r < 0) {
        return r;
    }
    if (net_rpc_call(client, 0x13, packet, size + 3, size + 3) < 0) {
        return -0x21E;
    }
    r = net_rpc_copy_out(client, data, packet, 3, size);
    if (r >= 0) {
        r = packet->id;
    }
    return r;
}
