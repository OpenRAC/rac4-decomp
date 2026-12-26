/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 net_queue_alloc_blocks(void *arg0, u32 arg1);

typedef struct NetQueueNode {
    u32 size;
    struct NetQueueNode *next;
} NetQueueNode;

typedef struct {
    u32 capacity;
    u32 used_bytes;
    void *block_pool;
    NetQueueNode *head;
} NetQueue;

typedef struct {
    u8 *source;
    s32 size;
} NetSpan;

typedef struct {
    NetSpan spans[8];
    u32 total_size;
    s32 span_count;
} NetSpanList;

/* Allocates a node, gathers the pieces listed in spans into it (last to first) and links it after
   arg1, or at the head when arg1 is NULL. Returns 0, 2 for bad arguments or 0x12D when there is
   no room. */
s32 net_queue_insert_after(NetQueue *queue, NetQueueNode *after, NetSpanList *spans) {
    u32 size;
    NetQueueNode *node;
    u8 *cursor;
    s32 i;

    if (queue == NULL || queue->block_pool == NULL || queue->capacity == 0) {
        return 2;
    }
    if (spans == NULL) {
        return 2;
    }
    if (spans->total_size == 0) {
        return 2;
    }
    size = spans->total_size + 8;
    if ((queue->capacity - queue->used_bytes) < size) {
        return 0x12D;
    }
    cursor = (u8 *)net_queue_alloc_blocks(queue->block_pool, size);
    if (cursor == NULL) {
        return 0x12D;
    }
    node = (NetQueueNode *)cursor;
    node->size = spans->total_size;
    cursor += 8;
    for (i = spans->span_count - 1; i >= 0; i--) {
        if (spans->spans[i].source != NULL && spans->spans[i].size != 0) {
            libc_memcpy(cursor, spans->spans[i].source, spans->spans[i].size);
            cursor += spans->spans[i].size;
        }
    }
    if (after == NULL) {
        node->next = queue->head;
        queue->head = node;
    } else {
        node->next = after->next;
        after->next = node;
    }
    queue->used_bytes += size;
    return 0;
}
