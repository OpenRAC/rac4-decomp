/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memcpy(u8 *, u8 *, s32);
extern void *net_queue_alloc_blocks(void *, u32);
extern void net_pool_free(void *, void *);

typedef struct QueueNode {
    u32 size;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    u32 capacity;
    u32 used;
    void *pool;
    QueueNode *head;
} PacketQueue;

typedef struct {
    u8 *data;
    s32 length;
} PacketSpan;

typedef struct {
    PacketSpan spans[8];
    u32 total_length;
    s32 span_count;
} PacketSpanList;

/* Rebuilds a buffer node with the scattered chunks appended behind its first keep bytes and puts
   it in the old node's place in the list. */
s32 net_queue_extend_packet(PacketQueue *queue, QueueNode **slot, PacketSpanList *chunks, s32 keep) {
    u32 size;
    QueueNode *node;
    u8 *dst;
    QueueNode *prev;
    s32 i;

    if (queue == NULL || queue->pool == NULL || queue->capacity == 0) {
        return 2;
    }
    if (*slot == NULL) {
        return 2;
    }
    if (chunks == NULL) {
        return 2;
    }
    if (chunks->total_length == 0) {
        return 2;
    }
    size = chunks->total_length + (*slot)->size + 8;
    if ((queue->capacity - queue->used) < size) {
        return 0x12D;
    }
    dst = (u8 *)net_queue_alloc_blocks(queue->pool, size);
    if (dst == NULL) {
        return 0x12D;
    }
    node = (QueueNode *)dst;
    node->size = chunks->total_length + (*slot)->size;
    dst += 8;
    libc_memcpy(dst, (u8 *)*slot + 8, keep);
    dst += keep;
    for (i = chunks->span_count - 1; i >= 0; i--) {
        if (chunks->spans[i].data != NULL && chunks->spans[i].length != 0) {
            libc_memcpy(dst, chunks->spans[i].data, chunks->spans[i].length);
            dst += chunks->spans[i].length;
        }
    }
    if (queue->head == *slot) {
        node->next = (*slot)->next;
        queue->head = node;
        net_pool_free(queue->pool, *slot);
        *slot = node;
        queue->used += chunks->total_length;
        return 0;
    }
    for (prev = queue->head; prev != NULL; prev = prev->next) {
        if (*slot == prev->next) {
            node->next = (*slot)->next;
            prev->next = node;
            net_pool_free(queue->pool, *slot);
            *slot = node;
            queue->used += chunks->total_length;
            return 0;
        }
    }
    return 0x12C;
}
