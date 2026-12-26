/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 ip; s32 f4; } PlatformDatagramTarget;
extern void rt_socket_address_set_ipv4(u8 *p, u32 x);
extern s32 net_queue_datagram(void *a, void *b, s32 c, s32 d, s32 e, s32 *f, u8 *g, u32 h, s32 i);
extern s32 rt_network_started[];
extern s32 rt_network_rpc_client_short[];
extern s32 rt_network_rpc_packet_short[];

/* Sends size bytes from buffer on socket `socket` to the address `address` and port `port`, storing the count sent in
   *out_sent. Returns 0 or an error code. */
s32 rt_send_platform_datagram(s32 socket, PlatformDatagramTarget address, u32 port, s32 buffer, s32 size, s32 *out_sent)
{
    u8 ipv4[16];
    s32 status;
    u8 *p;
    s32 ip;
    s32 result;

    ip = address.ip;
    status = 0;
    if (rt_network_started[0] == 0) {
        return 5;
    }
    if (socket < 0) {
        return 2;
    }
    if (ip == 0) {
        return 2;
    }
    if (port & 0xFFFF0000) {
        return 2;
    }
    p = ipv4;
    out_sent[0] = 0;
    rt_socket_address_set_ipv4(p, ip);
    result = net_queue_datagram(rt_network_rpc_client_short, rt_network_rpc_packet_short, socket, buffer, size, &status, p, port, 0);
    if (result < 0) {
        return 0xC350;
    }
    out_sent[0] = result;
    return 0;
}
