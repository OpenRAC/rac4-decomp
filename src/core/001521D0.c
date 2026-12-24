/* cflags: @ee296 -O2 -G0 */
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
extern VoiceRpc *D_0016F8DC;
extern s32 D_0016F8E4;
extern u8 D_001B9300[];
extern s32 func_00126BE0(s32);
extern s32 func_0011D5D8(const char *, ...);
extern s32 func_0012A718(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 D_0016F8D4;
extern VoiceEvent D_001B94B0;
extern s32 func_0012A918(void *);
extern void D_00152E58(VoiceEvent *);
extern const char D_001A4200[];
extern const char D_001A4228[];
extern const char D_001A4258[];
extern const char D_001A4298[];

/* headset_read_async: Start a read from handle in direction into data. The completion handler
 * updates size and unlocks the buffer. Return 0 or an error. */
s32 func_001521D0(s32 handle, s32 direction, void *data, s32 *size)
{
    if (D_0016F8E4 == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011D5D8(D_001A4200);
        return 0x80000004;
    }
    if (!size || *size > D_0016F8D4) {
        func_0011D5D8(D_001A4228);
        return 0x80000004;
    }
    if (func_0012A918(D_001B9300)) {
        func_0011D5D8(D_001A4258);
        return 0x80000008;
    }
    func_00126BE0(D_0016F8E4);
    D_0016F8DC->handle = handle;
    D_0016F8DC->payload.size = *size;
    D_0016F8DC->direction = direction;
    D_001B94B0.data = data;
    D_001B94B0.out = size;
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    /* The nonblocking call keeps the output pointers until completion. */
    if (func_0012A718(D_001B9300, 8, 1, D_0016F8DC, 48,
                      D_0016F8DC, ((*size + 63) >> 4) << 4, D_00152E58, &D_001B94B0)) {
        *size = 0;
        func_0011D5D8(D_001A4298);
        return 0x80000000;
    }
    return 0;
}
