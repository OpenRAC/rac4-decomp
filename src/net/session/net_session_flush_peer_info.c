/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; char _p4[0x4C]; } Slot_50;
typedef struct { char _p0[0x184]; Slot_50 *slots; char _p188[0x14]; u16 f19C; char _p19E[4]; u16 f1A2; u16 f1A4; } Conn;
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
    if (session->f1A4 != 0xFFFE && session->f1A4 == session->f1A2) {
        word_count = ((u32)(session->f19C + 31) >> 5) + 1;
        result = net_session_send_peer_info(session, session->f1A2, word_count);
        if (result != 0) {
            return result;
        }
        for (i = 0; i < session->f19C; i++) {
            Slot_50 *peer = &session->slots[i];
            if (peer->f0 != 0 && peer->f0 != 9) {
                result = net_session_send_peer_info(session, i, word_count);
                if (result != 0) {
                    return result;
                }
            }
        }
    }
    return 0;
}
