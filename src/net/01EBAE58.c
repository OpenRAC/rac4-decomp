/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"

extern s32 func_01EBE618(void *transport, PalNetTransportPeer *peer, u16 key, PalNetSpans *spans);

s32 func_01EBAE58(PalNetPeerState *state, PalNetPeer *peer, u16 key, PalNetSpans *spans)
{
    s32 result = 0xD2F3;

    if (peer->first != NULL && peer->first_pending != 0) {
        result = func_01EBE618(state->transport, peer->first, key, spans);
        if (result != 0) {
            return result;
        }
    } else if (peer->second != NULL && peer->second_pending != 0) {
        result = func_01EBE618(state->transport, peer->second, key, spans);
        if (result != 0) {
            return result;
        }
    }
    return result;
}
