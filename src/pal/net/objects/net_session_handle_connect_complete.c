/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/pal/net.h"

extern s32 dme_read_le16(u8 *, u16 *);
extern s32 net_session_is_index_valid(u32);

/* Reads a 16-bit value from the message, stores it, marks the session connected (state 8) and
   reports it through the state callback. */
s32 net_session_handle_connect_complete(NetSession *session, s32 unused, u8 *data, u32 size)
{
    u16 id;
    u32 handle;
    u32 one = 1;
    s32 ret = 0xCB20;
    if (one < size) {
        dme_read_le16(data, &id);
        session->f78 = id;
        if (session->f6C != 0)
            goto state;
        session->f78 = one;
state:
        session->f8 = 8;
        if (session->fA4 != 0) {
            handle = session->f0;
            session->fA4(session->fA0, 1, session->f64, session->f78, 0);
            if (net_session_is_index_valid(handle) == 0) {
                ret = 0xCB23;
                goto out;
            }
        }
        ret = 0;
    }
out:
    return ret;
}
