/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 w[83];
} Info14C;

extern s32 libc_printf(const char *fmt, ...);
extern void signal_sema(s32);
extern s32 wait_sema(s32);
extern s32 sce_sif_call_rpc();
extern s32 *headset_rpc_buffer[];
extern s32 headset_sema[];
extern char str_lg_aud_enumerate_invalid_parameter_descripti[];
extern char str_lg_aud_enumerate_rpc_call_failed[];
extern s32 headset_rpc_client_short[];

/* Sends request 1 through the shared buffer at `headset_rpc_buffer` and copies the 0x14C-byte reply into arg1. */
s32 headset_enumerate(s32 arg0, Info14C *arg1) {
    s32 ret;

    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    if (arg1 == NULL) {
        libc_printf(str_lg_aud_enumerate_invalid_parameter_descripti);
        return 0x80000004;
    }
    wait_sema(headset_sema[0]);
    headset_rpc_buffer[0][2] = arg0;
    if (sce_sif_call_rpc(headset_rpc_client_short, 1, 0, headset_rpc_buffer[0], 0x20, headset_rpc_buffer[0], 0x170, 0, 0) == 0) {
        ret = headset_rpc_buffer[0][0];
        *arg1 = *(Info14C *)(headset_rpc_buffer[0] + 8);
        signal_sema(headset_sema[0]);
        return ret;
    }
    libc_printf(str_lg_aud_enumerate_rpc_call_failed);
    signal_sema(headset_sema[0]);
    return 0x80000000;
}
