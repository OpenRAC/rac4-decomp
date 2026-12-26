/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 dme_close_session(s32);
extern s32 dme_map_transport_error(s32);
extern s32 dme_lock();
extern s32 dme_unlock();

/* Closes a connection. Runs under the DME lock and returns the lock error if taking or releasing
   it fails. */
s32 dme_disconnect(s32 request) {
    s32 r;
    s32 a;
    s32 b;

    r = dme_map_transport_error(dme_lock());
    if (r == 0) {
        a = dme_close_session(request);
        b = dme_map_transport_error(dme_unlock());
        r = (b == 0) ? a : b;
    }
    return r;
}
