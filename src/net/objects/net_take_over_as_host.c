/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0xC];
    s32 fC;
    s32 f10;
    s32 f14;
    char _p18[4];
    s32 f1C;
    s32 f20;
} Client;

typedef struct {
    Client *clients[0x100];
    char _p400[4];
    s32 f404;
    char _p408[0x54];
    s32 f45C;
} Connection;

typedef struct {
    char _p0[0x124];
    s32 f124;
    char _p128[0x14];
    s32 f13C;
    void (*f140)(void *);
    s32 f144;
} Ctx;

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } Grp;

extern Ctx *net_object_context;

extern void dme_send_peer_description(Connection *, s32);
extern void func_01EA3B10(Connection *, s32);
extern Client *dme_get_client(Connection *, u32);
extern Grp *net_client_record_get(Connection *, u32);
extern s32 net_set_host_index(Connection *, u32);
extern void net_reset_peer_record(Connection *, u32);
extern void net_assign_peer_ranges(Connection *, u32, s32, s32);

/* Takes over as host when the lowest client waiting for it is this side: marks it,
   tells the application and connects to the other waiting clients. */
void net_take_over_as_host(Connection *conn) {
    void (*cb)(void *);
    Client *client;
    Grp *group;
    s32 count = 0;
    u32 host = 0x100;
    u32 i;

    if (conn == NULL || conn->f45C != 0) {
        return;
    }
    if ((u32)(net_object_context->f13C - 1) >= 2) {
        return;
    }
    for (i = 0; i < 0x100; i++) {
        client = dme_get_client(conn, i);
        if (client != NULL && client->f20 != 0) {
            if (client->fC == 0) {
                return;
            }
            if (client->fC == 5) {
                return;
            }
            if (client->fC == 3 && host == 0x100) {
                host = i;
            }
            if (client->fC == 4) {
                count++;
            }
        }
    }
    if (count != 0) {
        return;
    }
    if (host != conn->f404) {
        return;
    }
    group = net_client_record_get(conn, host);
    if (group == NULL) {
        conn->clients[host]->fC = 2;
        dme_send_peer_description(conn, -1);
        cb = net_object_context->f140;
        if (cb != NULL) {
            s32 buf[2];
            s32 v = net_object_context->f144;
            buf[0] = 0x16;
            buf[1] = v;
            cb(buf);
            net_object_context->f140 = NULL;
            net_object_context->f144 = 0;
            return;
        }
    }
    conn->clients[host]->fC = 5;
    conn->clients[host]->f1C = 1;
    net_set_host_index(conn, host);
    dme_send_peer_description(conn, -1);
    group->f8 = 0;
    group->f10 = 0;
    net_object_context->f124 = 1;
    func_01EA3B10(conn, 1);
    net_reset_peer_record(conn, host);
    if (net_object_context->f140 != NULL) {
        s32 buf[2];
        s32 v = net_object_context->f144;
        buf[0] = 0;
        buf[1] = v;
        net_object_context->f140(buf);
        net_object_context->f140 = NULL;
        net_object_context->f144 = 0;
    }
    for (i = 0; i < 0x100; i++) {
        client = dme_get_client(conn, i);
        if (client != NULL && client->f20 != 0 && client->fC == 3 && host != i) {
            net_assign_peer_ranges(conn, i, client->f10, client->f14);
        }
    }
}
