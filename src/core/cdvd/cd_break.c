/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern int signal_sema();
extern volatile s32 cdvd_scmd_semaphore; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile s32 cd_running_ncmd; /* volatile: the disc callbacks, from the SIF interrupt */
extern s32 cd_scmd_reply_buffer[];
extern u8 cdvd_scmd_rpc_client[];
extern s32 cd_scmd_precheck(s32);
extern s32 signal_sema(s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* mp_sce_cd_break: Request cancellation of the drive operation with special command 0x16.
 * Return the drive reply or zero on failure. */
s32 cd_break(void) {
    s32 *reply;
    s32 result;

    if (cd_scmd_precheck(0x1E) == 0)
        return 0;
    reply = cd_scmd_reply_buffer;
    cd_running_ncmd = 8;
    if (sce_sif_call_rpc(cdvd_scmd_rpc_client, 0x16, 0, 0, 0, reply, 4, 0, 0) < 0) {
        signal_sema(cdvd_scmd_semaphore);
        cd_running_ncmd = 0;
        return 0;
    }
    cd_running_ncmd = 0;
    result = *(s32 *)((u32)reply | 0x20000000);
    signal_sema(cdvd_scmd_semaphore);
    return result;
}
