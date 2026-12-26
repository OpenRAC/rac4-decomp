/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u32 ip; u32 f4; } PlatformListTarget;
extern s32 rt_network_started[];
extern s32 rt_network_rpc_client_short[];
extern s32 rt_network_rpc_packet_short[];
extern s32 net_queue_datagram_list();
extern void rt_socket_address_set_ipv4(u8 *p, u32 x);

/* Calls `net_queue_datagram_list` on socket `socket` with a3, the address `address` and port `port`, and adds its result to
   *out_count. Returns 0 or an error code. */
s32 rt_send_platform_datagram_list(s32 socket, PlatformListTarget address, u32 port, s32 a3, s32 *out_count)
{
    u8 ipv4[16];
    s32 flags;
    s32 r;
    u32 ip;
    u8 *p;

    ip = address.ip;
    flags = 0;
    if (!rt_network_started[0]) return 5;
    if (socket < 0) return 2;
    if (!ip) return 2;
    if (port & 0xFFFF0000) return 2;
    p = ipv4;
    *out_count = 0;
    rt_socket_address_set_ipv4(p, ip);
    r = net_queue_datagram_list(rt_network_rpc_client_short, rt_network_rpc_packet_short, socket, a3, &flags, p, port, 0);
    if (r < 0) return 0xC350;
    *out_count += r;
    return 0;
}
