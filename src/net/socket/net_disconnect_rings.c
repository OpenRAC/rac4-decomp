/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void net_dispatch_messages(void *);
extern void kernel_delay_thread(s32);
extern s32 net_rpc_call(void *, s32, void *, s32, s32);
extern s32 net_ring_destroy(s32);
extern s32 net_receive_ring;
extern s32 net_send_ring;
/* Pumps the rings before and after the shutdown command 0x38, then destroys both. Returns 0 or a
   negative error. */
s32 net_disconnect_rings(void *client, void *packet) {
    s32 i;
    i = 1000;
    while (i--) {
        net_dispatch_messages(client);
        kernel_delay_thread(100);
    }
    if (net_rpc_call(client, 0x38, packet, 0, 4) < 0) {
        return -0x21E;
    }
    i = 1000;
    while (i--) {
        net_dispatch_messages(client);
        kernel_delay_thread(100);
    }
    if (net_ring_destroy(net_receive_ring) != 0) {
        return -0x21C;
    }
    if (net_ring_destroy(net_send_ring) != 0) {
        return -0x21C;
    }
    net_send_ring = 0;
    net_receive_ring = 0;
    return 0;
}
