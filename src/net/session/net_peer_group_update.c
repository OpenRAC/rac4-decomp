/* cflags: @ee296 -O2 -G8 */
#include "pal/net_peers.h"
#include "names/net.h"

typedef struct { char _p0[0x184]; void *slots; char _p188[0x14]; u16 capacity; char _p19E[4]; u16 host_index; u16 local_index; } NetPeerGroup;
extern s32 net_session_try_finish_join(NetPeerGroup *);
extern s32 net_session_send_keepalive(NetPeerGroup *);
extern s32 net_session_drop_stale_links(NetPeerGroup *);
extern s32 net_session_flush_peer_info(NetPeerGroup *);
extern void net_sync_due(s32 *);

/* Per-tick update of a peer group: runs the four polling steps and, when the sync interval has
   passed, calls `net_session_request_clock`. Returns 0 or the first error, 2 for NULL. */
s32 net_peer_group_update(NetPeerGroup *group) {
    s32 result;
    s32 due;
    u16 v;

    result = 2;
    if (group != 0) {
        result = net_session_try_finish_join(group);
        if (result == 0) {
            result = net_session_send_keepalive(group);
            if (result == 0) {
                result = net_session_drop_stale_links(group);
                if (result == 0) {
                    result = net_session_flush_peer_info(group);
                    if (result == 0) {
                        v = group->host_index;
                        if (v != 0xFFFE && v != group->local_index) {
                            due = 0;
                            net_sync_due(&due);
                            if (due != 0) {
                                net_session_request_clock((PalNetPeerState *)group);
                            }
                        }
                        result = 0;
                    }
                }
            }
        }
    }
    return result;
}
