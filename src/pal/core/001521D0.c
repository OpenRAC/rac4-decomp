/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0018EF30. */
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

typedef struct {
    void *data;
    s32 *out;
    s32 status;
} VoiceEvent;

extern VoiceRpc *D_0016F95C;
extern s32 D_0016F964;
extern u8 D_001B9380[];
extern s32 func_00126BE0(s32);
extern s32 func_0011D5D8(const char *, ...);
extern s32 func_0012A718(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 D_0016F954;
extern VoiceEvent D_001B9530;
extern s32 func_0012A918(void *);
extern void func_00152E58(VoiceEvent *);
extern const char D_001A4280[];
extern const char D_001A42A8[];
extern const char D_001A42D8[];
extern const char D_001A4318[];

s32 func_001521D0__pal(s32 handle, s32 direction, void *data, s32 *size) {
    if (D_0016F964 == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011D5D8(D_001A4280);
        return 0x80000004;
    }
    if (!size || *size > D_0016F954) {
        func_0011D5D8(D_001A42A8);
        return 0x80000004;
    }
    if (func_0012A918(D_001B9380)) {
        func_0011D5D8(D_001A42D8);
        return 0x80000008;
    }
    func_00126BE0(D_0016F964);
    D_0016F95C->handle = handle;
    D_0016F95C->payload.size = *size;
    D_0016F95C->direction = direction;
    D_001B9530.data = data;
    D_001B9530.out = size;

    if (func_0012A718(D_001B9380, 8, 1, D_0016F95C, 48,
                      D_0016F95C, ((*size + 63) >> 4) << 4, func_00152E58, &D_001B9530)) {
        *size = 0;
        func_0011D5D8(D_001A4318);
        return 0x80000000;
    }
    return 0;
}
