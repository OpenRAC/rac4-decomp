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

extern Reply cd_scmd_reply_buffer;
extern u8 cdvd_scmd_rpc_client[];
extern s32 cdvd_scmd_semaphore;
extern s32 cd_scmd_precheck(s32 command);
extern s32 signal_sema(s32 semaphore);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

extern s32 cd_media_mode_payload;
extern s32 cd_media_mode_command_number, cd_media_mode_send_size, cd_media_mode_reply_size;
extern void sif_write_back_dcache(const void *buffer, s32 length);

/* Sends one word with an S command whose function number and sizes come from globals, and
   returns the reply status, or 0 on failure. */
s32 cd_set_media_mode(s32 value)
{
    s32 *payload = &cd_media_mode_payload;
    s32 result;

    if (!cd_scmd_precheck(0x22))
        return 0;
    *payload = value;
    sif_write_back_dcache(payload, sizeof(cd_media_mode_payload));
    if (sce_sif_call_rpc(cdvd_scmd_rpc_client, cd_media_mode_command_number, 0,
                      payload, cd_media_mode_send_size, &cd_scmd_reply_buffer, cd_media_mode_reply_size,
                      NULL, NULL) < 0) {
        signal_sema(cdvd_scmd_semaphore);
        return 0;
    }
    /* Read the reply through its uncached alias. */
    result = *(s32 *)((u32)&cd_scmd_reply_buffer.status | 0x20000000);
    signal_sema(cdvd_scmd_semaphore);
    return result;
}
