/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xC];
    u8 fC;
    u8 padD[3];
    u8 f10;
    u8 pad11[3];
    u8 f14;
    u8 pad15[7];
    s32 f1C;
} Peer;

typedef struct {
    u8 pad00[0x400];
    Peer *peer;
    s32 owner;
    u8 pad408[0x58];
    s32 max_clients;
    s32 f464;
} Conn;

typedef struct {
    u8 index, owner, a, b;
    u16 h4;
    s32 f8;
    s32 fC;
} Note;

typedef struct {
    u8 pad00[0x18];
    s32 (*time)(u16 *);
} Hooks;

typedef struct {
    void *connection;
    u8 f4;
    s32 f8;
    s32 *targets;
    u8 pad10[0x24];
    s32 max_clients;
    s32 payload_size;
    Note *payload;
} Req;

typedef struct {
    s32 w[12];
} Out;

extern Hooks *net_object_context;
extern s32 dme_client_byte(s32);
extern void *libc_memset(void *, s32, u32);
extern s32 dme_get_connected_recipients(Conn *, s32 **);
extern s32 dme_route_message(Req *, Out *, s32);

/* Sends the connection's peer description to the target, with the list of players when the target is -1. */
void dme_send_peer_description(Conn *conn, s32 *target) {
    s32 owner = conn->owner;
    s32 status = 0;
    Peer *peer;
    Note note;
    Req req;
    Out out;

    if (owner != 0x100 && (peer = conn->peer) != 0) {
        note.owner = dme_client_byte(owner);
        note.index = peer->fC;
        note.a = peer->f10;
        note.b = peer->f14;
        note.f8 = peer->f1C;
        note.fC = conn->f464;
        if (net_object_context != 0) {
            status = net_object_context->time(&note.h4);
        } else {
            note.h4 = 0;
        }
        if (status == 0) {
            libc_memset(&req, 0, sizeof(req));
            req.connection = conn;
            req.f4 = 0x50;
            req.max_clients = conn->max_clients;
            req.f8 = 0x16;
            req.payload_size = 0x10;
            req.targets = target;
            req.payload = &note;
            if (target == (s32 *)-1) {
                dme_get_connected_recipients(conn, &req.targets);
            }
            dme_route_message(&req, &out, 0);
        }
    }
}
