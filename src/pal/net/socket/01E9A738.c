/* cflags: @ee296 -O2 -G0 */
#include "pal/rpc_request.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern void kprintf(char *, ...);
extern char net_control_log_prefix_format[];
extern char str_ez_net_ctl_up_interface[];
extern char str_rpc_service_not_running_2[];
extern s32 net_control_initialized;
extern s32 net_control_rpc_client;
extern s32 net_control_rpc_reply;

/* Request operation five and return the scalar reply. */
s32 func_01E9A738__pal(void)
{
    s32 *reply = &net_control_rpc_reply;

    if (net_control_initialized == 0) {
        kprintf(net_control_log_prefix_format, str_ez_net_ctl_up_interface);
        kprintf(str_rpc_service_not_running_2);
        return -1;
    }
    sce_sif_call_rpc(&net_control_rpc_client, 5, 0, NULL, 0, reply, 4, NULL, NULL);
    return *reply;
}
