/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 dme_copy_poll_report(s32 a0);
s32 dme_map_transport_error(s32);
s32 dme_lock();
s32 dme_unlock();

/* Copies the latest transport poll results to out. Runs under the DME lock and returns the lock
   error if taking or releasing it fails. */
s32 dme_get_poll_status(s32 out) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = dme_map_transport_error(dme_lock());
    if (var_v0 == 0) {
        temp_s0 = dme_copy_poll_report(out);
        temp_v0 = dme_map_transport_error(dme_unlock());
        var_v0 = (temp_v0 == 0) ? temp_s0 : temp_v0;
    }
    return var_v0;
}
