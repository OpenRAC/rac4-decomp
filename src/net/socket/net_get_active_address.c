/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_find_active_interface(void *, s32, s32 *);
extern s32 net_rpc_get_interface_ids(void *, s32, s32 *, s32);
extern s32 net_rpc_get_interface_address(void *, s32, s32, s32);
/* Finds an active interface, or falls back to fetching the interface ids, then reads its address
   into the fifth argument. Returns 0 or a negative error. */
s32 net_get_active_address(void *client, s32 packet, s32 *interface_id, s32 count, s32 address) {
    s32 r;
    if (net_find_active_interface(client, packet, interface_id) < 0) {
        r = net_rpc_get_interface_ids(client, packet, interface_id, count);
        if (r < 0) {
            return r;
        }
    }
    r = net_rpc_get_interface_address(client, packet, *interface_id, address);
    if (r < 0) {
        return r;
    }
    return 0;
}
