/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/net.h"

extern s32 http_connection_set_state(s32, s32);

/* If the socket has connected, moves to state 7 or 10 depending on the method at 0x4C. */
s32 http_connection_poll_connect(s32 connection)
{
    s32 socket;
    s32 vt;

    socket = *(s32 *)(connection + 0x20);
    vt = *(s32 *)(socket + 0x8);
    if ((*(s32 (**)(s32))((u8 *)vt + 0x28))(socket) != 0) {
        vt = *(s32 *)connection;
        if ((*(s32 (**)(s32))((u8 *)vt + 0x4C))(connection) != 0)
            return http_connection_set_state(connection, 7);
        http_connection_set_state(connection, 0xA);
    }
}
