/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 bytes[8];
} Payload;

typedef struct {
    s32 status;
    Payload data;
    u32 reserved;
} Reply;

extern Reply D_00167240;
extern u8 cdvd_scmd_rpc_client[];
extern s32 cdvd_scmd_semaphore;
extern s32 cd_scmd_precheck(s32 command);
extern s32 func_00126BC0(s32 semaphore);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

/* Sends S command function 1, copies 8 bytes of reply data to output and returns the reply
   status, or 0 on failure. The data is probably the console clock. */
s32 func_00138290__pal(void *output)
{
    s32 result;

    if (!cd_scmd_precheck(15))
        return 0;
    if (sce_sif_call_rpc(cdvd_scmd_rpc_client, 1, 0, NULL, 0, &D_00167240, sizeof(Reply), NULL, NULL) < 0) {
        func_00126BC0(cdvd_scmd_semaphore);
        return 0;
    }
    /* The reply is read through the EE's uncached alias. */
    *(Payload *)output = *(Payload *)((u32)&D_00167240.data | 0x20000000);
    result = *(s32 *)((u32)&D_00167240.status | 0x20000000);
    func_00126BC0(cdvd_scmd_semaphore);
    return result;
}
