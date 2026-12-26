/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RtSocketApi RtSocketApi;
struct RtSocketApi {
    char _p0[0x4C];
    s32 (*dispatch_messages)();
};

extern s32 rt_dns_retry(void *);
extern s32 rt_dns_poll_reply(void *);
extern s32 rt_discovery_poll();
extern RtSocketApi *rt_socket_api;
extern s32 rt_socket_users;
extern s32 rt_pending_dns_query;
extern s32 rt_address_discovery;

/* While the socket services run, retries the pending DNS query, polls the driver, reads the DNS
   reply and drains address discovery. Returns the first error or 0. */
s32 rt_socket_update(void) {
    s32 result;

    if (rt_socket_users != 0) {
        result = rt_dns_retry(&rt_pending_dns_query);
        if ((result == 0) && (result = rt_socket_api->dispatch_messages(), (result == 0)) && (result = rt_dns_poll_reply(&rt_pending_dns_query), (result == 0))) {
            if ((rt_address_discovery == 0) || (result = rt_discovery_poll(), (result == 0))) {
                goto block_6;
            }
        }
    } else {
block_6:
        result = 0;
    }
    return result;
}
