/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct HttpListener HttpListener;
typedef struct { char _p0[0x14]; void (*on_data)(HttpListener *, s32, s32, s32, s32); } Vt;
struct HttpListener { Vt *vt; };
typedef struct { char _p0[0x2C]; s32 body_received; char _p30[0x8670]; s32 idle_frames; char _p86a4[0x418]; HttpListener *listener; s32 listener_context; } HttpConnection;
/* Counts received bytes, clears the idle counter and passes the block to the connection's
   listener. */
void http_connection_on_data(HttpConnection *connection, s32 a1, s32 a2, s32 length) {
    connection->idle_frames = 0;
    connection->body_received += length;
    connection->listener->vt->on_data(connection->listener, connection->listener_context, a1, a2, length);
}
