/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x468]; s32 connection_type; } DmeConnection;
typedef struct { char _p0[0xE0]; void (*send_local_client)(DmeConnection *, u16); char _pe4[0x40]; s32 session_running; } DmeSession;
extern DmeSession *net_object_context;
/* Sends the local client record to a client when it is connected and the session is running.
   Only for peer connections. */
void dme_on_peer_update(u16 client, s32 connected, DmeConnection *connection) {
    DmeSession *session;
    if (connection->connection_type != 2) {
        return;
    }
    session = net_object_context;
    if (session == 0 || connected == 0 || session->session_running == 0 || connection == 0) {
        return;
    }
    session->send_local_client(connection, client);
}
