/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0018EAE0. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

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

extern VoiceRpc *headset_rpc_buffer_pal;
extern s32 headset_sema_pal;
extern u8 D_001B9380[];
extern s32 libc_printf(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 wait_sema(s32);
extern s32 signal_sema(s32);
extern const char str_lg_aud_open_invalid_parameter_device[];
extern const char str_lg_aud_open_invalid_parameter_openparam[];
extern const char str_lg_aud_open_invalid_parameter_openparam_2[];
extern const char str_lg_aud_open_rpc_call_failed[];

/* Opens device with the stream formats in config, writes the returned handle and returns the
   device status or an RPC error. */
s32 headset_open_stream(s32 device, VoiceStreamConfig *config, s32 *handle) {
    s32 result;

    if (headset_sema_pal == -1) {
        return 0x8000000A;
    }
    if (!handle) {
        libc_printf(str_lg_aud_open_invalid_parameter_device);
        return 0x80000004;
    }
    if (!config) {
        libc_printf(str_lg_aud_open_invalid_parameter_openparam);
        return 0x80000004;
    }
    if (!config->mode) {
        libc_printf(str_lg_aud_open_invalid_parameter_openparam_2);
        return 0x80000004;
    }
    wait_sema(headset_sema_pal);
    headset_rpc_buffer_pal->device = device;
    headset_rpc_buffer_pal->payload.config = *config;
    if (sce_sif_call_rpc(D_001B9380, 2, 0, headset_rpc_buffer_pal, 48, headset_rpc_buffer_pal, 32, 0, 0) == 0) {
        result = headset_rpc_buffer_pal->result;
        *handle = headset_rpc_buffer_pal->handle;
        signal_sema(headset_sema_pal);
        return result;
    }
    libc_printf(str_lg_aud_open_rpc_call_failed);
    signal_sema(headset_sema_pal);
    return 0x80000000;
}
