/* cflags: @ee296 -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004D51F0. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x24];
    void *server;
} RpcClient;

extern s32 sif_rpc_bind(RpcClient *client, s32 id, s32 mode);
extern s32 kernel_delay_thread(s32 usec);

/* Binds an RPC client to a server, retrying every 10 ms up to 1000 times until the server
   pointer is set. Returns 0, or -1. */
s32 dnas_rpc_bind_menu(RpcClient *client, s32 server_id, s32 mode)
{
    s32 attempts = 0;
    s32 status;

    for (;;) {
        if (++attempts > 1000) {
            status = -1;
            break;
        }
        if (sif_rpc_bind(client, server_id, mode) < 0) {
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
