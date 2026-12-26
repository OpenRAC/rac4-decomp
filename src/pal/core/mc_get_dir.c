/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Client {
    u8 prefix[0x24];
    u32 remoteServer;
} Client;

typedef struct Request {
    s32 port;
    s32 slot;
    s32 mode;
    s32 count;
    void *buffer;
    char path[0x400];
} Request;

extern Client mc_rpc_client;
extern Request mc_open_request;
extern s32 mc_rpc_reply_buffer[];
extern s32 mc_semaphore[];
extern s32 mc_current_command[];
extern s32 poll_sema(s32 semaphore);
extern s32 signal_sema(s32 semaphore);
extern char *libc_strncpy(char *destination, const char *source, u32 length);
extern void sif_write_back_dcache(const void *base, s32 bytes);
extern void mc_rpc_end_callback(void *argument);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

s32 mc_get_dir(s32 port, s32 slot, const char *path, s32 mode, s32 count, void *buffer)
{
    if (mc_rpc_client.remoteServer == 0) {
        return -100;
    }
    if (poll_sema(mc_semaphore[0]) < 0) {
        return -200;
    }
    if (path == 0 || path[0] == 0) {
        signal_sema(mc_semaphore[0]);
        return -210;
    }
    mc_open_request.port = port;
    mc_open_request.slot = slot;
    mc_open_request.mode = mode;
    mc_open_request.count = count;
    mc_open_request.buffer = buffer;
    libc_strncpy(mc_open_request.path, path, 0x3FF);
    mc_open_request.path[0x3FF] = 0;
    if (count >= 0) {
        sif_write_back_dcache(buffer, (s32)((u32)count << 6));
    }
    if (sce_sif_call_rpc(&mc_rpc_client, 13, 1, &mc_open_request, 0x414,
                      mc_rpc_reply_buffer, 4, mc_rpc_end_callback, 0) != 0) {
        signal_sema(mc_semaphore[0]);
        return -91;
    }
    mc_current_command[0] = 13;
    return 0;
}
