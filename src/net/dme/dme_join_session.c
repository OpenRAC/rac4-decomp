/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef enum { SOURCE_NONE, SOURCE_ONE, SOURCE_TWO, SOURCE_THREE, SOURCE_FOUR } SourceKind;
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
    u16 port;
    u16 second_port;
} Entry;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
} Server;

typedef struct {
    s32 version;
    s32 max_clients;
    u8 pad8[0x9C];
    void (*on_complete)(Completion *);
    User *complete_user;
    void (*fAC)(Completion *);
    User *fB0;
    void (*on_notice)(Notice *);
    User *notice_user;
    void (*fBC)(Notice *);
    User *fC0;
    s32 fC4;
    s32 fC8;
    void (*on_ready)(Completion *);
    User *ready_user;
    Server voice_config;
    u8 padF4[0x144 - 0xF4];
    s32 f144;
    s32 port;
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
    void (*f430)(Completion *);
    User *f434;
    void (*f438)(Notice *);
    User *f43C;
    void (*f440)(Notice *);
    User *f444;
    void (*f448)(Completion *);
    User *f44C;
    s32 f450;
    LinkState f454;
    s32 f458;
    s32 f45C;
    s32 f460;
    s32 f464;
    SourceKind f468;
    s32 f46C;
    s32 f470;
    s32 f474;
    u8 pad478[0x498 - 0x478];
    void (*f498)(Data *);
    User *f49C;
    s32 f4A0;
    s32 f4A4;
};

typedef struct {
    s32 f0;
    s32 (*f4)(Connection *, s32, Server *);
    void (*f8)(Connection *);
    u8 padC[0x70 - 0xC];
    void (*f70)(void);
} Handler;

typedef struct { u8 pad0[0x44]; void (*f44)(Connection *, s32); } Observer;

typedef struct { u8 b[17]; } Key;

typedef struct {
    SourceKind f0;
    Entry f4;
    Entry f1C;
    s32 f34;
    u8 f38[0x40];
    Key f78;
    Key f89;
} Source;

typedef struct {
    s32 f0;
    s32 error_code;
    Session *session;
} Result;

typedef struct {
    s32 f0;
    Address address;
    s32 port;
    s32 f10;
    s32 local_port;
    u8 *f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 *key_data;
    s32 key_size;
    u8 f34;
    u8 f35;
    u8 pad36[2];
    User * user_data;
    void (*join_result_handler)(u8 *, s32, s32, s32, s32);
    s32 (*client_event_handler)();
    void (*server_message_handler)(s32, s32, s32, s32);
    void (*disconnect_handler)(u8 *, s32);
    void (*transport_event_handler)();
    void (*id_update_handler)();
    void (*session_event_handler)();
    s32 f58;
} Options;

typedef struct {
    s32 (*open)(s32 *, Options *);
    u8 pad4[0x10];
    s32 (*close)(s32, s32);
    u8 pad18[0x38];
    void (*init_options)(Options *);
} Methods;

extern Methods *net_session_api;
extern Handler *dme_stream_api;
extern Observer *net_object_context;
extern s32 dme_join_timeout_ms;
extern void *libc_memset(void *, s32, u32);
extern s32 dme_address_get_binary(Entry *p, s32 *kind, Address *dst, u16 *a, u16 *b);
extern s32 dme_server_slot(s32);
extern s32 dme_on_client_event();
extern void dme_on_server_message(s32, s32, s32, s32);
extern void dme_on_join_result(u8 *, s32, s32, s32, s32);
extern void dme_on_disconnect(u8 *, s32);
extern s32 dme_set_current_server(Entry *);
extern s32 dme_map_transport_error(s32);
extern Connection *dme_alloc_connection(void);
extern s32 dme_install_connection(s32, Connection *);
extern s32 dme_free_unlinked_connection(Connection *);
extern s32 dme_set_target_address(Connection *, Address *);
extern void dme_on_transport_event();
extern void dme_on_session_event();
extern void dme_apply_id_update();
extern s32 net_id_table_create(void **);

/* Joins a session over the network: checks the target and the settings, packs both keys, fills the options of the
 * transport and opens it, then sets up a new connection. The connection and the error go into result. */
s32 dme_join_session(Settings *settings, Source *source, Result *result) {
    Options options;
    u8 keys[256];
    u16 a;
    u16 b;
    s32 kind;
    s32 handle;
    s32 opened;
    Connection *connection;
    u8 *data = 0;
    u16 size = 0;
    s32 error = 1;

    if (result == 0) {
        return 0x17;
    }
    result->f0 = error;
    result->error_code = 3;
    result->session = 0;
    if (settings == 0) {
        result->error_code = 0x17;
        return 0x17;
    }
    if (source == 0) {
        result->error_code = 0x17;
        return 0x17;
    }
    if (settings->version == 0) {
        result->error_code = 0x26;
        return 0x26;
    }
    if (settings->max_clients <= 0) {
        result->error_code = 0x17;
        return 0x17;
    }
    if (source->f0 != SOURCE_ONE && source->f0 != SOURCE_THREE && source->f0 != SOURCE_FOUR) {
        result->error_code = 0x17;
        return 0x17;
    }
    if (source->f1C.kind == 3) {
        dme_set_current_server(&source->f1C);
    }
    if ((s8)source->f78.b[0] != 0 && (s8)source->f89.b[0] != 0) {
        libc_memset(keys, 0, sizeof(keys));
        data = keys;
        *(Key *)data = source->f78;
        data += sizeof(Key);
        *(Key *)data = source->f89;
        data += sizeof(Key);
        size = data - keys;
        data = keys;
    }
    net_session_api->init_options(&options);
    if (source->f0 == SOURCE_ONE || source->f0 == SOURCE_FOUR) {
        options.f0 = 0;
    } else if (source->f0 == SOURCE_THREE) {
        options.f0 = 1;
        options.local_port = settings->port;
    } else {
        result->error_code = 0x17;
        return 0x17;
    }
    if (settings->f158 != 0) {
        options.f35 |= 4;
    } else {
        options.f35 &= ~4;
    }
    if (settings->f154 != 0) {
        options.f35 |= 0x20;
    } else {
        options.f35 &= ~0x20;
    }
    options.id_update_handler = dme_apply_id_update;
    options.session_event_handler = dme_on_session_event;
    dme_address_get_binary(&source->f4, &kind, &options.address, &a, &b);
    options.port = a;
    options.f10 = (u16)source->f34;
    options.f18 = source->f38;
    options.f1C = dme_join_timeout_ms;
    options.f24 = settings->f15C;
    options.f28 = settings->f160;
    options.key_data = data;
    options.key_size = size;
    options.join_result_handler = dme_on_join_result;
    options.disconnect_handler = dme_on_disconnect;
    options.client_event_handler = dme_on_client_event;
    options.server_message_handler = dme_on_server_message;
    options.transport_event_handler = dme_on_transport_event;
    connection = dme_alloc_connection();
    if (connection == 0) {
        result->error_code = 0x16;
        return 0x16;
    }
    connection->f428 = settings->on_complete;
    connection->f42C = settings->complete_user;
    connection->f434 = settings->fB0;
    connection->f430 = settings->fAC;
    options.user_data = (User *)connection;
    error = net_session_api->open(&handle, &options);
    if (error != 0) {
        net_session_api->close(handle, 2);
        if (connection->f428 != 0) {
            Completion event;

            libc_memset(&event, 0, sizeof(event));
            event.connection = 0;
            event.state = LINK_CLOSED;
            event.result = 1;
            event.reason = 3;
            event.user = connection->f42C;
            connection->f428(&event);
        }
        result->error_code = dme_map_transport_error(error);
        if (result->error_code != 0) {
            return result->error_code;
        }
    }
    opened = handle;
    connection->f46C = dme_server_slot(opened);
    result->session = (Session *)connection;
    connection->f470 = opened;
    connection->f404 = 0x100;
    connection->f43C = settings->notice_user;
    connection->f458 = source->f34;
    connection->f438 = settings->on_notice;
    connection->f444 = settings->fC0;
    connection->f460 = settings->max_clients;
    connection->f440 = settings->fBC;
    connection->f448 = settings->on_ready;
    connection->f44C = settings->ready_user;
    connection->f454 = LINK_PENDING;
    connection->f464 = settings->f144;
    connection->f468 = source->f0;
    connection->f400 = 0;
    result->error_code = dme_install_connection(connection->f46C, connection);
    if (result->error_code != 0) {
        dme_free_unlinked_connection(connection);
    } else if (settings->voice_config.f4 != 0) {
        result->error_code = dme_stream_api->f4(connection, settings->max_clients, &settings->voice_config);
    }
    if (result->error_code != 0) {
        net_session_api->close(handle, 3);
        if (connection->f428 != 0) {
            Completion event;

            libc_memset(&event, 0, sizeof(event));
            event.connection = 0;
            event.state = LINK_CLOSED;
            event.result = 1;
            event.reason = 3;
            event.user = connection->f42C;
            connection->f428(&event);
        }
        return result->error_code;
    }
    if (net_object_context != 0) {
        net_object_context->f44(connection, 0x100);
    }
    connection->f4A0 = settings->f154;
    connection->f498 = settings->f14C;
    connection->f49C = settings->f150;
    connection->f4A4 = settings->f158;
    if (connection->f4A0 != 0) {
        net_id_table_create(&connection->f40C);
    }
    result->error_code = dme_set_target_address(connection, &source->f4.addr);
    if (result->error_code != 0) {
        connection->f454 = LINK_CLOSED;
        return result->error_code;
    }
    result->error_code = 0;
    return 0;
}
