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
    s32 f460;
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
    void *f0;
    u8 f4;
    s32 f8;
    s32 *fC;
    u8 pad10[0x24];
    s32 f34;
    s32 f38;
    Note *f3C;
} Req;

typedef struct {
    s32 w[12];
} Out;

extern Hooks *net_object_context;
extern s32 dme_client_byte(s32);
extern void *libc_memset(void *, s32, u32);
extern s32 func_01EA0048(Conn *, s32 **);
extern s32 dme_route_message(Req *, Out *, s32);

/* Sends the connection's peer description to the target, with the list of players when the target is -1. */
void func_01EA0368(Conn *conn, s32 *target) {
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
            req.f0 = conn;
            req.f4 = 0x50;
            req.f34 = conn->f460;
            req.f8 = 0x16;
            req.f38 = 0x10;
            req.fC = target;
            req.f3C = &note;
            if (target == (s32 *)-1) {
                func_01EA0048(conn, &req.fC);
            }
            dme_route_message(&req, &out, 0);
        }
    }
}
