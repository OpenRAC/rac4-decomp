/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct NetEndpoint NetEndpoint;
struct NetEndpoint {
    char _p0[0x10];
    s32 lookup_socket;
};

s32 net_address_query_enable_keep_alive(s32);

/* Calls `net_address_query_enable_keep_alive` on the endpoint's lookup socket. Returns 0, or 0xD2F2 for a null endpoint. */
s32 net_endpoint_enable_address_keep_alive(NetEndpoint *endpoint) {
    s32 result;

    result = 0xD2F2;
    if (endpoint != NULL) {
        net_address_query_enable_keep_alive(endpoint->lookup_socket);
        result = 0;
    }
    return result;
}
