/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012E7A8 (NTSC-U func_0012E7A8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    s32 server;
} McRpcClient;

typedef struct {
    s32 port;
    s32 slot;
    s32 f8;
    u8 padC[0x14 - 0xC];
    char path[0x400];
} McPathRequest;

extern McRpcClient mc_rpc_client;
extern McPathRequest mc_open_request;
extern u8 mc_rpc_reply_buffer[];
extern s32 mc_semaphore;
extern s32 mc_current_command[];
extern s32 poll_sema(s32);
extern s32 signal_sema(s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 sce_sif_call_rpc();
extern void mc_rpc_end_callback();

/* Sends memory card request 15 (delete) for a path on a port and slot. Returns -210 for an empty
   path. Returns 0 once the request is sent, -100 if the server is not bound, -200 if another
   request holds the semaphore and -91 if the call fails. */
s32 mc_delete(s32 port, s32 slot, char *path)
{
    if (mc_rpc_client.server == 0) {
        return -100;
    }
    if (poll_sema(mc_semaphore) < 0) {
        return -200;
    }
    if (path == 0 || *path == 0) {
        signal_sema(mc_semaphore);
        return -210;
    }
    libc_strncpy(mc_open_request.path, path, 0x3FF);
    mc_open_request.port = port;
    mc_open_request.slot = slot;
    mc_open_request.path[0x3FF] = 0;
    mc_open_request.f8 = 0;
    if (sce_sif_call_rpc(&mc_rpc_client, 0xF, 1, &mc_open_request, 0x414, mc_rpc_reply_buffer, 4, mc_rpc_end_callback, 0) != 0) {
        signal_sema(mc_semaphore);
        return -91;
    }
    mc_current_command[0] = 0xF;
    return 0;
}
