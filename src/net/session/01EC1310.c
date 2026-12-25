/* cflags: @ee296 -O2 -G0 */
#include "net_reply.h"
#include "names/net.h"

typedef struct { s32 f0; } Obj;
extern void net_connection_check_duplicate(Obj *, s32, s32 *);
extern s32 func_01EC1DB8(s32, Obj *, s32);
/* Handles a packet on a connection: sends an acknowledgement for it and, in most states, first
   changes the state (13 becomes 4, others become 2). Returns 0xD2F3 without a connection. */
s32 func_01EC1310(s32 transport, s32 packet, Obj *connection) {
    s32 rejected = 0;
    if (connection == 0) {
        return 0xD2F3;
    }
    net_connection_check_duplicate(connection, packet, &rejected);
    if (rejected == 0) {
        if (connection->f0 == 13) {
            connection->f0 = 4;
            return func_01EC1DB8(transport, connection, packet);
        }
        if (connection->f0 == 5 || connection->f0 == 6) {
            return func_01EC1DB8(transport, connection, packet);
        }
        connection->f0 = 2;
        return func_01EC1D40((s32 *)transport, (char *)connection);
    }
    return func_01EC1DB8(transport, connection, packet);
}
