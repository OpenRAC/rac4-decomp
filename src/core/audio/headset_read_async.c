/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 channels;
    u8 bits;
    u16 rate;
    u16 bufferSize;
} VoiceFormat;
typedef struct {
    u8 mode;
    u8 pad;
    VoiceFormat input;
    VoiceFormat output;
} VoiceStreamConfig;
typedef struct {
    s32 words[83];
} VoiceDeviceInfo;
typedef union {
    VoiceStreamConfig config;
    VoiceDeviceInfo info;
    s32 size;
} VoicePayload;
typedef struct {
    s32 result;
    s32 reserved;
    s32 device;
    s32 handle;
    u8 channel;
    u8 level;
    u8 direction;
    u8 pad13[13];
    VoicePayload payload;
} VoiceRpc;
typedef struct {
    void *data;
    s32 *out;
    s32 status;
} VoiceEvent;
extern VoiceRpc *headset_rpc_buffer;
extern s32 headset_sema;
extern u8 headset_rpc_client[];
extern s32 wait_sema(s32);
extern s32 libc_printf(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 headset_max_transfer;
extern VoiceEvent headset_async_request;
extern s32 sce_sif_check_stat_rpc(void *);
extern void headset_read_done_callback(VoiceEvent *);
extern const char str_lg_aud_aread_invalid_parameter_dest[];
extern const char str_lg_aud_aread_invalid_parameter_size[];
extern const char str_lg_aud_aread_error_another_async[];
extern const char str_lg_aud_aread_rpc_call_failed[];

/* headset_read_async: Start a read from handle in direction into data. The completion handler
 * updates size and unlocks the buffer. Return 0 or an error. */
s32 headset_read_async(s32 handle, s32 direction, void *data, s32 *size)
{
    if (headset_sema == -1) {
        return 0x8000000A;
    }
    if (!data) {
        libc_printf(str_lg_aud_aread_invalid_parameter_dest);
        return 0x80000004;
    }
    if (!size || *size > headset_max_transfer) {
        libc_printf(str_lg_aud_aread_invalid_parameter_size);
        return 0x80000004;
    }
    if (sce_sif_check_stat_rpc(headset_rpc_client)) {
        libc_printf(str_lg_aud_aread_error_another_async);
        return 0x80000008;
    }
    wait_sema(headset_sema);
    headset_rpc_buffer->handle = handle;
    headset_rpc_buffer->payload.size = *size;
    headset_rpc_buffer->direction = direction;
    headset_async_request.data = data;
    headset_async_request.out = size;
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    /* The nonblocking call keeps the output pointers until completion. */
    if (sce_sif_call_rpc(headset_rpc_client, 8, 1, headset_rpc_buffer, 48,
                      headset_rpc_buffer, ((*size + 63) >> 4) << 4, headset_read_done_callback, &headset_async_request)) {
        *size = 0;
        libc_printf(str_lg_aud_aread_rpc_call_failed);
        return 0x80000000;
    }
    return 0;
}
