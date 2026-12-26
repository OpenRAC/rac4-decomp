/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u32 key;
    u32 size;
    u8 payload[0x1F8];
} FragmentSlot;

typedef struct {
    u32 read_sequence;
    u32 f4;
    u32 count;
    FragmentSlot slots[64];
} FragmentRing;

/* Finds the next complete fragmented message in the 64-slot ring and returns its total length. */
u32 media_fragment_ring_find_message(FragmentRing *arg0) {
    u32 saved = 0;
    u32 total = 0;
    u32 head;
    u32 seq;
    u32 idx;
    u32 cur;
    u32 i;

    if (arg0 == NULL) {
        return 0;
    }
    head = arg0->read_sequence;
    seq = head & 0x1FFFFFFF;
    idx = head & 0x3F;
    if (arg0->count == 0) {
        return 0;
    }
    if (arg0->slots[idx].size == 0 || (arg0->slots[idx].key & 0x20000000) == 0) {
        u32 w;
        u32 next_seq;
        cur = idx;
        do {
            cur = (cur + 1) & 0x3F;
            if (cur == idx) {
                break;
            }
        } while (arg0->slots[cur].size == 0 || (arg0->slots[cur].key & 0x20000000) == 0);
        w = arg0->slots[cur].key;
        next_seq = w & 0x1FFFFFFF;
        if (head < next_seq) {
            arg0->read_sequence = next_seq;
            seq = next_seq;
            idx = w & 0x3F;
        } else {
            return 0;
        }
    }

    cur = idx;
    i = 0;
    do {
        FragmentSlot *rec = &arg0->slots[cur];
        u32 hdr = rec->key;
        if (hdr & 0x20000000) {
            saved = hdr;
            total = rec->size;
            seq = saved & 0x1FFFFFFF;
            seq++;
        } else if (total == 0 || rec->size == 0 || seq != (hdr & 0x1FFFFFFF)) {
            total = 0;
        } else {
            total += rec->size;
            if (hdr & 0x40000000) {
                break;
            }
            seq++;
        }
        cur = (cur + 1) & 0x3F;
        i++;
    } while (i < 64);
    if (i == 64) {
        total = 0;
    }
    if (total != 0) {
        arg0->read_sequence = saved;
    }
    return total;
}
