/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RtSocketApi RtSocketApi;
typedef struct RtEndpointSocket RtEndpointSocket;
struct RtSocketApi {
    char _p0[0x2C];
    s32 (*read_endpoint)();
};
struct RtEndpointSocket {
    char _p0[0x8];
    s32 connection;
    s32 kind;
};

s32 rt_socket_is_valid(RtEndpointSocket *);
s32 rt_count_traffic(s32, s32, s32);
extern RtSocketApi *rt_socket_api;

/* Polls an endpoint-query socket for a result; found is nonzero when an address and port were
   written. Returns 0 or an error code. */
s32 rt_socket_read_endpoint(RtEndpointSocket *socket, s32 *found, s32 address, s32 port) {
    s32 status;
    *found = 0;
    if (rt_socket_is_valid(socket) == 0) {
        return 2;
    }
    if (socket->kind != 3) {
        return 0xC355;
    }
    status = rt_socket_api->read_endpoint(socket->connection, found, address, port);
    if (status != 0) {
        return status;
    }
    if (*found != 0) {
        rt_count_traffic(0, 0x1C, 0);
    }
    return 0;
}
