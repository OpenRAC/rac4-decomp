/* cflags: @ee32-040921 -O2 -G8 */
#include "net_session.h"
#include "names/net.h"

extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 net_session_lock();
extern s32 net_session_unlock();
extern s32 net_link_queue_message(s32, s32, s32, void *, s32, s32);

/* Under the lock, sends a byte and a 16-bit value to the session's main link as message type
   0x27. */
s32 net_session_send_message_27(s32 index, s32 value, s32 kind) {
    s32 lock_result;
    s32 result;
    u8 *session;
    u8 buf[16];

    lock_result = net_session_lock();
    if (lock_result != 0) {
        return lock_result;
    }
    result = 2;
    session = (u8 *)net_session_find(index);
    if (session != 0) {
        buf[0] = kind;
        dme_write_le16(buf + 1, value & 0xFFFF);
        result = net_link_queue_message(*(s32 *)(session + 0x9C), 0x27, 0xFFFF, buf, 3, 0);
    }
    net_session_unlock();
    return result;
}
