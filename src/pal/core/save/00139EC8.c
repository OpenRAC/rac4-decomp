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
extern s32 mc_semaphore[];
extern s32 mc_done_semaphore[];
extern s32 func_00126BE0(s32 semaphore);
extern s32 func_00126BC0(s32 semaphore);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

extern char D_00194F20[], D_00194F30[], D_00194F48[], D_00194F60[], D_00194F88[];
extern s32 func_00126BA0(void *);
extern void func_00126BB0(s32);
extern void mc_sync(s32, s32, s32);
extern void func_00129D90(s32);
extern s32 func_0012A538(void *, s32, s32);
extern void kprintf(char *, ...);

/* Initializes the memory card library: creates its semaphores, binds the card RPC server
   (0x80000400) and checks the server's versions. Returns the server's result or a negative
   error. */
s32 func_00139EC8__pal(void)
{
    s32 bind_tries = 0;
    s32 delay;
    s32 result;
    struct {
        s32 status, maximum, initial, wait, attribute;
        char *option;
    } sema_params;

    if (mc_semaphore[0] < 0) {
        sema_params.initial = 1;
        sema_params.maximum = 1;
        sema_params.option = D_00194F20;
        mc_semaphore[0] = func_00126BA0(&sema_params);
        if (mc_semaphore[0] == -1)
            return -101;
        sema_params.maximum = 1;
        sema_params.initial = 0;
        sema_params.option = D_00194F30;
        mc_done_semaphore[0] = func_00126BA0(&sema_params);
        if (mc_done_semaphore[0] == -1) {
            func_00126BB0(mc_semaphore[0]);
            mc_semaphore[0] = -1;
            return -101;
        }
    }
    mc_sync(0, 0, 0);
    func_00126BE0(mc_semaphore[0]);
    func_00129D90(0);

    /* A failed bind stops here. Only a missing server is retried. */
    for (;;) {
        if (func_0012A538(&mc_rpc_client, 0x80000400, 0) < 0) {
            kprintf(D_00194F48);
            for (;;) {
            }
        }
        if (mc_rpc_client.remoteServer != 0)
            break;
        delay = 0x100000;
        while (--delay) {
        }
        if (++bind_tries >= 512) {
            kprintf(D_00194F48);
            return -91;
        }
    }

    /* Query the two server versions before accepting the client. */
    result = sce_sif_call_rpc(&mc_rpc_client, 0xFE, 0, D_001AD980, 0x30, D_001AEEC0, 12, 0, 0);
    func_00126BC0(mc_semaphore[0]);
    if (result < 0) {
        mc_rpc_client.remoteServer = 0;
        return -91;
    }
    if (D_001AEEC0[1] < 0x20A) {
        kprintf(D_00194F60);
        mc_rpc_client.remoteServer = 0;
        return -120;
    }
    if (D_001AEEC0[2] < 0x20E) {
        kprintf(D_00194F88);
        mc_rpc_client.remoteServer = 0;
        return -121;
    }
    return D_001AEEC0[0];
}
