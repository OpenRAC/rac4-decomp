/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_network_started;
extern char rt_network_rpc_client[];
extern char rt_network_rpc_packet[];
extern s32 net_queue_stream_send(void *, void *, s32, s32, s32, s32 *, s32);
/* Queues size bytes of buffer on the stream socket a and stores the accepted count in *out_sent. Returns 0, 5
   when the network is down, 2 for a bad socket or 50000 on failure. */
s32 rt_send_platform_stream(s32 socket, s32 buffer, s32 size, s32 *out_sent) {
    s32 status = 0;
    s32 result;
    if (rt_network_started == 0) {
        return 5;
    }
    if (socket < 0) {
        return 2;
    }
    result = net_queue_stream_send(rt_network_rpc_client, rt_network_rpc_packet, socket, buffer, size, &status, 0);
    if (result < 0) {
        return 50000;
    }
    *out_sent = result;
    return 0;
}
