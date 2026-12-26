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
extern char str_eznetcnf[];
extern char net_config_log_prefix_format[];
extern char str_ez_net_cnf_init[];
extern char str_module_not_found[];
extern char str_sce_sif_bind_rpc_failed_retrying[];
extern RpcClientData net_config_rpc_client;
extern s32 net_config_module_id;
extern s32 net_config_ready;
/* Loads the network configuration module and binds its RPC service, retrying every 10000
   microseconds until the server answers. Returns 0 on success or the negative load error. */
s32 net_config_init(void) {
    s32 module_id;
    char *module_path = str_eznetcnf;
    net_config_module_id = module_id = lf_search_module_by_name(module_path);
    if (module_id < 0) {
        kprintf(net_config_log_prefix_format, str_ez_net_cnf_init);
        kprintf(str_module_not_found, module_path);
        net_config_ready = 0;
    } else {
        while (1) {
            if (sif_rpc_bind(&net_config_rpc_client, 0x75499128, 0) < 0) {
                kprintf(net_config_log_prefix_format, str_ez_net_cnf_init);
                kprintf(str_sce_sif_bind_rpc_failed_retrying);
            }
            if (net_config_rpc_client.server != 0) {
                break;
            }
            kernel_delay_thread(10000);
        }
        net_config_ready = 1;
    }
    return (module_id > 0) ? 0 : module_id;
}
