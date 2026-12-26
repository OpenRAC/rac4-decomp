/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_lock(s32, s32);
extern s32 dme_map_transport_error(s32);
extern s32 net_get_host_index(s32, s32);
extern s32 dme_unlock(void);

/* Under the library lock, calls `net_get_host_index` with both arguments and returns its result, or the
   lock or unlock error. */
s32 net_get_host_index_locked(s32 arg0, s32 arg1)
{
    s32 lock_error = dme_lock(arg0, arg1);
    s32 lock_result = dme_map_transport_error(lock_error);
    if (lock_result == 0) {
        s32 call_result = net_get_host_index(arg0, arg1);
        s32 unlock_error = dme_unlock();
        s32 unlock_result = dme_map_transport_error(unlock_error);
        return unlock_result == 0 ? call_result : unlock_result;
    }
    return lock_result;
}
