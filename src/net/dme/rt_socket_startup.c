/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 (*startup)(void); void (*cleanup)(void); } SocketDriver;
extern SocketDriver *rt_socket_api;
extern s32 rt_socket_users;
extern char rt_pending_dns_query[0x224];
extern char rt_address_discovery[0xC];
extern void rt_traffic_stats_reset(void);
extern void *libc_memset(void *, s32, s32);
/* Starts the socket services for one more user: the first one initializes the driver and clears
   the statistics, the DNS query and the discovery state. Returns 0, 5 without a driver or the
   driver's error. */
s32 rt_socket_startup(void) {
    s32 status;
    if (rt_socket_api == 0) {
        return 5;
    }
    if (rt_socket_users == 0) {
        status = rt_socket_api->startup();
        if (status != 0) {
            return status;
        }
        rt_traffic_stats_reset();
        libc_memset(rt_pending_dns_query, 0, sizeof(rt_pending_dns_query));
        libc_memset(rt_address_discovery, 0, sizeof(rt_address_discovery));
    }
    rt_socket_users++;
    return 0;
}
