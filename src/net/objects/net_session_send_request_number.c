/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/net.h"

extern s32 net_session_lock(void);
extern s32 net_session_unlock(void);
extern void dme_write_le16(u8 *, u16);
extern s32 net_link_queue_message(NetSessionPeer *, s32, s32, u8 *, s32, s32);

/* Sends message 0x2F with a kind (1 to 3) and a number to a session, under the lock. Returns 2 for an unknown session and 0xCB20
 * for another kind (the lock stays held then, as on the disc). */
s32 net_session_send_request_number(s32 index, s32 number, u32 kind) {
    u8 message[8];
    s32 err = net_session_lock();
    s32 result;
    s32 ret;
    NetSession *session;

    if (err != 0) {
        return err;
    }
    result = 2;
    session = (NetSession *)net_session_find(index);
    if (session != NULL) {
        message[0] = kind;
        if (kind - 1 >= 3) {
            return 0xCB20;
        }
        dme_write_le16(message + 1, number);
        result = net_link_queue_message(session->f9C, 0x2F, 0xFFFF, message, 3, 0);
    }
    net_session_unlock();
    return result;
}
