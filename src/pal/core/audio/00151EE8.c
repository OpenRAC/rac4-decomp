/* cflags: @ee296 -O2 -G0 */
#include "pal/client_request.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern void *libc_memcpy(void *, const void *, s32);
extern s32 headset_max_transfer[];
extern char D_001A3F28[];
extern char D_001A3F50[];
extern char D_001A3F80[];

/* Reads up to *length bytes from headset device 'device' (request 8) into buffer, updating
   *length with the number received. Returns the reply status, or a negative error code. */
s32 func_00151EE8__pal(s32 device, s32 mode, u8 *buffer, s32 *length)
{
    Request *request;
    s32 status;

    if (D_0016F964[0] == -1) {
        return 0x8000000A;
    }
    if (buffer == NULL) {
        libc_printf(D_001A3F28);
        return 0x80000004;
    }
    if ((length == NULL) || (headset_max_transfer[0] < *length)) {
        libc_printf(D_001A3F50);
        return 0x80000004;
    }
    func_00126BE0(D_0016F964[0]);
    request = D_0016F95C;
    request->value = device;
    request->size = *length;
    request->option = mode;
    if (sce_sif_call_rpc(D_1B9300, 8, 0, D_0016F95C, 0x30,
                      D_0016F95C, ((*length + 0x3F) >> 4) << 4, 0, 0) == 0) {
        status = D_0016F95C->result;
        libc_memcpy(buffer, (u8 *)(D_0016F95C + 1), D_0016F95C->size);
        *length = D_0016F95C->size;
        func_00126BC0(D_0016F964[0]);
        return status;
    }
    *length = 0;
    libc_printf(D_001A3F80);
    func_00126BC0(D_0016F964[0]);
    return 0x80000000;
}
