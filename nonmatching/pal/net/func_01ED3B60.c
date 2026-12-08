/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 464 / disc 488.
 *
 * Best structural draft p1.c, SIZE ours 464 / disc 488. It keeps the retail 0x40-byte frame
 * and set of six saved registers. The kind and sequence registers are swapped, the reset path
 * carries the new sequence rather than reloading it, and record address setup no longer shares
 * a base rooted at queue+4. The typed entry layout uses a 256-byte stride and a 248-byte
 * payload, matching the reset routine at 01ED3B08. Queue counters must remain within their
 * initialized 64-slot bounds. p5-p7 reached 468 bytes, but moving the character base to
 * queue+4 required an extra saved register and flipped the primary branch. p2 should not be
 * retained because its character pointer was derived from the f4 subobject rather than from
 * the complete queue. Separate length pointers, loop peeling, and the no-GCSE profile did not
 * restore retail layout. The stock compiler needs to retain the separate field base without
 * increasing register pressure. Main-only PAL body. No relocation audit was run because there
 * was no raw MATCH.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01ED3B60 nonmatching/pal/net/func_01ED3B60.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 data[248];
} Entry;

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
    s32 fC;
    Entry entries[64];
} Queue;

extern void func_01ED3B08(Queue *queue);
extern void *func_0011A370(void *out, const void *in, u32 count);

/* Queues one record in the sequence-indexed buffer. */
void func_01ED3B60(Queue *queue, u32 kind, u32 sequence, const u8 *data, u32 count)
{
    u32 slot = sequence & 63;
    Entry *entry;
    s32 delta;

    if (count > sizeof(queue->entries[0].data) || queue == 0 || count == 0)
        return;

    queue->f4 = kind;
    if (queue->fC == 0 && (u32)queue->f8 < sequence)
        queue->f8 = sequence;

    delta = (s32)(sequence - (u32)queue->f8);
    if (delta < 0) {
        if ((s32)((u32)queue->f8 - sequence) < 64)
            return;
        queue->f8 = sequence;
    } else if (delta >= 64) {
        func_01ED3B08(queue);
        queue->f4 = kind;
        queue->f8 = sequence;
    }

    while ((s32)(sequence - (u32)queue->f8) >= 64) {
        entry = &queue->entries[(u32)queue->f8 & 63];
        if (entry->f4 != 0) {
            entry->f4 = 0;
            queue->f0 = 2;
            queue->fC--;
        }
        queue->f8 = (u32)queue->f8 + 1U;
    }

    entry = &queue->entries[slot];
    if (entry->f4 != 0) {
        entry->f4 = 0;
        queue->fC--;
    }
    entry->f0 = sequence;
    if (count != 0) {
        func_0011A370(entry->data, data, count);
        entry->f4 = count;
        queue->fC++;
    }
    if (queue->f0 == 1 && (u32)queue->fC >= 5)
        queue->f0 = 0;
    if ((u32)queue->fC >= 48)
        queue->f0 = 2;
}
