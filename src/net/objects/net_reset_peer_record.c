/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *net_client_record_get();
extern void *net_client_record_alloc();
extern void net_peer_mark_streams();
extern u8 *net_object_context;

/* Finds or creates the record of client `client`, sets its main object to the object limit (meaning
   none) and marks its transfer records in use. */
void net_reset_peer_record(s32 conn, s32 client) {
    u8 *peer;
    s32 object_limit;
    peer = net_client_record_get(conn, client);
    if (peer == 0) {
        peer = net_client_record_alloc(conn, client);
        if (peer == 0) {
            return;
        }
    }
    object_limit = *(s32 *)(net_object_context + 0x100);
    *(s32 *)(peer + 4) = object_limit;
    net_peer_mark_streams(peer);
}
