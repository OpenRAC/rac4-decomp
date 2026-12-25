/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_map_transport_error(s32);
s32 dme_lock(void);
s32 dme_unlock(void);
s32 func_01ECF6B8(s32, s32, s32, s32, s32, s32);

/* Under the library lock, calls func_01ECF6B8 with the six arguments and returns its result, or
   the lock or unlock error. */
s32 func_01EC9340(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 lock_result;
    s32 result;

    lock_result = dme_map_transport_error(dme_lock());
    if (lock_result != 0) {
        return lock_result;
    }
    result = func_01ECF6B8(arg0, arg1, arg2, arg3, arg4, arg5);
    lock_result = dme_map_transport_error(dme_unlock());
    if (lock_result != 0) {
        return lock_result;
    }
    return result;
}
