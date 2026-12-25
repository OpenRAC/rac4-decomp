/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 f0; char _p4[0x88]; u16 *f8C; } E;
typedef struct { char _p0[0x404]; u32 f404; } Obj;
E *net_media_get_session(Obj *);
/* Stores `member_id` as the local client's transport member id. Returns 0 or 0x17. */
s32 net_media_set_local_member_id(Obj *conn, u16 member_id) {
    E *media;
    if (conn == 0) {
        return 0x17;
    }
    media = net_media_get_session(conn);
    if (media == 0) {
        return 0x17;
    }
    if (conn->f404 >= media->f0) {
        return 0x17;
    }
    media->f8C[conn->f404] = member_id;
    return 0;
}
