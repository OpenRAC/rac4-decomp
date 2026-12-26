/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012AEA8 (NTSC-U func_0012AEA8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* libcdvd: init-style RPC bind under the sema (`cdvd_scmd_semaphore`); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 server; } RpcClient;

extern void cd_create_semaphores(void);
extern s32 poll_sema(s32);
extern s32 signal_sema(s32);
extern void kprintf();
extern s32 cd_scmd_sync(s32);
extern void sif_rpc_init(s32);
extern s32 sif_rpc_bind(void *, s32, s32);
extern volatile s32 cdvd_scmd_semaphore;
extern s32 cdvd_debug_level;
extern s32 cd_scmd_current_command;
extern s32 cdvd_scmd_bind_state;
extern RpcClient cdvd_scmd_rpc_client;
extern char str_scmd_fail_sema_cur_cmd_keep[];
extern char str_libcdvd_bind_err_s_cmd[];

/* Prepares a disc S command: takes the S command semaphore without blocking, checks no command
   is running and binds the RPC server (0x80000593) if needed. Returns 1 when the command may be
   sent. */
s32 cd_scmd_precheck(s32 command) {
    cd_create_semaphores();
    if (cdvd_scmd_semaphore != poll_sema(cdvd_scmd_semaphore)) {
        if (cdvd_debug_level > 0) {
            kprintf(str_scmd_fail_sema_cur_cmd_keep, command, cd_scmd_current_command);
        }
        return 0;
    }
    cd_scmd_current_command = command;
    if (cd_scmd_sync(1) != 0) {
        signal_sema(cdvd_scmd_semaphore);
        return 0;
    }
    sif_rpc_init(0);
    if (cdvd_scmd_bind_state < 0) {
        while (1) {
            s32 i;
            if (sif_rpc_bind(&cdvd_scmd_rpc_client, 0x80000593, 0) < 0) {
                if (cdvd_debug_level > 0) {
                    kprintf(str_libcdvd_bind_err_s_cmd);
                }
                i = 0x100000;
                while (--i != -1) {
                }
            } else if (cdvd_scmd_rpc_client.server != 0) {
                cdvd_scmd_bind_state = 0;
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
