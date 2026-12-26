/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Pair { s32 a; s32 b; } Pair;
extern s32 rt_socket_api[];
extern s32 rt_socket_is_valid(const void *handle);
extern void rt_count_traffic(s32, s32, s32);

/* Calls driver slot 0x1C on a datagram socket with an address and data, and counts the bytes
   written to count as sent traffic. Returns 0, 2 for bad input or 0xC355 for the wrong mode. */
s32 rt_socket_send_list_to(u8 *socket, Pair address, s32 arg2, s32 data, s32 *count) {
    s32 status;

    if (((s32 (*)(Pair))(*(s32 *)((u8 *)rt_socket_api[0] + 0x54)))(address) != 0) {
        return 2;
    }
    *count = 0;
    if (data == 0) {
        return 2;
    }
    if (rt_socket_is_valid(socket) == 0) {
        return 2;
    }
    if (*(s32 *)(socket + 0xC) != 1) {
        return 0xC355;
    }
    status = ((s32 (*)(s32, Pair, s32, s32, s32 *))(*(s32 *)((u8 *)rt_socket_api[0] + 0x1C)))(*(s32 *)(socket + 8), address, arg2, data, count);
    if (status != 0) {
        return status;
    }
    rt_count_traffic(*count, 0, 0x1C);
    return 0;
}
