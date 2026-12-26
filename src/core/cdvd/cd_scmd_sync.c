/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012B138 (NTSC-U func_0012B138, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 cdvd_debug_level[];
extern u8 cdvd_scmd_rpc_client[];
extern char str_s_cmd_wait[];
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 kernel_delay_thread(s32);
extern void kprintf(const char *, ...);

/* Waits for or polls the running S command. With mode 0 it blocks until done and returns 0;
   otherwise returns the busy state. */
s32 cd_scmd_sync(s32 mode) {
    if (mode == 0) {
        if (cdvd_debug_level[0] > 0) {
            kprintf(str_s_cmd_wait);
        }
        while (sce_sif_check_stat_rpc(cdvd_scmd_rpc_client) != 0) {
            kernel_delay_thread(0xFA0);
        }
        return 0;
    }
    return sce_sif_check_stat_rpc(cdvd_scmd_rpc_client);
}
