/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Pair { s32 a; s32 b; } Pair;
extern s32 rt_socket_api[];
extern s32 rt_socket_is_valid(const void *handle);
extern void rt_count_traffic(s32, s32, s32);

/* Submits an address and port to an endpoint-query socket (mode 3) and writes the match flag.
   Returns 0, 2 for bad input or 0xC355 for the wrong mode. */
s32 rt_socket_query_endpoint(u8 *socket, s32 *matched, Pair address, s32 port) {
    s32 status;

    status = 2;
    if (matched == 0) {
        return status;
    }
    *matched = 0;
    if (((s32 (*)(Pair))(*(s32 *)((u8 *)rt_socket_api[0] + 0x54)))(address) != 0) {
        return 2;
    }
    if (rt_socket_is_valid(socket) == 0) {
        return 2;
    }
    if (*(s32 *)(socket + 0xC) != 3) {
        return 0xC355;
    }
    status = ((s32 (*)(s32, s32 *, Pair, s32))(*(s32 *)((u8 *)rt_socket_api[0] + 0x20)))(*(s32 *)(socket + 8), matched, address, port);
    if (status != 0) {
        return status;
    }
    rt_count_traffic(0x1C, 0, 0);
    return 0;
}
