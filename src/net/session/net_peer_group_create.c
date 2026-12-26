/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u32 quarter_windows;
    u32 capacity;
    u32 f8;
    u32 fC;
    u32 use_broadcast;
    u32 use_value_table;
    u32 use_sync;
    u32 f1C;
    u32 value_count;
    void *default_value;
    void *f28;
    void *f2C;
    void *f30;
    void *f34;
    void *message_handler;
    void *f3C;
    void *f40;
    void *f44;
    void *f48;
    void *f4C;
    void *handler_context;
} PeerGroupConfig;

typedef struct {
    s32 f0;
    s32 first_connection;
    s32 second_connection;
    u8 padC[0x40];
    s32 peer_mask;
} NetPeerSlot;

typedef struct {
    s32 peer_words;
    u8 pad4[0x10];
    u32 value;
} PacketValueEntry;

typedef struct {
    s32 f0;
    u8 pad4[0x180];
    s32 peers;
    s32 value_table;
    u8 f18C;
    u8 pad18D[3];
    s32 send_list;
    s32 f194;
    s32 relay_table;
    u16 capacity;
    u16 pad19E;
    u16 f1A0;
    u16 host_index;
    u16 local_index;
    u8 pad1A6[0x16];
    u32 use_broadcast;
    u32 use_sync;
    u32 f1C4;
    u32 f1C8;
    u16 group_id;
    u16 pad1CE;
    u32 f1D0;
    u32 f1D4;
    u32 value_count;
    u32 default_value;
    u16 f1E0;
    u16 pad1E2;
    u32 quarter_windows;
    u32 f1E8;
    u32 f1EC;
    u32 f1F0;
    u32 f1F4;
    u32 f1F8;
    u32 f1FC;
    u32 message_handler;
    u32 f204;
    u32 f208;
    u32 f20C;
    u32 f210;
    u32 f214;
    u32 handler_context;
} NetPeerGroup;

typedef struct {
    u16 key;
    s32 link_handler;
    s32 bundle_handler;
    s32 context;
} Req;

extern s32 dme_heap_calloc(void *, s64);
extern u32 dme_random_word(void);
extern s32 net_id_table_add(Req *, s32 *);
extern void net_session_on_link_event(s32, s32, u32, s32, s32 *);
extern void net_session_dispatch_bundle(s32, s32, u8 *, s32, s32, s32, s32 *);
extern void net_sync_reset(void);

/* Makes the storage of a session from its settings: copies them, allocates its tables, and registers its message handler, with up to ten tries for a free key. */
s32 net_peer_group_create(PeerGroupConfig *config, NetPeerGroup **out) {
    Req request;
    NetPeerGroup *storage = NULL;
    u32 i;
    s32 status;
    s32 initial = dme_heap_calloc(&storage, sizeof(NetPeerGroup));
    if (initial != 0) {
        return initial;
    }
    *out = storage;
    storage->quarter_windows = config->quarter_windows;
    storage->capacity = config->capacity;
    storage->f1A0 = 0;
    storage->use_broadcast = config->use_broadcast;
    storage->use_sync = config->use_sync;
    storage->f1C8 = config->f1C;
    storage->f1C4 = 1;
    storage->f1D0 = config->f8;
    storage->f1D4 = config->fC;
    storage->f1F4 = (u32)config->f2C;
    storage->f1F8 = (u32)config->f30;
    storage->f1FC = (u32)config->f34;
    storage->message_handler = (u32)config->message_handler;
    storage->f204 = (u32)config->f3C;
    storage->f208 = (u32)config->f40;
    storage->f20C = (u32)config->f44;
    storage->f210 = (u32)config->f48;
    storage->f214 = (u32)config->f4C;
    storage->handler_context = (u32)config->handler_context;
    storage->host_index = 0xFFFE;
    storage->local_index = 0xFFFE;
    storage->f1E0 = 1;

    dme_heap_calloc(&storage->peers, (u32)(storage->capacity * sizeof(NetPeerSlot)));
    if (storage->peers == 0) {
        return 0x64;
    }
    dme_heap_calloc(&storage->f194, (u32)(storage->capacity * 4));
    if (storage->peers == 0) {
        return 0x64;
    }
    dme_heap_calloc(&storage->send_list, (u32)(storage->capacity * 4));
    if (storage->peers == 0) {
        return 0x64;
    }
    for (i = 0; i < storage->capacity; i++) {
        dme_heap_calloc(&((NetPeerSlot *)storage->peers)[i].peer_mask, (u32)((storage->capacity + 31U) / 32 * 4 + 4));
        if (((NetPeerSlot *)storage->peers)[i].peer_mask == 0) {
            return 0x64;
        }
        ((NetPeerSlot *)storage->peers)[i].first_connection = 0;
        ((NetPeerSlot *)storage->peers)[i].second_connection = 0;
    }
    i = 0;
    do {
        while (storage->group_id == 0) {
            storage->group_id = dme_random_word();
        }
        request.key = storage->group_id;
        request.link_handler = (s32)net_session_on_link_event;
        request.bundle_handler = (s32)net_session_dispatch_bundle;
        request.context = (s32)storage;
        status = net_id_table_add(&request, &storage->f0);
        if (status != 0xD301) {
            break;
        }
        storage->group_id = 0;
        ++i;
    } while (i < 10);

    if (config->use_value_table != 0) {
        config->value_count = config->value_count > 64 ? 64 : config->value_count;
        storage->f18C = 0xFF;
        storage->value_count = config->value_count;
        storage->default_value = (u32)config->default_value;
        storage->f1EC = (u32)config->f28;
        dme_heap_calloc(&storage->value_table, (u32)(storage->value_count * sizeof(PacketValueEntry)));
        if (storage->value_table == 0) {
            return 0x64;
        }
        for (i = 0; i < storage->value_count; i++) {
            ((PacketValueEntry *)storage->value_table)[i].value = storage->default_value;
            dme_heap_calloc(&((PacketValueEntry *)storage->value_table)[i].peer_words, (u32)(storage->capacity * 4));
            if (((PacketValueEntry *)storage->value_table)[i].peer_words == 0) {
                return 0x64;
            }
        }
        dme_heap_calloc(&storage->relay_table, (u32)(storage->capacity * 3));
        if (storage->relay_table == 0) {
            return 0x64;
        }
    }
    if (storage->use_sync != 0) {
        net_sync_reset();
    }
    return status;
}
