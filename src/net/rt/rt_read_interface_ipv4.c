/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_interface_id;
extern char rt_network_rpc_client[];
extern char rt_network_rpc_packet[];
extern void *libc_memset(void *, s32, s32);
extern s32 net_rpc_interface_control(void *, void *, s32, s32, void *, s32);
extern s32 rt_socket_address_get_ipv4(u8 *);
/* Reads control 11 of the active interface and stores its IPv4 address in *out_address. Returns 0 or
   0xC350. */
s32 rt_read_interface_ipv4(s32 *out_address) {
    u8 record[16];
    if (rt_interface_id < 0) {
        return 0xC350;
    }
    libc_memset(record, 0, sizeof(record));
    if (net_rpc_interface_control(rt_network_rpc_client, rt_network_rpc_packet, rt_interface_id, 11, record, sizeof(record)) != 0) {
        return 0xC350;
    }
    *out_address = rt_socket_address_get_ipv4(record);
    return 0;
}
