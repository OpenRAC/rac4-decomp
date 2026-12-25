/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type1 {
    char _p0[0x2C];
    s32 (*f2C)();
};
struct Type2 {
    char _p0[0x8];
    s32 f8;
    s32 fC;
};

s32 rt_socket_is_valid(Type2 *);
s32 rt_count_traffic(s32, s32, s32);
extern Type1 *rt_socket_api;

/* Polls an endpoint-query socket for a result; found is nonzero when an address and port were
   written. Returns 0 or an error code. */
s32 rt_socket_read_endpoint(Type2 *socket, s32 *found, s32 address, s32 port) {
    s32 status;
    *found = 0;
    if (rt_socket_is_valid(socket) == 0) {
        return 2;
    }
    if (socket->fC != 3) {
        return 0xC355;
    }
    status = rt_socket_api->f2C(socket->f8, found, address, port);
    if (status != 0) {
        return status;
    }
    if (*found != 0) {
        rt_count_traffic(0, 0x1C, 0);
    }
    return 0;
}
