/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct NetSocket { char _p0[8]; s32 status; char _pc[4]; s32 id, handle; char _p18[0x24]; struct NetSocket *next; } NetSocket;
typedef struct { char _p0[8]; s32 status; char _pc[4]; s32 socket_id, handle; } CreateReply;
extern NetSocket *net_socket_list;
/* Copies the handle and status of a create reply into the socket with the matching id. Returns
   0. */
s32 net_apply_create_reply(CreateReply *reply) {
    NetSocket *socket = net_socket_list;
    while (socket != 0) {
        if (socket->id == reply->socket_id) {
            socket->handle = reply->handle;
            socket->status = reply->status;
            socket = 0;
        } else {
            socket = socket->next;
        }
    }
    return 0;
}
