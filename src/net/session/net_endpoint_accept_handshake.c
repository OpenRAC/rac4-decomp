/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_reply.h"
#include "net_configured_address.h"
#include "net_word_pair.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef union { u16 word; u8 bytes[2]; } Half;
typedef struct { u16 flags, count; } Packet;
typedef struct {
    u8 pad00[6];
    u16 token, id;
    u8 pad0A[0x40];
} Payload;
typedef struct {
    s32 state;
    u8 pad04[4];
    NetAddressWords address;
    s32 value;
    char first[16], second[16];
    u32 start[2], end[2];
    u8 pad44[8];
    s32 round_trip_mean_us, max_round_trip_ms, min_round_trip_ms, delay;
    u16 token, flags;
    u32 id;
    u16 sequence, f66, delivered_sequence;
    u8 pad6A[10];
    u32 index;
    u8 pad78[4];
    s32 receive_handler, event_handler;
    s32 *storage;
    s32 handler_context;
    u8 pad8C[4];
} PoolEntry;

typedef struct {
    s32 reserved, mode;
    u8 pad08[0xC];
    s32 pool[20];
    u32 firstCount, secondCount;
    u8 pad6C[0x14];
    s32 active;
    u8 pad84[4];
    s32 useLookup;
    u8 pad8C[0x18];
    s32 first, second, third;
} EntryPool;

typedef struct {
    u8 pad00[0x2C];
    void (*set)(s32, u32, u8 *);
    u8 pad30[0x24];
    void (*get)(u8 *);
} Methods;

typedef struct { u16 id, f2; s32 first, second, third; } Item;
extern Methods *net_callbacks;
extern u8 *net_packet_skip_header(Packet *);
extern u32 net_random_nonzero(u32);
extern u16 net_packet_get_sequence(u8 *);
extern s32 net_queue_init(char *, s32 *, u32);
extern s32 dme_heap_calloc(s32 *, s64);
extern void net_endpoint_add_connection(u8 *, u8 *);
extern void *libc_memcpy(void *, const void *, s32);
extern PoolEntry *net_endpoint_alloc_connection(EntryPool *);
extern s32 net_id_table_find(u16, Item **);
extern s32 net_conn_queue_handshake(void *, void *);

/* The caller supplies a payload containing both the token and id. */
s32 net_endpoint_accept_handshake(EntryPool *pool, PoolEntry **out, Packet *packet, NetAddressWords address, s32 value)
{
    Payload data;
    struct {
        Half flags;
        u16 header;
        Half length;
    } h;
    u8 info[0x40];
    Item *item;
    u8 *p, *payload;
    PoolEntry *entry;
    s32 result;
    s32 *slots;

    if (!(packet->flags & 0x3FF))
        return 0;
    p = net_packet_skip_header(packet);
    h.flags.bytes[0] = p[0];
    h.flags.bytes[1] = p[1];
    h.flags.word &= 0xF800;
    if (h.flags.word & 0x6000)
        h.header = 4;
    else
        h.header = 2;
    payload = p + h.header;
    h.length.bytes[0] = p[0];
    h.length.bytes[1] = p[1];
    h.length.word &= 0x7FF;
    if (h.length.word <= sizeof(data))
        goto allocate;
    return 0xD2F5;
fail:
    entry->state = 7;
    net_conn_send_reset((s32 *)pool, (char *)entry);
    result = 0xD2F7;
    goto done;
setup:
    *out = entry;
    slots = pool->pool;
    entry->sequence = net_random_nonzero(0xFFFF);
    entry->f66 = 0;
    entry->delivered_sequence = net_packet_get_sequence(p);
    entry->value = value;
    entry->flags = packet->flags & 0x3FF;
    entry->id = data.id;
    entry->token = data.token;
    entry->address = address;
    net_clock_get(entry->start);
    net_clock_get(entry->end);
    entry->delay = 500;
    entry->min_round_trip_ms = 0xFFFE;
    entry->round_trip_mean_us = 0;
    entry->max_round_trip_ms = 0;
    if (net_queue_init(entry->first, slots, pool->firstCount) ||
        net_queue_init(entry->second, slots, pool->secondCount))
        goto fail;
    result = dme_heap_calloc((s32 *)&entry->storage, 0x402);
    if (!entry->storage || result) {
        entry->state = 7;
        return 0xD2F7;
    }
    if (pool->mode == 1) {
        net_callbacks->get(info);
        net_callbacks->set(-1, entry->index, info);
    }
    net_endpoint_add_connection((u8 *)pool, (u8 *)entry);
    goto done;
allocate:
    libc_memcpy(&data, payload, h.length.word);
    entry = net_endpoint_alloc_connection(pool);
    if (entry)
        goto setup;
    result = 0xD2F7;
done:
    if (result)
        return result;
    switch (entry->state) {
    case 0:
        item = NULL;
        if (pool->useLookup) {
            s32 status = net_id_table_find(data.token, &item);
            if (status)
                return status;
        }
        if (item) {
            entry->event_handler = item->first;
            entry->receive_handler = item->second;
            entry->handler_context = item->third;
        } else {
            s32 first = pool->first;
            s32 second = pool->second;
            s32 third = pool->third;
            entry->event_handler = first;
            entry->receive_handler = second;
            entry->handler_context = third;
        }
        if (!pool->active) {
            entry->state = 8;
        } else {
            entry->state = 10;
            result = net_conn_queue_handshake(pool, entry);
            if (result) {
                entry->state = 2;
                net_conn_send_reset((s32 *)pool, (char *)entry);
            }
        }
        break;
    case 1:
    case 2:
    case 3:
        entry->state = 2;
        result = net_conn_send_reset((s32 *)pool, (char *)entry);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        entry->state = 2;
        result = net_conn_send_reset((s32 *)pool, (char *)entry);
        break;
    case 8:
    case 9:
    case 10:
        entry->state = 2;
        result = net_conn_send_reset((s32 *)pool, (char *)entry);
        break;
    case 11:
    case 12:
    case 13:
        entry->state = 2;
        result = net_conn_send_reset((s32 *)pool, (char *)entry);
        break;
    default:
        entry->state = 2;
        result = net_conn_send_reset((s32 *)pool, (char *)entry);
        break;
    }
    return result;
}
