/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct NetSocket { char _p0[0x10]; s32 id; char _p14[0x18]; s32 receive_pending; char _p30[0xC]; struct NetSocket *next; } NetSocket;
typedef struct { s32 f0, socket_id; } ReceiveReply;
extern NetSocket *net_socket_list;
/* Clears the outstanding receive request flag on the socket matching a reply of type 14 to 16.
   Returns 0. */
s32 net_apply_receive_ack(ReceiveReply *reply) {
    NetSocket *socket = net_socket_list;
    while (socket != 0) {
        if (socket->id == reply->socket_id) {
            socket->receive_pending = 0;
            socket = 0;
        } else {
            socket = socket->next;
        }
    }
    return 0;
}
