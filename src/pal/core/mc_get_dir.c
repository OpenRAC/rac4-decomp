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
extern Request D_001AD9B0;
extern s32 D_001AEEC0[];
extern s32 mc_semaphore[];
extern s32 D_00167C78[];
extern s32 func_00126BF0(s32 semaphore);
extern s32 func_00126BC0(s32 semaphore);
extern char *libc_strncpy(char *destination, const char *source, u32 length);
extern void func_00129CE0(const void *base, s32 bytes);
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
    if (func_00126BF0(mc_semaphore[0]) < 0) {
        return -200;
    }
    if (path == 0 || path[0] == 0) {
        func_00126BC0(mc_semaphore[0]);
        return -210;
    }
    D_001AD9B0.port = port;
    D_001AD9B0.slot = slot;
    D_001AD9B0.mode = mode;
    D_001AD9B0.count = count;
    D_001AD9B0.buffer = buffer;
    libc_strncpy(D_001AD9B0.path, path, 0x3FF);
    D_001AD9B0.path[0x3FF] = 0;
    if (count >= 0) {
        func_00129CE0(buffer, (s32)((u32)count << 6));
    }
    if (sce_sif_call_rpc(&mc_rpc_client, 13, 1, &D_001AD9B0, 0x414,
                      D_001AEEC0, 4, mc_rpc_end_callback, 0) != 0) {
        func_00126BC0(mc_semaphore[0]);
        return -91;
    }
    D_00167C78[0] = 13;
    return 0;
}
