/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_list_interfaces(void *, s32, s32 *, s32);
extern s32 net_rpc_interface_control(void *, s32, s32, s32, s32 *, s32);
/* Lists the interfaces and returns in out the id of the first whose flags have bit 1 set.
   Returns 0, -1 on an RPC error or -2 when there is none. */
s32 net_find_active_interface(void *client, s32 packet, s32 *interface_id) {
    s32 ids[256];
    s32 flags[4];
    s32 count;
    s32 i;
    count = net_rpc_list_interfaces(client, packet, ids, 256);
    if (count < 0) {
        return -1;
    }
    if (count == 0) {
        return -2;
    }
    for (i = 0; i < count; i++) {
        if (net_rpc_interface_control(client, packet, ids[i], 8, flags, 4) < 0) {
            return -1;
        }
        if (flags[0] & 2) {
            break;
        }
    }
    if (i == count) {
        return -2;
    }
    *interface_id = ids[i];
    return 0;
}
