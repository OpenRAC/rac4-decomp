/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
s32 dme_map_transport_error(s32);
s32 dme_lock(void);
s32 dme_unlock(void);
s32 net_class_set_callbacks(s32,s32,s32,s32);
/* Under the library lock, calls `net_class_set_callbacks` with four arguments and returns its result, or the
   lock or unlock error. */
s32 net_class_set_callbacks_locked(s32 a0,s32 a1,s32 a2,s32 a3) {
    s32 result=dme_map_transport_error(dme_lock());
    if (result == 0) {
       s32 call_result=net_class_set_callbacks(a0,a1,a2,a3);
       s32 unlock_result=dme_map_transport_error(dme_unlock());
       if(unlock_result == 0) result=call_result; else result=unlock_result;
    }
    return result;
}
