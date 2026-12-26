/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern void kprintf(char *, ...);
extern char net_control_log_prefix_format[];
extern char str_ez_net_ctl_down_interface[];
extern char str_rpc_service_not_running_2[];
extern s32 net_control_initialized;
extern s32 net_control_rpc_client;
extern s32 net_control_rpc_reply;
/* Asks the control service to shut the interface down (command 6). Returns the service result,
   or -1 when the service is not ready. */
s32 ez_net_ctl_down_interface(void) {
    s32 *reply = &net_control_rpc_reply;
    if (net_control_initialized == 0) {
        kprintf(net_control_log_prefix_format, str_ez_net_ctl_down_interface);
        kprintf(str_rpc_service_not_running_2);
        return -1;
    }
    sce_sif_call_rpc(&net_control_rpc_client, 6, 0, 0, 0, reply, 4, 0, 0);
    return *reply;
}
