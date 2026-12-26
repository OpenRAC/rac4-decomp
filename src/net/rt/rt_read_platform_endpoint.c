/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_pop_endpoint();
extern s32 rt_socket_address_get_ipv4(u8 *p);
extern s32 rt_network_started[];
extern s32 rt_network_rpc_client_short[];
extern s32 rt_network_rpc_packet_short[];

/* Polls for the reply to an endpoint request; when it is there, sets the flag and returns the
   port and the IPv4 address. */
s32 rt_read_platform_endpoint(s32 a0, s32 *flag, s32 *sum, s32 *len)
{
    u8 buf[16];
    u16 n;
    s32 r;

    *flag = 0;
    if (!rt_network_started[0]) return 5;
    if (a0 < 0) return 2;
    r = net_pop_endpoint(rt_network_rpc_client_short, rt_network_rpc_packet_short, a0, &n, buf);
    if (r < 0) {
        if (r != -500) return 0xC350;
        r = 0;
    }
    if (r > 0) {
        *flag = 1;
        *len = n;
        *sum = rt_socket_address_get_ipv4(buf);
        return 0;
    }
    return 0;
}
