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
extern s32 rt_discovery_close();
extern void *libc_memset(void *, s32, s32);
/* Drops one user of the socket services; the last one stops address discovery and the driver and
   clears the state. */
void rt_socket_cleanup(void) {
    if (rt_socket_users > 0) {
        rt_discovery_close();
        if (--rt_socket_users == 0) {
            rt_socket_api->cleanup();
            rt_traffic_stats_reset();
            libc_memset(rt_pending_dns_query, 0, sizeof(rt_pending_dns_query));
            libc_memset(rt_address_discovery, 0, sizeof(rt_address_discovery));
        }
    }
}
