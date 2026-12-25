/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_lock(s32, s32);
extern s32 dme_map_transport_error(s32);
extern s32 dme_median_delay(s32, s32);
extern s32 dme_unlock(void);

/* Writes the median timing sample of a client to out. Runs under the DME lock and returns the
   lock error if taking or releasing it fails. */
s32 dme_get_median_ping(s32 out, s32 client)
{
    s32 first = dme_lock(out, client);
    s32 status = dme_map_transport_error(first);
    if (status == 0) {
        s32 result = dme_median_delay(out, client);
        s32 next = dme_unlock();
        s32 other = dme_map_transport_error(next);
        return other == 0 ? result : other;
    }
    return status;
}
