/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 net_select_interface_address(void *, void *, s32 *, s32, void *, s32);
extern s32 rt_socket_address_get_ipv4(void *);
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
/* Selects the local address through the network client and stores it in *out_address. Returns 0 or
   0xC350. */
s32 rt_read_local_ipv4(s32 *out_address) {
    s32 record[4];
    s32 x;
    libc_memset(record, 0, 0x10);
    if (net_select_interface_address(rt_network_rpc_client, rt_network_rpc_packet, &x, 1, record, 2) < 0) {
        return 0xC350;
    }
    *out_address = rt_socket_address_get_ipv4(record);
    return 0;
}
