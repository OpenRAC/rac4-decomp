/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 net_ring_reserve(s32, s32, s32 *, s32 *, s32 *, s32 *);
extern s32 net_ring_commit_record(s32, s32, s32);
extern s32 net_send_ring;

typedef struct { u8 *p; s32 len; } Pair;
typedef struct { Pair data[8]; s32 total_size; s32 segment_count; } SegmentList;

/* Reserves room in the send ring for a header of the given size plus the segments in the list,
   copies them across any wrap and commits. Returns 0, or -0x222 when the ring is full. */
s32 net_queue_record(u8 *header, s32 header_size, SegmentList *segments) {
    s32 first, first_size, second, second_size;
    s32 rem;
    u8 *src;
    s32 avail;
    u8 *out;
    s32 n;
    s32 i;

    if (net_ring_reserve(net_send_ring, header_size + segments->total_size, &first, &first_size, &second, &second_size) != 0)
        return -0x222;

    src = header;
    rem = header_size;
    out = (u8 *)first;
    avail = first_size;
    if (src != 0 && rem > 0) {
        n = rem < avail ? rem : avail;
        if (n != 0) {
            libc_memcpy(out, src, n);
            out += n;
            src += n;
            rem -= n;
            avail -= n;
        }
        if (avail == 0) {
            out = (u8 *)second;
            avail = second_size;
        }
        if (rem != 0) {
            libc_memcpy(out, src, rem);
            out += rem;
            avail -= rem;
        }
    }

    i = 0;
    while (i < segments->segment_count) {
        src = segments->data[i].p;
        rem = segments->data[i].len;
        if (src != 0) {
            if (rem > 0) {
                n = rem < avail ? rem : avail;
                if (n != 0) {
                    libc_memcpy(out, src, n);
                    out += n;
                    src += n;
                    rem -= n;
                    avail -= n;
                }
                if (avail == 0) {
                    out = (u8 *)second;
                    avail = second_size;
                }
                if (rem != 0) {
                    libc_memcpy(out, src, rem);
                    out += rem;
                    avail -= rem;
                }
            }
        }
        i++;
    }

    net_ring_commit_record(net_send_ring, first, second);
    return 0;
}
