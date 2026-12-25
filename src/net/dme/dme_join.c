/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 *net_object_context;
extern s32 dme_lock(s32, s32);
extern s32 dme_map_transport_error(s32);
extern s32 dme_unlock(void);

/* Joins the peer session described by options and fills in result through the session interface.
   Runs under the DME lock and returns the lock error if taking or releasing it fails. */
s32 dme_join(s32 options, s32 result)
{
    s32 first = dme_lock(options, result);
    s32 status = dme_map_transport_error(first);
    if (status == 0) {
        s32 (*callback)(s32, s32) = *(s32 (**)(s32, s32))(net_object_context + 0x2C);
        s32 status_result = callback(options, result);
        s32 next = dme_unlock();
        s32 other = dme_map_transport_error(next);
        return other == 0 ? status_result : other;
    }
    return status;
}
