/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct HttpListener HttpListener;
typedef struct { char _p0[0x14]; void (*f14)(HttpListener *, s32, s32, s32, s32); } Vt;
struct HttpListener { Vt *vt; };
typedef struct { char _p0[0x2C]; s32 f2C; char _p30[0x8670]; s32 f86A0; char _p86a4[0x418]; HttpListener *f8ABC; s32 f8AC0; } HttpConnection;
/* Counts received bytes, clears the idle counter and passes the block to the connection's
   listener. */
void func_01EEAAA4(HttpConnection *connection, s32 a1, s32 a2, s32 length) {
    connection->f86A0 = 0;
    connection->f2C += length;
    connection->f8ABC->vt->f14(connection->f8ABC, connection->f8AC0, a1, a2, length);
}
