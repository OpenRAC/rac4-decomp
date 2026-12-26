/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_network_started[];
extern u8 rt_network_rpc_client_short[];
extern u8 rt_network_rpc_packet_short[];
extern s32 net_socket_control(void *, void *, s32, s32, void *, s32);
extern s32 rt_socket_address_get_ipv4(void *);

/* Queries control 1 on socket `socket` and stores the address it holds in *out_address. Returns 0 or an
   error code. */
s32 rt_read_socket_address(s32 socket, s32 *out_address)
{
    u8 record[0x4C];

    if (!rt_network_started[0]) return 5;
    if (socket < 0) return 2;
    if (net_socket_control(rt_network_rpc_client_short, rt_network_rpc_packet_short, socket, 1, record, 0x4C) != 1)
        return 0xC350;
    *out_address = rt_socket_address_get_ipv4(record + 0x24);
    return 0;
}
