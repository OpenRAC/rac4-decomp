/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/net.h"

extern s32 net_session_tick(void *, s32);
extern s32 net_session_is_index_valid(u32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 pad[0x94];
    u8 *unkA0;
    NetSessionStateCallback unkA4;
} S;

/* Updates one session. On an error with incoming processing enabled, reports the failure to the
   state callback and puts the session in state 0xB. */
s32 net_session_update_by_index(s32 index, s32 process_incoming) {
    S *session;
    s32 result;

    session = (S *)net_session_find(index);
    if (session == 0) {
        return 2;
    }
    result = net_session_tick(session, process_incoming);
    if (result != 0 && process_incoming != 0) {
        if (session->unk8 == 2 || session->unk8 == 4 || session->unk8 == 3 ||
            session->unk8 == 5 || session->unk8 == 6 || session->unk8 == 7 ||
            session->unk8 == 9 || session->unk8 == 0xA || session->unk8 == 0xC) {
            if (session->unkA4 != 0) {
                s32 session_id = session->unk0;
                session->unkA4(session->unkA0, 0, 0, 0, 1);
                if (net_session_is_index_valid(session_id) == 0) {
                    return 0xCB23;
                }
            }
            session->unk8 = 0xB;
        }
    }
    return result;
}
