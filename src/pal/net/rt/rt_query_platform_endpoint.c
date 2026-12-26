/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { u32 ip; u32 f4; } PlatformQueryTarget;
extern s32 rt_network_started_pal[];
extern s32 rt_network_rpc_client[];
extern s32 rt_network_rpc_packet_pal[];
extern s32 net_queue_endpoint_query();
extern void rt_socket_address_set_ipv4(u8 *p, u32 x);

/* Submits the address target and port `port` on socket `socket` and sets *out_matched to 1 for a positive result.
   Returns 0 or an error code. */
s32 rt_query_platform_endpoint(s32 socket, s32 *out_matched, PlatformQueryTarget target, s32 port)
{
    u8 ipv4[16];
    s32 started;
    s32 r;
    u32 ip;
    u8 *p;

    *out_matched = 0;
    ip = target.ip;
    started = rt_network_started_pal[0];
    if (started != 1) return 5;
    if (socket < 0) return 2;
    if (!ip) return 2;
    p = ipv4;
    rt_socket_address_set_ipv4(p, ip);
    r = net_queue_endpoint_query(rt_network_rpc_client, rt_network_rpc_packet_pal, socket, (u16)port, p);
    if (r < 0) return 0xC350;
    if (r > 0) *out_matched = started;
    return 0;
}
