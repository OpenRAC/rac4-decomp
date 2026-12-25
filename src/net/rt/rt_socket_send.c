/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_is_valid(void *handle);
extern s32 rt_socket_ready(void *arg0, void *arg1);
extern void rt_count_traffic(s32 arg0, s32 arg1, s32 arg2);
extern s32 rt_socket_api[];

/* Sends up to the given length on a stream socket (waiting for it to connect first) and counts
   the traffic. Writes the number sent; returns 0, 2 for a bad socket or 0xC355 for the wrong
   socket mode. */
s32 rt_socket_send(u8 *socket, s32 data, s32 length, s32 *sent) {
    s32 ready;
    s32 mode;
    s32 result;

    *sent = 0;
    if (rt_socket_is_valid(socket) == 0) {
        return 2;
    }
    mode = *(s32 *)(socket + 0xC);
    if (mode != 0) {
        if (mode != 2) {
            return 0xC355;
        }
    }
    if (*(s32 *)(socket + 0x20) == 0 && mode == 0) {
        ready = 0;
        result = rt_socket_ready(socket, &ready);
        if (result != 0) {
            return result;
        }
        if (ready == 0) {
            *sent = 0;
            return 0;
        }
        *(s32 *)(socket + 0x20) = 1;
    }
    result = ((s32 (*)())(*(s32 *)((u8 *)rt_socket_api[0] + 0x10)))(*(s32 *)(socket + 8), data, length, sent);
    if (result != 0) {
        return result;
    }
    rt_count_traffic(*sent, 0, 0x28);
    return 0;
}
