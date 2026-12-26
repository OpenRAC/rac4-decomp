/* cflags: @ee32-040921 -O2 -G8 */
#include "net_session.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_write_u8(u8 *arg0, s32 arg1);
extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 net_session_lock();
extern s32 net_session_unlock();
extern s32 net_link_queue_message(s32 arg0, s32 arg1, s32 arg2, u8 *arg3, s32 arg4, s32 arg5);

/* Under the lock, sends four bytes, a length and that much data from the record as message type
   0x31. */
s32 net_session_send_message_31(s32 index, u8 *record) {
    u8 sp[0x250];
    u8 *cur;
    u8 *nxt;
    s32 result;
    s32 lock_result;
    u8 *session;

    lock_result = net_session_lock();
    if (lock_result != 0) {
        return lock_result;
    }
    result = 2;
    session = (u8 *)net_session_find(index);
    if (session != NULL) {
        nxt = sp + 1;
        dme_write_u8(sp, record[0]);
        cur = nxt;
        nxt = sp + 2;
        dme_write_u8(cur, record[4]);
        cur = nxt;
        nxt = sp + 3;
        dme_write_u8(cur, record[8]);
        cur = nxt;
        nxt = sp + 4;
        dme_write_u8(cur, record[0xC]);
        cur = nxt;
        nxt = sp + 6;
        dme_write_le16(cur, *(u16 *)(record + 0x10));
        cur = nxt;
        libc_memcpy(cur, *(u8 **)(record + 0x14), *(u16 *)(record + 0x10));
        result = net_link_queue_message(*(s32 *)(session + 0x9C), 0x31, 0xFFFF, sp, *(u16 *)(record + 0x10) + 6, 0x40);
    }
    net_session_unlock();
    return result;
}
