/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 len; s32 blocks; char data[1]; } Pkt_8;
typedef struct { s32 f0; char _p4[0xC]; s32 write_offset; } RingCursors;
typedef struct {
    char _p0[4];
    s32 count;
    char _p8[0x14];
    char *cur;
    char _p20[8];
    char *base;
    char *limit;
    RingCursors *info;
} NetTransferRing;
/* Advances the ring over one padded record and returns its payload as one or two spans, two when
   it wraps. All outputs are zero when the ring is empty. */
s32 net_ring_read(NetTransferRing *ring, char **p1, s32 *first_size, char **second, s32 *second_size) {
    Pkt_8 *record;
    s32 size;
    char *next;
    char *data;
    char *limit;
    s32 first;
    s32 rest;
    *p1 = 0;
    *first_size = 0;
    *second = 0;
    *second_size = 0;
    record = (Pkt_8 *)ring->cur;
    if ((char *)record == ring->base + ring->info->write_offset) {
        return 0;
    }
    data = record->data;
    *p1 = data;
    size = record->blocks << 6;
    next = (char *)record + size;
    limit = ring->limit;
    rest = size - (limit - (char *)record);
    if (limit < next) {
        *first_size = first = limit - data;
        *second = ring->base;
        *second_size = record->len - first;
        ring->cur = ring->base + rest;
    } else {
        *first_size = record->len;
        ring->cur += size;
        if (limit == next) {
            ring->cur = ring->base;
        }
    }
    ring->count++;
    return 0;
}
