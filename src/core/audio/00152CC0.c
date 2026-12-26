/* cflags: @ee296 -O2 -G0 */
#include "pal/client_request.h"
#include "names/core.h"
#include "names/resident_data.h"
extern s32 headset_sema[];
extern Request *headset_rpc_buffer;

extern char str_lg_aud_stop_playback_rpc_call[];

/* Sends headset request 14 for 'device' with two byte arguments and returns the reply status, or
   a negative error code. Probably sets a device volume or similar setting. */
s32 func_00152CC0(s32 device, u8 first, u8 second)
{
    s32 status;
    Request *request;

    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    wait_sema(headset_sema[0]);
    request = headset_rpc_buffer;
    request->value = device;
    request->first = first;
    headset_rpc_buffer->second = second;
    if (sce_sif_call_rpc(headset_rpc_client_short, 0xE, 0, headset_rpc_buffer, 0x20, headset_rpc_buffer, 0x20, 0, 0) == 0) {
        status = headset_rpc_buffer->result;
        signal_sema(headset_sema[0]);
        return status;
    }
    libc_printf(str_lg_aud_stop_playback_rpc_call);
    signal_sema(headset_sema[0]);
    return 0x80000000;
}
