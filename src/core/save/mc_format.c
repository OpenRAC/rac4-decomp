/* cflags: @ee29 -O2 -G0 */
/* Ordinary local memory-card request. Source layout adapted from OpenRAC PAL src/pal/core/mc_format.c at 3181de05. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
extern s32 sce_sif_call_rpc(void *, s32, u32, const void *, s32, void *, s32, void (*)(void *), void *);

typedef struct McRpcClient {
    u8 prefix[0x24];
    u32 remoteServer;
} McRpcClient;

extern McRpcClient mc_rpc_client;
extern s32 mc_rpc_send_buffer[];
extern s32 mc_rpc_reply_buffer[];
extern s32 mc_semaphore[];
extern s32 mc_current_command[];
extern s32 poll_sema(s32 semaphore);
extern s32 signal_sema(s32 semaphore);
extern void mc_rpc_end_callback(void *argument);

/* Sends memory card request 16 (format) for a port and slot. Returns 0 once the request is sent,
   -100 if the server is not bound, -200 if another request holds the semaphore and -91 if the
   call fails. */
s32 mc_format(s32 port, s32 slot)
{
    if (mc_rpc_client.remoteServer == 0) {
        return -100;
    }
    if (poll_sema(mc_semaphore[0]) < 0) {
        return -200;
    }
    mc_rpc_send_buffer[1] = port;
    mc_rpc_send_buffer[2] = slot;
    if (sce_sif_call_rpc(&mc_rpc_client, 16, 1, mc_rpc_send_buffer, 0x30,
                      mc_rpc_reply_buffer, 4, mc_rpc_end_callback, 0) != 0) {
        signal_sema(mc_semaphore[0]);
        return -91;
    }
    mc_current_command[0] = 16;
    return 0;
}
