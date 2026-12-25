/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x24]; s32 f24; char _p28[0x8]; } Type1;
extern s32 func_0012CB20(char *);
extern void kprintf(char *, ...);
extern void func_00127A08(s32);
extern s32 func_0012A538(Type1 *, s32, s32);
extern char D_00193FD0[];
extern char D_00193FE0[];
extern char D_00193FE8[];
extern char D_00193FF8[];
extern char D_00194010[];
extern Type1 net_config_rpc_client;
extern s32 net_config_module_id;
extern s32 net_config_ready;
/* Loads the network configuration module and binds its RPC service, retrying every 10000
   microseconds until the server answers. Returns 0 on success or the negative load error. */
s32 net_config_init(void) {
    s32 module_id;
    char *module_path = D_00193FD0;
    net_config_module_id = module_id = func_0012CB20(module_path);
    if (module_id < 0) {
        kprintf(D_00193FE0, D_00193FE8);
        kprintf(D_00193FF8, module_path);
        net_config_ready = 0;
    } else {
        while (1) {
            if (func_0012A538(&net_config_rpc_client, 0x75499128, 0) < 0) {
                kprintf(D_00193FE0, D_00193FE8);
                kprintf(D_00194010);
            }
            if (net_config_rpc_client.f24 != 0) {
                break;
            }
            func_00127A08(10000);
        }
        net_config_ready = 1;
    }
    return (module_id > 0) ? 0 : module_id;
}
