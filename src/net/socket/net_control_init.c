/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x24]; s32 server; char _p28[0x8]; } RpcClientData;
extern s32 lf_search_module_by_name(char *);
extern void kprintf(char *, ...);
extern void kernel_delay_thread(s32);
extern s32 sif_rpc_bind(RpcClientData *, s32, s32);
extern char str_eznetctl_inet[];
extern char net_control_log_prefix_format[];
extern char str_ez_net_ctl_init[];
extern char str_module_not_found_2[];
extern char str_sce_sif_bind_rpc_failed_retrying_2[];
extern RpcClientData net_control_rpc_client;
extern s32 net_control_module_id;
extern s32 net_control_initialized;
/* Loads the network control module and binds RPC service 0x75488909, retrying until the server
   answers. Returns 0 on success or the negative load error. */
s32 net_control_init(void) {
    s32 module_id;
    char *module_path = str_eznetctl_inet;
    net_control_module_id = module_id = lf_search_module_by_name(module_path);
    if (module_id < 0) {
        kprintf(net_control_log_prefix_format, str_ez_net_ctl_init);
        kprintf(str_module_not_found_2, module_path);
        net_control_initialized = 0;
    } else {
        while (1) {
            if (sif_rpc_bind(&net_control_rpc_client, 0x75488909, 0) < 0) {
                kprintf(net_control_log_prefix_format, str_ez_net_ctl_init);
                kprintf(str_sce_sif_bind_rpc_failed_retrying_2);
            }
            if (net_control_rpc_client.server != 0) {
                break;
            }
            kernel_delay_thread(10000);
        }
        net_control_initialized = 1;
    }
    return (module_id > 0) ? 0 : module_id;
}
