/* cflags: @ee296 -O2 -G0 */
#include "net_word_pair.h"
#include "pal/net_peers.h"

extern s32 func_01EB9820(char *state, s32 target);
extern void func_01EB90C8__pal(PalNetPeerState *, PalNetPeer *, u32);

/* Update a matching peer and forward its pending event. */
void func_01EB94B0__pal(PalNetPeerState *state, PalNetTransportPeer *target)
{
    u32 index = func_01EB9820((char *)state, (s32)(u32)target);

    if (index < state->peer_count) {
        PalNetPeer *peer = &state->peers[index];
        func_01EAB270(state->f1AC);
        state->f1A8 = 0;
        if (target == peer->first) {
            peer->first_pending = 1;
        } else if (target == peer->second) {
            peer->second_pending = 1;
        }
        func_01EB90C8__pal(state, peer, index);
    } else {
        func_01EBE4D8(state->transport, target);
    }
}
