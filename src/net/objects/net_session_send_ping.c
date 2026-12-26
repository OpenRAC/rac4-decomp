/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "names/net.h"

extern s32 net_session_get_clock_ms(u32 *out);
extern void dme_write_le32(void *, s32);
extern s32 net_session_lock();
extern s32 net_session_unlock();
extern s32 net_link_send_command(s32, void *, s32, s32);

/* Returns the nonzero result of `net_session_lock` if it fails; otherwise, when arg0 is nonzero, reads a word through `net_session_get_clock_ms`, passes it with a stack buffer to `dme_write_le32`, and returns `net_link_send_command` on that buffer; else returns 2. */
s32 net_session_send_ping(s32 arg0, s32 arg1) {
    s32 ret;
    s32 res;
    s32 buf[4];
    u32 x;

    ret = net_session_lock();
    if (ret != 0) {
        return ret;
    }
    res = 2;
    if (arg0 != 0) {
        net_session_get_clock_ms(&x);
        dme_write_le32(buf, x);
        res = net_link_send_command(arg1, buf, 4, 0x2D);
    }
    net_session_unlock();
    return res;
}
