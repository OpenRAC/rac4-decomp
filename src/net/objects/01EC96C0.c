/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_map_transport_error(s32);
s32 dme_lock();
s32 dme_unlock();
s32 func_01EC98E8(s32);
s32 func_01ECB548(s32, s32, s32);

/* Under the library lock, looks up the object with this id and passes it to func_01ECB548;
   returns that result, or the lock or unlock error. */
s32 func_01EC96C0(s32 arg0, s32 id) {
    s32 call_result;
    s32 unlock_result;
    s32 result;

    result = dme_map_transport_error(dme_lock());
    if (result == 0) {
        call_result = func_01ECB548(arg0, func_01EC98E8(id), 0);
        unlock_result = dme_map_transport_error(dme_unlock());
        result = (unlock_result == 0) ? call_result : unlock_result;
    }
    return result;
}
