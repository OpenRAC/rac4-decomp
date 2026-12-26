/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern s32 rt_network_started[];
extern s32 rt_interface_id_list[];
extern s32 rt_network_rpc_packet[];

s32 net_queue_stream_send_list(s32 *a0, s32 *a1, s32 a2, s32 a3, s32 *a4, s32 a5);

/* Calls `net_queue_stream_send_list` on socket `socket` with arg1 and stores its non-negative result in *out_count.
   Returns 0, 5 when the network is down, 2 for a bad socket or 0xC350 on failure. */
s32 rt_send_platform_stream_list(s32 socket, s32 arg1, s32 *out_count)
{
    s32 status = 0;
    s32 result;

    if (!rt_network_started[0]) {
        return 5;
    }
    if (socket < 0) {
        return 2;
    }
    *out_count = 0;
    result = net_queue_stream_send_list(rt_interface_id_list, rt_network_rpc_packet, socket, arg1, &status, 0);
    if (result < 0) {
        return 0xC350;
    }
    *out_count = result;
    return 0;
}
