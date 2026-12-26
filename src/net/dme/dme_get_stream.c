/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DmeStreamApi {
    u8 pad0[0x34];
    s32 (*get_stream)(s32, s32, s32);
} DmeStreamApi;

s32 dme_map_transport_error(s32);
s32 dme_lock(void);
s32 dme_unlock(void);
extern DmeStreamApi *dme_stream_api;

/* Looks up a stream on a connection through the stream interface. Runs under the DME lock and
   returns the lock error if taking or releasing it fails. */
s32 dme_get_stream(s32 connection, s32 stream, s32 out)
{
    s32 r;
    s32 result;

    r = dme_map_transport_error(dme_lock());
    if (r != 0) {
        return r;
    }
    result = dme_stream_api->get_stream(connection, stream, out);
    r = dme_map_transport_error(dme_unlock());
    if (r != 0) {
        return r;
    }
    return result;
}
