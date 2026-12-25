/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt,...);
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 sce_sif_call_rpc();
extern s32 *headset_rpc_buffer[];
extern s32 headset_sema[];
extern char D_001A4148[];
extern char D_1B9300[];

/* Sends request 7 with arg0 through the shared buffer and returns its result word. */
s32 func_00152AF8(s32 arg0) {
    s32 r;
    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    func_00126BE0(headset_sema[0]);
    headset_rpc_buffer[0][3] = arg0;
    if (sce_sif_call_rpc(D_1B9300, 7, 0, headset_rpc_buffer[0], 0x20, headset_rpc_buffer[0], 0x20, 0, 0) == 0) {
        r = headset_rpc_buffer[0][0];
        func_00126BC0(headset_sema[0]);
        return r;
    }
    libc_printf(D_001A4148);
    func_00126BC0(headset_sema[0]);
    return 0x80000000;
}
