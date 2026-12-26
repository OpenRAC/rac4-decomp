/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 net_session_lock(void);
extern s32 net_session_unlock(void);
extern s32 net_link_queue_message(s32, s32, s32, void *, s32, s32);

/* Under the lock, sends a byte and a peer bit mask (first index to last index) to the session's
   main link as message type 0x29. */
s32 net_session_send_message_29(s32 index, s32 first_index, u32 last_index, u8 *mask, s32 value)
{
    s32 r = net_session_lock();
    s32 ret;
    s32 send_result;
    s32 session;
    u8 buf[0x90];
    u8 mask_size;
    s32 hdr;
    s32 total;
    u8 *dst;

    if (r != 0) {
        ret = r;
    } else {
        send_result = 2;
        session = net_session_find(index);
        if (session != 0) {
            mask_size = (((u32)last_index - (u32)first_index) >> 3) + 1;
            hdr = mask_size | 0x80;
            buf[0] = value;
            if (first_index == 0)
                hdr = mask_size;
            buf[1] = hdr;
            total = 2;
            dst = buf + 2;
            if (first_index != 0) {
                dme_write_le16(dst, first_index & 0xFFFF);
                dst = buf + 4;
                total = 4;
            }
            libc_memcpy(dst, mask, mask_size);
            total += mask_size;
            send_result = net_link_queue_message(*(s32 *)(session + 0x9C), 0x29, 0xFFFF, buf, total, 0);
        }
        net_session_unlock();
        ret = send_result;
    }
    return ret;
}
