/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
extern u8 cdvd_scmd_rpc_client[];
extern s32 cd_scmd_reply_buffer[];
extern s32 cdvd_scmd_semaphore;
extern s32 cd_scmd_precheck(s32 command);
extern s32 signal_sema(s32 semaphore);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 send_size, void *receive, s32 receive_size,
                         void (*complete)(void *), void *argument);
/* Returns the disc drive's last error code (S command function 4), or -1 if it cannot be read. */
s32 sce_cd_get_error(void)
{
    s32 result;
    if (!cd_scmd_precheck(3))
        return -1;
    if (sce_sif_call_rpc(cdvd_scmd_rpc_client, 4, 0, 0, 0, cd_scmd_reply_buffer, 4, 0, 0) < 0) {
        signal_sema(cdvd_scmd_semaphore);
        return -1;
    }
    result = *(s32 *)((u32)cd_scmd_reply_buffer | 0x20000000u);
    signal_sema(cdvd_scmd_semaphore);
    return result;
}
