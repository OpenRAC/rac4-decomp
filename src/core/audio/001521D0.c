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
extern s32 func_00126BE0(s32);
extern s32 libc_printf(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 headset_max_transfer;
extern VoiceEvent D_001B94B0;
extern s32 sce_sif_check_stat_rpc(void *);
extern void D_00152E58(VoiceEvent *);
extern const char D_001A4200[];
extern const char D_001A4228[];
extern const char D_001A4258[];
extern const char D_001A4298[];

/* headset_read_async: Start a read from handle in direction into data. The completion handler
 * updates size and unlocks the buffer. Return 0 or an error. */
s32 func_001521D0(s32 handle, s32 direction, void *data, s32 *size)
{
    if (headset_sema == -1) {
        return 0x8000000A;
    }
    if (!data) {
        libc_printf(D_001A4200);
        return 0x80000004;
    }
    if (!size || *size > headset_max_transfer) {
        libc_printf(D_001A4228);
        return 0x80000004;
    }
    if (sce_sif_check_stat_rpc(headset_rpc_client)) {
        libc_printf(D_001A4258);
        return 0x80000008;
    }
    func_00126BE0(headset_sema);
    headset_rpc_buffer->handle = handle;
    headset_rpc_buffer->payload.size = *size;
    headset_rpc_buffer->direction = direction;
    D_001B94B0.data = data;
    D_001B94B0.out = size;
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    /* The nonblocking call keeps the output pointers until completion. */
    if (sce_sif_call_rpc(headset_rpc_client, 8, 1, headset_rpc_buffer, 48,
                      headset_rpc_buffer, ((*size + 63) >> 4) << 4, D_00152E58, &D_001B94B0)) {
        *size = 0;
        libc_printf(D_001A4298);
        return 0x80000000;
    }
    return 0;
}
