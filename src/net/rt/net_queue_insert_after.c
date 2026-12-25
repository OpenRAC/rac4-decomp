/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 func_01EB6788(void *arg0, u32 arg1);

typedef struct NetQueueNode {
    u32 f0;
    struct NetQueueNode *f4;
} NetQueueNode;

typedef struct {
    u32 f0;
    u32 f4;
    void *f8;
    NetQueueNode *fC;
} NetQueue;

typedef struct {
    u8 *f0;
    s32 f4;
} NetSpan;

typedef struct {
    NetSpan f0[8];
    u32 f40;
    s32 f44;
} NetSpanList;

/* Allocates a node, gathers the pieces listed in spans into it (last to first) and links it after
   arg1, or at the head when arg1 is NULL. Returns 0, 2 for bad arguments or 0x12D when there is
   no room. */
s32 net_queue_insert_after(NetQueue *queue, NetQueueNode *after, NetSpanList *spans) {
    u32 size;
    NetQueueNode *node;
    u8 *cursor;
    s32 i;

    if (queue == NULL || queue->f8 == NULL || queue->f0 == 0) {
        return 2;
    }
    if (spans == NULL) {
        return 2;
    }
    if (spans->f40 == 0) {
        return 2;
    }
    size = spans->f40 + 8;
    if ((queue->f0 - queue->f4) < size) {
        return 0x12D;
    }
    cursor = (u8 *)func_01EB6788(queue->f8, size);
    if (cursor == NULL) {
        return 0x12D;
    }
    node = (NetQueueNode *)cursor;
    node->f0 = spans->f40;
    cursor += 8;
    for (i = spans->f44 - 1; i >= 0; i--) {
        if (spans->f0[i].f0 != NULL && spans->f0[i].f4 != 0) {
            libc_memcpy(cursor, spans->f0[i].f0, spans->f0[i].f4);
            cursor += spans->f0[i].f4;
        }
    }
    if (after == NULL) {
        node->f4 = queue->fC;
        queue->fC = node;
    } else {
        node->f4 = after->f4;
        after->f4 = node;
    }
    queue->f4 += size;
    return 0;
}
