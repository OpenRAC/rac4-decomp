/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_api[];
s32 rt_socket_is_valid(void *handle);
s32 rt_socket_ready(void *, void *);
s32 rt_count_traffic(s32, s32, s32);

/* Reads up to the given length from a stream socket (waiting for it to connect first) and counts
   the traffic. Writes the number read; returns 0, 2 for bad input or 0xC355 for the wrong mode. */
s32 rt_socket_receive(void *socket, s32 buffer, s32 length, s32 *received) {
    s32 ready;
    s32 mode;
    s32 status;

    status = 2;
    *received = 0;
    if (buffer == 0) {
        return status;
    }
    status = rt_socket_is_valid(socket);
    if (status == 0) {
        return 2;
    }
    mode = *(s32 *)((u8 *)socket + 0xC);
    if (mode != 0) {
        status = 0xC355;
        if (mode != 2) {
            return status;
        }
    }
    if (*(s32 *)((u8 *)socket + 0x20) == 0 && mode == 0) {
        ready = 0;
        status = rt_socket_ready(socket, &ready);
        if (status != 0) {
            return status;
        }
        if (ready == 0) {
            *received = 0;
            return status;
        }
        *(s32 *)((u8 *)socket + 0x20) = 1;
    }
    status = ((s32 (*)(s32, s32, s32, s32 *))(*(s32 *)((u8 *)rt_socket_api[0] + 0x24)))(*(s32 *)((u8 *)socket + 0x8), buffer, length, received);
    if (status != 0) {
        return status;
    }
    rt_count_traffic(0, *received, 0x28);
    return 0;
}
