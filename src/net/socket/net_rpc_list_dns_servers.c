/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_call(void *,s32,void *,s32,s32);
extern s32 net_rpc_copy_out(void *,s32,void *,s32,s32);

/* Requests up to the given number of 16-byte entries (RPC command 0xB) and copies them out.
   Returns the entry count or a negative error. */
s32 net_rpc_list_dns_servers(void *client, s32 *packet, s32 entries, s32 capacity) {
    s32 r;
    s32 count;
    s32 m;

    r = capacity;
    *packet = r;
    r = net_rpc_call(client, 0xB, packet, 4, (r << 4) + 4);
    if (r < 0) {
        return -0x21E;
    }
    count = *packet;
    m = count << 4;
    if (count < 0) {
        return count;
    }
    r = net_rpc_copy_out(client, entries, packet, 1, m);
    if (r >= 0) {
        r = *packet;
    }
    return r;
}
