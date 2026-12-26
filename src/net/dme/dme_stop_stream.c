/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 *dme_stream_api;
extern s32 dme_lock(s32, s32);
extern s32 dme_map_transport_error(s32);
extern s32 dme_unlock(void);

/* Stops a stream on a connection through the stream interface. Runs under the DME lock and
   returns the lock error if taking or releasing it fails. */
s32 dme_stop_stream(s32 connection, s32 stream)
{
    s32 first = dme_lock(connection, stream);
    s32 status = dme_map_transport_error(first);
    if (status == 0) {
        s32 (*callback)(s32, s32) = *(s32 (**)(s32, s32))(dme_stream_api + 0x3C);
        s32 result = callback(connection, stream);
        s32 next = dme_unlock();
        s32 other = dme_map_transport_error(next);
        return other == 0 ? result : other;
    }
    return status;
}
