/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                  const void *send, s32 sendSize,
                  void *receive, s32 receiveSize,
                  void (*complete)(void *), void *argument);

extern void kprintf(char *, ...);
extern char net_control_log_prefix_format[];
extern char str_ez_net_ctl_up_interface[];
extern char str_rpc_service_not_running_2[];
extern s32 net_control_initialized;
extern s32 net_control_rpc_client;
extern s32 net_control_rpc_reply;

/* Request operation five and return the scalar reply. */
s32 net_ctl_up_interface(void)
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
