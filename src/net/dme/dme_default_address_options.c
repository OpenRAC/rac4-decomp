/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 func_01EA37B0(s32);
extern s32 dme_map_transport_error(s32);
extern s32 dme_lock();
extern s32 dme_unlock();

/* Initializes address lookup options to version 1. Runs under the DME lock and returns the lock
   error if taking or releasing it fails. */
s32 dme_default_address_options(s32 options) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = dme_map_transport_error(dme_lock());
    if (var_v0 == 0) {
        temp_s0 = func_01EA37B0(options);
        temp_v0 = dme_map_transport_error(dme_unlock());
        var_v0 = (temp_v0 == 0) ? temp_s0 : temp_v0;
    }
    return var_v0;
}
