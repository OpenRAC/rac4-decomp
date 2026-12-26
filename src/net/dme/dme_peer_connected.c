/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 w[11]; } Sub_2c;
typedef struct { void *obj; u8 kind; char _p5[3]; s32 message_id; Sub_2c sub; s32 size; s32 payload; } DmeSendRequest;
typedef struct { s32 status; Sub_2c sub; } DmeSendResult;
typedef struct {
    u8 server_slot;
    u8 client_id;
    u8 _p2[2];
    NetAddressWords addr;
    u8 key[0x44];
} DmeJoinRecord;

typedef struct DmeClientEntry {
    NetAddressWords addr;
    s32 port;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 connected;
    s32 f24;
    s32 announced;
} DmeClientEntry;

typedef struct DmeConnection {
    u8 _p0[0x400];
    DmeClientEntry *local_client;
    s32 local_client_id;
    u8 _p408[0x438 - 0x408];
    void (*client_join_callback)(void *);
    s32 client_join_user_data;
    u8 _p440[0x448 - 0x440];
    void (*status_callback)(void *);
    s32 status_user_data;
    u32 status_flags;
    s32 link_state;
    u8 _p458[0x45C - 0x458];
    s32 pending_client_count;
    s32 f460;
    u8 _p464[0x468 - 0x464];
    s32 connection_type;
    u8 server_slot;
    u8 _p46D[0x4A8 - 0x46D];
    s32 status_raised;
} DmeConnection;

extern void *libc_memset(void *, s32, s32);
extern s32 dme_ensure_client(DmeConnection *, s32, DmeClientEntry **);
extern void dme_send_peer_description(DmeConnection *, s32);
extern s32 dme_get_client(DmeConnection *, u32);
extern s32 dme_client_byte(s32);
extern s32 dme_get_key(s32, u8 *);
extern s32 dme_route_message(DmeSendRequest *, DmeSendResult *, s32);
extern s32 dme_client_timing(s32);
extern void net_clock_read(void *);
extern u8 *net_object_context[];

/* Takes the address and port a client connected from, records them in its entry and announces
   the client; once the pending count runs out it raises the status callback. A host also sends
   the client its join record. */
void dme_peer_connected(DmeConnection *connection, u32 client, NetAddressWords address, s32 port)
{
    DmeJoinRecord msg;
    DmeSendRequest req;
    DmeSendResult res;
    s32 blk0[4];
    u8 sp10[0x10];
    struct { void *obj; s32 idx; void *str; s32 fC; s32 f10; void *f14; s32 f18; s32 f1C; } blk20;
    DmeClientEntry *entry = 0;
    s32 id = 0x100;
    s32 ret;
    s32 k;

    if (client < 0x100 && connection != 0) {
        ret = dme_ensure_client(connection, client, &entry);
        if (ret == 0 && entry != 0) {
            if (entry->connected != 0) {
                if (connection->connection_type != 4) {
                    dme_send_peer_description(connection, client);
                }
            } else {
                if (connection->pending_client_count != 0 && --connection->pending_client_count == 0) {
                    u32 v1 = connection->status_flags;
                    if (!(v1 & 1) && connection->status_raised == 0) {
                        connection->status_flags = v1 | 1;
                        connection->status_raised = 1;
                        if (connection->status_callback != 0) {
                            libc_memset(blk0, 0, 0x10);
                            k = connection->status_flags;
                            blk0[3] = connection->status_user_data;
                            blk0[1] = k;
                            blk0[0] = (s32)connection;
                            blk0[2] = 0;
                            connection->status_callback(blk0);
                        }
                    }
                }
                entry->addr = address;
                entry->port = port;
                entry->connected = 1;
                entry = connection->local_client;
                if (entry != 0) {
                    if (entry->connected != 0 && connection->connection_type == 4) {
                        entry = (DmeClientEntry *)dme_get_client(connection, client);
                        if (ret == 0 && entry != 0) {
                            entry->fC = 2;
                            entry->f10 = 0;
                            entry->f14 = 0;
                            entry->f1C = 0;
                            rt_address_format(sp10, entry->addr);
                            libc_memset(&blk20, 0, 0x18);
                            blk20.str = sp10;
                            blk20.fC = entry->fC;
                            blk20.obj = connection;
                            blk20.idx = client;
                            blk20.f10 = 0;
                            blk20.f14 = (void *)connection->client_join_user_data;
                            connection->client_join_callback(&blk20);
                            entry->announced = 1;
                        } else {
                            return;
                        }
                    }
                    if (connection->link_state == 1 && connection->connection_type != 4) {
                        msg.client_id = dme_client_byte(connection->local_client_id);
                        entry = (DmeClientEntry *)dme_get_client(connection, msg.client_id);
                        if (entry != 0) {
                            msg.addr = entry->addr;
                            msg.server_slot = connection->server_slot;
                            dme_get_key(0, msg.key);
                            libc_memset(&req, 0, 0x40);
                            req.kind = 0x50;
                            req.sub.w[10] = connection->f460;
                            req.message_id = 0x10;
                            req.size = 0x4C;
                            req.payload = (s32)&msg;
                            req.obj = connection;
                            req.sub.w[0] = client;
                            dme_route_message(&req, &res, 0);
                            dme_send_peer_description(connection, client);
                            if (net_object_context[0] != 0) {
                                ((void (*)(void *, DmeConnection *))*(void **)(net_object_context[0] + 0x30))(&id, connection);
                            }
                            if (connection->connection_type == 2 && connection->local_client_id == id) {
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
