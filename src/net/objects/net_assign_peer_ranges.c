/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[0x404]; s32 f404; char _p408[0x58]; s32 max_clients; } Obj_464;
typedef struct { s32 connection; u8 f4; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 payload_length; void *payload; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; u32 f1C; } Ent;
extern void *libc_memset(void *, s32, s32);
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);
extern Ent *dme_get_client(Obj_464 *table, u32 index);
extern s32 net_client_record_get(Obj_464 *, u32);
extern Ent *net_client_record_alloc(Obj_464 *, u32);
extern s32 net_get_host_index(s32 *out, Obj_464 *ctx);
extern s32 net_find_free_stream_range(s32);
extern s32 net_find_free_object_ids(s32);

/* Host only: reserves `object_count` object ids and `record_count` transfer records for client `client`, sends
   them, then gives the client the next join order number and sends that. */
void net_assign_peer_ranges(Obj_464 *conn, u32 client, s32 object_count, s32 record_count) {
    Req_40 request;
    Res_30 response;
    u16 range_starts[2];
    s32 host_index;
    u32 join_order;
    Ent *peer;
    Ent *p;
    s32 t;
    u32 i;
    u32 highest_order;

    if (conn == 0) {
        return;
    }
    if (client >= 0x100) {
        return;
    }
    net_get_host_index(&host_index, conn);
    if (host_index == 0x100) {
        return;
    }
    if ((u32)host_index >= 0x100) {
        return;
    }
    if (dme_get_client(conn, client) == 0) {
        return;
    }
    if (conn->f404 != host_index) {
        return;
    }
    if (net_client_record_get(conn, client) != 0) {
        return;
    }
    peer = net_client_record_alloc(conn, client);
    if (peer == 0) {
        return;
    }
    if (object_count != 0) {
        t = net_find_free_object_ids(object_count) & 0xFFFF;
        peer->f8 = t;
        if (t != -1) {
            peer->fC = object_count;
        }
    }
    if (record_count != 0) {
        t = net_find_free_stream_range(record_count) & 0xFFFF;
        peer->f10 = t;
        if (t != -1) {
            peer->f14 = record_count;
        }
    }
    range_starts[0] = peer->f8;
    range_starts[1] = peer->f10;
    libc_memset(&request, 0, sizeof(request));
    request.f4 = 0x50;
    request.f34 = conn->max_clients;
    request.f8 = 9;
    request.payload_length = 4;
    request.payload = range_starts;
    request.connection = (s32)conn;
    request.fC = client;
    dme_route_message(&request, &response, 0);
    highest_order = 0;
    i = 0;
    do {
        p = dme_get_client(conn, i++);
        if (p != 0) {
            if (highest_order < p->f1C) {
                highest_order = p->f1C;
            }
        }
    } while (i < 0x100);
    highest_order += 1;
    if (highest_order > 0x0FFFFFFE) {
        highest_order = 1;
    }
    join_order = highest_order;
    p = dme_get_client(conn, client);
    if (p != 0) {
        p->f1C = join_order;
    }
    libc_memset(&request, 0, sizeof(request));
    request.f4 = 0x50;
    request.fC = client;
    request.f34 = conn->max_clients;
    request.f8 = 0x17;
    request.payload_length = 4;
    request.payload = &join_order;
    request.connection = (s32)conn;
    dme_route_message(&request, &response, 0);
}
