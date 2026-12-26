#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 net_queue_socket_close(void *, void *, s32, s32);
extern s32 rt_network_started_view[];
extern s32 rt_network_rpc_client_short_view[];
extern s32 rt_network_rpc_packet_short_view[];
#define D_001694FC (D_001694FC_[0])
#define D_1B26C0 (D_1B26C0_[0])
#define D_1B2700 (D_1B2700_[0])

/* Closes socket `socket` with a 500 ms limit when the network is started. */
void rt_close_platform_socket(s32 socket) {
    if ((rt_network_started != 0) && (socket >= 0)) {
        net_queue_socket_close(&rt_network_rpc_client_short, &rt_network_rpc_packet_short, socket, 0x1F4);
    }
}
