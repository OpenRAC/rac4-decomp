/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8[0x1F8];
} Type2;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    Type2 fC[64];
} Type1;

/* Finds the next complete fragmented message in the 64-slot ring and returns its total length. */
u32 func_01ED4038(Type1 *arg0) {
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
    head = arg0->f0;
    seq = head & 0x1FFFFFFF;
    idx = head & 0x3F;
    if (arg0->f8 == 0) {
        return 0;
    }
    if (arg0->fC[idx].f4 == 0 || (arg0->fC[idx].f0 & 0x20000000) == 0) {
        u32 w;
        u32 next_seq;
        cur = idx;
        do {
            cur = (cur + 1) & 0x3F;
            if (cur == idx) {
                break;
            }
        } while (arg0->fC[cur].f4 == 0 || (arg0->fC[cur].f0 & 0x20000000) == 0);
        w = arg0->fC[cur].f0;
        next_seq = w & 0x1FFFFFFF;
        if (head < next_seq) {
            arg0->f0 = next_seq;
            seq = next_seq;
            idx = w & 0x3F;
        } else {
            return 0;
        }
    }

    cur = idx;
    i = 0;
    do {
        Type2 *rec = &arg0->fC[cur];
        u32 hdr = rec->f0;
        if (hdr & 0x20000000) {
            saved = hdr;
            total = rec->f4;
            seq = saved & 0x1FFFFFFF;
            seq++;
        } else if (total == 0 || rec->f4 == 0 || seq != (hdr & 0x1FFFFFFF)) {
            total = 0;
        } else {
            total += rec->f4;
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
        arg0->f0 = saved;
    }
    return total;
}
