/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct McRpcClient {
    u8 prefix[0x24];
    u32 remoteServer;
} McRpcClient;

typedef struct Request {
    s32 port;
    s32 slot;
    s32 mode;
    s32 count;
    void *buffer;
    char path[0x400];
} Request;

extern McRpcClient mc_rpc_client;
extern Request mc_open_request;
extern s32 D_001AEE40[];
extern s32 mc_semaphore[];
extern s32 D_00167BF8[];
extern s32 func_00126BF0(s32 semaphore);
extern s32 func_00126BC0(s32 semaphore);
extern char *libc_strncpy(char *destination, const char *source, u32 length);
extern void func_00129CE0(const void *base, s32 bytes);
extern void mc_rpc_end_callback(void *argument);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

/* Sends memory card request 13 (list directory) for a path, filling up to `count` 64-byte
   entries in the buffer. Returns -210 for an empty path. Returns 0 once the request is sent,
   -100 if the server is not bound, -200 if another request holds the semaphore and -91 if the
   call fails. */
s32 mc_get_dir(s32 port, s32 slot, const char *path, s32 mode, s32 max_entries, void *buffer)
{
    if (mc_rpc_client.remoteServer == 0) {
        return -100;
    }
    if (func_00126BF0(mc_semaphore[0]) < 0) {
        return -200;
    }
    if (path == 0 || path[0] == 0) {
        func_00126BC0(mc_semaphore[0]);
        return -210;
    }
    mc_open_request.port = port;
    mc_open_request.slot = slot;
    mc_open_request.mode = mode;
    mc_open_request.count = max_entries;
    mc_open_request.buffer = buffer;
    libc_strncpy(mc_open_request.path, path, 0x3FF);
    mc_open_request.path[0x3FF] = 0;
    if (max_entries >= 0) {
        func_00129CE0(buffer, (s32)((u32)max_entries << 6));
    }
    if (sce_sif_call_rpc(&mc_rpc_client, 13, 1, &mc_open_request, 0x414,
                      D_001AEE40, 4, mc_rpc_end_callback, 0) != 0) {
        func_00126BC0(mc_semaphore[0]);
        return -91;
    }
    D_00167BF8[0] = 13;
    return 0;
}
