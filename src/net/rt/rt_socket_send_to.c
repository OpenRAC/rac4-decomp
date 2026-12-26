/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_is_valid(void *handle);
extern void rt_count_traffic(s32 a, s32 b, s32 n);
extern s32 rt_socket_api[];

typedef struct {
    s32 f0;
    s32 f4;
} RtSendToAddress;

/* Sends a datagram to an address and port on a datagram socket and writes the number of bytes
   sent. Returns 0, 2 for bad input or 0xC355 for the wrong mode. */
s32 rt_socket_send_to(u8 *socket, RtSendToAddress address, s32 port, s32 data, s32 length, s32 *sent) {
    s32 status;

    if (((s32 (*)(RtSendToAddress))(*(s32 *)((u8 *)rt_socket_api[0] + 0x54)))(address) != 0) {
        return 2;
    }
    *sent = 0;
    if (data == 0) {
        return 2;
    }
    if (rt_socket_is_valid((void *)socket) == 0) {
        return 2;
    }
    if (*(s32 *)(socket + 0xC) != 1) {
        return 0xC355;
    }
    status = ((s32 (*)(s32, RtSendToAddress, s32, s32, s32, s32 *))(*(s32 *)((u8 *)rt_socket_api[0] + 0x14)))(*(s32 *)(socket + 8), address, port, data, length, sent);
    if (status != 0) {
        return status;
    }
    rt_count_traffic(*sent, 0, 0x1C);
    return 0;
}
