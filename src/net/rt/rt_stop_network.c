/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 net_rpc_wait_unbind(void *);
s32 net_rpc_stop_stack(void *, void *);
s32 net_disconnect_rings(void *, void *);
extern s32 rt_network_started[];
extern s32 rt_interface_id[];
extern s32 rt_network_rpc_client[];
extern s32 rt_network_rpc_packet[];

/* Disconnects the network rings and stops the RPC service; on success unbinds the client and
   clears the interface id and started flag. */
void rt_stop_network(void) {
    net_disconnect_rings(rt_network_rpc_client, rt_network_rpc_packet);
    if (net_rpc_stop_stack(rt_network_rpc_client, rt_network_rpc_packet) >= 0) {
        net_rpc_wait_unbind(rt_network_rpc_client);
        rt_interface_id[0] = -1;
        rt_network_started[0] = 0;
    }
}
