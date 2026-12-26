/* cflags: @ee32-040921 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
s32 rt_resolve_host(s32, s32);
s32 net_session_lock();
s32 net_session_unlock();

/* Under the lock, calls `rt_resolve_host` with both arguments. Returns 2 when the first is zero. */
s32 net_session_resolve_host(s32 arg0, s32 arg1) {
    s32 lock_result = net_session_lock();
    s32 result;

    if (lock_result == 0) {
        result = 2;
        if (arg0 != 0) {
            result = rt_resolve_host(arg0, arg1);
        }
        net_session_unlock();
        return result;
    }
    return lock_result;
}
