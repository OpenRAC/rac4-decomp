/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt,...);
extern void signal_sema(s32);
extern s32 wait_sema(s32);
extern s32 sce_sif_call_rpc();
extern s32 *headset_rpc_buffer[];
extern s32 headset_sema[];
extern char str_lg_aud_start_recording_rpc_call[];
extern char headset_rpc_client_short[];

/* Sends request 4 with arg0 through the shared buffer and returns its result word. */
s32 headset_start_recording(s32 arg0) {
    s32 r;
    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    wait_sema(headset_sema[0]);
    headset_rpc_buffer[0][3] = arg0;
    if (sce_sif_call_rpc(headset_rpc_client_short, 4, 0, headset_rpc_buffer[0], 0x20, headset_rpc_buffer[0], 0x20, 0, 0) == 0) {
        r = headset_rpc_buffer[0][0];
        signal_sema(headset_sema[0]);
        return r;
    }
    libc_printf(str_lg_aud_start_recording_rpc_call);
    signal_sema(headset_sema[0]);
    return 0x80000000;
}
