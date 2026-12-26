/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x18]; s32 (*poll_host_lookup)(); } SocketMethods;
typedef struct { char _p0[8]; SocketMethods *vt; } Socket;
typedef struct { char _p0[0x1C]; s32 host_address; Socket *socket; } HttpConnection;
extern void http_connection_set_state(HttpConnection *, s32);
/* Polls the host lookup and moves to state 5 when it is done. */
void http_connection_poll_resolve(HttpConnection *connection) {
    s32 address = connection->host_address;
    if (connection->socket->vt->poll_host_lookup(connection->socket, &address) != 0) {
        http_connection_set_state(connection, 5);
    }
}
