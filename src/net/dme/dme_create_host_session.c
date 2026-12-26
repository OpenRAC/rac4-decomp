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
    s32 version;
    void (*on_complete)(Completion *);
    User *complete_user;
    void (*fC)(Completion *);
    User *f10;
    void (*on_notice)(Notice *);
    User *notice_user;
    void (*f1C)(Notice *);
    User *f20;
    void (*on_ready)(Traffic *);
    User *ready_user;
    s32 max_clients;
    Server voice_config;
    u8 pad50[0xA0 - 0x50];
    s32 fA0;
    s32 fA4;
    void (*on_data)(Data *);
    User *data_user;
    s32 use_id_table;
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
    s32 error_code;
    Session *session;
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

extern Handler *dme_stream_api;
extern Observer *net_object_context;
extern Transport *net_transport_api;
extern s32 dme_room_clock_running;
extern void *libc_memset(void *, s32, u32);
extern s32 dme_create_peer_session(Connection *, s32, s32, s32, s32, s32, s32, s32, s32, void (*)(void));
extern void dme_select_or_drop_peer(Connection *, s32, s32, s32, s32);
extern s32 dme_ensure_connection(u32, Connection **);
extern s32 dme_ensure_client(Connection *, u32, Client **);
extern s32 net_latency_reset(void);
extern s32 net_id_table_create(void **);

typedef struct {
    Connection *connection;
} Slot;

/* Opens a session with the caller's settings: takes a free connection, sets up its transport and its own client,
 * copies the callbacks, and starts or refuses it. The connection and the error go into result. */
s32 dme_create_host_session(Settings *settings, Result *result) {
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
    result->error_code = 0x1D;
    result->f0 = 1;
    if (settings == 0) {
        result->error_code = 0x17;
        return 0x17;
    }
    if (settings->version == 0) {
        result->error_code = 0x26;
        return 0x26;
    }
    if (settings->max_clients == 0 || settings->on_complete == 0) {
        result->error_code = 0x17;
        return 0x17;
    }
    result->error_code = dme_ensure_connection(0, &slot.connection);
    if (result->error_code != 0) {
        return result->error_code;
    }
    if (slot.connection == 0) {
        return result->error_code;
    }
    if (settings->fB4 != 0) {
        if (dme_room_clock_running != 0) {
            result->error_code = 0x2F;
            return 0x2F;
        }
        net_latency_reset();
        dme_room_clock_running = 1;
    }
    slot.connection->f4A4 = settings->fB4;
    server = &settings->voice_config;
    if (dme_stream_api != 0) {
        result->error_code = dme_create_peer_session(slot.connection, settings->fA4, slot.connection->f4A4, settings->max_clients, settings->fB8,
                                   settings->fBC, server->f4, server->f8, server->f1C, dme_stream_api->f70);
    } else {
        result->error_code = dme_create_peer_session(slot.connection, settings->fA4, slot.connection->f4A4, settings->max_clients, settings->fB8,
                                   settings->fBC, 0, 0, 0, 0);
    }
    if (result->error_code != 0 || slot.connection->f474 == 0) {
        return result->error_code;
    }
    result->error_code = dme_ensure_client(slot.connection, 0, &client);
    if (result->error_code != 0) {
        return result->error_code;
    }
    if (client == 0) {
        return result->error_code;
    }
    if (net_object_context != 0) {
        net_object_context->f44(slot.connection, 0x100);
    }
    slot.connection->f458 = 1;
    slot.connection->f42C = settings->complete_user;
    slot.connection->f460 = settings->max_clients;
    slot.connection->f434 = settings->f10;
    slot.connection->f464 = settings->fA0;
    slot.connection->f43C = settings->notice_user;
    slot.connection->f428 = settings->on_complete;
    slot.connection->f438 = settings->on_notice;
    slot.connection->f444 = settings->f20;
    slot.connection->f44C = settings->ready_user;
    slot.connection->f430 = settings->fC;
    slot.connection->f440 = settings->f1C;
    slot.connection->f448 = settings->on_ready;
    slot.connection->f498 = settings->on_data;
    slot.connection->f49C = settings->data_user;
    slot.connection->f468 = SOURCE_TWO;
    slot.connection->f4A0 = settings->use_id_table;
    if (slot.connection->f4A0 != 0) {
        net_id_table_create(&slot.connection->f40C);
    }
    slot.connection->f454 = LINK_PENDING;
    slot.connection->f404 = 0x100;
    result->session = (Session *)slot.connection;
    slot.connection->f400 = 0;
    if (settings->voice_config.f4 == 1) {
        error = dme_stream_api->f4(slot.connection, settings->max_clients, server);
    }
    if (error != 0) {
        if (dme_stream_api != 0) {
            dme_stream_api->f8(slot.connection);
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
        result->error_code = error;
        return error;
    }
    if (net_transport_api->f2C(slot.connection->f474, &slot.connection->f404) == 0) {
        slot.connection->f400 = client;
        dme_select_or_drop_peer(slot.connection, slot.connection->f404, 1, 1, 0);
        result->error_code = 0;
    } else {
        dme_select_or_drop_peer(slot.connection, 0x100, 0, 0, 1);
        result->error_code = 3;
    }
    return result->error_code;
}
