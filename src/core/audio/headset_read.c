/* cflags: @ee296 -O2 -G0 */
#include "pal/client_request.h"
#include "names/core.h"
#include "names/resident_data.h"
extern s32 headset_sema[];
extern Request *headset_rpc_buffer;

extern void *libc_memcpy(void *, const void *, s32);
extern s32 headset_max_transfer[];
extern char str_lg_aud_read_invalid_parameter_dest[];
extern char str_lg_aud_read_invalid_parameter_size[];
extern char str_lg_aud_read_rpc_call_failed[];

/* Reads up to *length bytes from headset device 'device' (request 8) into buffer, updating
   *length with the number received. Returns the reply status, or a negative error code. */
s32 headset_read(s32 device, s32 mode, u8 *buffer, s32 *length)
{
    Request *request;
    s32 status;

    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    if (buffer == NULL) {
        libc_printf(str_lg_aud_read_invalid_parameter_dest);
        return 0x80000004;
    }
    if ((length == NULL) || (headset_max_transfer[0] < *length)) {
        libc_printf(str_lg_aud_read_invalid_parameter_size);
        return 0x80000004;
    }
    wait_sema(headset_sema[0]);
    request = headset_rpc_buffer;
    request->value = device;
    request->size = *length;
    request->option = mode;
    if (sce_sif_call_rpc(headset_rpc_client_short, 8, 0, headset_rpc_buffer, 0x30,
                      headset_rpc_buffer, ((*length + 0x3F) >> 4) << 4, 0, 0) == 0) {
        status = headset_rpc_buffer->result;
        libc_memcpy(buffer, (u8 *)(headset_rpc_buffer + 1), headset_rpc_buffer->size);
        *length = headset_rpc_buffer->size;
        signal_sema(headset_sema[0]);
        return status;
    }
    *length = 0;
    libc_printf(str_lg_aud_read_rpc_call_failed);
    signal_sema(headset_sema[0]);
    return 0x80000000;
}
