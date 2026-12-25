/* cflags: @ee296 -O2 -G0 */
#include "pal/client_request.h"
#include "names/pal/core.h"

extern char D_001A41C8[];

/* Sends headset request 14 for 'device' with two byte arguments and returns the reply status, or
   a negative error code. Probably sets a device volume or similar setting. */
s32 func_00152CC0__pal(s32 device, u8 first, u8 second)
{
    s32 status;
    Request *request;

    if (D_0016F964[0] == -1) {
        return 0x8000000A;
    }
    func_00126BE0(D_0016F964[0]);
    request = D_0016F95C;
    request->value = device;
    request->first = first;
    D_0016F95C->second = second;
    if (sce_sif_call_rpc(D_1B9300, 0xE, 0, D_0016F95C, 0x20, D_0016F95C, 0x20, 0, 0) == 0) {
        status = D_0016F95C->result;
        func_00126BC0(D_0016F964[0]);
        return status;
    }
    libc_printf(D_001A41C8);
    func_00126BC0(D_0016F964[0]);
    return 0x80000000;
}
