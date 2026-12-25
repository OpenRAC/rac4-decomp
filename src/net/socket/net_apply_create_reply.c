/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Node { char _p0[8]; s32 f8; char _pc[4]; s32 f10, f14; char _p18[0x24]; struct Node *f3C; } Node;
typedef struct { char _p0[8]; s32 f8; char _pc[4]; s32 f10, f14; } Obj;
extern Node *net_socket_list;
/* Copies the handle and status of a create reply into the socket with the matching id. Returns
   0. */
s32 net_apply_create_reply(Obj *reply) {
    Node *socket = net_socket_list;
    while (socket != 0) {
        if (socket->f10 == reply->f10) {
            socket->f14 = reply->f14;
            socket->f8 = reply->f8;
            socket = 0;
        } else {
            socket = socket->f3C;
        }
    }
    return 0;
}
