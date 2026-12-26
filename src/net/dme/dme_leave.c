/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DmeSessionApi DmeSessionApi;
struct DmeSessionApi {
    char _p0[0x1C];
    s32 (*leave)();
};

s32 dme_map_transport_error(s32);
s32 dme_lock();
s32 dme_unlock();
extern DmeSessionApi *net_object_context;

/* Asks the session interface to leave the connection. Runs under the DME lock and returns the
   lock error if taking or releasing it fails. */
s32 dme_leave(s32 connection) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = dme_map_transport_error(dme_lock());
    if (var_v0 == 0) {
        temp_s0 = net_object_context->leave(connection);
        temp_v0 = dme_map_transport_error(dme_unlock());
        var_v0 = (temp_v0 == 0) ? temp_s0 : temp_v0;
    }
    return var_v0;
}
