/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
s32 dme_update_connections();
s32 dme_map_transport_error(s32);
s32 dme_lock();
s32 dme_unlock();

/* Polls the transports and services the room clock, messages and session objects. Runs under the
   DME lock and returns the lock error if taking or releasing it fails. */
s32 dme_update(void) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = dme_map_transport_error(dme_lock());
    if (var_v0 == 0) {
        temp_s0 = dme_update_connections();
        temp_v0 = dme_map_transport_error(dme_unlock());
        var_v0 = (temp_v0 == 0) ? temp_s0 : temp_v0;
    }
    return var_v0;
}
