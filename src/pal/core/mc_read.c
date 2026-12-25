/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Client {
    u8 prefix[0x24];
    u32 remoteServer;
} Client;

extern Client mc_rpc_client;
extern s32 D_001AD980[];
extern s32 D_001AEEC0[];
extern u8 D_001ADE00[];
extern void func_00129CE0(const void *base, s32 bytes);
extern s32 mc_semaphore[];
extern s32 D_00167C78[];
extern s32 func_00126BF0(s32 semaphore);
extern s32 func_00126BC0(s32 semaphore);
extern void mc_read_complete(void *argument);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

s32 mc_read(s32 descriptor, void *buffer, s32 bytes)
{
    if (mc_rpc_client.remoteServer == 0) {
        return -100;
    }
    if (func_00126BF0(mc_semaphore[0]) < 0) {
        return -200;
    }
    D_001AD980[0] = descriptor;
    D_001AD980[6] = (s32)buffer;
    D_001AD980[3] = bytes;
    D_001AD980[7] = (s32)D_001ADE00;
    func_00129CE0(buffer, bytes);
    func_00129CE0(D_001ADE00, 0xC0);
    if (sce_sif_call_rpc(&mc_rpc_client, 5, 1, D_001AD980, 0x30,
                      D_001AEEC0, 4, mc_read_complete, D_001ADE00) != 0) {
        func_00126BC0(mc_semaphore[0]);
        return -91;
    }
    D_00167C78[0] = 5;
    return 0;
}
