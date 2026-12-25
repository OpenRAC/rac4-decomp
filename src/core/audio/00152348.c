/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_printf(const char *fmt,...);
extern void func_00126BE0(s32);
extern s32 sce_sif_call_rpc();
extern s32 sce_sif_check_stat_rpc(void *p);
extern void headset_write_done(void);
extern s32 headset_max_transfer[];
extern s32 *headset_rpc_buffer[];
extern s32 headset_sema[];
extern char D_001A42B8[];
extern char D_001A42E0[];
extern char D_001A4310[];
extern char D_001A4350[];
extern s32 D_1B9300[];
extern s32 D_1B94B0[];

/* Starts an asynchronous headset write (request 9) of *length bytes; `headset_write_done` stores the
   results in *length and the request record when it finishes. Returns 0 once started, or a
   negative error code (0x80000008 while a transfer is still running). */
s32 func_00152348(s32 device, s32 mode, u8 *data, s32 *length) {
    s32 *request;

    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    if (data == 0) {
        libc_printf(D_001A42B8);
        return 0x80000004;
    }
    if ((length == 0) || (headset_max_transfer[0] < *length)) {
        libc_printf(D_001A42E0);
        return 0x80000004;
    }
    if (sce_sif_check_stat_rpc(D_1B9300) != 0) {
        libc_printf(D_001A4310);
        return 0x80000008;
    }
    func_00126BE0(headset_sema[0]);
    request = headset_rpc_buffer[0];
    request[3] = device;
    request[8] = *length;
    *((u8 *)request + 0x12) = mode;
    D_1B94B0[0] = (s32)data;
    D_1B94B0[1] = (s32)length;
    libc_memcpy((u8 *)(headset_rpc_buffer[0] + 12), data, headset_rpc_buffer[0][8]);
    if (sce_sif_call_rpc(D_1B9300, 9, 1, headset_rpc_buffer[0], ((*length + 0x3F) >> 4) << 4,
                      headset_rpc_buffer[0], 0x30, headset_write_done, D_1B94B0) == 0) {
        return 0;
    }
    *length = 0;
    libc_printf(D_001A4350);
    return 0x80000000;
}
