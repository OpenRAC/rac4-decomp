/* cflags: @ee296 -O2 -G0 -falign-loops=1 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *net_client_record_get(void *arg0, s32 arg1);
extern void net_client_send_info(void *arg0, s32 arg1);
extern void *net_object_get(u32 arg0);

/* Records object `arg0` as the local client's main object and sends the local record to
   everyone. Returns 0, or an error when there is no session or the object is missing or not
   owned here. */
s32 net_set_local_player_object(s32 object_id) {
    NetGroupIndexContext *conn;
    void *peer;
    void *object;

    conn = net_context.session;
    if (conn == 0) {
        return 8;
    }
    peer = net_client_record_get(conn, conn->local_client);
    if (peer == 0) {
        return 0x15;
    }
    object = net_object_get(object_id);
    if (object == 0) {
        return 0x1E;
    }
    if (*(s32 *)((u32)object + 0xC) != conn->local_client) {
        return 8;
    }
    *(s32 *)((u32)peer + 0x4) = object_id;
    net_client_send_info(conn, -1);
    return 0;
}
