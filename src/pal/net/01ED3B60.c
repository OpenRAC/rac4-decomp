/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 data[248];
} Entry;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    Entry entries[64];
} Queue;

extern void func_01ED3B08(Queue *queue);
extern void *func_0011A370(void *out, const void *in, u32 count);

void func_01ED3B60__pal(Queue *queue, u32 kind, u32 sequence, const u8 *data, u32 count) {
    u32 slot = sequence & 63;
    s32 delta;

    if (count > sizeof(queue->entries[0].data) || queue == 0 || count == 0)
        return;

    queue->f4 = kind;
    if (queue->fC == 0 && queue->f8 < sequence)
        queue->f8 = sequence;

    delta = (s32)(sequence - queue->f8);
    if (delta < 0) {
        if ((s32)(queue->f8 - sequence) < 64)
            return;
        queue->f8 = sequence;
    } else if (delta < 64)
        goto insert;
    else {
        func_01ED3B08(queue);
        queue->f4 = kind;
        queue->f8 = sequence;
    }

    while ((s32)(sequence - queue->f8) >= 64) {
        u32 i = queue->f8 & 63;
        if (queue->entries[i].f4 != 0) {
            queue->entries[i].f4 = 0;
            queue->f0 = 2;
            queue->fC--;
        }
        queue->f8++;
    }

insert:
    if (queue->entries[slot].f4 != 0) {
        queue->entries[slot].f4 = 0;
        queue->fC--;
    }
    queue->entries[slot].f0 = sequence;
    if (count != 0) {
        func_0011A370((u8 *)(slot * sizeof(Entry) + (u32)queue + 24), data, count);
        queue->entries[slot].f4 = count;
        queue->fC++;
    }
    if (queue->f0 == 1 && queue->fC >= 5)
        queue->f0 = 0;
    if (queue->fC >= 48)
        queue->f0 = 2;
}
