/* cflags: @ee296 -O2 -G0 */
#include "pal/client_request.h"

extern char D_001A41C8[];

/* Sends request 14 with arg0, arg1, and arg2 through the shared buffer and returns its result word. */
s32 func_00152CC0__pal(s32 arg0, u8 arg1, u8 arg2)
{
    s32 r;
    Request *request;

    if (D_0016F964[0] == -1) {
        return 0x8000000A;
    }
    func_00126BE0(D_0016F964[0]);
    request = D_0016F95C;
    request->value = arg0;
    request->first = arg1;
    D_0016F95C->second = arg2;
    if (func_0012A718(D_1B9300, 0xE, 0, D_0016F95C, 0x20, D_0016F95C, 0x20, 0, 0) == 0) {
        r = D_0016F95C->result;
        func_00126BC0(D_0016F964[0]);
        return r;
    }
    func_0011D5D8(D_001A41C8);
    func_00126BC0(D_0016F964[0]);
    return 0x80000000;
}
