/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/net.h"

s32 net_session_is_valid(s32);

/* Returns the session in this slot only if it is valid, otherwise 0. */
s32 net_session_find(s32 index)
{
    s32 session = net_session_get((u32)index);

    if (net_session_is_valid(session) == 0) {
        return 0;
    }
    return session;
}
