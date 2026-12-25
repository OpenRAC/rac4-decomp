/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt,...);
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 sce_sif_call_rpc();

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 f11;
} Type1;

extern Type1 *headset_rpc_buffer;
extern s32 headset_sema[];
extern char D_001A4148[];
extern char D_1B9300[];

/* Sends headset request 13 for 'device' with two byte arguments and returns the reply status, or
   a negative error code. Probably sets a device volume or similar setting. */
s32 func_00152BC8(s32 device, u8 first, u8 second) {
    s32 status;
    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    func_00126BE0(headset_sema[0]);
    headset_rpc_buffer->fC = device;
    headset_rpc_buffer->f10 = first;
    headset_rpc_buffer->f11 = second;
    if (sce_sif_call_rpc(D_1B9300, 0xD, 0, headset_rpc_buffer, 0x20, headset_rpc_buffer, 0x20, 0, 0) == 0) {
        status = headset_rpc_buffer->f0;
        func_00126BC0(headset_sema[0]);
        return status;
    }
    libc_printf(D_001A4148);
    func_00126BC0(headset_sema[0]);
    return 0x80000000;
}
