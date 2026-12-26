/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Sess {
    char _p0[0xC];
    s32 fC;
} Sess;

typedef struct Obj {
    char _p0[0x400];
    Sess *f400;
} Obj;

typedef struct Msg {
    u8 client;
    char _p1[0x7];
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    u16 f10;
    char _p12[0x4];
    char name[1];
} Msg;

typedef struct Ent {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    char name[1];
} Ent;

extern s32 net_client_record_get(s32 a0, u32 i);
extern void *net_client_record_alloc(s32 a0, u32 i);
extern void net_add_peer(s32 a, u32 b);
extern char *libc_strcpy(char *, char *);

/* Message handler: copies a client's main object, object and record ranges and name into its
   record, and adds the client if it is new. Returns the 0x24 bytes read. */
s32 net_handle_peer_info(Obj *conn, s32 arg1, s32 arg2, Msg *message)
{
    u32 client;
    Ent *peer;

    if (conn == 0) {
        return 0x24;
    }
    if (conn->f400 == 0) {
        return 0x24;
    }
    if ((u32)(conn->f400->fC - 4) < 2) {
        client = message->client;
        if (client >= 0x100) {
            return 0x24;
        }
        peer = (Ent *)net_client_record_get((s32)conn, client);
        if (peer == 0) {
            peer = net_client_record_alloc((s32)conn, client);
            if (peer == 0) {
                return 0x24;
            }
        }
        peer->f4 = message->f8;
        peer->f8 = message->fA;
        peer->fC = message->fC;
        peer->f10 = message->fE;
        peer->f14 = message->f10;
        libc_strcpy(peer->name, message->name);
        if (peer->f0 == 0) {
            net_add_peer((s32)conn, client);
        }
    }
    return 0x24;
}
