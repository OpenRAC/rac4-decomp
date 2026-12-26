/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void kprintf(char *fmt, ...);
extern s32 sce_sif_call_rpc();
extern void net_status_format(s32, s32, void *, void *);
extern void net_status_decode(void *, void *, void *);
extern char net_control_log_prefix_format[];
extern char str_rpc_service_not_running_2[];
extern char str_ez_net_ctl_get_status[];
extern s32 net_control_rpc_reply_short;
extern s32 net_control_rpc_client_short;
extern s32 net_control_initialized_short;
extern s32 net_control_status_details;
typedef struct { char b[0x38]; } NetStatusRecord;

/* Reads the interface status (command 3), copies the 0x38-byte status record to status, decodes
   the detail payload and formats a message into the text buffer. Returns the service result, or
   -1 when the service is not ready. */
s32 ez_net_ctl_get_status(NetStatusRecord *status, s32 text, s32 text_size) {
    s32 *reply = &net_control_rpc_reply_short;
    if (net_control_initialized_short == 0) {
        kprintf(net_control_log_prefix_format, str_ez_net_ctl_get_status);
        kprintf(str_rpc_service_not_running_2);
        return -1;
    }
    sce_sif_call_rpc(&net_control_rpc_client_short, 3, 0, 0, 0, reply, 0x180, 0, 0);
    *status = *(NetStatusRecord *)((char *)reply + 0x110);
    net_status_decode((char *)reply + 0x10, status, &net_control_status_details);
    net_status_format(text, text_size, status, &net_control_status_details);
    return *reply;
}
