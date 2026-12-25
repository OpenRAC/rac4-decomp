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

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
} Server;

typedef struct {
    s32 f0;
    void (*f4)(Completion *);
    User *f8;
    void (*fC)(Completion *);
    User *f10;
    void (*f14)(Notice *);
    User *f18;
    void (*f1C)(Notice *);
    User *f20;
    void (*f24)(Traffic *);
    User *f28;
    s32 f2C;
    Server f30;
    u8 pad50[0xA0 - 0x50];
    s32 fA0;
    s32 fA4;
    void (*fA8)(Data *);
    User *fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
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
    void (*f430)(Completion *);
    User *f434;
    void (*f438)(Notice *);
    User *f43C;
    void (*f440)(Notice *);
    User *f444;
    void (*f448)(Traffic *);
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
typedef struct { u8 pad0[0x2C]; s32 (*f2C)(s32, s32 *); } Transport;

extern Handler *D_00167F30;
extern Observer *net_object_context;
extern Transport *net_transport_api;
extern s32 D_00167F58;
extern void *libc_memset(void *, s32, u32);
extern s32 func_01EA1E48(Connection *, s32, s32, s32, s32, s32, s32, s32, s32, void (*)(void));
extern void func_01EA21A0(Connection *, s32, s32, s32, s32);
extern s32 dme_ensure_connection(u32, Connection **);
extern s32 dme_ensure_client(Connection *, u32, Client **);
extern s32 func_01EABC80(void);
extern s32 net_id_table_create(void **);

typedef struct {
    Connection *connection;
} Slot;

/* Opens a session with the caller's settings: takes a free connection, sets up its transport and its own client,
 * copies the callbacks, and starts or refuses it. The connection and the error go into result. */
s32 func_01EA33C0(Settings *settings, Result *result) {
    Completion event;
    Completion *e;
    Slot slot;
    Client *client;
    Server *server;
    s32 error = 0;

    slot.connection = 0;
    client = 0;
    if (result == 0) {
        return 0x17;
    }
    result->f4 = 0x1D;
    result->f0 = 1;
    if (settings == 0) {
        result->f4 = 0x17;
        return 0x17;
    }
    if (settings->f0 == 0) {
        result->f4 = 0x26;
        return 0x26;
    }
    if (settings->f2C == 0 || settings->f4 == 0) {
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
    if (settings->fB4 != 0) {
        if (D_00167F58 != 0) {
            result->f4 = 0x2F;
            return 0x2F;
        }
        func_01EABC80();
        D_00167F58 = 1;
    }
    slot.connection->f4A4 = settings->fB4;
    server = &settings->f30;
    if (D_00167F30 != 0) {
        result->f4 = func_01EA1E48(slot.connection, settings->fA4, slot.connection->f4A4, settings->f2C, settings->fB8,
                                   settings->fBC, server->f4, server->f8, server->f1C, D_00167F30->f70);
    } else {
        result->f4 = func_01EA1E48(slot.connection, settings->fA4, slot.connection->f4A4, settings->f2C, settings->fB8,
                                   settings->fBC, 0, 0, 0, 0);
    }
    if (result->f4 != 0 || slot.connection->f474 == 0) {
        return result->f4;
    }
    result->f4 = dme_ensure_client(slot.connection, 0, &client);
    if (result->f4 != 0) {
        return result->f4;
    }
    if (client == 0) {
        return result->f4;
    }
    if (net_object_context != 0) {
        net_object_context->f44(slot.connection, 0x100);
    }
    slot.connection->f458 = 1;
    slot.connection->f42C = settings->f8;
    slot.connection->f460 = settings->f2C;
    slot.connection->f434 = settings->f10;
    slot.connection->f464 = settings->fA0;
    slot.connection->f43C = settings->f18;
    slot.connection->f428 = settings->f4;
    slot.connection->f438 = settings->f14;
    slot.connection->f444 = settings->f20;
    slot.connection->f44C = settings->f28;
    slot.connection->f430 = settings->fC;
    slot.connection->f440 = settings->f1C;
    slot.connection->f448 = settings->f24;
    slot.connection->f498 = settings->fA8;
    slot.connection->f49C = settings->fAC;
    slot.connection->f468 = SOURCE_TWO;
    slot.connection->f4A0 = settings->fB0;
    if (slot.connection->f4A0 != 0) {
        net_id_table_create(&slot.connection->f40C);
    }
    slot.connection->f454 = LINK_PENDING;
    slot.connection->f404 = 0x100;
    result->f8 = (Session *)slot.connection;
    slot.connection->f400 = 0;
    if (settings->f30.f4 == 1) {
        error = D_00167F30->f4(slot.connection, settings->f2C, server);
    }
    if (error != 0) {
        if (D_00167F30 != 0) {
            D_00167F30->f8(slot.connection);
        }
        slot.connection->f454 = LINK_CLOSED;
        if (slot.connection->f428 != 0) {
            e = &event;
            libc_memset(e, 0, sizeof(event));
            event.connection = 0;
            event.state = LINK_CLOSED;
            event.result = 1;
            event.reason = error;
            event.user = slot.connection->f42C;
            slot.connection->f428(e);
        }
        result->f4 = error;
        return error;
    }
    if (net_transport_api->f2C(slot.connection->f474, &slot.connection->f404) == 0) {
        slot.connection->f400 = client;
        func_01EA21A0(slot.connection, slot.connection->f404, 1, 1, 0);
        result->f4 = 0;
    } else {
        func_01EA21A0(slot.connection, 0x100, 0, 0, 1);
        result->f4 = 3;
    }
    return result->f4;
}
