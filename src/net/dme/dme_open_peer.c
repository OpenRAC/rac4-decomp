/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef enum { SOURCE_NONE, SOURCE_ONE, SOURCE_TWO } SourceKind;
typedef struct User User;
typedef struct Client Client;
typedef struct Session Session;
typedef struct Notice Notice;
typedef struct Traffic Traffic;
typedef struct Data Data;

typedef struct Connection Connection;

typedef enum { LINK_IDLE, LINK_READY, LINK_PENDING, LINK_CLOSED } LinkState;

typedef struct {
    Connection *connection;
    LinkState state;
    s32 result;
    s32 reason;
    User *user;
} Completion;

typedef struct { u8 b[8]; } Address;

typedef struct {
    s32 kind;
    Address addr;
    u8 padC[8];
    u16 f14;
    u16 f16;
} Entry;

typedef struct {
    SourceKind f0;
    Entry entries[2];
} Source;

typedef struct {
    Address addr0;
    Address addr1;
    s32 port0;
    s32 port1;
    s32 port2;
} Info;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
} Server;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x9C];
    void (*fA4)(Completion *);
    User *fA8;
    void (*fAC)(Traffic *);
    User *fB0;
    void (*fB4)(Notice *);
    User *fB8;
    void (*fBC)(Completion *);
    User *fC0;
    s32 fC4;
    s32 fC8;
    void (*fCC)(Notice *);
    User *fD0;
    Server fD4;
    u8 padF4[0x144 - 0xF4];
    s32 f144;
    s32 f148;
    void (*f14C)(Data *);
    User *f150;
    s32 f154;
    s32 f158;
    s32 f15C;
    s32 f160;
} Settings;

struct Connection {
    Client *clients[256];
    Client *f400;
    s32 f404;
    s32 f408;
    void *f40C;
    u8 pad410[0x18];
    void (*f428)(Completion *);
    User *f42C;
    void (*f430)(Traffic *);
    User *f434;
    void (*f438)(Notice *);
    User *f43C;
    void (*f440)(Completion *);
    User *f444;
    void (*f448)(Notice *);
    User *f44C;
    s32 f450;
    LinkState f454;
    s32 f458;
    s32 f45C;
    s32 f460;
    s32 f464;
    SourceKind f468;
    u8 pad46C[8];
    s32 f474;
    u8 pad478[0x498 - 0x478];
    void (*f498)(Data *);
    User *f49C;
    s32 f4A0;
    s32 f4A4;
};

typedef struct {
    s32 f0;
    s32 f4;
    Session *f8;
} Result;

typedef struct {
    s32 f0;
    s32 (*f4)(Connection *, s32, Server *);
    void (*f8)(Connection *);
    u8 padC[0x70 - 0xC];
    void (*f70)(void);
} Handler;

typedef struct { u8 pad0[0x44]; void (*f44)(Connection *, s32); } Observer;
typedef struct { u8 pad0[0x34]; s32 (*f34)(s32, Info *, void (*)(u16, s32, s32, Connection *)); } Transport;

extern Handler *D_00167F30;
extern Observer *net_object_context;
extern Transport *net_transport_api;
extern void *libc_memset(void *, s32, u32);
extern s32 func_01E9EE28(Entry *p, s32 *kind, Address *dst, u16 *a, u16 *b);
extern s32 dme_set_status_callback(s32, s32);
extern u32 func_01EA0BD0(void);
extern s32 func_01EA1E48(Connection *, s32, s32, s32, s32, s32, s32, s32, s32, void (*)(void));
extern void func_01EA3E08(void);
extern s32 dme_ensure_connection(u32, Connection **);
extern void dme_on_peer_ready(u16, s32, s32, Connection *);
extern s32 net_id_table_create(void **);

typedef struct {
    Connection *connection;
} Slot;

/* Joins a session with the caller's settings: takes a free connection, copies the callbacks, hands both addresses of
 * the source to the transport and, without a completion callback, waits up to thirty seconds for the answer. */
s32 dme_open_peer(Settings *settings, Source *source, Result *result) {
    Info info;
    Info *info_ptr;
    Completion event;
    Address addr;
    u16 a;
    u16 b;
    Slot slot;
    s32 kind;
    Entry *entry;
    u32 i;
    s32 error;
    u32 deadline;
    Server *server;

    slot.connection = 0;
    if (result == 0) {
        return 0x17;
    }
    result->f4 = 3;
    result->f0 = 1;
    if (settings == 0 || source == 0) {
        result->f4 = 0x17;
        return 0x17;
    }
    if (settings->f0 == 0) {
        result->f4 = 0x26;
        return 0x26;
    }
    if (settings->f4 <= 0 || source->f0 != SOURCE_TWO) {
        result->f4 = 0x17;
        return 0x17;
    }
    result->f4 = dme_ensure_connection(0, &slot.connection);
    if (result->f4 != 0) {
        return result->f4;
    }
    if (slot.connection == 0) {
        return result->f4;
    }
    slot.connection->f4A4 = settings->f158;
    server = &settings->fD4;
    if (D_00167F30 != 0 && server->f4 == 1) {
        result->f4 = func_01EA1E48(slot.connection, 0, slot.connection->f4A4, settings->f4,
                                   settings->f15C, settings->f160, 1, server->f8, server->f1C, D_00167F30->f70);
    } else {
        result->f4 = func_01EA1E48(slot.connection, 0, slot.connection->f4A4, settings->f4,
                                   settings->f15C, settings->f160, 0, 0, 0, 0);
    }
    if (result->f4 != 0 || slot.connection->f474 == 0) {
        return result->f4;
    }
    if (net_object_context != 0) {
        net_object_context->f44(slot.connection, 0x100);
    }
    slot.connection->f458 = 1;
    slot.connection->f42C = settings->fA8;
    slot.connection->f460 = settings->f4;
    slot.connection->f434 = settings->fB0;
    slot.connection->f428 = settings->fA4;
    slot.connection->f438 = settings->fB4;
    slot.connection->f43C = settings->fB8;
    slot.connection->f404 = 0x100;
    slot.connection->f444 = settings->fC0;
    slot.connection->f44C = settings->fD0;
    slot.connection->f464 = settings->f144;
    slot.connection->f468 = source->f0;
    slot.connection->f430 = settings->fAC;
    slot.connection->f440 = settings->fBC;
    slot.connection->f448 = settings->fCC;
    slot.connection->f498 = settings->f14C;
    slot.connection->f400 = 0;
    result->f8 = (Session *)slot.connection;
    slot.connection->f49C = settings->f150;
    slot.connection->f4A0 = settings->f154;
    if (slot.connection->f4A0 != 0) {
        net_id_table_create(&slot.connection->f40C);
    }
    error = dme_set_status_callback(settings->fC4, settings->fC8);
    if (error == 0 && settings->fD4.f4 == 1) {
        error = D_00167F30->f4(slot.connection, settings->f4, server);
    }
    if (error != 0) {
        if (D_00167F30 != 0) {
            D_00167F30->f8(slot.connection);
        }
        slot.connection->f454 = LINK_CLOSED;
        if (slot.connection->f428 != 0) {
            libc_memset(&event, 0, sizeof(event));
            event.connection = 0;
            event.state = LINK_CLOSED;
            event.result = 1;
            event.reason = 3;
            event.user = slot.connection->f42C;
            slot.connection->f428(&event);
        }
        result->f4 = error;
        if (result->f4 != 0) {
            return result->f4;
        }
    }
    slot.connection->f454 = LINK_PENDING;
    info_ptr = &info;
    libc_memset(info_ptr, 0, sizeof(info));
    entry = source->entries;
    for (i = 0; i < 2; i++, entry++) {
        func_01E9EE28(entry, &kind, &addr, &a, &b);
        switch (kind) {
        case 2:
        case 5:
        case 7:
            info_ptr->addr0 = addr;
            info.port0 = a;
            info.port2 = b;
            break;
        case 1:
        case 4:
        case 6:
            info.addr1 = addr;
            info.port1 = a;
            info.port2 = b;
            break;
        case 0:
        case 3:
            break;
        }
    }
    if (net_transport_api->f34(slot.connection->f474, &info, dme_on_peer_ready) != 0) {
        result->f4 = 0x25;
        return 0x25;
    }
    if (settings->fA4 == 0) {
        deadline = func_01EA0BD0() + 30000;
        while (slot.connection->f454 == LINK_PENDING) {
            if (func_01EA0BD0() > deadline) {
                result->f4 = 0xE;
                slot.connection->f454 = LINK_IDLE;
                return 0xE;
            }
            func_01EA3E08();
        }
        if (slot.connection->f404 == 0x100 || slot.connection->f454 == LINK_CLOSED) {
            result->f4 = 3;
            return 3;
        }
    }
    result->f4 = 0;
    return 0;
}
