/* cflags: @ee296 -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004D51F0. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x24];
    void *server;
} PalRpcClient;

extern s32 sif_rpc_bind(PalRpcClient *client, s32 id, s32 mode);
extern s32 kernel_delay_thread(s32 usec);

/* Binds the RPC client to server id, retrying every 10000 microseconds for up to 1000 attempts.
   Returns 0 or -1. */
s32 dnas_rpc_bind_mp(PalRpcClient *client, s32 id, s32 mode)
{
    s32 attempts = 0;
    s32 status;

    for (;;) {
        if (++attempts > 1000) {
            status = -1;
            break;
        }
        if (sif_rpc_bind(client, id, mode) < 0) {
            if (kernel_delay_thread(10000) < 0) {
                status = -1;
                break;
            }
            continue;
        }
        if (client->server != NULL) {
            status = 0;
            break;
        }
        if (kernel_delay_thread(10000) < 0) {
            status = -1;
            break;
        }
    }
    return status;
}
