/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x18]; s32 (*f18)(); } SocketMethods;
typedef struct { char _p0[8]; SocketMethods *vt; } Socket;
typedef struct { char _p0[0x1C]; s32 f1C; Socket *f20; } HttpConnection;
extern void func_01EEBEA4(HttpConnection *, s32);
/* Polls the host lookup and moves to state 5 when it is done. */
void func_01EEBE54(HttpConnection *connection) {
    s32 address = connection->f1C;
    if (connection->f20->vt->f18(connection->f20, &address) != 0) {
        func_01EEBEA4(connection, 5);
    }
}
