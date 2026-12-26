/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 client_limit; char _p4[0x88]; u16 *member_ids; } Chan;
typedef struct { u16 member_id; u16 f2; u32 client_index; } Msg;
typedef struct { s32 f0; } Sess;
extern Chan *net_media_get_session(Sess *, s32);
extern void net_media_send_hello(Sess *, u16, s32);
/* Message handler for a member's hello: stores the sender's transport id for its client index
   and answers with a hello reply. Returns the 8 bytes read, or -1. */
s32 net_media_handle_hello(Sess *conn, s32 a, s32 b, Msg *message) {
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
    if (message->client_index >= media->client_limit) {
        return -1;
    }
    media->member_ids[message->client_index] = message->member_id;
    net_media_send_hello(conn, message->member_id, 1);
    return 8;
}
