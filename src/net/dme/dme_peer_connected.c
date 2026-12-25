/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 w[11]; } Sub_2c;
typedef struct { void *obj; u8 f4; char _p5[3]; s32 f8; Sub_2c sub; s32 f38; s32 f3C; } Req_40;
typedef struct { s32 f0; Sub_2c sub; } Res_30;
typedef struct {
    u8 f0;
    u8 f1;
    u8 _p2[2];
    NetAddressWords addr;
    u8 fC[0x44];
} Msg_50;

typedef struct Entry {
    NetAddressWords addr;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} Entry;

typedef struct Obj {
    u8 _p0[0x400];
    Entry *f400;
    s32 f404;
    u8 _p408[0x438 - 0x408];
    void (*f438)(void *);
    s32 f43C;
    u8 _p440[0x448 - 0x440];
    void (*f448)(void *);
    s32 f44C;
    u32 f450;
    s32 f454;
    u8 _p458[0x45C - 0x458];
    s32 f45C;
    s32 f460;
    u8 _p464[0x468 - 0x464];
    s32 f468;
    u8 f46C;
    u8 _p46D[0x4A8 - 0x46D];
    s32 f4A8;
} Obj;

extern void *libc_memset(void *, s32, s32);
extern s32 dme_ensure_client(Obj *, s32, Entry **);
extern void func_01EA0368(Obj *, s32);
extern s32 func_01EA47E8(Obj *, u32);
extern s32 dme_client_byte(s32);
extern s32 dme_get_key(s32, u8 *);
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);
extern s32 dme_client_timing(s32);
extern void net_clock_read(void *);
extern u8 *net_object_context[];

/* Takes the address and port a client connected from, records them in its entry and announces
   the client; once the pending count runs out it raises the status callback. A host also sends
   the client its join record. */
void dme_peer_connected(Obj *connection, u32 client, NetAddressWords address, s32 port)
{
    Msg_50 msg;
    Req_40 req;
    Res_30 res;
    s32 blk0[4];
    u8 sp10[0x10];
    struct { void *obj; s32 idx; void *str; s32 fC; s32 f10; void *f14; s32 f18; s32 f1C; } blk20;
    Entry *entry = 0;
    s32 id = 0x100;
    s32 ret;
    s32 k;

    if (client < 0x100 && connection != 0) {
        ret = dme_ensure_client(connection, client, &entry);
        if (ret == 0 && entry != 0) {
            if (entry->f20 != 0) {
                if (connection->f468 != 4) {
                    func_01EA0368(connection, client);
                }
            } else {
                if (connection->f45C != 0 && --connection->f45C == 0) {
                    u32 v1 = connection->f450;
                    if (!(v1 & 1) && connection->f4A8 == 0) {
                        connection->f450 = v1 | 1;
                        connection->f4A8 = 1;
                        if (connection->f448 != 0) {
                            libc_memset(blk0, 0, 0x10);
                            k = connection->f450;
                            blk0[3] = connection->f44C;
                            blk0[1] = k;
                            blk0[0] = (s32)connection;
                            blk0[2] = 0;
                            connection->f448(blk0);
                        }
                    }
                }
                entry->addr = address;
                entry->f8 = port;
                entry->f20 = 1;
                entry = connection->f400;
                if (entry != 0) {
                    if (entry->f20 != 0 && connection->f468 == 4) {
                        entry = (Entry *)func_01EA47E8(connection, client);
                        if (ret == 0 && entry != 0) {
                            entry->fC = 2;
                            entry->f10 = 0;
                            entry->f14 = 0;
                            entry->f1C = 0;
                            func_01EA8C38(sp10, entry->addr);
                            libc_memset(&blk20, 0, 0x18);
                            blk20.str = sp10;
                            blk20.fC = entry->fC;
                            blk20.obj = connection;
                            blk20.idx = client;
                            blk20.f10 = 0;
                            blk20.f14 = (void *)connection->f43C;
                            connection->f438(&blk20);
                            entry->f28 = 1;
                        } else {
                            return;
                        }
                    }
                    if (connection->f454 == 1 && connection->f468 != 4) {
                        msg.f1 = dme_client_byte(connection->f404);
                        entry = (Entry *)func_01EA47E8(connection, msg.f1);
                        if (entry != 0) {
                            msg.addr = entry->addr;
                            msg.f0 = connection->f46C;
                            dme_get_key(0, msg.fC);
                            libc_memset(&req, 0, 0x40);
                            req.f4 = 0x50;
                            req.sub.w[10] = connection->f460;
                            req.f8 = 0x10;
                            req.f38 = 0x4C;
                            req.f3C = (s32)&msg;
                            req.obj = connection;
                            req.sub.w[0] = client;
                            dme_route_message(&req, &res, 0);
                            func_01EA0368(connection, client);
                            if (net_object_context[0] != 0) {
                                ((void (*)(void *, Obj *))*(void **)(net_object_context[0] + 0x30))(&id, connection);
                            }
                            if (connection->f468 == 2 && connection->f404 == id) {
                                s32 p = dme_client_timing(client);
                                if (p != 0) {
                                    net_clock_read((void *)(p + 0x198));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
