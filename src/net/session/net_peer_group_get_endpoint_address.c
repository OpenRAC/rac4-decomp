/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_endpoint_get_local_address(s32 p, s32 out, s32 other);
extern s32 net_endpoint_get_public_address(s32 p, s32 out, s32 other);

/* Queries the group transport of group through `net_endpoint_get_local_address` (kind is 0) or `net_endpoint_get_public_address` (kind
   is 1). Returns 0, 2 for bad arguments or the query error. */
s32 net_peer_group_get_endpoint_address(s32 *group, s32 kind, s32 arg2, s32 arg3) {
    s32 error;
    if (group == NULL) return 2;
    if (kind == 0) {
        error = net_endpoint_get_local_address(*group, arg2, arg3);
        if (error != 0) return error;
    } else if (kind == 1) {
        error = net_endpoint_get_public_address(*group, arg2, arg3);
        if (error != 0) return error;
    } else {
        return 2;
    }
    return 0;
}
