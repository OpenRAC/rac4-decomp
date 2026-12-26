/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
extern u8 cdvd_ncmd_rpc_client[];
extern s32 cd_disk_ready_result[];
extern s32 cdvd_ncmd_semaphore;
extern s32 cd_ncmd_precheck(s32 command);
extern s32 signal_sema(s32 semaphore);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 send_size, void *receive, s32 receive_size,
                         void (*complete)(void *), void *argument);
/* Asks the disc server whether the drive is ready (function 14). Returns the reply, or 0 if the
   command cannot be sent. */
s32 cd_ncmd_disk_ready(void)
{
    s32 result;
    if (!cd_ncmd_precheck(2))
        return 0;
    if (sce_sif_call_rpc(cdvd_ncmd_rpc_client, 14, 0, 0, 0, cd_disk_ready_result, 4, 0, 0) < 0) {
        signal_sema(cdvd_ncmd_semaphore);
        return 0;
    }
    result = *(s32 *)((u32)cd_disk_ready_result | 0x20000000u);
    signal_sema(cdvd_ncmd_semaphore);
    return result;
}
