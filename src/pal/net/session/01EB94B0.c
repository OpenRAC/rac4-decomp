/* cflags: @ee296 -O2 -G0 */
#include "net_word_pair.h"
#include "pal/net_peers.h"
#include "names/pal/net.h"

extern s32 net_session_find_peer_by_link(char *state, s32 target);
extern void net_session_on_peer_link_ready(PalNetPeerState *, PalNetPeer *, u32);

/* Update a matching peer and forward its pending event. */
void func_01EB94B0__pal(PalNetPeerState *state, PalNetTransportPeer *target)
{
    u32 index = net_session_find_peer_by_link((char *)state, (s32)(u32)target);

    if (index < state->peer_count) {
        PalNetPeer *peer = &state->peers[index];
        net_clock_get(state->f1AC);
        state->f1A8 = 0;
        if (target == peer->first) {
            peer->first_pending = 1;
        } else if (target == peer->second) {
            peer->second_pending = 1;
        }
        net_session_on_peer_link_ready(state, peer, index);
    } else {
        net_conn_disconnect(state->transport, target);
    }
}
