/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_lock_enter(void *, s32);
extern s32 net_session_initialized;
extern s32 net_session_mutex[];

/* Locks the networking library's mutex. Returns 5 when the library is not initialized. */
s32 net_session_lock(void) {
    s32 result;

    result = 5;
    if (net_session_initialized != 0) {
        result = dme_lock_enter(net_session_mutex, 0);
    }
    return result;
}
