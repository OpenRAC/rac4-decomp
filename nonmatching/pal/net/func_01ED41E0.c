/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 50/408 (15 words differ).
 *
 * Best candidate p4.c, BYTES 50/408 across 15 words. The copy loop and epilogue match from
 * +0x7C onward. The remaining block at +0x40 through +0x78 merges the zero-length and capacity
 * guards differently, reuses s0 for the comparison, and assigns the initial slot directly.
 * Computing capacity before the guard enabled the intended sltu delay slot. Separate returns
 * reached the retail branch polarity but still placed the error constant and first slot
 * differently. The no-GCSE profile left the same differences. Main-only PAL target. The
 * pre-scan helper at 01ED4038 returns the assembled length and can update the starting
 * sequence. Copy safety depends on its scan matching the same queue state and on output
 * storage being disjoint from the queue. No relocation audit was run because there was no raw
 * MATCH.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01ED41E0 nonmatching/pal/net/func_01ED41E0.c --diff
 */
#include "common.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 data[504];
} Entry;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    Entry entries[64];
} Queue;

extern s32 func_01ED4038(u8 *queue);
extern void *func_0011A370(void *out, const void *in, u32 count);

/* Consumes one complete record from the sequence-indexed buffer. */
s32 func_01ED41E0(Queue *queue, u8 *out, u32 capacity)
{
    u32 total = func_01ED4038((u8 *)queue);
    s32 noSpace = capacity < total;
    u32 sequence;
    u32 slot;
    u32 i;

    if (total == 0 || noSpace)
        return -1;

    sequence = queue->f0 & 0x1FFFFFFF;
    slot = queue->f0 & 63;
    total = 0;
    if (queue->f8 == 0)
        return 0;

    for (i = 0; i < 64; i++, slot = (slot + 1) & 63) {
        Entry *entry = &queue->entries[slot];
        if ((entry->f0 & 0x20000000) != 0) {
            func_0011A370(out + total, entry->data, entry->f4);
            total += entry->f4;
            entry->f4 = 0;
            sequence = entry->f0 & 0x1FFFFFFF;
            queue->f8--;
            sequence++;
        } else if (total == 0 || entry->f4 == 0 || sequence != (entry->f0 & 0x1FFFFFFF)) {
            total = 0;
        } else {
            func_0011A370(out + total, entry->data, entry->f4);
            total += entry->f4;
            entry->f4 = 0;
            queue->f8--;
            if ((entry->f0 & 0x40000000) != 0)
                break;
            sequence++;
        }
    }

    if (i == 64)
        total = 0;
    if (total != 0)
        queue->f0 = sequence + 1;
    return total;
}
