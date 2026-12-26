/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u8 f0[0xC]; u16 send_flags; u8 fE[2]; } PacketTrailer;
extern void *libc_memset(void *, s32, u32);
extern void *net_queue_last(void *arg0);
extern s32 net_queue_insert_after(void *, void *, void *);

/* Queues the spans as one packet, with a 4-byte word in front and a cleared 16-byte tail holding
   send_flags behind. Returns 3 when it cannot be queued. */
s32 net_queue_packet(s32 arg0, void *queue, IovList *spans, u16 send_flags, s32 checksum) {
    PacketTrailer trailer;
    IovList all_spans;
    s32 front;
    s32 i;

    front = checksum;
    libc_memset(&trailer, 0, sizeof(trailer));
    trailer.send_flags = send_flags;
    if (spans->count < 8) {
        spans->v[spans->count].p = &trailer;
        spans->v[spans->count].n = sizeof(trailer);
        spans->total += sizeof(trailer);
        spans->count++;
    }
    all_spans.count = 0;
    all_spans.total = 0;
    all_spans.v[all_spans.count].p = &front;
    all_spans.v[all_spans.count].n = 4;
    all_spans.total += 4;
    all_spans.count++;
    for (i = 0; i < spans->count; i++) {
        if (all_spans.count < 8) {
            all_spans.v[all_spans.count].p = spans->v[i].p;
            all_spans.v[all_spans.count].n = spans->v[i].n;
            all_spans.total += spans->v[i].n;
            all_spans.count++;
        }
    }
    spans->count--;
    spans->total -= spans->v[spans->count].n;
    return net_queue_insert_after(queue, net_queue_last(queue), &all_spans) ? 3 : 0;
}
