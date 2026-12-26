/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct NetEndpoint NetEndpoint;
typedef struct NetChannel NetChannel;

typedef struct {
    u8 pad00[0x474];
    NetEndpoint *endpoint;
} NetSession;

typedef struct {
    NetSession *session;
    u32 index;
    u32 value;
} NetQueryResult;

typedef struct {
    u8 pad00[0x70];
    s32 (*query)(NetEndpoint *, u8, s32 *);
} NetQueryMethods;

extern NetQueryMethods *net_transport_api;
extern s32 dme_map_transport_error(s32);
extern NetChannel *net_media_get_session(NetSession *);

/* Fills `r` with the connection, the channel and the number of members of channel `v`. Returns 0
   or an error code. */
s32 net_media_get_channel_member_count(NetSession *session, u32 index, NetQueryResult *output)
{
    s32 result = 0x17;
    s32 value = 0;

    if (output == NULL) {
        return result;
    }
    output->session = session;
    output->index = index;
    output->value = 0;
    if (session == NULL) {
        return result;
    }
    if (net_media_get_session(session) == NULL) {
        return 0x17;
    }
    result = dme_map_transport_error(net_transport_api->query(session->endpoint, (u8)index, &value));
    output->value = value;
    return result;
}
