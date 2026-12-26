/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void dcache_sync_range(void *, void *);
extern void kprintf(char *fmt, ...);
extern s32 sce_sif_call_rpc();
extern s32 ez_net_ctl_wait_event_to(s32 arg0);
extern char net_control_log_prefix_format[];
extern char str_ez_net_ctl_set_properties[];
extern char str_rpc_service_not_running_2[];
extern char str_dma_address_0x_not_byte_aligned_2[];
extern char str_returned_2[];
extern s32 net_control_rpc_reply_short;
extern char net_control_rpc_client_short[];
extern s32 net_control_initialized_short;

/* Writes back the 0x1340-byte, 64-byte-aligned property block, hands its address to the control
   service (command 1) and waits for the reply to settle below 2. Returns a negative value when
   the service is not ready or the block is misaligned. */
s32 ez_net_ctl_set_properties(s32 properties) {
    s32 *reply;
    s32 request_result;
    s32 event_status;

    reply = &net_control_rpc_reply_short;
    if (net_control_initialized_short == 0) {
        kprintf(net_control_log_prefix_format, str_ez_net_ctl_set_properties);
        kprintf(str_rpc_service_not_running_2);
        return -1;
    }
    if (properties & 0x3F) {
        kprintf(net_control_log_prefix_format, str_ez_net_ctl_set_properties);
        kprintf(str_dma_address_0x_not_byte_aligned_2, properties, 0x40);
        return -0x16;
    }
    dcache_sync_range((void *)properties, (void *)(properties + 0x133F));
    *reply = properties;
    sce_sif_call_rpc(net_control_rpc_client_short, 1, 0, reply, 4, reply, 4, 0, 0);
    request_result = *reply;
    kprintf(net_control_log_prefix_format, str_ez_net_ctl_set_properties);
    kprintf(str_returned_2, request_result);
    do {
        event_status = ez_net_ctl_wait_event_to(0x7D0);
    } while (event_status >= 2);
    return event_status;
}
