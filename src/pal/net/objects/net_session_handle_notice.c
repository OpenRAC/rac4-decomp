/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/pal/net.h"

extern s32 net_session_is_index_valid(u32);

/* Dispatches the supported notice codes to the session callback. */
s32 net_session_handle_notice(NetSession *p, s32 unused, const u8 *data, u32 size)
{
    s32 event;
    u32 handle;
    if (size == 0)
        return 0xCB20;
    switch (*data) {
    case 0:
        event = 0;
        break;
    case 1:
        event = 1;
        break;
    case 2:
        event = 2;
        break;
    case 3:
        event = 3;
        break;
    case 5:
        event = 5;
        break;
    case 6:
        event = 6;
        break;
    case 7:
        event = 7;
        break;
    default:
        return 0xCB20;
    }
    if (p->fB0 != 0) {
        s32 status;
        handle = p->f0;
        p->fB0(p->fA0, event);
        status = net_session_is_index_valid(handle);
        if (status == 0)
            return 0xCB23;
    }
    return 0;
}
