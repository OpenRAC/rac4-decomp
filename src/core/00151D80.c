/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0018EAE0. */
#include "common.h"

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

extern VoiceRpc *D_0016F8DC;
extern s32 D_0016F8E4;
extern u8 D_001B9300[];
extern s32 func_0011D5D8(const char *, ...);
extern s32 func_0012A718(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern const char D_001A3DE0[];
extern const char D_001A3E08[];
extern const char D_001A3E38[];
extern const char D_001A3E68[];

s32 func_00151D80(s32 device, VoiceStreamConfig *config, s32 *handle) {
    s32 result;

    if (D_0016F8E4 == -1) {
        return 0x8000000A;
    }
    if (!handle) {
        func_0011D5D8(D_001A3DE0);
        return 0x80000004;
    }
    if (!config) {
        func_0011D5D8(D_001A3E08);
        return 0x80000004;
    }
    if (!config->mode) {
        func_0011D5D8(D_001A3E38);
        return 0x80000004;
    }
    func_00126BE0(D_0016F8E4);
    D_0016F8DC->device = device;
    D_0016F8DC->payload.config = *config;
    if (func_0012A718(D_001B9300, 2, 0, D_0016F8DC, 48, D_0016F8DC, 32, 0, 0) == 0) {
        result = D_0016F8DC->result;
        *handle = D_0016F8DC->handle;
        func_00126BC0(D_0016F8E4);
        return result;
    }
    func_0011D5D8(D_001A3E68);
    func_00126BC0(D_0016F8E4);
    return 0x80000000;
}
