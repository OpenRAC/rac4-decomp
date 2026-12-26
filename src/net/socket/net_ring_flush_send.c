/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u32 source;
    u32 destination;
    s32 size;
    s32 fC;
} DmaTransfer;

typedef struct {
    u8 pad0[0x10];
    s32 write_offset[4];
} RingCursors;

typedef struct {
    s32 f0;
    s32 pending_records;
    s32 dma_ids[5];
    u8 *flushed_position;
    u8 *write_position;
    s32 capacity;
    u8 *buffer_base;
    u8 *buffer_limit;
    RingCursors *cursors;
    s32 f34;
    u8 *remote_buffer;
    s32 f3C;
    u8 *remote_cursors;
} NetTransferRing;

extern s32 sif_dma_status(s32);
extern s32 sif_set_dma(DmaTransfer *, s32);
extern void libc_memset(void *, s32, s32);

/* Frees finished transfer handles, then queues the pending part of the ring (one or two pieces) and its header in a free slot. */
s32 net_ring_flush_send(NetTransferRing *p)
{
    DmaTransfer x[3];
    s32 i;
    s32 slot;
    s32 n;
    s32 saved;
    s32 r;
    u8 *rd;
    u8 *wr;

    n = 0;
    slot = -1;
    for (i = 0; i < 5; i++) {
        if (p->dma_ids[i] != 0) {
            if (sif_dma_status(p->dma_ids[i]) >= 0) {
                continue;
            }
            p->dma_ids[i] = 0;
        }
        slot = i;
    }
    if (slot == -1) {
        return 0;
    }
    if (p->pending_records != 0) {
        libc_memset(x, 0, sizeof(x));
        wr = p->write_position;
        rd = p->flushed_position;
        if (rd < wr) {
            x[n].source = (u32)rd;
            x[n].size = wr - rd;
            x[n].destination = (u32)(p->remote_buffer + (rd - p->buffer_base));
        } else if (wr < rd) {
            x[n].source = (u32)rd;
            x[n].size = p->buffer_limit - rd;
            x[n].destination = (u32)(p->remote_buffer + (rd - p->buffer_base));
            n++;
            x[n].source = (u32)p->buffer_base;
            x[n].size = wr - p->buffer_base;
            x[n].destination = (u32)p->remote_buffer;
        } else {
            x[n].source = (u32)p->buffer_base;
            x[n].size = p->capacity;
            x[n].destination = (u32)p->remote_buffer;
        }
        n++;
        saved = p->cursors->write_offset[0];
        p->cursors->write_offset[0] = p->write_position - p->buffer_base;
        x[n].source = (u32)p->cursors->write_offset;
        x[n].size = sizeof(p->cursors->write_offset);
        x[n].destination = (u32)(p->remote_cursors + 0x10);
        r = sif_set_dma(x, n + 1);
        p->dma_ids[slot] = r;
        if (r != 0) {
            p->pending_records = 0;
            p->flushed_position = p->write_position;
        } else {
            p->cursors->write_offset[0] = saved;
        }
    }
    return 0;
}
