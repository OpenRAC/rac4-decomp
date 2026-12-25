/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0018EAE0. */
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

extern VoiceRpc *headset_rpc_buffer;
extern s32 headset_sema;
extern u8 headset_rpc_client[];
extern s32 libc_printf(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern const char D_001A3DE0[];
extern const char D_001A3E08[];
extern const char D_001A3E38[];
extern const char D_001A3E68[];

/* Opens device with the stream formats in config, writes the returned handle and returns the
   device status or an RPC error. */
s32 headset_open_stream(s32 device, VoiceStreamConfig *config, s32 *handle) {
    s32 result;

    if (headset_sema == -1) {
        return 0x8000000A;
    }
    if (!handle) {
        libc_printf(D_001A3DE0);
        return 0x80000004;
    }
    if (!config) {
        libc_printf(D_001A3E08);
        return 0x80000004;
    }
    if (!config->mode) {
        libc_printf(D_001A3E38);
        return 0x80000004;
    }
    func_00126BE0(headset_sema);
    headset_rpc_buffer->device = device;
    headset_rpc_buffer->payload.config = *config;
    if (sce_sif_call_rpc(headset_rpc_client, 2, 0, headset_rpc_buffer, 48, headset_rpc_buffer, 32, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        *handle = headset_rpc_buffer->handle;
        func_00126BC0(headset_sema);
        return result;
    }
    libc_printf(D_001A3E68);
    func_00126BC0(headset_sema);
    return 0x80000000;
}
