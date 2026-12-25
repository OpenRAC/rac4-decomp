/* cflags: @ee29 -O2 -G0 */
#include "pal/rpc_request.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Client {
    u8 prefix[0x24];
    u32 remoteServer;
} Client;

extern Client mc_rpc_client;
extern s32 D_001AD980[];
extern s32 D_001AEEC0[];
extern s32 mc_semaphore[];
extern s32 D_00167C78[];
extern s32 func_00126BF0(s32 semaphore);
extern s32 func_00126BC0(s32 semaphore);
extern void mc_rpc_end_callback(void *argument);

s32 mc_unformat(s32 port, s32 slot)
{
    if (mc_rpc_client.remoteServer == 0) {
        return -100;
    }
    if (func_00126BF0(mc_semaphore[0]) < 0) {
        return -200;
    }
    D_001AD980[1] = port;
    D_001AD980[2] = slot;
    if (sce_sif_call_rpc(&mc_rpc_client, 17, 1, D_001AD980, 0x30,
                      D_001AEEC0, 4, mc_rpc_end_callback, 0) != 0) {
        func_00126BC0(mc_semaphore[0]);
        return -91;
    }
    D_00167C78[0] = 17;
    return 0;
}
