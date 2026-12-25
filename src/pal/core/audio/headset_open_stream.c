/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0018EAE0. */
#include "common.h"
#include "names/pal/core.h"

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

extern VoiceRpc *D_0016F95C;
extern s32 D_0016F964;
extern u8 D_001B9380[];
extern s32 libc_printf(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern const char D_001A3E60[];
extern const char D_001A3E88[];
extern const char D_001A3EB8[];
extern const char D_001A3EE8[];

/* Opens device with the stream formats in config, writes the returned handle and returns the
   device status or an RPC error. */
s32 headset_open_stream(s32 device, VoiceStreamConfig *config, s32 *handle) {
    s32 result;

    if (D_0016F964 == -1) {
        return 0x8000000A;
    }
    if (!handle) {
        libc_printf(D_001A3E60);
        return 0x80000004;
    }
    if (!config) {
        libc_printf(D_001A3E88);
        return 0x80000004;
    }
    if (!config->mode) {
        libc_printf(D_001A3EB8);
        return 0x80000004;
    }
    func_00126BE0(D_0016F964);
    D_0016F95C->device = device;
    D_0016F95C->payload.config = *config;
    if (sce_sif_call_rpc(D_001B9380, 2, 0, D_0016F95C, 48, D_0016F95C, 32, 0, 0) == 0) {
        result = D_0016F95C->result;
        *handle = D_0016F95C->handle;
        func_00126BC0(D_0016F964);
        return result;
    }
    libc_printf(D_001A3EE8);
    func_00126BC0(D_0016F964);
    return 0x80000000;
}
