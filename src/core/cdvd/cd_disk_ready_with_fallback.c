/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012B800 (NTSC-U func_0012B800, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    int server;
    u8 pad28[0x40 - 0x28];
} RpcClient;
extern int cdvd_debug_level;
extern volatile int cdvd_disk_ready_semaphore;
extern int cdvd_old_disk_ready_used;
extern int cdvd_disk_ready_bind_state;
extern char str_libcdvd_bind_err_cd_disk_ready[];
extern char str_disk_ready_ended[];
extern char str_new_disk_ready_call[];
extern RpcClient cdvd_disk_ready_rpc_client;
extern int cdvd_disk_ready_mode;
extern int cd_disk_ready_reply[];
extern int kprintf();
extern int signal_sema();
extern int poll_sema();
extern int sif_rpc_init();
extern void sif_write_back_dcache();
extern int cd_create_semaphores();
extern int sce_cd_disk_ready();
extern int disable_interrupts();
extern int enable_interrupts();
extern s32 sif_rpc_bind(void *, s32, s32);
extern s32 sce_sif_call_rpc();

/* Disk-ready check through RPC server 0x8000059C; if that server does not bind after several
   tries it uses `sce_cd_disk_ready` instead. */
int cd_disk_ready_with_fallback(int mode)
{
    int bind_tries;
    int delay;
    int result;
    int k;

    if (cdvd_debug_level > 0) {
        kprintf(str_new_disk_ready_call);
    }
    cd_create_semaphores();
    if (cdvd_disk_ready_semaphore != poll_sema(cdvd_disk_ready_semaphore)) {
        return mode != 8 ? 6 : -1;
    }
    sif_rpc_init(0);
    bind_tries = 0;
    if (cdvd_disk_ready_bind_state < 0) {
        for (;;) {
    L1:
        if (sif_rpc_bind(&cdvd_disk_ready_rpc_client, 0x8000059C, 0) < 0) {
            if (cdvd_debug_level > 0) {
                kprintf(str_libcdvd_bind_err_cd_disk_ready);
            }
            delay = 0x100000;
            while (delay--) {
            }
            goto L1;
        }
        if (cdvd_disk_ready_rpc_client.server != 0) {
            cdvd_disk_ready_bind_state = 0;
            break;
        }
        if (bind_tries > 16) {
            signal_sema(cdvd_disk_ready_semaphore);
            return sce_cd_disk_ready(mode);
        }
        k = bind_tries + 1;
        delay = 0x100000;
        while (delay--) {
        }
        bind_tries = k;
        }
    }
    result = disable_interrupts();
    cdvd_old_disk_ready_used = 0;
    if (result) {
        enable_interrupts();
    }
    cdvd_disk_ready_mode = mode;
    sif_write_back_dcache(&cdvd_disk_ready_mode, 4);
    if (sce_sif_call_rpc(&cdvd_disk_ready_rpc_client, 0, 0, &cdvd_disk_ready_mode, 4, cd_disk_ready_reply, 4, 0, 0) < 0) {
        signal_sema(cdvd_disk_ready_semaphore);
        return mode != 8 ? 6 : -1;
    }
    if (cdvd_debug_level > 0) {
        kprintf(str_disk_ready_ended);
    }
    result = *(int *)((u32)cd_disk_ready_reply | 0x20000000);
    signal_sema(cdvd_disk_ready_semaphore);
    return result;
}
