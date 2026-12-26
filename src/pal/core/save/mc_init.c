/* cflags: @ee29 -O2 -G0 */
#include "common.h"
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
extern s32 mc_done_semaphore[];
extern s32 wait_sema(s32 semaphore);
extern s32 signal_sema(s32 semaphore);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

extern char str_sce_mc_sema_regs[], str_sce_mc_sema_timer[], str_bind_error_libmc[], str_libmc_too_old_release_of_mcserv[], str_libmc_too_old_release_of_mcman[];
extern s32 create_sema(void *);
extern void delete_sema(s32);
extern void mc_sync(s32, s32, s32);
extern void sif_rpc_init(s32);
extern s32 sif_rpc_bind(void *, s32, s32);
extern void kprintf(char *, ...);

/* Initializes the memory card library: creates its semaphores, binds the card RPC server
   (0x80000400) and checks the server's versions. Returns the server's result or a negative
   error. */
s32 mc_init(void)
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
        sema_params.option = str_sce_mc_sema_regs;
        mc_semaphore[0] = create_sema(&sema_params);
        if (mc_semaphore[0] == -1)
            return -101;
        sema_params.maximum = 1;
        sema_params.initial = 0;
        sema_params.option = str_sce_mc_sema_timer;
        mc_done_semaphore[0] = create_sema(&sema_params);
        if (mc_done_semaphore[0] == -1) {
            delete_sema(mc_semaphore[0]);
            mc_semaphore[0] = -1;
            return -101;
        }
    }
    mc_sync(0, 0, 0);
    wait_sema(mc_semaphore[0]);
    sif_rpc_init(0);

    /* A failed bind stops here. Only a missing server is retried. */
    for (;;) {
        if (sif_rpc_bind(&mc_rpc_client, 0x80000400, 0) < 0) {
            kprintf(str_bind_error_libmc);
            for (;;) {
            }
        }
        if (mc_rpc_client.remoteServer != 0)
            break;
        delay = 0x100000;
        while (--delay) {
        }
        if (++bind_tries >= 512) {
            kprintf(str_bind_error_libmc);
            return -91;
        }
    }

    /* Query the two server versions before accepting the client. */
    result = sce_sif_call_rpc(&mc_rpc_client, 0xFE, 0, mc_rpc_send_buffer, 0x30, mc_rpc_reply_buffer, 12, 0, 0);
    signal_sema(mc_semaphore[0]);
    if (result < 0) {
        mc_rpc_client.remoteServer = 0;
        return -91;
    }
    if (mc_rpc_reply_buffer[1] < 0x20A) {
        kprintf(str_libmc_too_old_release_of_mcserv);
        mc_rpc_client.remoteServer = 0;
        return -120;
    }
    if (mc_rpc_reply_buffer[2] < 0x20E) {
        kprintf(str_libmc_too_old_release_of_mcman);
        mc_rpc_client.remoteServer = 0;
        return -121;
    }
    return mc_rpc_reply_buffer[0];
}
