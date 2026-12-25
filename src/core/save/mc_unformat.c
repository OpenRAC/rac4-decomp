/* cflags: @ee29 -O2 -G0 */
/* Paired with src/pal/core/mc_unformat.c; uses the NTSC-U local memory-card state and buffers. */
#include "pal/rpc_request.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct McRpcClient {
    u8 prefix[0x24];
    u32 remoteServer;
} McRpcClient;

extern McRpcClient mc_rpc_client;
extern s32 D_001AD900[];
extern s32 D_001AEE40[];
extern s32 mc_semaphore[];
extern s32 D_00167BF8[];
extern s32 func_00126BF0(s32 semaphore);
extern s32 func_00126BC0(s32 semaphore);
extern void mc_rpc_end_callback(void *argument);

/* Sends memory card request 17 (unformat) for a port and slot. Returns 0 once the request is
   sent, -100 if the server is not bound, -200 if another request holds the semaphore and -91 if
   the call fails. */
s32 mc_unformat(s32 port, s32 slot)
{
    if (mc_rpc_client.remoteServer == 0) {
        return -100;
    }
    if (func_00126BF0(mc_semaphore[0]) < 0) {
        return -200;
    }
    D_001AD900[1] = port;
    D_001AD900[2] = slot;
    if (sce_sif_call_rpc(&mc_rpc_client, 17, 1, D_001AD900, 0x30,
                      D_001AEE40, 4, mc_rpc_end_callback, 0) != 0) {
        func_00126BC0(mc_semaphore[0]);
        return -91;
    }
    D_00167BF8[0] = 17;
    return 0;
}
