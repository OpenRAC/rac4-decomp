/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_printf(const char *fmt,...);
extern void signal_sema(s32);
extern s32 wait_sema(s32);
extern s32 sce_sif_call_rpc();
extern s32 headset_max_transfer[];
extern s32 *headset_rpc_buffer[];
extern s32 headset_sema[];
extern char str_lg_aud_write_invalid_parameter_src[];
extern char str_lg_aud_write_invalid_parameter_size[];
extern char str_lg_aud_write_rpc_call_failed[];
extern s32 headset_rpc_client_short[];

/* Sends *length bytes of data to headset device 'device' (request 9) and waits for the reply.
   Returns the reply status with *length set to the count accepted, or a negative error code. */
s32 headset_write(s32 device, s32 mode, s32 data, s32 *length) {
    s32 *request;
    s32 status;

    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    if (data == 0) {
        libc_printf(str_lg_aud_write_invalid_parameter_src);
        return 0x80000004;
    }
    if ((length == NULL) || (headset_max_transfer[0] < *length)) {
        libc_printf(str_lg_aud_write_invalid_parameter_size);
        return 0x80000004;
    }
    wait_sema(headset_sema[0]);
    request = headset_rpc_buffer[0];
    request[3] = device;
    request[8] = *length;
    libc_memcpy((u8 *)(request + 12), (u8 *)data, *length);
    *((u8 *)headset_rpc_buffer[0] + 0x12) = mode;
    if (sce_sif_call_rpc(headset_rpc_client_short, 9, 0, headset_rpc_buffer[0], ((*length + 0x3F) >> 4) << 4,
                      headset_rpc_buffer[0], 0x30, 0, 0) == 0) {
        status = headset_rpc_buffer[0][0];
        *length = headset_rpc_buffer[0][8];
        signal_sema(headset_sema[0]);
        return status;
    }
    *length = 0;
    libc_printf(str_lg_aud_write_rpc_call_failed);
    signal_sema(headset_sema[0]);
    return 0x80000000;
}
