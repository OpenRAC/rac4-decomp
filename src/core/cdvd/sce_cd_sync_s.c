/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012B098 (NTSC-U func_0012B098, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 cdvd_debug_level;
extern s32 cdvd_busy;
/* RPC bind state, shared with the initialization routine. */
typedef struct { u8 pad0[0x24]; s32 result; } RpcState_137448;
extern RpcState_137448 cdvd_ncmd_rpc_client;
extern s32 kprintf();
extern u8 str_n_cmd_wait[];
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 kernel_delay_thread(s32);
/* Waits for or polls the running N command. With mode 0 it blocks until done and returns 0;
   otherwise returns 1 while busy. */
s32 sce_cd_sync_s(s32 mode) {
    if (mode == 0) {
        if (cdvd_debug_level > 0) {
            kprintf(str_n_cmd_wait);
        }
        while (cdvd_busy != 0 || sce_sif_check_stat_rpc(&cdvd_ncmd_rpc_client) != 0) {
            kernel_delay_thread(0xFA0);
        }
        return 0;
    }
    if (cdvd_busy != 0 || sce_sif_check_stat_rpc(&cdvd_ncmd_rpc_client) != 0) {
        return 1;
    }
    return 0;
}
