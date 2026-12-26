/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct RtSocket {
    u8 pad0[0x1C];
    s32 port;
} RtSocket;

s32 rt_socket_is_valid(void);

/* Writes the socket's saved port. Returns 0, or 2 for an invalid socket. */
s32 rt_socket_port(RtSocket *socket, s32 *port_out)
{
    *port_out = 0;
    if (rt_socket_is_valid() == 0) {
        return 2;
    }
    *port_out = socket->port;
    return 0;
}
