/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x6C];
    u8 send_flags;
    u8 pad6D[0x2F];
    s32 link;
} Type1;
extern s32 net_session_lock();
extern s32 net_link_queue_message(s32, s32, s32, u8 *, s32, s32);
extern void net_session_unlock(void);

/* Under the lock, stores a mode byte below 0x10 in the session and sends it as a one-byte
   message of type 0xD. */
s32 net_session_send_flags(s32 index, u8 mode) {
    u8 payload;
    s32 err;
    s32 result;
    Type1 *session;

    err = net_session_lock();
    if (err != 0) {
        return err;
    }
    result = 2;
    if ((mode & 0xF0) == 0) {
        session = (Type1 *)net_session_find(index);
        if (session != 0) {
            session->send_flags = mode;
            payload = mode;
            result = net_link_queue_message(session->link, 0xD, 0xFFFF, &payload, 1, 0x40);
        }
    }
    net_session_unlock();
    return result;
}
