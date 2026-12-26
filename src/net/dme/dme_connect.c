/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DmeConnectInfo DmeConnectInfo;
struct DmeConnectInfo {
    char _p0[0x158];
    s32 time_sync_enabled;
};

s32 dme_begin_connect(void *, s32);
s32 dme_map_transport_error(s32);
s32 dme_lock();
s32 dme_unlock();
extern s32 dme_room_clock_running[];

/* Starts a world connection described by info and fills in result. Runs under the DME lock and
   returns the lock error if taking or releasing it fails. */
s32 dme_connect(DmeConnectInfo *info, s32 result) {
    s32 status;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = dme_map_transport_error(dme_lock());
    if (var_v0 == 0) {
        status = dme_begin_connect(info, result);
        if ((info->time_sync_enabled != 0) && (status != 0)) {
            dme_room_clock_running[0] = 0;
        }
        temp_v0 = dme_map_transport_error(dme_unlock());
        var_v0 = (temp_v0 == 0) ? status : temp_v0;
    }
    return var_v0;
}
