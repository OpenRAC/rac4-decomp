#include "common.h"
#include "names/pal/game.h"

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

/* Based on OpenRAC/rac3-decomp PAL func_003B20A8.
 * Trim the oldest ranges while their starts lie in the requested window. */
s32 vi_buf_trim_time_stamps(RangeRing *ring, const Range *window)
{
    Range *base;
    s32 size;
    s32 index;
    s32 overlap;
    Range *range;
    s32 skip;
    s32 bytes;
    s32 remaining;
    s32 count;
    s64 emptyMarker;

    overlap = 1;
    index = (ring->next - ring->count + ring->capacity) % ring->capacity;
    size = ring->pages << 11;
    if (ring->count > 0) {
        range = &ring->ranges[index];
        if (range->length != 0 && window->length != 0) {
            emptyMarker = -1;
            do {
                bytes = range->start;
                if ((bytes + size - window->start) % size < window->length) {
                    skip = window->start + window->length - bytes;
                    if (range->length < skip)
                        skip = range->length;
                    remaining = range->length - skip;
                    range->length = remaining;
                    range->start = (bytes + skip) % size;
                    if (remaining == 0) {
                        if (range->f00 >= 0) {
                            range->f00 = emptyMarker;
                            range->f08 = emptyMarker;
                            range->start = 0;
                            range->length = 0;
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
                do {
                    base = ring->ranges;
                } while (0);
                range = &base[index];
                bytes = range->length;
                if (bytes == 0)
                    break;
            } while (window->length != 0);
        }
    }
    return 0;
}
