/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Node { char _p0[0x40]; s32 *f40; char _p44[8]; struct Node *f4C; } Node;
typedef struct { s32 f0; s32 f4; u32 f8; s32 fC; } Ev;
typedef struct { char _p0[0x148]; void (*f148)(Ev *); s32 f14C; } Ctx;
typedef struct { char _p0[0x10]; s32 f10; } Clock;
typedef struct { s32 f0; } Grp;
extern Ctx *net_object_context;
extern Clock *dme_runtime;
extern Node *net_object_list_head;
extern Grp *net_client_record_get(s32, u32);
extern Grp *net_client_record_alloc(s32, u32);
extern s32 dme_get_client(s32, u32);
extern void net_peer_mark_streams(Grp *);
extern void net_client_send_info(s32, u32);
/* Adds client `client`: creates its record if needed, stamps the current time, marks its transfer
   records in use, clears the sent times of every local object for it, reports the event and
   sends it the local record. */
void net_add_peer(s32 conn, u32 client) {
    Grp *peer;
    Node *object;
    Ctx *context;
    if (client >= 256) {
        return;
    }
    if (conn == 0) {
        return;
    }
    peer = net_client_record_get(conn, client);
    if (peer == 0) {
        peer = net_client_record_alloc(conn, client);
    }
    if (dme_get_client(conn, client) == 0) {
        return;
    }
    peer->f0 = dme_runtime->f10;
    net_peer_mark_streams(peer);
    for (object = net_object_list_head; object != 0; object = object->f4C) {
        object->f40[client] = 0;
    }
    context = net_object_context;
    if (context->f148 != 0) {
        Ev event;
        event.fC = context->f14C;
        event.f0 = 0;
        event.f4 = conn;
        event.f8 = client;
        context->f148(&event);
    }
    net_client_send_info(conn, client);
}
