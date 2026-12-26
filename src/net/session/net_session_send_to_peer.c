/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"

extern s32 net_conn_send_message(void *transport, PalNetTransportPeer *peer, u16 key, PalNetSpans *spans);

/* Sends the spans to a peer on its first link when that one is ready, else on its second.
   Returns 0xD2F3 when neither is. */
s32 net_session_send_to_peer(PalNetPeerState *session, PalNetPeer *peer, u16 send_flags, PalNetSpans *spans)
{
    s32 result = 0xD2F3;

    if (peer->first != NULL && peer->first_pending != 0) {
        result = net_conn_send_message(session->transport, peer->first, send_flags, spans);
        if (result != 0) {
            return result;
        }
    } else if (peer->second != NULL && peer->second_pending != 0) {
        result = net_conn_send_message(session->transport, peer->second, send_flags, spans);
        if (result != 0) {
            return result;
        }
    }
    return result;
}
