/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_reply.h"
#include "net_configured_address.h"
#include "net_word_pair.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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
    s32 f4C, f50, f54, delay;
    u16 token, flags;
    u32 id;
    u16 sequence, f66, f68;
    u8 pad6A[10];
    u32 index;
    u8 pad78[4];
    s32 f7C, f80;
    s32 *storage;
    s32 f88;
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
extern u8 *func_01EBD718(Packet *);
extern u32 net_random_nonzero(u32);
extern u16 func_01EBD5C8(u8 *);
extern s32 func_01EB6168(char *, s32 *, u32);
extern s32 dme_heap_calloc(s32 *, s64);
extern void net_endpoint_add_connection(u8 *, u8 *);
extern void *libc_memcpy(void *, const void *, s32);
extern PoolEntry *func_01EBF9D0__pal(EntryPool *);
extern s32 func_01EC2558(u16, Item **);
extern s32 func_01EC0DB8(void *, void *);

/* The caller supplies a payload containing both the token and id. */
s32 func_01EC0FA8__pal(EntryPool *pool, PoolEntry **out, Packet *packet, NetAddressWords address, s32 value)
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
    p = func_01EBD718(packet);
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
    func_01EC1D40((s32 *)pool, (char *)entry);
    result = 0xD2F7;
    goto done;
setup:
    *out = entry;
    slots = pool->pool;
    entry->sequence = net_random_nonzero(0xFFFF);
    entry->f66 = 0;
    entry->f68 = func_01EBD5C8(p);
    entry->value = value;
    entry->flags = packet->flags & 0x3FF;
    entry->id = data.id;
    entry->token = data.token;
    entry->address = address;
    net_clock_get(entry->start);
    net_clock_get(entry->end);
    entry->delay = 500;
    entry->f54 = 0xFFFE;
    entry->f4C = 0;
    entry->f50 = 0;
    if (func_01EB6168(entry->first, slots, pool->firstCount) ||
        func_01EB6168(entry->second, slots, pool->secondCount))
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
    entry = func_01EBF9D0__pal(pool);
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
            s32 status = func_01EC2558(data.token, &item);
            if (status)
                return status;
        }
        if (item) {
            entry->f80 = item->first;
            entry->f7C = item->second;
            entry->f88 = item->third;
        } else {
            s32 first = pool->first;
            s32 second = pool->second;
            s32 third = pool->third;
            entry->f80 = first;
            entry->f7C = second;
            entry->f88 = third;
        }
        if (!pool->active) {
            entry->state = 8;
        } else {
            entry->state = 10;
            result = func_01EC0DB8(pool, entry);
            if (result) {
                entry->state = 2;
                func_01EC1D40((s32 *)pool, (char *)entry);
            }
        }
        break;
    case 1:
    case 2:
    case 3:
        entry->state = 2;
        result = func_01EC1D40((s32 *)pool, (char *)entry);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        entry->state = 2;
        result = func_01EC1D40((s32 *)pool, (char *)entry);
        break;
    case 8:
    case 9:
    case 10:
        entry->state = 2;
        result = func_01EC1D40((s32 *)pool, (char *)entry);
        break;
    case 11:
    case 12:
    case 13:
        entry->state = 2;
        result = func_01EC1D40((s32 *)pool, (char *)entry);
        break;
    default:
        entry->state = 2;
        result = func_01EC1D40((s32 *)pool, (char *)entry);
        break;
    }
    return result;
}
