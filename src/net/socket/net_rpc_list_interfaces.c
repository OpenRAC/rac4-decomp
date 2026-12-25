/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_call(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 net_rpc_copy_out(void *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);

/* Requests up to capacity interface ids (RPC command 8) and copies them to interfaces. Returns
   the count, or a negative error. */
s32 net_rpc_list_interfaces(void *client, s32 *packet, u8 *interfaces, s32 capacity) {
    s32 r;
    s32 count;
    *packet = capacity;
    if (net_rpc_call(client, 8, (s32)packet, 4, capacity * 4 + 4) < 0) {
        return -0x21E;
    }
    count = *packet;
    if (count < 0) {
        return count;
    }
    r = net_rpc_copy_out(client, interfaces, (s32)packet, 1, count * 4);
    if (r >= 0) {
        r = *packet;
    }
    return r;
}
