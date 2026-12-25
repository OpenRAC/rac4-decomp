/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"
typedef struct {
    void *data;
    u8 *key;
} QueueSlot;

typedef struct {
    u8 pad00[0x104];
    u32 capacity;
    u8 pad108[0x10];
    u32 count;
    u8 pad11C[0x48];
    QueueSlot *slots;
} NetState;

typedef struct {
    void *data;
    u8 *key;
} QueueRequest;

extern NetState *net_object_context;

typedef struct {
    s32 slot;
    void *sent;
} QueueIndex;

/* Append a request to the network queue and report its slot index; 0x17 for a bad request, 0x13 when full. */
s32 func_01ECFB68(QueueRequest *request, QueueIndex *index) {
    void *data;
    u32 n;
    NetState *state;

    if (request == NULL) {
        return 0x17;
    }
    if (index == NULL) {
        return 0x17;
    }
    data = request->data;
    if (data == NULL) {
        return 0x17;
    }
    state = net_object_context;
    n = state->count;
    if (n >= state->capacity) {
        return 0x13;
    }
    index->slot = n;
    index->sent = NULL;
    state->slots[n].key = request->key;
    state->slots[n].data = data;
    state->count++;
    return 0;
}
