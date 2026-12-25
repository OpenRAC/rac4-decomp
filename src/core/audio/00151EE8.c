/* cflags: @ee296 -O2 -G0 */
#include "pal/client_request.h"
#include "names/core.h"
#include "names/resident_data.h"
extern s32 headset_sema[];
extern Request *headset_rpc_buffer;

extern void *libc_memcpy(void *, const void *, s32);
extern s32 headset_max_transfer[];
extern char D_001A3EA8[];
extern char D_001A3ED0[];
extern char D_001A3F00[];

/* Reads up to *length bytes from headset device 'device' (request 8) into buffer, updating
   *length with the number received. Returns the reply status, or a negative error code. */
s32 func_00151EE8(s32 device, s32 mode, u8 *buffer, s32 *length)
{
    Request *request;
    s32 status;

    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    if (buffer == NULL) {
        libc_printf(D_001A3EA8);
        return 0x80000004;
    }
    if ((length == NULL) || (headset_max_transfer[0] < *length)) {
        libc_printf(D_001A3ED0);
        return 0x80000004;
    }
    func_00126BE0(headset_sema[0]);
    request = headset_rpc_buffer;
    request->value = device;
    request->size = *length;
    request->option = mode;
    if (sce_sif_call_rpc(D_1B9300, 8, 0, headset_rpc_buffer, 0x30,
                      headset_rpc_buffer, ((*length + 0x3F) >> 4) << 4, 0, 0) == 0) {
        status = headset_rpc_buffer->result;
        libc_memcpy(buffer, (u8 *)(headset_rpc_buffer + 1), headset_rpc_buffer->size);
        *length = headset_rpc_buffer->size;
        func_00126BC0(headset_sema[0]);
        return status;
    }
    *length = 0;
    libc_printf(D_001A3F00);
    func_00126BC0(headset_sema[0]);
    return 0x80000000;
}
