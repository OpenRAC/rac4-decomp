/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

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

extern void media_packet_ring_reset(Queue *queue);
extern void *libc_memcpy(void *out, const void *in, u32 count);

/* Stores a packet of up to 248 bytes in the ring slot its sequence number picks, dropping old
   ones and moving the read position forward when the new one is far ahead. Playback starts at 5
   packets. */
void func_01ED3B60__pal(Queue *ring, u32 kind, u32 sequence, const u8 *data, u32 count) {
    u32 slot = sequence & 63;
    s32 delta;

    if (count > sizeof(ring->entries[0].data) || ring == 0 || count == 0)
        return;

    ring->f4 = kind;
    if (ring->fC == 0 && ring->f8 < sequence)
        ring->f8 = sequence;

    delta = (s32)(sequence - ring->f8);
    if (delta < 0) {
        if ((s32)(ring->f8 - sequence) < 64)
            return;
        ring->f8 = sequence;
    } else if (delta < 64)
        goto insert;
    else {
        media_packet_ring_reset(ring);
        ring->f4 = kind;
        ring->f8 = sequence;
    }

    while ((s32)(sequence - ring->f8) >= 64) {
        u32 i = ring->f8 & 63;
        if (ring->entries[i].f4 != 0) {
            ring->entries[i].f4 = 0;
            ring->f0 = 2;
            ring->fC--;
        }
        ring->f8++;
    }

insert:
    if (ring->entries[slot].f4 != 0) {
        ring->entries[slot].f4 = 0;
        ring->fC--;
    }
    ring->entries[slot].f0 = sequence;
    if (count != 0) {
        libc_memcpy((u8 *)(slot * sizeof(Entry) + (u32)ring + 24), data, count);
        ring->entries[slot].f4 = count;
        ring->fC++;
    }
    if (ring->f0 == 1 && ring->fC >= 5)
        ring->f0 = 0;
    if (ring->fC >= 48)
        ring->f0 = 2;
}
