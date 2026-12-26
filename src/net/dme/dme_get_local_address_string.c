/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 dme_format_local_address(s32);
extern s32 dme_map_transport_error(s32);
extern s32 dme_lock();
extern s32 dme_unlock();

/* Writes the local address as text into the buffer. Runs under the DME lock and returns the lock
   error if taking or releasing it fails. */
s32 dme_get_local_address_string(s32 buffer) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = dme_map_transport_error(dme_lock());
    if (var_v0 == 0) {
        temp_s0 = dme_format_local_address(buffer);
        temp_v0 = dme_map_transport_error(dme_unlock());
        var_v0 = (temp_v0 == 0) ? temp_s0 : temp_v0;
    }
    return var_v0;
}
