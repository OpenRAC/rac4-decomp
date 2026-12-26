/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0014C1E8, func_0014F690, func_0014F768, func_0014F7B0 and func_0014F910.
 * The callers only match when the allocator is compiled in the same file. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;

typedef struct {
    u32 samples[100];
    u32 count;
    s32 next;
    DmeTime timer;
} DmeTiming;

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
    u32 address;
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
    s32 field28;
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
    u8 pad420[0x24];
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
    u8 pad474[0x38];
};

extern DmeTiming *dme_client_slots[256];
extern DmeConnection *dme_connections[4];
extern char str_rt_memory_allocate_failed[];
extern s32 dme_heap_calloc(void **block, u64 size);
extern void libc_printf(const char *message);

/* Allocates size cleared bytes, logging a failure. Returns the block or null. */
void *func_01EA0668__pal(u32 size) {
    void *block = 0;

    if (dme_heap_calloc(&block, size)) {
        libc_printf(str_rt_memory_allocate_failed);
    }
    return block;
}

/* Returns the timing history of a client, allocating it on first use; null for a bad index or
   failed allocation. */
DmeTiming *dme_client_timing(s32 client) {
    if ((u32)client < 256) {
        if (!dme_client_slots[client]) {
            dme_client_slots[client] = func_01EA0668__pal(sizeof(DmeTiming));
        }
        return dme_client_slots[client];
    }
    return 0;
}

/* Allocates a cleared connection record. */
DmeConnection *dme_alloc_connection(void) {
    return func_01EA0668__pal(sizeof(DmeConnection));
}

/* Returns in out the connection of a slot, allocating it on first use. Returns 0, 23 on bad
   input or 22 when out of memory. */
s32 dme_ensure_connection(u32 slot, DmeConnection **out) {
    if (!out) {
        return 23;
    }
    *out = 0;
    if (slot >= 4) {
        return 23;
    }
    if (!dme_connections[slot]) {
        dme_connections[slot] = dme_alloc_connection();
        if (!dme_connections[slot]) {
            return 22;
        }
        dme_connections[slot]->transport = slot;
    }
    *out = dme_connections[slot];
    return 0;
}

/* Returns in out a client record of a connection, allocating it on first use. Returns 0 or an
   argument or allocation error. */
s32 dme_ensure_client(DmeConnection *connection, s32 client, DmeClient **out) {
    if (!out) {
        return 23;
    }
    *out = 0;
    if ((u32)client >= 256) {
        return 23;
    }
    if (!connection) {
        return 10;
    }
    if (!connection->clients[client]) {
        connection->clients[client] = func_01EA0668__pal(sizeof(DmeClient));
        if (!connection->clients[client]) {
            return 22;
        }
    }
    *out = connection->clients[client];
    return 0;
}
