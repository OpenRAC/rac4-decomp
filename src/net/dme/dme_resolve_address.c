/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_lock(s32, s32);
extern s32 dme_map_transport_error(s32);
extern s32 dme_resolve_server_address(s32, s32);
extern s32 dme_unlock(void);

/* Starts an address resolution for request and writes its status to result. Runs under the DME
   lock and returns the lock error if taking or releasing it fails. */
s32 dme_resolve_address(s32 request, s32 result)
{
    s32 first = dme_lock(request, result);
    s32 status = dme_map_transport_error(first);
    if (status == 0) {
        s32 status_result = dme_resolve_server_address(request, result);
        s32 next = dme_unlock();
        s32 other = dme_map_transport_error(next);
        return other == 0 ? status_result : other;
    }
    return status;
}
