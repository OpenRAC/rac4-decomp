/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; char _p4[0x4C]; } NetPeer;
typedef struct { char _p0[0x184]; NetPeer *slots; } NetSession;
extern void net_session_broadcast_peer_removed(NetSession *, u16);
extern void net_session_report_lost_peer(NetSession *, u16, u16);
/* Spreads the news of a lost peer by cause: causes 1 and 3 broadcast the removal; cause 2
   broadcasts it when the local peer is the host or the lost peer was the host, and otherwise
   reports it to the host. */
s32 net_session_notify_peer_lost(s32 cause, NetSession *session, s32 local_state, u16 local_index, u16 lost_index) {
    NetPeer *lost_peer;
    if (cause == 3 || cause == 1) {
        net_session_broadcast_peer_removed(session, lost_index);
    } else if (cause == 2) {
        lost_peer = &session->slots[lost_index];
        if (local_state == 9 || lost_peer->f0 == 4) {
            net_session_broadcast_peer_removed(session, lost_index);
        } else {
            net_session_report_lost_peer(session, local_index, lost_index);
        }
    }
    return 0;
}
