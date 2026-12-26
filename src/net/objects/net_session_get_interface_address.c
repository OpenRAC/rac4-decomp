/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "names/net.h"

extern s32 rt_get_interface_address(s32 arg0);
extern s32 net_session_lock();
extern s32 net_session_unlock(void);

/* Fetch a network value, initializing it if it is not ready yet. */
s32 net_session_get_interface_address(s32 arg0)
{
    s32 r = net_session_lock();
    s32 x;

    if (r != 0) {
        return r;
    }
    x = rt_get_interface_address(arg0);
    net_session_unlock();
    return x;
}
