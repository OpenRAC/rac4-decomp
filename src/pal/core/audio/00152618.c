/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 w[83];
} Info14C;

extern s32 libc_printf(const char *fmt, ...);
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 sce_sif_call_rpc();
extern s32 *headset_rpc_buffer[];
extern s32 headset_sema[];
extern char D_001A3D80[];
extern char D_001A3DB8[];
extern s32 D_1B9300[];

/* Sends request 1 through the shared buffer at `headset_rpc_buffer` and copies the 0x14C-byte reply into arg1. */
s32 func_00152618__pal(s32 arg0, Info14C *arg1) {
    s32 ret;

    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    if (arg1 == NULL) {
        libc_printf(D_001A3D80);
        return 0x80000004;
    }
    func_00126BE0(headset_sema[0]);
    headset_rpc_buffer[0][2] = arg0;
    if (sce_sif_call_rpc(D_1B9300, 1, 0, headset_rpc_buffer[0], 0x20, headset_rpc_buffer[0], 0x170, 0, 0) == 0) {
        ret = headset_rpc_buffer[0][0];
        *arg1 = *(Info14C *)(headset_rpc_buffer[0] + 8);
        func_00126BC0(headset_sema[0]);
        return ret;
    }
    libc_printf(D_001A3DB8);
    func_00126BC0(headset_sema[0]);
    return 0x80000000;
}
