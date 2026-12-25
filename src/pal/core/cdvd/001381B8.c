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

extern s32 D_00167680;
extern s32 D_00167BE8, D_00167BEC, D_00167BF0;
extern void func_00129CE0(const void *buffer, s32 length);

/* Sends one word with an S command whose function number and sizes come from globals, and
   returns the reply status, or 0 on failure. */
s32 func_001381B8__pal(s32 value)
{
    s32 *payload = &D_00167680;
    s32 result;

    if (!cd_scmd_precheck(0x22))
        return 0;
    *payload = value;
    func_00129CE0(payload, sizeof(D_00167680));
    if (sce_sif_call_rpc(cdvd_scmd_rpc_client, D_00167BE8, 0,
                      payload, D_00167BEC, &D_00167240, D_00167BF0,
                      NULL, NULL) < 0) {
        func_00126BC0(cdvd_scmd_semaphore);
        return 0;
    }
    /* Read the reply through its uncached alias. */
    result = *(s32 *)((u32)&D_00167240.status | 0x20000000);
    func_00126BC0(cdvd_scmd_semaphore);
    return result;
}
