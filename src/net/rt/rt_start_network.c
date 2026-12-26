/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void ring_rpc_initialize(s32 a);
extern s32 net_rpc_bind(void *, s32, s32, s32);
extern s32 net_rpc_start_stack(void *a,s32 *p);
extern s32 net_connect_rings(void *a, void *p);
extern s32 rt_wait_for_interface();
extern s32 rt_read_local_ipv4(void *);
extern s32 rt_read_interface_ipv4(void *);
extern s32 rt_network_started[];
extern s32 rt_local_ip_address[];
extern s32 rt_interface_ip_address[];
extern s32 rt_interface_id[];
extern s32 rt_network_rpc_client_short[];
extern s32 rt_network_rpc_packet_short[];

/* One-time setup: runs the init steps once and sets the done flag. */
s32 rt_start_network(void)
{
    s32 r;

    if (rt_network_started[0] != 0) {
        return 0xC351;
    }
    ring_rpc_initialize(0);
    net_rpc_bind(rt_network_rpc_client_short, 0x800, 0x2000, 0x20);
    if (net_rpc_start_stack(rt_network_rpc_client_short, rt_network_rpc_packet_short) < 0) {
        return 0xC350;
    }
    if (net_connect_rings(rt_network_rpc_client_short, rt_network_rpc_packet_short) != 0) {
        return 0xC350;
    }
    r = rt_wait_for_interface();
    if (r != 0) {
        return r;
    }
    if (rt_interface_id[0] < 0) {
        return 0xC350;
    }
    r = rt_read_local_ipv4(rt_local_ip_address);
    if (r != 0) {
        return r;
    }
    r = rt_read_interface_ipv4(rt_interface_ip_address);
    if (r == 0) {
        rt_network_started[0] = 1;
    }
    return r;
}
