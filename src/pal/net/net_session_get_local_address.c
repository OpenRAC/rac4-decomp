/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "net_configured_address.h"
#include "names/pal/net.h"

extern s32 net_session_lock(void);
extern s32 net_session_unlock(void);

/* Read the configured word while the local context is held. */
s32 net_session_get_local_address(s32 *out)
{
    s32 status = net_session_lock();
    s32 result;

    if (status != 0) {
        return status;
    }
    result = rt_get_local_address(out);
    net_session_unlock();
    return result;
}
