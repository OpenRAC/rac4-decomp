/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_network_started[];
extern s32 rt_network_rpc_client_short[];
extern s32 rt_network_rpc_packet_short[];
extern s32 net_read_datagram();
extern s32 rt_socket_address_get_ipv4(u8 *p);

/* Reads a datagram of up to size bytes from socket `socket` into buffer, storing the source address in *out_address,
   the port in *out_port and the count in *out_count. An empty queue gives a count of 0. */
s32 rt_read_platform_datagram(s32 socket, s32 *out_address, s32 *out_port, s32 buffer, u32 size, s32 *out_count)
{
    u8 source[16];
    s32 flags;
    s32 length;
    s32 source_port;
    s32 result;

    flags = 0;
    if (!rt_network_started[0]) return 5;
    if (socket < 0) return 2;
    *out_count = 0;
    length = 0x1000;
    if (size <= 0x1000) length = size;
    result = net_read_datagram(rt_network_rpc_client_short, rt_network_rpc_packet_short, socket, buffer, length, &flags, source, &source_port, 2);
    if (result < 0) {
        if (result != -500) return 0xC350;
        result = 0;
    }
    if (result > 0) {
        *out_port = source_port;
        *out_address = rt_socket_address_get_ipv4(source);
    }
    *out_count = result;
    return 0;
}
