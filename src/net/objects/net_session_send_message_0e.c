/* cflags: @ee32-040921 -O2 -G8 */
#include "net_session.h"
#include "names/net.h"
extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 net_session_lock();
extern s32 net_session_unlock();
extern s32 net_link_queue_message(s32, s32, s32, void *, s32, s32);
/* Under the lock, sends a 16-bit value to the session's main link as message type 0xE. */
s32 net_session_send_message_0e(s32 index, s32 value)
{
    s32 r = net_session_lock();
    s32 result;
    s32 session;
    u8 buf[0x10];
    if (r != 0) {
        return r;
    }
    result = 2;
    session = net_session_find(index);
    if (session != 0) {
        dme_write_le16(buf, value & 0xFFFF);
        result = net_link_queue_message(*(s32 *)(session + 0x9C), 0xE, 0xFFFF, buf, 2, 0x40);
    }
    net_session_unlock();
    return result;
}
