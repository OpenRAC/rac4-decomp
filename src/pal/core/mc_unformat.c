/* cflags: @ee29 -O2 -G0 */
#include "pal/rpc_request.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Client {
    u8 prefix[0x24];
    u32 remoteServer;
} Client;

extern Client mc_rpc_client;
extern s32 mc_rpc_send_buffer[];
extern s32 mc_rpc_reply_buffer[];
extern s32 mc_semaphore[];
extern s32 mc_current_command[];
extern s32 poll_sema(s32 semaphore);
extern s32 signal_sema(s32 semaphore);
extern void mc_rpc_end_callback(void *argument);

s32 mc_unformat(s32 port, s32 slot)
{
    if (mc_rpc_client.remoteServer == 0) {
        return -100;
    }
    if (poll_sema(mc_semaphore[0]) < 0) {
        return -200;
    }
    mc_rpc_send_buffer[1] = port;
    mc_rpc_send_buffer[2] = slot;
    if (sce_sif_call_rpc(&mc_rpc_client, 17, 1, mc_rpc_send_buffer, 0x30,
                      mc_rpc_reply_buffer, 4, mc_rpc_end_callback, 0) != 0) {
        signal_sema(mc_semaphore[0]);
        return -91;
    }
    mc_current_command[0] = 17;
    return 0;
}
