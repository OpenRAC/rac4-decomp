/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 net_rpc_resolve(void *, void *, s32, void *, s32, s32, s32);
extern s32 rt_socket_address_get_ipv4(void *);
/* Resolves the host name host_name to an IPv4 address in *out_address. Returns 0 or an error code. */
s32 rt_resolve(s32 host_name, s32 *out_address) {
    s32 record[4];
    if (rt_network_started == 0) {
        return 5;
    }
    if (host_name == 0) {
        return 2;
    }
    if (net_rpc_resolve(rt_network_rpc_client, rt_network_rpc_packet, 0, record, host_name, 0, 0) < 0) {
        return 0xC350;
    }
    *out_address = rt_socket_address_get_ipv4(record);
    return 0;
}
