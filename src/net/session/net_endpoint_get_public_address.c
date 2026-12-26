/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x10]; s32 lookup_query; } NetEndpoint;
extern s32 net_address_query_get_result(s32);
extern s32 net_endpoint_get_local_address(NetEndpoint *, s32, s32);
/* Reads the endpoint's stored address and port (`net_endpoint_get_local_address`), except while its lookup socket
   makes `net_address_query_get_result` return 0, when it returns 0 and leaves the outputs alone. */
s32 net_endpoint_get_public_address(NetEndpoint *endpoint, s32 out_address, s32 out_port) {
    if (endpoint == 0) {
        return 0xD2F2;
    }
    if (endpoint->lookup_query != 0) {
        if (net_address_query_get_result(endpoint->lookup_query) == 0) {
            return 0;
        }
        return net_endpoint_get_local_address(endpoint, out_address, out_port);
    }
    return net_endpoint_get_local_address(endpoint, out_address, out_port);
}
