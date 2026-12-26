/* cflags: @ee32-040921 -O2 -G8 */
#include "net_session.h"
#include "names/net.h"

extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 net_session_lock();
extern s32 net_session_unlock();
extern s32 net_link_queue_message();

/* Under the lock, sends a 16-bit value to the session's main link as message type 0x35. */
s32 net_session_send_message_35(s32 index, s32 value) {
    s32 result;
    s32 lock_result;
    u8 buf[0x10];

    lock_result = net_session_lock();
    if (lock_result != 0) {
        return lock_result;
    }
    result = 2;
    index = net_session_find(index);
    if (index != 0) {
        dme_write_le16(buf, value & 0xFFFF);
        result = net_link_queue_message(*(s32 *)(index + 0x9C), 0x35, 0xFFFF, buf, 2, 0);
    }
    net_session_unlock();
    return result;
}
