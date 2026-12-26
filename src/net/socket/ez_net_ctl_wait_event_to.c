/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern void kprintf(char *, ...);
extern char net_control_log_prefix_format[];
extern char str_ez_net_ctl_wait_event_to[];
extern char str_rpc_service_not_running_2[];
extern char str_returned_2[];
extern s32 net_control_initialized;
extern s32 net_control_rpc_client;
extern s32 net_control_rpc_reply;
/* Waits for a network control event (command 4) with the given timeout, probably in
   milliseconds, logging any result other than -1. Returns the service result, or -1 when the
   service is not ready. */
s32 ez_net_ctl_wait_event_to(s32 timeout) {
    s32 *reply = &net_control_rpc_reply;
    if (net_control_initialized == 0) {
        kprintf(net_control_log_prefix_format, str_ez_net_ctl_wait_event_to);
        kprintf(str_rpc_service_not_running_2);
        return -1;
    }
    *reply = timeout;
    sce_sif_call_rpc(&net_control_rpc_client, 4, 0, reply, 4, reply, 4, 0, 0);
    if (*reply != -1) {
        kprintf(net_control_log_prefix_format, str_ez_net_ctl_wait_event_to);
        kprintf(str_returned_2, *reply);
    }
    return *reply;
}
