/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HostOptions HostOptions;
struct HostOptions {
    char _p0[0xB4];
    s32 fB4;
};

s32 dme_create_host_session(void *, s32);
s32 dme_map_transport_error(s32);
s32 dme_lock();
s32 dme_unlock();
extern s32 dme_room_clock_running[];

/* Opens a session from the caller settings and returns the connection and error in result. Runs
   under the DME lock and returns the lock error if taking or releasing it fails. */
s32 dme_open_session(HostOptions *settings, s32 result) {
    s32 status;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = dme_map_transport_error(dme_lock());
    if (var_v0 == 0) {
        status = dme_create_host_session(settings, result);
        if ((settings->fB4 != 0) && (status != 0)) {
            dme_room_clock_running[0] = 0;
        }
        temp_v0 = dme_map_transport_error(dme_unlock());
        var_v0 = (temp_v0 == 0) ? status : temp_v0;
    }
    return var_v0;
}
