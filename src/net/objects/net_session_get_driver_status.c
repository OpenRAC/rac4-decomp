/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

s32 rt_get_driver_status();
s32 net_session_lock();
s32 net_session_unlock();

/* Returns the result of `rt_get_driver_status`, called under the lock. */
s32 net_session_get_driver_status(void) {
    s32 temp_v0;
    s32 result;

    temp_v0 = net_session_lock();
    result = temp_v0;
    if (temp_v0 == 0) {
        result = rt_get_driver_status();
        net_session_unlock();
    }
    return result;
}
