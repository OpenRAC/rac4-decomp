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
    s32 enabled;
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
} DmeStreamSettings;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x9C];
    void (*connect_callback)(Completion *);
    User *connect_user_data;
    void (*disconnect_callback)(Traffic *);
    User *disconnect_user_data;
    void (*client_join_callback)(Notice *);
    User *client_join_user_data;
    void (*fBC)(Completion *);
    User *fC0;
    s32 network_status_callback;
    s32 network_status_user_data;
    void (*status_callback)(Notice *);
    User *status_user_data;
    DmeStreamSettings stream_settings;
    u8 padF4[0x144 - 0xF4];
    s32 f144;
    s32 f148;
    void (*f14C)(Data *);
    User *f150;
    s32 use_id_table;
    s32 time_sync_enabled;
    s32 f15C;
    s32 f160;
} DmeJoinSettings;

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
    s32 status;
    Session *connection;
} DmeJoinResult;

typedef struct {
    s32 f0;
    s32 (*open)(Connection *, s32, DmeStreamSettings *);
    void (*close)(Connection *);
    u8 padC[0x70 - 0xC];
    void (*f70)(void);
} DmeStreamApi;

typedef struct { u8 pad0[0x44]; void (*f44)(Connection *, s32); } DmeObjectApi;
typedef struct { u8 pad0[0x34]; s32 (*connect)(s32, Info *, void (*)(u16, s32, s32, Connection *)); } PeerTransportApi;

extern DmeStreamApi *dme_stream_api;
extern DmeObjectApi *net_object_context;
extern PeerTransportApi *net_transport_api;
extern void *libc_memset(void *, s32, u32);
extern s32 dme_address_get_binary(Entry *p, s32 *kind, Address *dst, u16 *a, u16 *b);
extern s32 dme_set_status_callback(s32, s32);
extern u32 dme_get_clock_ms(void);
extern s32 dme_create_peer_session(Connection *, s32, s32, s32, s32, s32, s32, s32, s32, void (*)(void));
extern void dme_update_connections(void);
extern s32 dme_ensure_connection(u32, Connection **);
extern void dme_on_peer_ready(u16, s32, s32, Connection *);
extern s32 net_id_table_create(void **);

typedef struct {
    Connection *connection;
} Slot;

/* Joins a session with the caller's settings: takes a free connection, copies the callbacks, hands both addresses of
 * the source to the transport and, without a completion callback, waits up to thirty seconds for the answer. */
s32 dme_open_peer(DmeJoinSettings *settings, Source *source, DmeJoinResult *result) {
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
    DmeStreamSettings *server;

    slot.connection = 0;
    if (result == 0) {
        return 0x17;
    }
    result->status = 3;
    result->f0 = 1;
    if (settings == 0 || source == 0) {
        result->status = 0x17;
        return 0x17;
    }
    if (settings->f0 == 0) {
        result->status = 0x26;
        return 0x26;
    }
    if (settings->f4 <= 0 || source->f0 != SOURCE_TWO) {
        result->status = 0x17;
        return 0x17;
    }
    result->status = dme_ensure_connection(0, &slot.connection);
    if (result->status != 0) {
        return result->status;
    }
    if (slot.connection == 0) {
        return result->status;
    }
    slot.connection->f4A4 = settings->time_sync_enabled;
    server = &settings->stream_settings;
    if (dme_stream_api != 0 && server->enabled == 1) {
        result->status = dme_create_peer_session(slot.connection, 0, slot.connection->f4A4, settings->f4,
                                   settings->f15C, settings->f160, 1, server->f8, server->f1C, dme_stream_api->f70);
    } else {
        result->status = dme_create_peer_session(slot.connection, 0, slot.connection->f4A4, settings->f4,
                                   settings->f15C, settings->f160, 0, 0, 0, 0);
    }
    if (result->status != 0 || slot.connection->f474 == 0) {
        return result->status;
    }
    if (net_object_context != 0) {
        net_object_context->f44(slot.connection, 0x100);
    }
    slot.connection->f458 = 1;
    slot.connection->f42C = settings->connect_user_data;
    slot.connection->f460 = settings->f4;
    slot.connection->f434 = settings->disconnect_user_data;
    slot.connection->f428 = settings->connect_callback;
    slot.connection->f438 = settings->client_join_callback;
    slot.connection->f43C = settings->client_join_user_data;
    slot.connection->f404 = 0x100;
    slot.connection->f444 = settings->fC0;
    slot.connection->f44C = settings->status_user_data;
    slot.connection->f464 = settings->f144;
    slot.connection->f468 = source->f0;
    slot.connection->f430 = settings->disconnect_callback;
    slot.connection->f440 = settings->fBC;
    slot.connection->f448 = settings->status_callback;
    slot.connection->f498 = settings->f14C;
    slot.connection->f400 = 0;
    result->connection = (Session *)slot.connection;
    slot.connection->f49C = settings->f150;
    slot.connection->f4A0 = settings->use_id_table;
    if (slot.connection->f4A0 != 0) {
        net_id_table_create(&slot.connection->f40C);
    }
    error = dme_set_status_callback(settings->network_status_callback, settings->network_status_user_data);
    if (error == 0 && settings->stream_settings.enabled == 1) {
        error = dme_stream_api->open(slot.connection, settings->f4, server);
    }
    if (error != 0) {
        if (dme_stream_api != 0) {
            dme_stream_api->close(slot.connection);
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
        result->status = error;
        if (result->status != 0) {
            return result->status;
        }
    }
    slot.connection->f454 = LINK_PENDING;
    info_ptr = &info;
    libc_memset(info_ptr, 0, sizeof(info));
    entry = source->entries;
    for (i = 0; i < 2; i++, entry++) {
        dme_address_get_binary(entry, &kind, &addr, &a, &b);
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
    if (net_transport_api->connect(slot.connection->f474, &info, dme_on_peer_ready) != 0) {
        result->status = 0x25;
        return 0x25;
    }
    if (settings->connect_callback == 0) {
        deadline = dme_get_clock_ms() + 30000;
        while (slot.connection->f454 == LINK_PENDING) {
            if (dme_get_clock_ms() > deadline) {
                result->status = 0xE;
                slot.connection->f454 = LINK_IDLE;
                return 0xE;
            }
            dme_update_connections();
        }
        if (slot.connection->f404 == 0x100 || slot.connection->f454 == LINK_CLOSED) {
            result->status = 3;
            return 3;
        }
    }
    result->status = 0;
    return 0;
}
