/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 state; char _p4[0x4C]; } Slot_50;
typedef struct { char _p0[0x184]; Slot_50 *peers; char _p188[0x14]; u16 peer_capacity; char _p19E[4]; u16 host_index; u16 local_index; } Conn;
extern s32 net_session_send_peer_info(Conn *, u16, s32);
/* Host only: sends all pending peer descriptions, the host's own first. Returns 2 for a null
   session, else 0 or the error. */
s32 net_session_flush_peer_info(Conn *session) {
    u32 i;
    s32 word_count;
    s32 result;
    if (session == 0) {
        return 2;
    }
    if (session->local_index != 0xFFFE && session->local_index == session->host_index) {
        word_count = ((u32)(session->peer_capacity + 31) >> 5) + 1;
        result = net_session_send_peer_info(session, session->host_index, word_count);
        if (result != 0) {
            return result;
        }
        for (i = 0; i < session->peer_capacity; i++) {
            Slot_50 *peer = &session->peers[i];
            if (peer->state != 0 && peer->state != 9) {
                result = net_session_send_peer_info(session, i, word_count);
                if (result != 0) {
                    return result;
                }
            }
        }
    }
    return 0;
}
