/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012B5E8 (NTSC-U func_0012B5E8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* libcdvd: mode command over the CD RPC (sema, bind loop, uncached reply); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 server; } RpcClient;

extern s32 cd_scmd_sync(s32);
extern void sif_rpc_init(s32);
extern s32 sif_rpc_bind(void *, s32, s32);
extern void kprintf();
extern void sif_write_back_dcache();
extern s32 sce_sif_call_rpc();
extern s32 disable_interrupts(void);
extern void enable_interrupts(void);
extern void cd_create_semaphores(void);
extern s32 poll_sema(s32);
extern s32 signal_sema(s32);
extern s32 cdvd_debug_level;
extern volatile s32 cdvd_scmd_semaphore;
extern s32 cdvd_old_disk_ready_used;
extern s32 cdvd_disk_ready_bind_state;
extern RpcClient cdvd_disk_ready_rpc_client;
extern s32 cdvd_disk_ready_mode;
extern s32 cd_scmd_reply_buffer[];
extern char str_old_disk_ready_call[];
extern char str_libcdvd_bind_err_cd_disk_ready[];
extern char str_disk_ready_ended[];

/* Asks the disc server (0x8000059A) whether the drive is ready, passing the mode. Returns the
   reply, or a busy code (6, or -1 for mode 8) if the request cannot be made. */
s32 sce_cd_disk_ready(s32 mode) {
    s32 interrupts_were_on;
    s32 result;

    if (cdvd_debug_level > 0) {
        kprintf(str_old_disk_ready_call);
    }
    interrupts_were_on = disable_interrupts();
    cdvd_old_disk_ready_used = 1;
    if (interrupts_were_on) {
        enable_interrupts();
    }
    cd_create_semaphores();
    if (cdvd_scmd_semaphore != poll_sema(cdvd_scmd_semaphore)) {
        return 6;
    }
    if (cd_scmd_sync(1) != 0) {
        signal_sema(cdvd_scmd_semaphore);
        return mode != 8 ? 6 : -1;
    }
    sif_rpc_init(0);
    if (cdvd_disk_ready_bind_state < 0) {
        while (1) {
            s32 i;
            if (sif_rpc_bind(&cdvd_disk_ready_rpc_client, 0x8000059A, 0) < 0) {
                if (cdvd_debug_level > 0) {
                    kprintf(str_libcdvd_bind_err_cd_disk_ready);
                }
                i = 0x100000;
                while (--i != -1) {
                }
            } else if (cdvd_disk_ready_rpc_client.server != 0) {
                cdvd_disk_ready_bind_state = 0;
                break;
            } else {
                i = 0x100000;
                while (--i != -1) {
                }
            }
        }
    }
    cdvd_disk_ready_mode = mode;
    sif_write_back_dcache(&cdvd_disk_ready_mode, 4);
    if (sce_sif_call_rpc(&cdvd_disk_ready_rpc_client, 0, 0, &cdvd_disk_ready_mode, 4, cd_scmd_reply_buffer, 4, 0, 0) < 0) {
        signal_sema(cdvd_scmd_semaphore);
        return mode != 8 ? 6 : -1;
    }
    if (cdvd_debug_level > 0) {
        kprintf(str_disk_ready_ended);
    }
    result = *(s32 *)((u32)cd_scmd_reply_buffer | 0x20000000);
    signal_sema(cdvd_scmd_semaphore);
    return result;
}
