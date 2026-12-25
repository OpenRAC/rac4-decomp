/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 f0; char _p4[0x88]; u16 *f8C; } Chan;
typedef struct { u16 f0; u16 f2; u32 f4; } Msg;
typedef struct { s32 f0; } Sess;
extern Chan *net_media_get_session(Sess *, s32);
extern void net_media_send_hello(Sess *, u16, s32);
/* Message handler for a member's hello: stores the sender's transport id for its client index
   and answers with a hello reply. Returns the 8 bytes read, or -1. */
s32 func_01ED1718(Sess *conn, s32 a, s32 b, Msg *message) {
    Chan *media;
    if (conn == 0) {
        return -1;
    }
    if (message == 0) {
        return -1;
    }
    media = net_media_get_session(conn, a);
    if (media == 0) {
        return -1;
    }
    if (message->f4 >= media->f0) {
        return -1;
    }
    media->f8C[message->f4] = message->f0;
    net_media_send_hello(conn, message->f0, 1);
    return 8;
}
