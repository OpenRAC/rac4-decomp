/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_lock(s32, s32);
extern s32 dme_map_transport_error(s32);
extern s32 dme_add_app_handler(s32, s32);
extern s32 dme_unlock(void);

/* Registers a receive handler in application class 2 and writes its id. Runs under the DME lock
   and returns the lock error if taking or releasing it fails. */
s32 dme_register_app_handler(s32 channel_out, s32 receive)
{
    s32 first = dme_lock(channel_out, receive);
    s32 status = dme_map_transport_error(first);
    if (status == 0) {
        s32 result = dme_add_app_handler(channel_out, receive);
        s32 next = dme_unlock();
        s32 other = dme_map_transport_error(next);
        return other == 0 ? result : other;
    }
    return status;
}
