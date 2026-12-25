/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x10]; s32 f10; } Sess;
extern s32 func_01EC27F8(s32);
extern s32 func_01EBE188(Sess *, s32, s32);
/* Reads the endpoint's stored address and port (func_01EBE188), except while its lookup socket
   makes func_01EC27F8 return 0, when it returns 0 and leaves the outputs alone. */
s32 net_endpoint_get_public_address(Sess *endpoint, s32 out_address, s32 out_port) {
    if (endpoint == 0) {
        return 0xD2F2;
    }
    if (endpoint->f10 != 0) {
        if (func_01EC27F8(endpoint->f10) == 0) {
            return 0;
        }
        return func_01EBE188(endpoint, out_address, out_port);
    }
    return func_01EBE188(endpoint, out_address, out_port);
}
