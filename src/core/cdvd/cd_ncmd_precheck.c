/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012AEA8 (NTSC-U func_0012AEA8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* libcdvd: init-style RPC bind under the sema (`cdvd_ncmd_semaphore`); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 server; } RpcClient;

extern void cd_create_semaphores(void);
extern s32 poll_sema(s32);
extern s32 signal_sema(s32);
extern void kprintf();
extern s32 sce_cd_sync_s(s32);
extern void sif_rpc_init(s32);
extern s32 sif_rpc_bind(void *, s32, s32);
extern volatile s32 cdvd_ncmd_semaphore;
extern s32 cdvd_debug_level;
extern s32 cd_ncmd_current_command;
extern s32 cdvd_ncmd_bind_state;
extern RpcClient cdvd_ncmd_rpc_client;
extern char str_ncmd_fail_sema_cur_cmd_keep[];
extern char str_libcdvd_bind_err_n_cmd[];

/* Prepares a disc N command: takes the N command semaphore without blocking, checks no command
   is running and binds the RPC server (0x80000595) if needed. Returns 1 when the command may be
   sent. */
s32 cd_ncmd_precheck(s32 command) {
    cd_create_semaphores();
    if (cdvd_ncmd_semaphore != poll_sema(cdvd_ncmd_semaphore)) {
        if (cdvd_debug_level > 0) {
            kprintf(str_ncmd_fail_sema_cur_cmd_keep, command, cd_ncmd_current_command);
        }
        return 0;
    }
    cd_ncmd_current_command = command;
    if (sce_cd_sync_s(1) != 0) {
        signal_sema(cdvd_ncmd_semaphore);
        return 0;
    }
    sif_rpc_init(0);
    if (cdvd_ncmd_bind_state < 0) {
        while (1) {
            s32 i;
            if (sif_rpc_bind(&cdvd_ncmd_rpc_client, 0x80000595, 0) < 0) {
                if (cdvd_debug_level > 0) {
                    kprintf(str_libcdvd_bind_err_n_cmd);
                }
                i = 0x100000;
                while (--i != -1) {
                }
            } else if (cdvd_ncmd_rpc_client.server != 0) {
                cdvd_ncmd_bind_state = 0;
                break;
            } else {
                i = 0x100000;
                while (--i != -1) {
                }
            }
        }
    }
    return 1;
}
