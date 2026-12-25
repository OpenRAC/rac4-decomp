/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_is_valid();
extern void rt_count_traffic(s32 a, s32 b, s32 n);
extern s32 rt_socket_api[];

/* Reads a datagram of up to the buffer length, reporting its source address and port, and counts
   the traffic. Returns 0, 2 for bad input or 0xC355 for the wrong mode. */
s32 rt_socket_receive_from(void *socket, s32 address, s32 port, s32 buffer, s32 length, s32 *received) {
    s32 status;

    if (received == 0) {
        return 2;
    }
    *received = 0;
    if (buffer == 0) {
        return 2;
    }
    if (rt_socket_is_valid() == 0) {
        return 2;
    }
    if (*(s32 *)((u8 *)socket + 0xC) != 1) {
        return 0xC355;
    }
    status = ((s32 (*)(s32, s32, s32, s32, s32, s32 *))((s32 *)rt_socket_api[0])[0x28 / 4])(*(s32 *)((u8 *)socket + 8), address, port, buffer, length, received);
    if (status != 0) {
        return status;
    }
    rt_count_traffic(0, *received, 0x1C);
    return 0;
}
