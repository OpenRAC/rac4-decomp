/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_endpoint_set_send_interval(s32);

/* Calls `net_endpoint_set_send_interval` on the transport of group `group` and returns its result, or 2 for NULL. */
s32 net_peer_group_set_send_interval(s32 *group) {
    s32 result;

    result = 2;
    if (group != NULL) {
        result = net_endpoint_set_send_interval(*group);
    }
    return result;
}
