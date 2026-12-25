/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct In In;
typedef struct { char _p0[0x34]; void (*f34)(In *, s32); } Vt;
struct In { char _p0[8]; Vt *f8; };
typedef struct { char _p0[0x18]; s32 f18; char _p1c[4]; In *f20; } Obj;
/* Closes the connection's socket once, if it is open. */
void func_01EEB924(Obj *connection) {
    In *socket = connection->f20;
    if (socket != 0 && connection->f18 != 0) {
        connection->f18 = 0;
        socket->f8->f34(socket, 0);
    }
}
