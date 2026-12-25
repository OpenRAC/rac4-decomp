/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct Node { char _p0[0x10]; s32 f10; char _p14[0x18]; s32 f2C; char _p30[0xC]; struct Node *f3C; } Node;
typedef struct { s32 f0, f4; } Obj;
extern Node *net_socket_list;
/* Clears the outstanding receive request flag on the socket matching a reply of type 14 to 16.
   Returns 0. */
s32 func_01E9DCA8(Obj *reply) {
    Node *socket = net_socket_list;
    while (socket != 0) {
        if (socket->f10 == reply->f4) {
            socket->f2C = 0;
            socket = 0;
        } else {
            socket = socket->f3C;
        }
    }
    return 0;
}
