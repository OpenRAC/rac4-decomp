/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt,...);
extern void signal_sema(s32);
extern s32 wait_sema(s32);
extern s32 sce_sif_call_rpc();

typedef struct {
    s32 status;
    s32 f4;
    s32 f8;
    s32 device;
    u8 first_value;
    u8 second_value;
} HeadsetRpcPacket;

extern HeadsetRpcPacket *headset_rpc_buffer;
extern s32 headset_sema[];
extern char str_lg_aud_stop_playback_rpc_call[];
extern char headset_rpc_client_short[];

/* Sends headset request 13 for 'device' with two byte arguments and returns the reply status, or
   a negative error code. Probably sets a device volume or similar setting. */
s32 func_00152BC8(s32 device, u8 first, u8 second) {
    s32 status;
    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    wait_sema(headset_sema[0]);
    headset_rpc_buffer->device = device;
    headset_rpc_buffer->first_value = first;
    headset_rpc_buffer->second_value = second;
    if (sce_sif_call_rpc(headset_rpc_client_short, 0xD, 0, headset_rpc_buffer, 0x20, headset_rpc_buffer, 0x20, 0, 0) == 0) {
        status = headset_rpc_buffer->status;
        signal_sema(headset_sema[0]);
        return status;
    }
    libc_printf(str_lg_aud_stop_playback_rpc_call);
    signal_sema(headset_sema[0]);
    return 0x80000000;
}
