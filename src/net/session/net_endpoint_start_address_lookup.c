/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"

typedef struct { u8 b[8]; } A8;
typedef struct { A8 f0; s32 f8; NetAddressCompletion fC; NetAddressCompletionContext *f10; } Req;
extern s32 func_01EC2618(s32 *, s32, s32);
extern s32 func_01EC2920(s32, s32);
extern s32 func_01EC2868(s32, A8, s32, NetAddressSocketCompletion, NetAddressSession *);
/* Starts a lookup against the requested address, opening the endpoint's lookup socket first if
   needed, and keeps the completion callback and its context. Probably finds the public address.
   Returns 0xD2F4 while one is running. */
s32 net_endpoint_start_address_lookup(NetAddressSession *endpoint, Req *request) {
    s32 result;
    if (endpoint == 0) {
        return 0xD2F2;
    }
    if (request->fC == 0) {
        return 2;
    }
    if (endpoint->f84 != 0) {
        return 0xD2F4;
    }
    endpoint->fB0 = request->fC;
    endpoint->fB4 = request->f10;
    if (endpoint->f10 == 0) {
        result = func_01EC2618(&endpoint->f10, endpoint->f0, endpoint->f9C);
        if (result != 0) {
            return result;
        }
        result = func_01EC2920(endpoint->f10, endpoint->f74);
        if (result != 0) {
            return result;
        }
    }
    result = func_01EC2868(endpoint->f10, request->f0, request->f8, func_01EC2228, endpoint);
    if (result != 0) {
        return result;
    }
    endpoint->f84 = 1;
    return 0;
}
