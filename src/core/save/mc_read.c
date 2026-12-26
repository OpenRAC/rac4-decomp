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
extern u8 D_001ADD80[];
extern void sif_write_back_dcache(const void *base, s32 bytes);
extern s32 mc_semaphore[];
extern s32 mc_current_command[];
extern s32 poll_sema(s32 semaphore);
extern s32 signal_sema(s32 semaphore);
extern void mc_read_complete(void *argument);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

/* Sends memory card request 5 (read) of `bytes` bytes from a descriptor into a buffer, with a
   completion callback that fills the unaligned edges. Returns 0 once the request is sent, -100
   if the server is not bound, -200 if another request holds the semaphore and -91 if the call
   fails. */
s32 mc_read(s32 descriptor, void *buffer, s32 bytes)
{
    if (mc_rpc_client.remoteServer == 0) {
        return -100;
    }
    if (poll_sema(mc_semaphore[0]) < 0) {
        return -200;
    }
    mc_rpc_send_buffer[0] = descriptor;
    mc_rpc_send_buffer[6] = (s32)buffer;
    mc_rpc_send_buffer[3] = bytes;
    mc_rpc_send_buffer[7] = (s32)D_001ADD80;
    sif_write_back_dcache(buffer, bytes);
    sif_write_back_dcache(D_001ADD80, 0xC0);
    if (sce_sif_call_rpc(&mc_rpc_client, 5, 1, mc_rpc_send_buffer, 0x30,
                      mc_rpc_reply_buffer, 4, mc_read_complete, D_001ADD80) != 0) {
        signal_sema(mc_semaphore[0]);
        return -91;
    }
    mc_current_command[0] = 5;
    return 0;
}
