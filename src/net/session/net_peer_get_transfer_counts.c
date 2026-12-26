/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"

/* Adds up the transfer counts of the two transports of peer peer_index: out_done and out_total get bytes done
   and total for direction 0, out_other_done and out_other_total for direction 1. Returns 2 on bad arguments, else 0. */
s32 net_peer_get_transfer_counts(PalNetPeerState *group, u16 peer_index, u32 *out_done, u32 *out_total, u32 *out_other_done, u32 *out_other_total) {
    u32 total = 0;
    u32 done = 0;
    u32 percent = 0;

    if (group == NULL) return 2;
    if (peer_index >= group->peer_count) return 2;
    if (out_done == NULL) return 2;
    if (out_other_done == NULL) return 2;
    if (out_total == NULL) return 2;
    if (out_other_total == NULL) return 2;
    *out_total = 0;
    *out_done = 0;
    *out_other_total = 0;
    *out_other_done = 0;
    if (group->peers[peer_index].first != NULL) {
        if (net_connection_get_queue_stats(group->transport, group->peers[peer_index].first, 0, &total, &done, &percent) != 0) return 0;
        *out_total += total;
        *out_done += done;
        if (net_connection_get_queue_stats(group->transport, group->peers[peer_index].first, 1, &total, &done, &percent) != 0) return 0;
        *out_other_total += total;
        *out_other_done += done;
    }
    if (group->peers[peer_index].second != NULL) {
        if (net_connection_get_queue_stats(group->transport, group->peers[peer_index].second, 0, &total, &done, &percent) != 0) return 0;
        *out_total += total;
        *out_done += done;
        if (net_connection_get_queue_stats(group->transport, group->peers[peer_index].second, 1, &total, &done, &percent) != 0) return 0;
        *out_other_total += total;
        *out_other_done += done;
    }
    return 0;
}
