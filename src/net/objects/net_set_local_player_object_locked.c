/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 dme_map_transport_error(s32);
extern s32 dme_lock();
extern s32 dme_unlock();
extern s32 net_set_local_player_object(s32);

/* Under the library lock, calls `net_set_local_player_object` and returns its result, or the lock or unlock
   error. */
s32 net_set_local_player_object_locked(s32 value) {
    s32 result;
    s32 call_result;

    result = dme_map_transport_error(dme_lock());
    if (result == 0) {
        call_result = net_set_local_player_object(value);
        result = dme_map_transport_error(dme_unlock());
        if (result == 0) {
            result = call_result;
        }
    }
    return result;
}
