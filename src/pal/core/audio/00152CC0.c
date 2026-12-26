/* cflags: @ee296 -O2 -G0 */
#include "pal/client_request.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern char str_lg_aud_stop_playback_rpc_call[];

/* Sends headset request 14 for 'device' with two byte arguments and returns the reply status, or
   a negative error code. Probably sets a device volume or similar setting. */
s32 func_00152CC0__pal(s32 device, u8 first, u8 second)
{
    s32 status;
    Request *request;

    if (headset_sema_pal[0] == -1) {
        return 0x8000000A;
    }
    wait_sema(headset_sema_pal[0]);
    request = headset_rpc_buffer_pal;
    request->value = device;
    request->first = first;
    headset_rpc_buffer_pal->second = second;
    if (sce_sif_call_rpc(headset_rpc_client_short, 0xE, 0, headset_rpc_buffer_pal, 0x20, headset_rpc_buffer_pal, 0x20, 0, 0) == 0) {
        status = headset_rpc_buffer_pal->result;
        signal_sema(headset_sema_pal[0]);
        return status;
    }
    libc_printf(str_lg_aud_stop_playback_rpc_call);
    signal_sema(headset_sema_pal[0]);
    return 0x80000000;
}
