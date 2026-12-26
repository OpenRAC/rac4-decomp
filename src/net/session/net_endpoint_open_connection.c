/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_word_pair.h"
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef enum { MODE_OFF, MODE_REPORT } Mode;

typedef struct {
    NetAddressWords address;
    s32 value;
    s32 context;
    u16 token;
    u32 firstCount, secondCount;
    void *first, *second, *third;
} Request;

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
    u8 pad6A[6];
    void *context;
    u32 index;
    u8 pad78[4];
    u8 *f7C, *f80;
    s32 *storage;
    u8 *f88;
    u8 pad8C[4];
} PoolEntry;

typedef struct {
    s32 reserved; Mode mode;
    u8 pad08[0xC];
    s32 pool[20];
    u32 firstCount, secondCount;
} EntryPool;

typedef struct {
    u8 pad00[0x2C];
    void (*set)(s32, u32, u8 *);
    u8 pad30[0x24];
    void (*get)(u8 *);
} Methods;

extern Methods *net_callbacks;
extern void rt_address_clear(void *);
extern s32 rt_addresses_equal(NetAddressWords, NetAddressWords);
extern s32 net_endpoint_get_public_address(EntryPool *, NetAddressWords *, s32 *);
extern s32 net_endpoint_get_local_address(EntryPool *, NetAddressWords *, s32 *);
extern PoolEntry *net_endpoint_alloc_connection(EntryPool *);
extern s32 net_queue_init(char *, s32 *, u32);
extern s32 dme_heap_calloc(s32 *, s64);
extern u32 net_random_nonzero(u32);
extern s32 net_clock_get(void *);
extern s32 net_conn_queue_handshake(void *, void *);
extern void net_endpoint_add_connection(u8 *, u8 *);

/* Opens a connection of the pool to the address of the request and hands it back in *out; a request for one of the
 * pool's own two addresses is refused. */
s32 net_endpoint_open_connection(EntryPool *pool, Request *request, PoolEntry **out) {
    NetAddressWords address;
    u8 info[0x40];
    s32 value;
    PoolEntry *entry;
    s32 *slots;
    s32 result;
    s32 **storage;
    s32 *block;

    if (out == NULL) {
        return 2;
    }
    *out = NULL;
    if (pool == NULL) {
        return 0xD2F2;
    }
    if (request->first == NULL) {
        return 2;
    }
    if (request->second == NULL) {
        return 2;
    }
    rt_address_clear(&address);
    value = 0;
    net_endpoint_get_public_address(pool, &address, &value);
    if (request->value == value && rt_addresses_equal(address, request->address)) {
        return 0xD305;
    }
    rt_address_clear(&address);
    value = 0;
    net_endpoint_get_local_address(pool, &address, &value);
    if (request->value == value && rt_addresses_equal(address, request->address)) {
        return 0xD305;
    }
    entry = net_endpoint_alloc_connection(pool);
    if (entry == NULL) {
        return 0xD2F7;
    }
    *out = entry;
    if (request->firstCount == 0) {
        request->firstCount = pool->firstCount;
    }
    if (request->secondCount == 0) {
        request->secondCount = pool->secondCount;
    }
    slots = pool->pool;
    if (net_queue_init(entry->first, slots, request->firstCount) ||
        net_queue_init(entry->second, slots, request->secondCount)) {
        entry->state = 7;
        return 0xD2F7;
    }
    storage = &entry->storage;
    result = dme_heap_calloc((s32 *)storage, 0x402);
    block = *storage;
    if (block == NULL || result) {
        entry->state = 7;
        return 0xD2F7;
    }
    *(u16 *)block = 0;
    entry->state = 10;
    entry->sequence = net_random_nonzero(0xFFFF);
    entry->flags = net_random_nonzero(0x3FF);
    entry->value = request->value;
    entry->f80 = request->first;
    entry->f7C = request->second;
    entry->f88 = request->third;
    entry->address = request->address;
    entry->token = request->token;
    net_clock_get(entry->start);
    net_clock_get(entry->end);
    entry->delay = 500;
    entry->f54 = 0xFFFE;
    entry->f4C = 0;
    entry->f50 = 0;
    entry->context = (void *)request->context;
    if (pool->mode == MODE_REPORT) {
        net_callbacks->get(info);
        net_callbacks->set(-1, entry->index, info);
    }
    if (net_conn_queue_handshake(pool, entry)) {
        entry->state = 7;
        return 0xD2F7;
    }
    net_endpoint_add_connection((u8 *)pool, (u8 *)entry);
    return 0;
}
