/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b[8]; } A8;
typedef struct { s32 f0; char _p4[0x58]; s32 f5C; char _p60[0x34]; A8 f94; s32 f9C; } Conn;
extern s32 rt_socket_receive_from(s32, A8 *, s32 *, s32, s32, u32 *);
extern s32 func_01EA8BD0(A8, A8);
extern void net_endpoint_handle_datagram(Conn *, A8, s32, u32);
/* Reads datagrams from the socket until none are left and handles each of 2 bytes or more,
   except those from the address and port stored at +0x94 and +0x9C. */
s32 net_endpoint_receive(Conn *endpoint) {
    A8 address;
    s32 port;
    u32 size = 0;
    do {
        size = 0;
        if (rt_socket_receive_from(endpoint->f0, &address, &port, endpoint->f5C, 0x5AA, &size) == 0) {
            if (size == 0) {
                break;
            }
            if (size >= 2) {
                if (func_01EA8BD0(address, endpoint->f94) == 0 || port != endpoint->f9C) {
                    net_endpoint_handle_datagram(endpoint, address, port, size);
                }
            }
        }
    } while (size != 0);
    return 0;
}
