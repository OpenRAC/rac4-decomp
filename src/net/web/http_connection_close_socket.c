/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct In In;
typedef struct { char _p0[0x34]; void (*close)(In *, s32); } Vt;
struct In { char _p0[8]; Vt *methods; };
typedef struct { char _p0[0x18]; s32 is_socket_open; char _p1c[4]; In *socket; } Obj;
/* Closes the connection's socket once, if it is open. */
void http_connection_close_socket(Obj *connection) {
    In *socket = connection->socket;
    if (socket != 0 && connection->is_socket_open != 0) {
        connection->is_socket_open = 0;
        socket->methods->close(socket, 0);
    }
}
