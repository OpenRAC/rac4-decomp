/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u32 sequence;
    u32 size;
    u8 data[248];
} Entry;

typedef struct {
    u32 state;
    u32 packet_type;
    u32 read_sequence;
    u32 count;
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

    ring->packet_type = kind;
    if (ring->count == 0 && ring->read_sequence < sequence)
        ring->read_sequence = sequence;

    delta = (s32)(sequence - ring->read_sequence);
    if (delta < 0) {
        if ((s32)(ring->read_sequence - sequence) < 64)
            return;
        ring->read_sequence = sequence;
    } else if (delta < 64)
        goto insert;
    else {
        media_packet_ring_reset(ring);
        ring->packet_type = kind;
        ring->read_sequence = sequence;
    }

    while ((s32)(sequence - ring->read_sequence) >= 64) {
        u32 i = ring->read_sequence & 63;
        if (ring->entries[i].size != 0) {
            ring->entries[i].size = 0;
            ring->state = 2;
            ring->count--;
        }
        ring->read_sequence++;
    }

insert:
    if (ring->entries[slot].size != 0) {
        ring->entries[slot].size = 0;
        ring->count--;
    }
    ring->entries[slot].sequence = sequence;
    if (count != 0) {
        libc_memcpy((u8 *)(slot * sizeof(Entry) + (u32)ring + 24), data, count);
        ring->entries[slot].size = count;
        ring->count++;
    }
    if (ring->state == 1 && ring->count >= 5)
        ring->state = 0;
    if (ring->count >= 48)
        ring->state = 2;
}
