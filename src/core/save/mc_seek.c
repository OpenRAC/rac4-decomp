/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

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
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

/* Sends memory card request 4 (seek) with a descriptor, offset and origin. Returns 0 once the
   request is sent, -100 if the server is not bound, -200 if another request holds the semaphore
   and -91 if the call fails. */
s32 mc_seek(s32 descriptor, s32 offset, s32 origin)
{
    if (mc_rpc_client.remoteServer == 0) {
        return -100;
    }
    if (poll_sema(mc_semaphore[0]) < 0) {
        return -200;
    }
    mc_rpc_send_buffer[0] = descriptor;
    mc_rpc_send_buffer[4] = offset;
    mc_rpc_send_buffer[5] = origin;
    if (sce_sif_call_rpc(&mc_rpc_client, 4, 1, mc_rpc_send_buffer, 0x30,
                      mc_rpc_reply_buffer, 4, mc_rpc_end_callback, 0) != 0) {
        signal_sema(mc_semaphore[0]);
        return -91;
    }
    mc_current_command[0] = 4;
    return 0;
}
