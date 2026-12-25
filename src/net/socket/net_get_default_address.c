/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_get_interface_ids(s32, s32, s32 *);
extern s32 net_rpc_get_interface_address(s32, s32, s32, s32);
/* Fetches the interface ids and reads the address of the first one. Returns 0 or a negative
   error. */
s32 net_get_default_address(s32 client, s32 packet, s32 *ids, s32 count, s32 address) {
    s32 r = net_rpc_get_interface_ids(client, packet, ids);
    if (r < 0) {
        return r;
    }
    r = net_rpc_get_interface_address(client, packet, *ids, address);
    if (r >= 0) {
        r = 0;
    }
    return r;
}
