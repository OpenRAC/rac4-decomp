/* PAL SCES_532.85 near miss.
 * Stock checker verdict is SIZE ours 296 / disc 304.
 *
 * The body walks a range ring and saturates its remaining count at zero. It
 * retains the native form of the conditional count update, but schedules the
 * record clears and loop arithmetic differently. Retail reuses neither the
 * constant register nor the loop-head instruction placement in the same way.
 * There are no symbol relocations in main, frontbin, or the 14 overlays.
 *
 * This draft assumes a positive ring capacity, a positive page span fitting
 * in a signed word after scaling by 2048, valid in-ring indices, and signed
 * range arithmetic that stays within word bounds. The native word arithmetic
 * and raw divisions do not by themselves establish those C input bounds.
 *
 * Reproduce from the clone root with:
 * python3 tools/check_func.py --version pal func_004F2780 \
 *   nonmatching/pal/game/func_004F2780.c --diff
 */
#include "common.h"

typedef struct {
    s64 f00;
    s64 f08;
    s32 start;
    s32 length;
} Range;

typedef struct {
    u8 pad00[8];
    s32 pages;
    u8 pad0C[0x44];
    Range *ranges;
    s32 capacity;
    s32 count;
    s32 next;
} RangeRing;

/* Consume ranges that overlap the requested window in the ring buffer. */
s32 func_004F2780(RangeRing *ring, const Range *window)
{
    s32 index = (ring->next - ring->count + ring->capacity) % ring->capacity;
    s32 size = ring->pages << 11;
    s32 overlap = 1;
    Range *range;

    if (ring->count > 0) {
        range = &ring->ranges[index];
        while (range->length && window->length) {
            s32 start = range->start;
            s32 windowStart = window->start;
            if ((start + size - windowStart) % size < window->length) {
                s32 count = range->length;
                s32 skip = windowStart + window->length - start;
                s32 remaining;
                if (count < skip)
                    skip = count;
                remaining = count - skip;
                range->length = remaining;
                range->start = (start + skip) % size;
                if (remaining == 0) {
                    if (range->f00 >= 0) {
                        range->length = 0;
                        range->f00 = -1;
                        range->f08 = -1;
                        range->start = 0;
                    }
                    count = ring->count - 1;
                    if (count < 0)
                        count = 0;
                    ring->count = count;
                }
            } else {
                overlap = 0;
            }
            index = (index + 1) % ring->capacity;
            if (!overlap)
                break;
            range = &ring->ranges[index];
        }
    }
    return 0;
}
