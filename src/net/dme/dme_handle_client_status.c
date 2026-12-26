/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00150DD8. */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef s32 (*ReceiveHandler)(void *connection, s32 index, s32 client, void *payload);
typedef struct DmeConnection DmeConnection;

typedef enum {
    DME_CLIENT_IDLE = 0,
    DME_CLIENT_CONNECTED = 2,
    DME_CLIENT_STATE_3 = 3,
    DME_CLIENT_STATE_4 = 4,
    DME_CLIENT_STATE_5 = 5
} DmeClientState;

typedef enum {
    DME_TARGET_NONE = 0,
    DME_TARGET_SERVER = 1,
    DME_TARGET_PEER = 2,
    DME_TARGET_HOST = 3,
    DME_TARGET_SERVER_4 = 4
} DmeConnectionType;

typedef struct {
    s32 words[2];
} NetAddress;

typedef struct {
    NetAddress address;
    s32 port;
    DmeClientState state;
    s32 field0c;
    s32 field10;
    u16 field14;
    u8 pad16[2];
    s32 joinOrder;
    s32 connected;
    s32 field20;
    s32 notified;
} DmeClient;

typedef struct {
    DmeConnection *connection;
    s32 client;
    char *address;
    s32 state;
    s32 field10;
    void *user;
} DmeClientEvent;

typedef enum {
    DME_LINK_IDLE,
    DME_LINK_READY,
    DME_LINK_PENDING,
    DME_LINK_CLOSED
} DmeLinkState;

struct DmeConnection {
    DmeClient *clients[256];
    DmeClient *local;
    s32 index;
    s32 host;
    u32 field40c;
    char name[16];
    u8 pad420[0x18];
    void (*onConnect)(DmeClientEvent *);
    void *connectUser;
    void (*onDisconnect)(DmeClientEvent *);
    void *disconnectUser;
    DmeLinkState active;
    s32 slot;
    s32 pending;
    s32 capacity;
    s32 field440;
    DmeConnectionType state;
    s32 transport;
    void *handle;
};

typedef struct ClientInfo {
    u32 field00;
    u32 playerObject;
    u32 objectBase;
    u32 objectCount;
    u32 streamBase;
    u32 streamCount;
    char name[12];
} ClientInfo;

typedef struct {
    s32 status;
    void *user;
} SessionEvent;

typedef struct {
    u8 type;
    u8 pad01;
    u8 state;
    u8 pad03;
    s32 owner;
    s32 creator;
    char name[16];
    void *data;
    void *resource20;
    u8 pad24[0x14];
    void *resource38;
    void *resource3C;
} NetObject;

typedef void (*ObjectEvent)(s32 creator, s32 id);
typedef void (*ObjectUpdate)(s32 creator, s32 id, s32 field);

typedef struct SessionApi {
    u8 pad00[8];
    s32 (*removeClient)(DmeConnection *connection, s32 client);
    s32 (*activateClient)(DmeConnection *connection, s32 client);
    u8 pad10[8];
    s32 (*getStatus)(u16 *status);
    s32 (*leave)(void *connection);
    u8 pad20[4];
    s32 (*updateClient)(DmeConnection *connection, s32 client);
    NetObject *(*getObject)(s32 index);
    s32 (*join)(void *connection, void *options);
    s32 (*getHost)(s32 *host, DmeConnection *connection);
    u8 pad34[0x44 - 0x34];
    s32 (*setClient)(DmeConnection *connection, s32 client);
    ClientInfo *(*getClient)(DmeConnection *connection, s32 client);
    u8 pad4c[4];
    s32 (*poll)(void);
    u8 pad54[4];
    s32 (*registerType)(s32 *id, const char *name, s32 size);
    s32 (*registerCallbacks)(s32 type, ObjectEvent create, ObjectUpdate update, ObjectEvent destroy);
    u8 pad60[12];
    s32 (*sendObject)(s32 target, s32 id);
    s32 (*setFirst)(s32);
    u8 pad74[0x1C];
    s32 (*setLast)(s32);
    s32 (*update)(DmeConnection *connection, s32 a, s32 b, s32 c);
    s32 (*updateObjects)(void);
    s32 (*updateStreams)(void);
    s32 (*updateSession)(void);
    s32 (*shutdown)(void);
    s32 (*updatePeer)(DmeConnection *connection, s32 client, s32 first, s32 second);
    ReceiveHandler handlers[12];
    u8 padc8[4];
    s32 fieldcc;
    s32 fieldd0;
    s32 fieldd4;
    s32 fieldd8;
    s32 fielddc;
    void *sessionData;
    u32 lastPing;
    DmeConnection *connection;
    s32 leaving;
    void (*onLeave)(SessionEvent *);
    void *leaveUser;
    void (*onClientLeave)(void *event);
    void *clientLeaveUser;
    void (*onHostChange)(void *event);
    void *hostUser;
    s32 running;
    s32 count;
    union {
        s32 field110;
        s8 states[4096];
    } objectState;
    NetObject *objects[4096];
    u32 first[16];
    u32 second[16];
    u32 third[16];
} SessionApi;

typedef struct {
    u8 state;
    u8 client;
    u8 field02;
    u8 field03;
    u16 status;
    u8 pad06[2];
    s32 joinOrder;
    s32 field0c;
} ClientStatus;

typedef struct {
    u8 state;
    u8 client;
    u8 first;
    u8 second;
} ClientReply;

typedef struct {
    DmeConnection *connection;
    s8 kind;
    u8 pad05[3];
    s32 message;
    s32 target;
    u8 pad10[0x24];
    s32 handle;
    s32 size;
    void *payload;
} SendRequest;

typedef struct {
    s32 words[12];
} SendResponse;

extern SessionApi *net_object_context;
extern void *libc_memset(void *dst, s32 fill, u32 size);
extern char *rt_address_format(char *out, NetAddress address);
extern DmeClient *dme_get_client(DmeConnection *connection, s32 client);
extern s32 dme_client_byte(s32 client);
extern s32 dme_route_message(SendRequest *request, SendResponse *response, s32 mode);

/* Updates the client named in a status record from its sender, notifies the connect callback
   once, and advances the join exchange: it answers with a reply record and asks the session
   layer to activate the peer. Returns the record size or -1 when the client is missing. */
s32 dme_handle_client_status(void *link, s32 index, s32 client, void *payload) {
    DmeConnection *connection = link;
    ClientStatus *message = payload;
    DmeClient *peer;
    DmeClient *local;
    char address[16];
    DmeClientEvent event;
    ClientReply reply;
    SendRequest request;
    SendResponse response;
    s32 state;

    if (!connection) {
        return sizeof(*message);
    }
    if ((u32)client >= 256) {
        return sizeof(*message);
    }
    peer = dme_get_client(connection, message->client);
    if (!peer) {
        return -1;
    }
    if (!peer->connected) {
        return sizeof(*message);
    }
    local = connection->local;
    if (!local) {
        return sizeof(*message);
    }
    peer->state = message->state;
    peer->field0c = message->field02;
    peer->field10 = message->field03;
    peer->field14 = message->status;
    if (peer->state == 5) {
        net_object_context->setClient(connection, message->client);
    }
    if (connection->onConnect && !peer->notified) {
        rt_address_format(address, peer->address);
        libc_memset(&event, 0, sizeof(event));
        event.connection = connection;
        event.client = message->client;
        event.state = peer->state;
        event.address = address;
        event.user = connection->connectUser;
        event.field10 = message->field0c;
        connection->onConnect(&event);
        peer->notified = 1;
        state = local->state;
        if (state == 3) {
            peer->state = 0;
            reply.state = state;
            reply.client = dme_client_byte(connection->index);
            reply.first = local->field0c;
            reply.second = local->field10;
            libc_memset(&request, 0, sizeof(request));
            request.connection = connection;
            request.kind = 0x50;
            request.target = message->client;
            request.handle = connection->transport;
            request.message = 21;
            request.size = sizeof(reply);
            request.payload = &reply;
            dme_route_message(&request, &response, 0);
            return sizeof(*message);
        }
    }
    if (message->joinOrder) {
        peer->joinOrder = message->joinOrder;
    }
    switch (local->state) {
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    case 3:
        net_object_context->update(connection, message->client, message->field02, message->field03);
        break;
    case 5:
        if (message->state == 3) {
            net_object_context->updatePeer(connection, message->client, message->field02, message->field03);
        }
        break;
    }
    return sizeof(*message);
}
