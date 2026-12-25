/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
extern u8 cdvd_scmd_rpc_client[];
extern s32 D_001671C0[];
extern s32 cdvd_scmd_semaphore;
extern s32 cd_scmd_precheck(s32 command);
extern s32 func_00126BC0(s32 semaphore);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 send_size, void *receive, s32 receive_size,
                         void (*complete)(void *), void *argument);
/* Sends S command function 33, stores the second reply word through output and returns the
   first; returns 0 on failure. */
s32 func_00138100(s32 *output)
{
    s32 result;
    if (!cd_scmd_precheck(33))
        return 0;
    if (sce_sif_call_rpc(cdvd_scmd_rpc_client, 33, 0, 0, 0, D_001671C0, 8, 0, 0) < 0) {
        func_00126BC0(cdvd_scmd_semaphore);
        return 0;
    }
    *output = *(s32 *)(((u32)D_001671C0 + 4u) | 0x20000000u);
    result = *(s32 *)((u32)D_001671C0 | 0x20000000u);
    func_00126BC0(cdvd_scmd_semaphore);
    return result;
}
